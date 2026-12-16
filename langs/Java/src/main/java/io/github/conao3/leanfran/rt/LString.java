package io.github.conao3.leanfran.rt;

import java.nio.charset.StandardCharsets;

public final class LString extends RC {
    byte[] data;
    int size;
    int count;

    LString(byte[] data, int size, int count) {
        this.data = data;
        this.size = size;
        this.count = count;
    }

    @Override
    public String toString() {
        return new String(data, 0, size, StandardCharsets.UTF_8);
    }
}
