LOCAL_PATH := $(call my-dir)

include $(CLEAR_VARS)
LOCAL_MODULE     := decoded_nxkhil
LOCAL_SRC_FILES  := jni_bridge.cpp mem_bridge.cpp aim.cpp
LOCAL_C_INCLUDES := $(LOCAL_PATH)
LOCAL_LDLIBS     := -llog
LOCAL_CPPFLAGS   := -std=c++17 -fvisibility=hidden -O2
include $(BUILD_SHARED_LIBRARY)
