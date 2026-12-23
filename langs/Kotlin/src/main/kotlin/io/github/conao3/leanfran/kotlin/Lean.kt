package io.github.conao3.leanfran.kotlin

import io.github.conao3.leanfran.Lean as JavaLean
import java.io.IOException
import java.nio.file.Files
import java.nio.file.Path
import java.security.MessageDigest
import java.util.HexFormat

/** Immutable bytes of a Lean `ByteArray`. */
public typealias LeanBytes = io.github.conao3.leanfran.LeanBytes

/** A value that Lean would reject, with the path to it. */
public typealias ValidationException = io.github.conao3.leanfran.ValidationException

/** Versions and checks shared by the generated Lean APIs. */
public object Lean {
    /** Release shared with the leanfran compiler. */
    public const val VERSION: String = "0.27.1"

    /** Kotlin generator compatibility version. */
    public const val GENERATOR_VERSION: String = "1"

    /** Lean toolchain version supported by this runtime. */
    public const val LEAN_VERSION: String = "4.35.0"

    /**
     * Checks that the `leanfran-java` on the class path has the release of this library.
     *
     * @throws IllegalStateException if the releases differ
     */
    public fun checkJavaVersion() {
        // A direct reference to the constant would be inlined when this file is compiled.
        val loaded = JavaLean::class.java.getDeclaredField("VERSION").get(null)
        if (loaded != VERSION) {
            throw IllegalStateException(
                "leanfran: leanfran-kotlin $VERSION requires leanfran-java $VERSION, found $loaded"
            )
        }
    }

    /**
     * Hashes the compiled source of a [LeanBlock].
     *
     * @return the lowercase hexadecimal SHA-256 digest of the UTF-8 bytes, with LF for CRLF and CR
     */
    public fun blockHash(source: String): String {
        val text = source.replace("\r\n", "\n").replace('\r', '\n')
        val digest = MessageDigest.getInstance("SHA-256").digest(text.toByteArray(Charsets.UTF_8))
        return HexFormat.of().formatHex(digest)
    }

    private class Freshness {
        @Volatile var checked: String? = null
    }

    private val fresh =
        object : ClassValue<Freshness>() {
            override fun computeValue(type: Class<*>): Freshness = Freshness()
        }

    @Volatile private var javaChecked = false
    private val syncLock = Any()
    private var synced = false

    /**
     * Checks the compiled block against the hash that the generator recorded.
     *
     * Generated functions call this on entry, never while a class is initialized. The owner is not
     * initialized either. With `LEANFRAN_AUTO_SYNC=1`, a mismatch regenerates the sources; the
     * running code stays as it is.
     *
     * @param facade generated object of the block
     * @param ownerBinaryName binary name of the class with the [LeanBlock]
     * @param blockName name of the block in its package
     * @param blockId qualified name of the block, for messages
     * @param expectedHash digest from [blockHash]
     * @throws StaleException if the block is missing or has another source
     * @throws IllegalStateException if the automatic sync fails, or `leanfran-java` has another
     *   release
     */
    public fun ensureFresh(
        facade: Class<*>,
        ownerBinaryName: String,
        blockName: String,
        blockId: String,
        expectedHash: String,
    ) {
        val state = fresh.get(facade)
        if (expectedHash == state.checked) return
        if (!javaChecked) {
            checkJavaVersion()
            javaChecked = true
        }
        synchronized(state) {
            if (expectedHash == state.checked) return
            if (compiledHash(facade, ownerBinaryName, blockName) != expectedHash) {
                if (System.getenv("LEANFRAN_AUTO_SYNC") != "1") {
                    throw StaleException(
                        "leanfran: the Lean block $blockId is out of date; " +
                            "run 'leanfran --lang kotlin sync'"
                    )
                }
                sync()
            }
            state.checked = expectedHash
        }
    }

    private fun compiledHash(facade: Class<*>, owner: String, name: String): String? {
        val type =
            try {
                Class.forName(owner, false, facade.classLoader)
            } catch (_: ClassNotFoundException) {
                return null
            }
        for (block in type.getAnnotationsByType(LeanBlock::class.java)) {
            if (block.name == name) return blockHash(block.source)
        }
        return null
    }

    /** One successful sync regenerates every block, so a process runs no second one. */
    private fun sync() {
        synchronized(syncLock) {
            if (synced) return
            runSync()
            synced = true
        }
    }

    private fun runSync() {
        var root: Path? = Path.of("").toAbsolutePath()
        while (
            root != null &&
                !Files.isRegularFile(root.resolve("leanfran.toml")) &&
                !Files.isRegularFile(root.resolve("build.gradle.kts"))
        ) {
            root = root.parent
        }
        if (root == null) {
            throw IllegalStateException(
                "leanfran: no leanfran.toml or build.gradle.kts in this directory or above it"
            )
        }
        val cli = System.getenv("LEANFRAN_CLI").orEmpty().ifEmpty { "leanfran" }
        val command = "leanfran --lang kotlin sync --dir $root"
        val builder = ProcessBuilder(cli, "--lang", "kotlin", "sync", "--dir", root.toString())
        builder.environment()["LEANFRAN_AUTO_SYNC"] = "0"
        builder.environment()["LEANFRAN_SYNC_MODELS"] = "0"
        try {
            val child = builder.redirectErrorStream(true).start()
            child.outputStream.close()
            val output = child.inputStream.use { String(it.readAllBytes(), Charsets.UTF_8) }
            val code = child.waitFor()
            if (code != 0) {
                throw IllegalStateException("$command failed (exit $code): $output")
            }
        } catch (e: IOException) {
            throw IllegalStateException("$command failed: ${e.message}", e)
        } catch (e: InterruptedException) {
            Thread.currentThread().interrupt()
            throw IllegalStateException("$command interrupted", e)
        }
    }
}
