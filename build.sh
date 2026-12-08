#!/bin/sh
# Builds the module inside a Fedora container matching the host release,
# so no compiler or -devel packages are needed on the host.
set -eu
cd "$(dirname "$0")"
. /etc/os-release
IMAGE="registry.fedoraproject.org/fedora:${VERSION_ID}"

podman run --rm -v "$PWD":/src:Z -w /src "$IMAGE" sh -c '
  dnf -y -q install gcc-c++ cmake extra-cmake-modules sassc \
      qt6-qtbase-devel kf6-kcoreaddons-devel kf6-kconfig-devel kf6-kdbusaddons-devel &&
  cmake -S . -B build -DCMAKE_BUILD_TYPE=Release &&
  cmake --build build -j"$(nproc)"
'
echo "Built: build/bin/kf6/kded/adwaitacolors.so"
