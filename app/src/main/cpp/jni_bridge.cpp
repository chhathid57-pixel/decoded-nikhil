// decoded nxkhil — JNI + background feature tick
#include <jni.h>
#include <android/log.h>
#include <pthread.h>
#include <unistd.h>
#include <atomic>
#include <string>

#include "mem_bridge.h"
#include "aim.h"
#include "offsets.h"

#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, "decoded_nxkhil", __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, "decoded_nxkhil", __VA_ARGS__)

static std::atomic<bool> g_run{false};
static nxkhil::FeatureState g_state{};
static pthread_t g_thread{};

static void* FeatureThread(void*) {
    LOGI("%s feature thread start", nxkhil::Brand().c_str());
    while (g_run.load()) {
        nxkhil::TickHeadshot(g_state);
        nxkhil::TickLocation(g_state);
        usleep(1000000 / 120); // ~120 Hz
    }
    LOGI("feature thread stop");
    return nullptr;
}

extern "C" JNIEXPORT jstring JNICALL
Java_com_decoded_nxkhil_NativeBridge_brand(JNIEnv* env, jclass) {
    return env->NewStringUTF(nxkhil::Brand().c_str());
}

extern "C" JNIEXPORT jboolean JNICALL
Java_com_decoded_nxkhil_NativeBridge_offsetsReady(JNIEnv*, jclass) {
    return nxkhil::offsets::kOffsetsFilled ? JNI_TRUE : JNI_FALSE;
}

extern "C" JNIEXPORT void JNICALL
Java_com_decoded_nxkhil_NativeBridge_setHeadshot(JNIEnv*, jclass, jboolean on) {
    g_state.headshot = (on == JNI_TRUE);
    LOGI("headshot=%d", (int)g_state.headshot);
}

extern "C" JNIEXPORT void JNICALL
Java_com_decoded_nxkhil_NativeBridge_setLocation(JNIEnv*, jclass, jboolean on) {
    g_state.location = (on == JNI_TRUE);
    LOGI("location=%d", (int)g_state.location);
}

extern "C" JNIEXPORT void JNICALL
Java_com_decoded_nxkhil_NativeBridge_setSmooth(JNIEnv*, jclass, jfloat s) {
    g_state.smooth = s;
}

extern "C" JNIEXPORT void JNICALL
Java_com_decoded_nxkhil_NativeBridge_setLocationDelta(JNIEnv*, jclass, jfloat x, jfloat y, jfloat z) {
    g_state.location_delta = {x, y, z};
}

extern "C" JNIEXPORT void JNICALL
Java_com_decoded_nxkhil_NativeBridge_start(JNIEnv*, jclass) {
    if (g_run.exchange(true)) return;
    pthread_create(&g_thread, nullptr, FeatureThread, nullptr);
}

extern "C" JNIEXPORT void JNICALL
Java_com_decoded_nxkhil_NativeBridge_stop(JNIEnv*, jclass) {
    if (!g_run.exchange(false)) return;
    pthread_join(g_thread, nullptr);
}

JNIEXPORT jint JNICALL JNI_OnLoad(JavaVM* vm, void*) {
    LOGI("JNI_OnLoad %s offsets_filled=%d", nxkhil::Brand().c_str(), nxkhil::offsets::kOffsetsFilled);
    return JNI_VERSION_1_6;
}
