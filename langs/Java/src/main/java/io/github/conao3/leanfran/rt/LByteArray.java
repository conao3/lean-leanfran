package io.github.conao3.leanfran.rt;

public final class LByteArray extends RC {
    byte[] data;
    int size;

    LByteArray(byte[] data, int size) {
        this.data = data;
        this.size = size;
    }
}
