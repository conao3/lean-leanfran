package io.github.conao3.leanfran.rt;

public final class Ctor extends RC {
    int tag;
    final Object[] objs;
    final byte[] scalars;

    Ctor(int tag, int objs, int scalars) {
        this.tag = tag;
        this.objs = new Object[objs];
        this.scalars = new byte[scalars];
    }

    @Override
    int childCount() {
        return objs.length;
    }

    @Override
    Object child(int index) {
        return objs[index];
    }
}
