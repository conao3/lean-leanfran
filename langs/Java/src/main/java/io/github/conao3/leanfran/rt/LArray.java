package io.github.conao3.leanfran.rt;

public final class LArray extends RC {
    Object[] data;
    int size;

    LArray(Object[] data, int size) {
        this.data = data;
        this.size = size;
    }

    @Override
    int childCount() {
        return size;
    }

    @Override
    Object child(int index) {
        return data[index];
    }
}
