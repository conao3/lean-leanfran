package io.github.conao3.leanfran.kotlin.cli;

import java.nio.charset.StandardCharsets;
import java.security.MessageDigest;
import java.security.NoSuchAlgorithmException;
import java.util.HexFormat;

/** {@code Lean.blockHash} of the Kotlin runtime, which needs kotlin-stdlib to run. */
final class Hashes {
    private Hashes() {}

    static String normalize(String text) {
        return text.replace("\r\n", "\n").replace('\r', '\n');
    }

    static String text(String text) {
        return bytes(normalize(text).getBytes(StandardCharsets.UTF_8));
    }

    static String bytes(byte[] bytes) {
        try {
            return HexFormat.of().formatHex(MessageDigest.getInstance("SHA-256").digest(bytes));
        } catch (NoSuchAlgorithmException e) {
            throw new AssertionError(e);
        }
    }
}
