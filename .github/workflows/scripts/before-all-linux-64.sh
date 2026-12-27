#!/usr/bin/env bash

# deps
yum install -y centos-release-scl-rh epel-release
yum install -y devtoolset-9-gcc devtoolset-9-gcc-c++
yum install -y wget gcc-c++ make git perl-IPC-Cmd gperf ninja-build
/opt/python/cp313-cp313/bin/python -m pip install cmake

# CI keeps the built libraries in this directory between runs
DEPS_DIR=${DEPS_DIR:-/tmp/deps}

if [ ! -d "$DEPS_DIR/usr/local" ]; then
  # Go, aws-lc needs it to build
  GOARCH=$(uname -m | sed 's/^x86_64$/amd64/;s/^aarch64$/arm64/')
  wget -O go.tar.gz "https://go.dev/dl/go1.24.0.linux-$GOARCH.tar.gz" || exit 1
  tar -xzf go.tar.gz -C /usr/local
  rm go.tar.gz
  export PATH="/usr/local/go/bin:$PATH"

  # aws-lc from source, as shared libraries with versioned names (libssl-awslc.so)
  wget -O aws-lc.tar.gz "https://github.com/aws/aws-lc/archive/refs/tags/v$AWSLC_VERSION.tar.gz" || exit 1
  tar -xzf aws-lc.tar.gz
  rm aws-lc.tar.gz
  mv aws-lc-$AWSLC_VERSION aws-lc
  cd aws-lc
  mkdir build
  cd build
  cmake -DCMAKE_BUILD_TYPE=Release -DBUILD_SHARED_LIBS=ON -DENABLE_PRE_SONAME_BUILD=OFF \
        -DBUILD_TESTING=OFF -DBUILD_TOOL=OFF -DCMAKE_INSTALL_LIBDIR=lib .. || exit 1
  make -j$(($(nproc) + 2)) || exit 1
  make install DESTDIR="$DEPS_DIR" || exit 1
  cd ../.. && rm -rf aws-lc

  # zlib-ng from source, as a static library with the zlib API
  wget -O zlib-ng.tar.gz "https://github.com/zlib-ng/zlib-ng/archive/refs/tags/$ZLIB_NG_VERSION.tar.gz" || exit 1
  mkdir zlib-ng
  tar -xzf zlib-ng.tar.gz --strip-components=1 -C zlib-ng
  rm zlib-ng.tar.gz
  cmake -S zlib-ng -B zlib-ng/build -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_LIBDIR=lib \
        -DCMAKE_POSITION_INDEPENDENT_CODE=ON -DBUILD_SHARED_LIBS=OFF -DZLIB_COMPAT=ON -DBUILD_TESTING=OFF || exit 1
  DESTDIR="$DEPS_DIR" cmake --build zlib-ng/build --target install -j$(($(nproc) + 2)) || exit 1
  rm -rf zlib-ng
fi

cp -a "$DEPS_DIR/usr/local/." /usr/local/ || exit 1
ldconfig

#Build TDLib
git clone --depth 100 https://github.com/tdlib/td.git
cd td
git checkout $TDLIB_COMMIT_HASH || exit 1
sed -i '
/^if (NOT CMAKE_CROSSCOMPILING)$/{
N
s/^if (NOT CMAKE_CROSSCOMPILING)\n[[:space:]]*add_executable(tg_cli /if (FALSE)\n  add_executable(tg_cli /
}' CMakeLists.txt
sed -i '
s/^[[:space:]]*add_subdirectory(benchmark)[[:space:]]*$/# add_subdirectory(benchmark)/;
s/^[[:space:]]*add_subdirectory(test)[[:space:]]*$/# add_subdirectory(test)/
' CMakeLists.txt

rm -rf build
mkdir build
cd build
CC=/opt/rh/devtoolset-9/root/usr/bin/gcc CXX=/opt/rh/devtoolset-9/root/usr/bin/g++ cmake -G Ninja -DOPENSSL_ROOT_DIR=/usr/local -DZLIB_ROOT=/usr/local -DZLIB_USE_STATIC_LIBS=TRUE -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX:PATH=/usr/local -DTD_ENABLE_PCH=ON ..
cmake --build . --target install || exit 1
ls -l /usr/local
cd ../.. && rm -rf td
ldconfig
