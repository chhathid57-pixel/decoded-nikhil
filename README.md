# decoded nxkhil — Non-Root Android Architecture

**Not** Termux `/proc/pid/mem`. That path is SELinux-blocked and becomes a no-op.

## Real model
1. **In-process `.so`** (`libdecoded_nxkhil.so`) loaded inside the game address space
   (APK injection, mod menu loader, or Virtual Space / dual-app where your code and the game share a process/container).
2. **Floating overlay** (`OverlayService`) for toggles — `SYSTEM_ALERT_WINDOW`.
3. **offsets.h** — paste real values from your `libil2cpp.so` dump; set `kOffsetsFilled = 1`.

## Layout
```
app/src/main/cpp/     CMakeLists.txt Android.mk offsets.h mem_bridge.* aim.* jni_bridge.cpp
app/src/main/java/com/decoded/nxkhil/  NativeBridge OverlayService MainActivity
scripts/build_ndk.sh  scripts/build_cmake_termux.sh
```

## Fill offsets
Edit `app/src/main/cpp/offsets.h` after Il2CppDumper / your dump tool.
Set each `0x0` and finally `kOffsetsFilled = 1`.

## Build `.so` (NDK)
```bash
export ANDROID_NDK_HOME=/path/to/ndk
# CMake (recommended)
bash scripts/build_cmake_termux.sh arm64-v8a
bash scripts/build_cmake_termux.sh armeabi-v7a
# or ndk-build
bash scripts/build_ndk.sh
```

## Build APK
Open folder in Android Studio, sync Gradle, Run.
Or inject `libdecoded_nxkhil.so` with your existing loader into FF and call `NativeBridge.start()` from your hook.

## Branding
All logs / overlay title: **decoded nxkhil**
