package com.decoded.nxkhil;

/** decoded nxkhil — JNI (MainActivity key system unchanged) */
public final class NativeBridge {
    static { System.loadLibrary("decoded_nxkhil"); }
    private NativeBridge() {}
    public static native String brand();
    public static native boolean offsetsReady();
    public static native void setIl2CppBase(long base); // optional; maps auto-detect default
    public static native void setHeadshot(boolean on);
    public static native void setLocation(boolean on);
    public static native void setSmooth(float s);
    public static native void setLocationDelta(float x, float y, float z);
    public static native void start();
    public static native void stop();
}
