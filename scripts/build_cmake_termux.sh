#!/usr/bin/env bash
# Termux / host: cross-compile with NDK cmake toolchain
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
CPP="$ROOT/app/src/main/cpp"
if [ -z "${NDK_ROOT:-${ANDROID_NDK_HOME:-}}" ]; then
  echo "Set ANDROID_NDK_HOME to NDK path"
  exit 1
fi
NDK="${NDK_ROOT:-$ANDROID_NDK_HOME}"
ABI="${1:-arm64-v8a}"
API=24
BUILD="$ROOT/build-$ABI"
rm -rf "$BUILD" && mkdir -p "$BUILD"
cmake -S "$CPP" -B "$BUILD" \
  -DCMAKE_TOOLCHAIN_FILE="$NDK/build/cmake/android.toolchain.cmake" \
  -DANDROID_ABI="$ABI" \
  -DANDROID_PLATFORM=android-$API \
  -DANDROID_STL=c++_static \
  -DCMAKE_BUILD_TYPE=Release
cmake --build "$BUILD" -j"$(nproc 2>/dev/null || echo 2)"
OUT="$ROOT/app/src/main/jniLibs/$ABI"
mkdir -p "$OUT"
cp -f "$BUILD"/libdecoded_nxkhil.so "$OUT/"
echo "OK $OUT/libdecoded_nxkhil.so"
ls -la "$OUT"
