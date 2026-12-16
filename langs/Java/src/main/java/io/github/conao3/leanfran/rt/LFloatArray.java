package io.github.conao3.leanfran.rt;

public final class LFloatArray extends RC {
    double[] data;
    int size;

    LFloatArray(double[] data, int size) {
        this.data = data;
        this.size = size;
    }
}
