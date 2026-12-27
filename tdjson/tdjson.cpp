#include <atomic>
#include <chrono>
#include <cmath>
#include <condition_variable>
#include <cstdlib>
#include <cstring>
#include <mutex>
#include <nanobind/nanobind.h>
#include <nanobind/stl/optional.h>
#include <optional>
#include <string>
#include <td/telegram/td_json_client.h>
#include <thread>
#include <utility>
#include <vector>

namespace nb = nanobind;
using bytes = nb::bytes;

// Marks that a thread is receiving updates. UpdateQueue is shared, so only one thread can use it at a time.
// If td_receive is called from a second thread, it raises RuntimeError. Only close_clients() waits for the first one.
class ReceiveGuard {
 public:
  ReceiveGuard() : is_only_receiver_(!is_receiving_.exchange(true)) {
  }
  ReceiveGuard(const ReceiveGuard &) = delete;
  ReceiveGuard &operator=(const ReceiveGuard &) = delete;
  ~ReceiveGuard() {
    release();
  }

  bool is_only_receiver() const {
    return is_only_receiver_;
  }

  void release() {
    if (is_only_receiver_) {
      is_only_receiver_ = false;
      is_receiving_ = false;
    }
  }

 private:
  static std::atomic<bool> is_receiving_;
  bool is_only_receiver_;
};

std::atomic<bool> ReceiveGuard::is_receiving_{false};

// Releases the GIL while TDLib is working.
//
// Python 3.10 - 3.13 kill the threads that ask for the GIL while the interpreter is exiting, which aborts the process
// if there is C++ code on the stack. So after start_exit() all other threads are stopped here and never ask for it.
class ReleaseGil {
 public:
  explicit ReleaseGil(ReceiveGuard *guard = nullptr) : state_(PyEval_SaveThread()), guard_(guard) {
    if (must_stop()) {
      stop();
    }
  }
  ReleaseGil(const ReleaseGil &) = delete;
  ReleaseGil &operator=(const ReleaseGil &) = delete;
  ~ReleaseGil() {
    waiting_threads_++;
    if (must_stop()) {
      waiting_threads_--;
      stop();
    }
    PyEval_RestoreThread(state_);
    waiting_threads_--;
  }

  // must be called without the GIL
  static void start_exit() {
    exit_thread_ = PyThread_get_thread_ident();
    is_exiting_ = true;
    while (waiting_threads_ != 0) {
      std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
  }

 private:
  static std::atomic<bool> is_exiting_;
  static std::atomic<unsigned long> exit_thread_;
  static std::atomic<int> waiting_threads_;

  PyThreadState *state_;
  ReceiveGuard *guard_;

  static bool must_stop() {
    return is_exiting_ && exit_thread_ != PyThread_get_thread_ident();
  }

  void stop() {
    if (guard_ != nullptr) {
      guard_->release();
    }
    while (true) {
      std::this_thread::sleep_for(std::chrono::hours(1));
    }
  }
};

std::atomic<bool> ReleaseGil::is_exiting_{false};
std::atomic<unsigned long> ReleaseGil::exit_thread_{0};
std::atomic<int> ReleaseGil::waiting_threads_{0};

// Takes all updates that TDLib has ready at once, so the GIL is released one time for all of them and not for each.
// Must be used only by the thread that is the only receiver, see ReceiveGuard.
class UpdateQueue {
 public:
  bool empty() const {
    return next_ == ends_.size();
  }

  // must be called only if the queue is empty
  void fill(double timeout) {
    ends_.clear();
    next_ = 0;
    if (data_.capacity() > 4 * MAX_SIZE) {
      data_ = std::string();
    }
    data_.clear();

    auto update = td_receive(timeout);
    while (update != nullptr) {
      check_closed(update);
      data_.append(update);
      ends_.push_back(data_.size());
      if (ends_.size() == MAX_COUNT || data_.size() >= MAX_SIZE) {
        break;
      }
      update = td_receive(0.0);
    }
  }

  bytes pop() {
    auto begin = next_ == 0 ? 0 : ends_[next_ - 1];
    auto end = ends_[next_++];
    return bytes(data_.data() + begin, end - begin);
  }

  const std::vector<int> &closed_clients() const {
    return closed_clients_;
  }

 private:
  static constexpr size_t MAX_COUNT = 64;
  static constexpr size_t MAX_SIZE = 1 << 18;

  std::string data_;
  std::vector<size_t> ends_;
  size_t next_ = 0;
  std::vector<int> closed_clients_;

  void check_closed(const char *update) {
    static constexpr char PREFIX[] =
        "{\"@type\":\"updateAuthorizationState\",\"authorization_state\":{\"@type\":\"authorizationStateClosed\"}";
    static constexpr char CLIENT_ID[] = "\"@client_id\":";
    if (std::strncmp(update, PREFIX, sizeof(PREFIX) - 1) != 0) {
      return;
    }
    auto client_id = std::strstr(update, CLIENT_ID);
    if (client_id != nullptr) {
      closed_clients_.push_back(std::atoi(client_id + sizeof(CLIENT_ID) - 1));
    }
  }
};

// Sends requests from its own thread, so td_send doesn't need to release the GIL and to wait for it again.
class RequestQueue {
 public:
  // can be called with the GIL, because the mutex is never held while TDLib or Python is working
  void push(int client_id, const char *request, size_t size) {
    std::string request_copy(request, size);
    {
      std::lock_guard<std::mutex> guard(mutex_);
      if (!is_started_) {
        std::thread([this] { run(); }).detach();
        is_started_ = true;
      }
      requests_.emplace_back(client_id, std::move(request_copy));
      if (!is_waiting_) {
        return;
      }
      is_waiting_ = false;
    }
    has_requests_.notify_one();
  }

 private:
  std::mutex mutex_;
  std::condition_variable has_requests_;
  std::vector<std::pair<int, std::string>> requests_;
  bool is_started_ = false;
  bool is_waiting_ = false;

  void run() {
    std::vector<std::pair<int, std::string>> requests;
    std::unique_lock<std::mutex> lock(mutex_);
    while (true) {
      while (requests_.empty()) {
        is_waiting_ = true;
        has_requests_.wait(lock);
      }
      is_waiting_ = false;
      requests.swap(requests_);
      lock.unlock();
      for (auto &request : requests) {
        td_send(request.first, request.second.c_str());
      }
      requests.clear();
      lock.lock();
    }
  }
};

// never destroyed, because its thread works until the process exits
static RequestQueue *requests = new RequestQueue();

// never destroyed, because other threads can use it while the process is exiting
static UpdateQueue &updates = *new UpdateQueue();

static std::atomic<int> last_client_id{0};
static std::atomic<bool> has_requests{false};
static unsigned long main_thread = 0;
static int main_process = 0;

int create_client_id() {
  ReleaseGil release;
  int client_id = td_create_client_id();
  int last = last_client_id;
  while (last < client_id && !last_client_id.compare_exchange_weak(last, client_id)) {
  }
  return client_id;
}

void send(int client_id, const bytes &request) {
  has_requests = true;
  requests->push(client_id, request.c_str(), request.size());
}

std::optional<bytes> receive(double timeout) {
  // only the main thread can handle signals, so it wakes up to check for them
  constexpr double SIGNAL_CHECK_PERIOD = 0.1;

  if (std::isnan(timeout)) {
    throw nb::value_error("timeout must not be NaN");
  }

  ReceiveGuard guard;
  if (!guard.is_only_receiver()) {
    PyErr_SetString(PyExc_RuntimeError, "td_receive must not be called simultaneously from two different threads");
    throw nb::python_error();
  }

  bool is_main_thread = PyThread_get_thread_ident() == main_thread;
  while (updates.empty()) {
    bool is_last = !is_main_thread || timeout <= SIGNAL_CHECK_PERIOD;
    {
      ReleaseGil release(&guard);
      updates.fill(is_last ? timeout : SIGNAL_CHECK_PERIOD);
    }
    if (!updates.empty()) {
      break;
    }
    if (is_main_thread && PyErr_CheckSignals() != 0) {
      throw nb::python_error();
    }
    if (is_last) {
      return std::nullopt;
    }
    timeout -= SIGNAL_CHECK_PERIOD;
  }

  return updates.pop();
}

std::optional<bytes> execute(const bytes &request) {
  const char *result;

  {
    ReleaseGil release;
    result = td_execute(request.c_str());
  }

  if (!result) {
    return std::nullopt;
  }

  return bytes(result);
}

// TDLib can crash if the process exits while its clients are open, so they are closed before that
void close_clients(double timeout) {
  ReleaseGil release;
  ReleaseGil::start_exit();
  if (!has_requests) {
    return;
  }

  static constexpr char CLOSE_REQUEST[] = "{\"@type\":\"close\"}";
  int client_count = last_client_id;
  for (int client_id = 1; client_id <= client_count; client_id++) {
    requests->push(client_id, CLOSE_REQUEST, sizeof(CLOSE_REQUEST) - 1);
  }

  auto deadline = std::chrono::steady_clock::now() + std::chrono::duration<double>(timeout);
  while (std::chrono::steady_clock::now() < deadline) {
    ReceiveGuard guard;
    if (!guard.is_only_receiver()) {
      // another thread is still in td_receive, the responses will wake it up
      std::this_thread::sleep_for(std::chrono::milliseconds(1));
      continue;
    }
    if (updates.closed_clients().size() >= static_cast<size_t>(client_count)) {
      break;
    }
    updates.fill(0.1);
  }
}

int get_process_id() {
  return nb::cast<int>(nb::module_::import_("os").attr("getpid")());
}

void close_at_exit() {
  // TDLib threads don't exist in forked processes
  if (get_process_id() == main_process) {
    close_clients(5.0);
  }
}

// the thread of the queue doesn't exist in the forked process, and its mutex can be locked forever
void after_fork() {
  requests = new RequestQueue();
}

NB_MODULE(tdjson_ext, m) {
  main_thread = nb::cast<unsigned long>(nb::module_::import_("threading").attr("main_thread")().attr("ident"));

  main_process = get_process_id();
  auto os = nb::module_::import_("os");
  if (nb::hasattr(os, "register_at_fork")) {
    os.attr("register_at_fork")(nb::arg("after_in_child") = nb::cpp_function(&after_fork));
  }
  nb::module_::import_("atexit").attr("register")(nb::cpp_function(&close_at_exit));

  m.def("td_create_client_id", &create_client_id, "Returns an opaque identifier of a new TDLib instance")
      .def("td_send", &send, nb::arg("client_id"), nb::arg("request"),
           "Sends request to the TDLib client. May be called from any thread")
      .def("td_receive", &receive, nb::arg("timeout"),
           "Receives incoming updates and request responses. Must not be called simultaneously from two different "
           "threads")
      .def("td_execute", &execute, nb::arg("request"), "Synchronously executes a TDLib request");
}
