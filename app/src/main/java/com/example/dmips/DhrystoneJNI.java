package com.example.dmips;

public class DhrystoneJNI {
    static {
        System.loadLibrary("dhrystone_benchmark");
    }

    public static native double runSingleCoreDhrystone(long durationSeconds);

    public static native double runMultiCoreDhrystone(long durationSeconds);

    public static native double runDhrystoneOnCore(int coreId, long durationSeconds);

    public static native int getCpuCoreCount();
}
