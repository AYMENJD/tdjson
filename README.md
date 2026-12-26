<div align="center">

<p>
<a href="https://pypi.org/project/tdjson">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="https://raw.githubusercontent.com/AYMENJD/tdjson/main/assets/banner-dark.svg">
    <img src="https://raw.githubusercontent.com/AYMENJD/tdjson/main/assets/banner.svg" alt="tdjson, TDLib for Python">
  </picture>
</a>
<a href="https://cupofgram.pages.dev/donate?a=UQCeySURtYxvqF2jNXlsFrXuTEqPjJhGx8uoev6tUbD_HELL&amp;n=AYMEN&amp;t=3&amp;c=You+deserve+a+Cup+of+Gram+for+tdjson%21">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="https://raw.githubusercontent.com/AYMENJD/tdjson/main/assets/button-dark.svg">
    <img src="https://raw.githubusercontent.com/AYMENJD/tdjson/main/assets/button.svg" alt="Buy me a cup of Gram">
  </picture>
</a>
</p>

[![Version](https://img.shields.io/pypi/v/tdjson?style=flat&label=TDLib&logo=data:image/svg+xml;base64,PD94bWwgdmVyc2lvbj0iMS4wIiBlbmNvZGluZz0iVVRGLTgiPz4KPHN2ZyB3aWR0aD0iMTAwMHB4IiBoZWlnaHQ9IjEwMDBweCIgdmlld0JveD0iMCAwIDEwMDAgMTAwMCIgdmVyc2lvbj0iMS4xIiB4bWxucz0iaHR0cDovL3d3dy53My5vcmcvMjAwMC9zdmciIHhtbG5zOnhsaW5rPSJodHRwOi8vd3d3LnczLm9yZy8xOTk5L3hsaW5rIj4KICAgIDwhLS0gR2VuZXJhdG9yOiBTa2V0Y2ggNTMuMiAoNzI2NDMpIC0gaHR0cHM6Ly9za2V0Y2hhcHAuY29tIC0tPgogICAgPHRpdGxlPkFydGJvYXJkPC90aXRsZT4KICAgIDxkZXNjPkNyZWF0ZWQgd2l0aCBTa2V0Y2guPC9kZXNjPgogICAgPGRlZnM+CiAgICAgICAgPGxpbmVhckdyYWRpZW50IHgxPSI1MCUiIHkxPSIwJSIgeDI9IjUwJSIgeTI9Ijk5LjI1ODM0MDQlIiBpZD0ibGluZWFyR3JhZGllbnQtMSI+CiAgICAgICAgICAgIDxzdG9wIHN0b3AtY29sb3I9IiMyQUFCRUUiIG9mZnNldD0iMCUiPjwvc3RvcD4KICAgICAgICAgICAgPHN0b3Agc3RvcC1jb2xvcj0iIzIyOUVEOSIgb2Zmc2V0PSIxMDAlIj48L3N0b3A+CiAgICAgICAgPC9saW5lYXJHcmFkaWVudD4KICAgIDwvZGVmcz4KICAgIDxnIGlkPSJBcnRib2FyZCIgc3Ryb2tlPSJub25lIiBzdHJva2Utd2lkdGg9IjEiIGZpbGw9Im5vbmUiIGZpbGwtcnVsZT0iZXZlbm9kZCI+CiAgICAgICAgPGNpcmNsZSBpZD0iT3ZhbCIgZmlsbD0idXJsKCNsaW5lYXJHcmFkaWVudC0xKSIgY3g9IjUwMCIgY3k9IjUwMCIgcj0iNTAwIj48L2NpcmNsZT4KICAgICAgICA8cGF0aCBkPSJNMjI2LjMyODQxOSw0OTQuNzIyMDY5IEMzNzIuMDg4NTczLDQzMS4yMTY2ODUgNDY5LjI4NDgzOSwzODkuMzUwMDQ5IDUxNy45MTcyMTYsMzY5LjEyMjE2MSBDNjU2Ljc3MjUzNSwzMTEuMzY3NDMgNjg1LjYyNTQ4MSwzMDEuMzM0ODE1IDcwNC40MzE0MjcsMzAxLjAwMzUzMiBDNzA4LjU2NzYyMSwzMDAuOTMwNjcgNzE3LjgxNTgzOSwzMDEuOTU1NzQzIDcyMy44MDY0NDYsMzA2LjgxNjcwNyBDNzI4Ljg2NDc5NywzMTAuOTIxMjEgNzMwLjI1NjU1MiwzMTYuNDY1ODEgNzMwLjkyMjU1MSwzMjAuMzU3MzI5IEM3MzEuNTg4NTUxLDMyNC4yNDg4NDggNzMyLjQxNzg3OSwzMzMuMTEzODI4IDczMS43NTg2MjYsMzQwLjA0MDY2NiBDNzI0LjIzNDAwNyw0MTkuMTAyNDg2IDY5MS42NzUxMDQsNjEwLjk2NDY3NCA2NzUuMTEwOTgyLDY5OS41MTUyNjcgQzY2OC4xMDIwOCw3MzYuOTg0MzQyIDY1NC4zMDEzMzYsNzQ5LjU0NzUzMiA2NDAuOTQwNjE4LDc1MC43NzcwMDYgQzYxMS45MDQ2ODQsNzUzLjQ0ODkzOCA1ODkuODU2MTE1LDczMS41ODgwMzUgNTYxLjczMzM5Myw3MTMuMTUzMjM3IEM1MTcuNzI2ODg2LDY4NC4zMDY0MTYgNDkyLjg2NjAwOSw2NjYuMzQ5MTgxIDQ1MC4xNTAwNzQsNjM4LjIwMDAxMyBDNDAwLjc4NDQyLDYwNS42Njg3OCA0MzIuNzg2MTE5LDU4Ny43ODkwNDggNDYwLjkxOTQ2Miw1NTguNTY4NTYzIEM0NjguMjgyMDkxLDU1MC45MjE0MjMgNTk2LjIxNTA4LDQzNC41NTY0NzkgNTk4LjY5MTIyNyw0MjQuMDAwMzU1IEM1OTkuMDAwOTEsNDIyLjY4MDEzNSA1OTkuMjg4MzEyLDQxNy43NTg5ODEgNTk2LjM2NDc0LDQxNS4xNjA0MzEgQzU5My40NDExNjgsNDEyLjU2MTg4MSA1ODkuMTI2MjI5LDQxMy40NTA0ODQgNTg2LjAxMjQ0OCw0MTQuMTU3MTk4IEM1ODEuNTk4NzU4LDQxNS4xNTg5NDMgNTExLjI5Nzc5Myw0NjEuNjI1Mjc0IDM3NS4xMDk1NTMsNTUzLjU1NjE4OSBDMzU1LjE1NDg1OCw1NjcuMjU4NjIzIDMzNy4wODA1MTUsNTczLjkzNDkwOCAzMjAuODg2NTI0LDU3My41ODUwNDYgQzMwMy4wMzM5NDgsNTczLjE5OTM1MSAyNjguNjkyNzU0LDU2My40OTA5MjggMjQzLjE2MzYwNiw1NTUuMTkyNDA4IEMyMTEuODUxMDY3LDU0NS4wMTM5MzYgMTg2Ljk2NDQ4NCw1MzkuNjMyNTA0IDE4OS4xMzE1NDcsNTIyLjM0NjMwOSBDMTkwLjI2MDI4Nyw1MTMuMzQyNTg5IDIwMi42NTkyNDQsNTA0LjEzNDUwOSAyMjYuMzI4NDE5LDQ5NC43MjIwNjkgWiIgaWQ9IlBhdGgtMyIgZmlsbD0iI0ZGRkZGRiI+PC9wYXRoPgogICAgPC9nPgo8L3N2Zz4=)](https://pypi.org/project/tdjson)
[![Python Versions](https://img.shields.io/pypi/pyversions/tdjson?style=flat&logo=python)](https://pypi.org/project/tdjson)
[![Downloads](https://img.shields.io/pepy/dt/tdjson?style=flat&logo=pypi)](https://pypi.org/project/tdjson)

</div>

`tdjson` is a native Python binding for the JSON interface of [**TDLib**](https://github.com/tdlib/td), the official library for building **Telegram** clients. TDLib comes inside the package, so there is nothing to compile.

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="https://raw.githubusercontent.com/AYMENJD/tdjson/main/assets/flow-dark.svg">
  <img src="https://raw.githubusercontent.com/AYMENJD/tdjson/main/assets/flow.svg" alt="Your code sends JSON to tdjson, tdjson passes it to TDLib, and TDLib talks to Telegram">
</picture>

## Features

- **Nothing to compile**: TDLib is already built and included in the wheels
- **Native**: A small C++ extension made with [nanobind](https://github.com/wjakob/nanobind), no `ctypes`
- **Simple**: Only four functions, JSON goes in and JSON comes out
- **Thread friendly**: The GIL is released while TDLib is working, and there are wheels for free-threaded Python
- **Typed**: Comes with type stubs, so your editor can help you
- **No dependencies**: It only needs Python
- **Same version as TDLib**: The version of `tdjson` is the version of TDLib inside it

## Installation

```bash
pip install --upgrade tdjson
```

Python 3.10 or newer.

## Usage

```python
import json

import tdjson


def execute(request: dict) -> dict:
    return json.loads(tdjson.td_execute(json.dumps(request).encode()))


def send(client_id: int, request: dict) -> None:
    tdjson.td_send(client_id, json.dumps(request).encode())


# Answered right away, no client needed
execute({"@type": "setLogVerbosityLevel", "new_verbosity_level": 1})

# Create a client and send it a request
client_id = tdjson.td_create_client_id()
send(client_id, {"@type": "getOption", "name": "version", "@extra": "my-request"})

# Updates and answers of all clients arrive here
while True:
    event = tdjson.td_receive(10.0)
    if event is None:  # nothing came in 10 seconds
        continue

    event = json.loads(event)
    print(event["@type"])

    if event.get("@extra") == "my-request":
        print("TDLib", event["value"])
        break
```

To log in to an account, see the [full example](https://github.com/AYMENJD/tdjson/blob/main/examples/tdjson_example.py).

## Functions

| Function | What it does |
| --- | --- |
| `td_create_client_id()` | Creates a new client and returns its id. It starts after its first request |
| `td_send(client_id, request)` | Sends a request to a client, from any thread |
| `td_receive(timeout)` | Waits for the next update or answer, of any client. Returns `None` if nothing came in `timeout` seconds. Call it from one thread at a time |
| `td_execute(request)` | Runs a request and returns the answer right away. Only for requests that TDLib marks with "Can be called synchronously" |

Requests and answers are JSON as `bytes`. You can find all of them in the [TDLib documentation](https://core.telegram.org/tdlib/docs/td__api_8h.html).

## Platforms

| System | Architecture | Works on |
| --- | --- | --- |
| **Linux** | `x64`, `ARM64` | Debian 8+, Ubuntu 13.10+, Fedora 19+, RHEL 7+ |
| **Windows** | `x64` | Windows 10+ |
| **macOS** | Apple silicon | macOS 11+ |

There are no wheels for Alpine Linux, Intel Macs and 32-bit systems.

## Building a bot?

`tdjson` gives you TDLib as it is. If you want to write a bot with handlers, filters and typed methods, use [**Pytdbot**](https://github.com/pytdbot/client), it runs on `tdjson`:

```bash
pip install --upgrade "pytdbot[tdjson]"
```

## License

MIT [License](https://github.com/AYMENJD/tdjson/blob/main/LICENSE)
