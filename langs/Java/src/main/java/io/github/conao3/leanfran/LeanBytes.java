package io.github.conao3.leanfran;

import java.util.Arrays;
import java.util.Base64;
import java.util.Objects;

/** Immutable Lean ByteArray with content equality and a standard Base64 string representation. */
public final class LeanBytes {
    private final byte[] bytes;

    private LeanBytes(byte[] bytes) {
        this.bytes = bytes;
    }

    /**
     * Copies the entire array.
     * @param source bytes to copy
     * @return an immutable snapshot
     */
    public static LeanBytes copyOf(byte[] source) {
        return new LeanBytes(source.clone());
    }

    /**
     * Copies the first {@code size} bytes.
     * @param source bytes to copy
     * @param size number of bytes
     * @return an immutable snapshot
     * @throws IndexOutOfBoundsException if the size is negative or exceeds the source length
     */
    public static LeanBytes copyOf(byte[] source, int size) {
        Objects.checkFromIndexSize(0, size, source.length);
        return new LeanBytes(Arrays.copyOf(source, size));
    }

    /** {@return a fresh copy of the bytes} */
    public byte[] toByteArray() { return bytes.clone(); }

    /** {@return the number of bytes} */
    public int size() { return bytes.length; }

    @Override
    public boolean equals(Object other) {
        return other instanceof LeanBytes b && Arrays.equals(bytes, b.bytes);
    }

    @Override
    public int hashCode() { return Arrays.hashCode(bytes); }

    @Override
    public String toString() { return Base64.getEncoder().encodeToString(bytes); }
}
