package io.github.conao3.leanfran.rt;

abstract class RC {
    int rc = 1;

    int childCount() {
        return 0;
    }

    Object child(int index) {
        throw new IndexOutOfBoundsException(index);
    }
}
