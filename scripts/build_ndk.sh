#!/usr/bin/env bash
# Build libdecoded_nxkhil.so with Android NDK (ndk-build)
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
JNI="$ROOT/app/src/main/cpp"
if [ -z "${NDK_ROOT:-${ANDROID_NDK_HOME:-}}" ]; then
  echo "Set NDK_ROOT or ANDROID_NDK_HOME"
  exit 1
fi
NDK="${NDK_ROOT:-$ANDROID_NDK_HOME}"
# ndk-build expects jni/ layout — symlink
WORKDIR=$(mktemp -d)
mkdir -p "$WORKDIR/jni"
cp "$JNI"/{Android.mk,Application.mk,*.cpp,*.h} "$WORKDIR/jni/"
"$NDK/ndk-build" -C "$WORKDIR" NDK_PROJECT_PATH="$WORKDIR" NDK_APPLICATION_MK="$WORKDIR/jni/Application.mk"
OUT="$ROOT/app/src/main/jniLibs"
mkdir -p "$OUT"
cp -a "$WORKDIR/libs/." "$OUT/"
echo "built .so into $OUT"
find "$OUT" -name "*.so"
