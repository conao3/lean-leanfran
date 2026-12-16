package io.github.conao3.leanfran;

import java.io.IOException;
import java.math.BigInteger;
import java.nio.charset.StandardCharsets;
import java.nio.file.Files;
import java.nio.file.Path;
import java.security.MessageDigest;
import java.security.NoSuchAlgorithmException;
import java.util.HexFormat;

/** Value checks shared by generated Lean APIs. */
public final class Lean {
    public static final String VERSION = "0.18.0";
    public static final String GENERATOR_VERSION = "2";
    public static final String LEAN_VERSION = "4.35.0";

    private Lean() {}

    public static String blockHash(String source) {
        try {
            var sha = MessageDigest.getInstance("SHA-256");
            return HexFormat.of().formatHex(sha.digest(source.getBytes(StandardCharsets.UTF_8)));
        } catch (NoSuchAlgorithmException e) {
            throw new AssertionError(e);
        }
    }

    private static final class Freshness {
        private volatile String checked;
    }

    private static final ClassValue<Freshness> FRESH = new ClassValue<>() {
        @Override
        protected Freshness computeValue(Class<?> type) {
            return new Freshness();
        }
    };

    /** Called by generated methods, never during class initialization. */
    public static void ensureFresh(Class<?> owner, String name, String hash) {
        var state = FRESH.get(owner);
        if (hash.equals(state.checked)) return;
        synchronized (state) {
            if (hash.equals(state.checked)) return;
            LeanBlock block = owner.getDeclaredAnnotation(LeanBlock.class);
            if (block == null || !hash.equals(blockHash(block.value()))) {
                if (!"1".equals(System.getenv("LEANFRAN_AUTO_SYNC"))) {
                    throw new IllegalStateException("leanfran: the Lean block " + name
                            + " is out of date; run 'leanfran --lang java sync'");
                }
                sync();
            }
            state.checked = hash;
        }
    }

    private static void sync() {
        Path root = Path.of("").toAbsolutePath();
        while (root != null && !Files.isRegularFile(root.resolve("leanfran.toml"))
                && !Files.isRegularFile(root.resolve("pom.xml"))) {
            root = root.getParent();
        }
        if (root == null) {
            throw new IllegalStateException("leanfran: no leanfran.toml or pom.xml in this directory or above it");
        }
        String cli = System.getenv("LEANFRAN_CLI");
        if (cli == null || cli.isEmpty()) cli = "leanfran";
        var builder = new ProcessBuilder(cli, "--lang", "java", "sync", "--dir", root.toString());
        builder.environment().put("LEANFRAN_SYNC_MODELS", "0");
        builder.environment().put("LEANFRAN_AUTO_SYNC", "0");
        String command = "leanfran --lang java sync --dir " + root;
        try {
            var child = builder.redirectErrorStream(true).start();
            String output;
            try (var stream = child.getInputStream()) {
                output = new String(stream.readAllBytes(), StandardCharsets.UTF_8);
            }
            int code = child.waitFor();
            if (code != 0) {
                throw new IllegalStateException(command + " failed (exit " + code + "): " + output);
            }
        } catch (IOException e) {
            throw new IllegalStateException(command + " failed: " + e.getMessage(), e);
        } catch (InterruptedException e) {
            Thread.currentThread().interrupt();
            throw new IllegalStateException(command + " interrupted", e);
        }
    }

    public static <T> T require(T value, String path) {
        if (value == null) {
            throw new ValidationException(path, "must not be null");
        }
        return value;
    }

    public static BigInteger integer(BigInteger value, String path) {
        require(value, path);
        return value.getClass() == BigInteger.class ? value : new BigInteger(value.toByteArray());
    }

    public static @Nat BigInteger nat(BigInteger value, String path) {
        value = integer(value, path);
        if (value.signum() < 0) {
            throw new ValidationException(path, "must be nonnegative");
        }
        return value;
    }

    public static long unsigned(long value, long maximum, String path) {
        if (value < 0 || value > maximum) {
            throw new ValidationException(path, "must be between 0 and " + maximum);
        }
        return value;
    }

    public static BigInteger unsigned(BigInteger value, int bits, String path) {
        value = integer(value, path);
        if (value.signum() < 0 || value.bitLength() > bits) {
            throw new ValidationException(path, "must be between 0 and "
                    + BigInteger.ONE.shiftLeft(bits).subtract(BigInteger.ONE));
        }
        return value;
    }

    public static long finite(long value, BigInteger bound, String path) {
        if (value < 0 || BigInteger.valueOf(value).compareTo(bound) >= 0) {
            throw new ValidationException(path, "must be nonnegative and less than " + bound);
        }
        return value;
    }

    public static BigInteger finite(BigInteger value, BigInteger bound, String path) {
        value = integer(value, path);
        if (value.signum() < 0 || value.compareTo(bound) >= 0) {
            throw new ValidationException(path, "must be nonnegative and less than " + bound);
        }
        return value;
    }

    public static @LeanChar int scalar(int value, String path) {
        if (!Character.isValidCodePoint(value) || value >= 0xD800 && value <= 0xDFFF) {
            throw new ValidationException(path, "must be a Unicode scalar value");
        }
        return value;
    }

    public static String string(String value, String path) {
        require(value, path);
        for (int i = 0; i < value.length(); i++) {
            char c = value.charAt(i);
            if (Character.isHighSurrogate(c)) {
                if (++i == value.length() || !Character.isLowSurrogate(value.charAt(i))) {
                    throw new ValidationException(path, "contains an unpaired UTF-16 surrogate");
                }
            } else if (Character.isLowSurrogate(c)) {
                throw new ValidationException(path, "contains an unpaired UTF-16 surrogate");
            }
        }
        return value;
    }
}
