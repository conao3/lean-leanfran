import boundary.Boundaries
import io.github.conao3.leanfran.kotlin.LeanBytes
import io.github.conao3.leanfran.kotlin.LeanChar
import io.github.conao3.leanfran.kotlin.LeanExcept
import io.github.conao3.leanfran.kotlin.LeanIOException
import io.github.conao3.leanfran.kotlin.LeanSome
import io.github.conao3.leanfran.kotlin.Leanfran
import io.github.conao3.leanfran.kotlin.ValidationException
import io.github.conao3.leanfran.kotlin.testing.ModelTester
import java.math.BigInteger
import java.nio.file.Files
import java.nio.file.Path

private val data = LeanBytes.copyOf(byteArrayOf(0, -1))

private fun n(value: Long): BigInteger = BigInteger.valueOf(value)

private fun equal(expected: Any?, actual: Any?) {
    check(expected == actual) { "expected $expected, found $actual" }
    check(expected.hashCode() == actual.hashCode()) { "the hash codes of $expected differ" }
}

private inline fun <reified E : Throwable> throws(message: String, action: () -> Any?): E {
    val result =
        try {
            action()
        } catch (e: Throwable) {
            if (e is E) return e
            throw e
        }
    error("expected ${E::class.java.simpleName} for $message, found $result")
}

private fun invalid(path: String, action: () -> Any?) {
    val e = throws<ValidationException>(path, action)
    check(e.path() == path) { "expected $path, found ${e.path()}: ${e.message}" }
}

/** Replaces the only occurrence of [from]. */
private fun String.change(from: String, to: String): String {
    check(split(from).size == 2) { "$from in $this" }
    return replace(from, to)
}

private fun packet(children: List<Boundaries.Tree>): Boundaries.Packet =
    Boundaries.Packet(
        data,
        Boundaries.Tree.Branch(children),
        Boundaries.Color.Red,
        listOf(null, LeanSome(null), LeanSome(data)),
        Unit,
        data to LeanExcept.Ok(data),
        Boundaries.Small(n(1)),
    )

private fun mixed(f: Double = 1.5, f32: Float = -2f): Boundaries.Mixed =
    Boundaries.Mixed(
        n(5),
        ULong.MAX_VALUE,
        Long.MIN_VALUE,
        f,
        f32,
        true,
        LeanChar.of(0x1f34e),
        -128,
    )

private val limits =
    Boundaries.Limits(
        3u,
        "猫",
        listOf(n(1), n(2)),
        listOf(true),
        BigInteger.TWO.pow(64),
        n(3),
    )

private val widths =
    Boundaries.Widths(
        UByte.MAX_VALUE,
        UShort.MAX_VALUE,
        UInt.MAX_VALUE,
        ULong.MAX_VALUE,
        Byte.MIN_VALUE,
        Short.MIN_VALUE,
        Int.MIN_VALUE,
        Long.MIN_VALUE,
        n(-1),
        4,
    )

private fun characters() {
    equal(0x10ffff, LeanChar.of(0x10ffff).code)
    equal("🍎", LeanChar.of(0x1f34e).toString())
    equal(LeanChar.of(0x1f34e), LeanChar.fromStringSingle("🍎"))
    for (code in listOf(-1, 0xd800, 0xdfff, 0x110000)) invalid("$") { LeanChar.of(code) }
    for (text in listOf("", "ab", "🍎🍎", "\ud83c", "e\u0301")) {
        invalid("$") { LeanChar.fromStringSingle(text) }
    }
}

private fun options() {
    val levels =
        listOf<LeanSome<LeanSome<Unit?>?>?>(
            null,
            LeanSome(null),
            LeanSome(LeanSome(null)),
            LeanSome(LeanSome(Unit)),
        )
    check(levels.toSet().size == 4)
    for (x in levels) equal(x, Boundaries.options(x))
    equal("LeanSome(LeanSome(null))", levels[2].toString())
    equal(null, Boundaries.optionalText(null))
    equal("a", Boundaries.optionalText("a"))
    val bytes = listOf(null, LeanSome(null), LeanSome(data))
    equal(bytes, Boundaries.optionalBytes(bytes))
    for (x in listOf(null, LeanSome(null), LeanSome(n(1)))) equal(x, Boundaries.optionalSmall(x))
    invalid("$.x.value") { Boundaries.optionalSmall(LeanSome(n(0))) }
    invalid("$.x.value.value") { Boundaries.optionalSmall(LeanSome(n(-1))) }
    invalid("$.x.value") { Boundaries.optionalText("\udc00").toString() }
}

private fun constructors() {
    val children = mutableListOf<Boundaries.Tree>(Boundaries.Tree.Leaf(data))
    val value = packet(children)
    children.clear()
    equal(1, (value.tree as Boundaries.Tree.Branch).children.size)
    equal(packet(listOf(Boundaries.Tree.Leaf(LeanBytes.copyOf(byteArrayOf(0, -1))))), value)
    check(value != packet(emptyList()))
    equal(value, value.copy())
    equal("Branch(children=[])", Boundaries.Tree.Branch(emptyList()).toString())

    check(mixed(Double.NaN, Float.NaN) == mixed(Double.NaN, Float.NaN))
    check(mixed(0.0) != mixed(-0.0) && mixed(f32 = 0f) != mixed(f32 = -0f))

    invalid("$.value") { Boundaries.Small(n(3)) }
    invalid("$.lower") { limits.copy(jsonSchema2 = 2u) }
    invalid("$.short") { limits.copy(toJson2 = "abcd") }
    invalid("$.nonempty") { limits.copy(toJson2 = "") }
    invalid("$.few") { limits.copy(fromJson2 = listOf(n(1), n(2), n(3))) }
    invalid("$.fromJson[1]") { limits.copy(fromJson2 = listOf(n(1), n(-1))) }
    invalid("$.inlineValue.value") { limits.copy(inlineValue = n(4)) }
    invalid("$.big") { limits.copy(big = BigInteger.TWO.pow(64) + n(1)) }
    invalid("$.toJson") { limits.copy(toJson2 = "\ud83c") }
    invalid("$.bound") { widths.copy(bound = 5) }
    equal(120uL, full().x120)
}

/** The 120 values from 1 to 120, through the constructor that takes them from Lean and JSON. */
private fun full(): Boundaries.Full.Mk {
    val fields = (1..120).joinToString(",") { "\"x$it\":$it" }
    val value = Boundaries.Full.fromJson("{\"ctor\":\"Mk\",\"fields\":{$fields}}")
    equal(value, Boundaries.full(value))
    val copy = (value as Boundaries.Full.Mk).copy(x1 = 7u)
    equal(7uL to 2uL, copy.x1 to copy.x2)
    return copy
}

private fun functions() {
    val value = packet(listOf(Boundaries.Tree.Leaf(data)))
    repeat(2) { equal(listOf(value), Boundaries.packet(value)) }
    val trees = listOf(Boundaries.Tree.Leaf(data), Boundaries.Tree.Branch(emptyList()))
    equal(trees.reversed(), Boundaries.trees(trees, n(1)))
    equal(trees, Boundaries.trees(trees, n(0)))
    invalid("$.f1") { Boundaries.trees(trees, n(-1)) }
    invalid("$.x") { Boundaries.refined(data) }
    invalid("$.x") { Boundaries.zeroBound(0) }
    invalid("$.x") { Boundaries.unused(n(4), n(1)) }
    equal(n(1), Boundaries.unused(n(3), n(1)))
    invalid("$.s") { Boundaries.text("a\udc00") }
    // Lean counts Unicode scalars and UTF-8 bytes, and Kotlin counts UTF-16 units.
    equal(n(3) to n(9), Boundaries.text("é猫🌱"))
    equal(4, "é猫🌱".length)
    equal(mixed(), Boundaries.echo(mixed()))
    equal(
        ULong.MAX_VALUE to (Long.MIN_VALUE to (LeanChar.of(0x1f34e) to true)),
        Boundaries.project(mixed()),
    )
    equal(Double.NEGATIVE_INFINITY to 0f, Boundaries.negate(Double.POSITIVE_INFINITY, -0f))
    check(Boundaries.negate(Double.NaN, Float.NaN).let { it.first.isNaN() && it.second.isNaN() })
    equal(Int.MAX_VALUE, Boundaries.fitInt(Int.MAX_VALUE))
    invalid("$.x") { Boundaries.fitInt(-1) }
    equal(listOf(1L shl 31), Boundaries.fitLongs(listOf(1L shl 31)))
    invalid("$.x[1]") { Boundaries.fitLongs(listOf(0, (1L shl 31) + 1)) }
    equal(Long.MAX_VALUE, Boundaries.fitLong(Long.MAX_VALUE))
    equal(BigInteger.TWO.pow(63), Boundaries.huge(BigInteger.TWO.pow(63)))
    invalid("$.x") { Boundaries.huge(BigInteger.TWO.pow(63) + n(1)) }
    for (x in listOf(LeanExcept.Error(n(3)), LeanExcept.Ok(ULong.MAX_VALUE))) {
        equal(x, Boundaries.errors(x))
    }
    val pairs =
        listOf(
            LeanChar.of(0) to LeanExcept.Error("猫"),
            LeanChar.of(0xffff) to LeanExcept.Ok(null),
            LeanChar.of(97) to LeanExcept.Ok(-0.0),
        )
    equal(pairs, Boundaries.pairs(pairs))
    invalid("$.x[0].snd.error") {
        Boundaries.pairs(listOf(LeanChar.of(0) to LeanExcept.Error("\ud800")))
    }
    equal(Unit, Boundaries.nothing(Unit))

    val single = Boundaries.Single.Wrap(n(77))
    equal(n(77), Boundaries.unwrap(single))
    equal(single, Boundaries.Single.fromJson(single.toJson()))
    val collision =
        Boundaries.Collision.Collision2(toString2 = n(1), equals2 = n(2), collision = n(3))
    equal(collision, Boundaries.collision(collision))
    equal(
        "{\"ctor\":\"Collision\",\"fields\":{\"toString\":1,\"equals\":2,\"collision\":3}}",
        collision.toJson(),
    )
    for (x in
        listOf(
            collision,
            Boundaries.Collision.ToJson(),
            Boundaries.Collision.Class(n(1), n(2), n(3)),
            Boundaries.Collision.Class2(n(4)),
        )) {
        equal(x, Boundaries.collision(x))
        equal(x, Boundaries.Collision.fromJson(x.toJson()))
    }
    equal(n(1), Boundaries.codec(n(3), n(2)))
    val hidden = Boundaries.Codecs0_(Boundaries.Ir0_(n(1)), Boundaries.Companion_(codec2 = n(2)))
    equal(n(3), Boundaries.private0(hidden))
}

/** A deep value needs a larger stack, and the failure without one leaves the types usable. */
private fun depth() {
    var tree: Boundaries.Tree = Boundaries.Tree.Leaf(data)
    repeat(20_000) { tree = Boundaries.Tree.Branch(listOf(tree)) }
    val json =
        Leanfran.withStack(1L shl 29) {
            check(Boundaries.tree(tree) == tree)
            tree.toJson()
        }
    throws<StackOverflowError>("a deep argument") {
        Leanfran.withStack(1L shl 18) { Boundaries.tree(tree) }
    }
    val e =
        throws<ValidationException>("deep JSON") {
            Leanfran.withStack(1L shl 18) { Boundaries.Tree.fromJson(json) }
        }
    equal("$", e.path().take(1))
    throws<LeanIOException>("a checked exception on another stack") {
        Leanfran.withStack(1L shl 20) { Boundaries.failWith("expected") }
    }
}

private fun json() {
    val packet = packet(listOf(Boundaries.Tree.Leaf(data)))
    val text = packet.toJson()
    equal(packet, Boundaries.Packet.fromJson(text))
    check(
        "\"tree\":{\"ctor\":\"Branch\",\"fields\":{\"children\":[{\"ctor\":\"Leaf\",\"fields\":" +
            "{\"data\":\"AP8=\"}}]}},\"color\":\"Red\",\"nested\":[{},{\"value\":{}}," +
            "{\"value\":{\"value\":\"AP8=\"}}],\"unit\":{\"value\":null},\"pair\":" +
            "{\"fst\":\"AP8=\",\"snd\":{\"value\":\"AP8=\"}}" in text
    ) {
        text
    }
    fun rejected(path: String, from: String, to: String) =
        invalid(path) { Boundaries.Packet.fromJson(text.change(from, to)) }
    for (base64 in listOf("AP8", "AP8=\\n", " AP8=", "_w==", "AA=A", "====", "AP9=")) {
        rejected("$.data", "{\"data\":\"AP8=\",\"tree\"", "{\"data\":\"$base64\",\"tree\"")
    }
    rejected("$.color", "Red", "Blue")
    rejected("$.tree.ctor", "Branch", "Twig")
    val fields = "\"fields\":{\"data\""
    rejected("$.tree.fields.children[0].fields.data", fields, "\"fields\":{\"data\":0,\"data\"")
    rejected("$.tree.fields.children[0].fields.x", fields, "\"fields\":{\"x\":0,\"data\"")
    rejected("$.nested[1].value", "{\"value\":{}}", "{\"value\":null}")
    rejected("$.nested[1].value", "{\"value\":{}}", "{\"value\":{},\"value\":{}}")
    rejected("$.unit.value", "{\"value\":null}", "{\"value\":{}}")
    rejected("$.pair.snd.value", "\"snd\":{", "\"snd\":{\"error\":\"\",")
    rejected("$.small.value", "\"small\":{\"value\":1}", "\"small\":{\"value\":3}")

    val words = widths.toJson()
    equal(widths, Boundaries.Widths.fromJson(words))
    for ((name, change) in
        listOf(
            "u8" to ("255" to "256"),
            "u16" to ("65535" to "65536"),
            "u32" to ("4294967295" to "4294967296"),
            "u64" to ("18446744073709551615" to "18446744073709551616"),
            "u64" to ("18446744073709551615" to "-1"),
            "i8" to ("-128" to "-129"),
            "i16" to ("-32768" to "-32769"),
            "i32" to ("-2147483648" to "2147483648"),
            "i64" to ("-9223372036854775808" to "9223372036854775808"),
            "signed" to ("-1" to "-1.0"),
            "signed" to ("-1" to "-1e0"),
            "signed" to ("-1" to "\"-1\""),
            "bound" to ("4" to "5"),
            "bound" to ("4" to "-1"),
            "u8" to ("255" to "null"),
        )) {
        val (from, to) = change
        val changed = words.change("\"$name\":$from", "\"$name\":$to")
        invalid("$.$name") { Boundaries.Widths.fromJson(changed) }
    }
    equal(limits, Boundaries.Limits.fromJson(limits.toJson()))

    val numbers =
        listOf(
            1.5 to -2f,
            -0.0 to 0.1f,
            1e100 to 1e-20f,
            Double.MAX_VALUE to Float.MAX_VALUE,
            Double.MIN_VALUE to Float.MIN_VALUE,
        )
    for ((f, f32) in numbers) {
        equal(mixed(f, f32), Boundaries.Mixed.fromJson(mixed(f, f32).toJson()))
    }
    val number = mixed().toJson()
    for ((path, from, to) in
        listOf(
            Triple("$.f", "1.5", "1e999"),
            Triple("$.f", "1.5", "\"NaN\""),
            Triple("$.f", "1.5", "NaN"),
            Triple("$.f32", "-2.0", "1e39"),
            Triple("$.f32", "-2.0", "\"-Infinity\""),
            Triple("$.cp", "🍎", "🍎🍎"),
            Triple("$.cp", "🍎", ""),
            Triple("$.cp", "🍎", "\\ud83c"),
            Triple("$.cp", "\"🍎\"", "127822"),
            Triple("$.flag", "true", "1"),
        )) {
        invalid(path) { Boundaries.Mixed.fromJson(number.change(from, to)) }
    }
    for (f in listOf(Double.NaN, Double.POSITIVE_INFINITY, Double.NEGATIVE_INFINITY)) {
        invalid("$.f") { mixed(f).toJson() }
        invalid("$.f32") { mixed(f32 = f.toFloat()).toJson() }
    }

    for (document in
        listOf(
            "",
            " ",
            "{",
            "{\"value\":1,}",
            "{\"value\":1} 1",
            "/**/{\"value\":1}",
            "{'value':1}",
            "{\"value\":1}//",
            "\ufeff{\"value\":1}",
            "[1]",
            "1",
            "null",
            "{\"\\udc00\":1}",
        )) {
        invalid("$") { Boundaries.Small.fromJson(document) }
    }
    for (value in
        listOf("01", "+1", ".5", "1.", "-", "0x1", "1e0", "1.0", "true", "[1]", "{}", "\"1\"")) {
        val e =
            throws<ValidationException>(value) { Boundaries.Small.fromJson("{\"value\":$value}") }
        check(e.path() == "$" || e.path() == "$.value") { "${e.path()} for $value" }
    }
    invalid("$.value") { Boundaries.Small.fromJson("{}") }
    equal(Boundaries.Small(n(1)), Boundaries.Small.fromJson(" { \"va\\u006cue\" : 1 } "))
    equal(Boundaries.Names.ToJson, Boundaries.Names.fromJson("\"ToJson\""))
    equal("\"JsonSchema\"", Boundaries.Names.JsonSchema.toJson())
    invalid("$") { Boundaries.Color.fromJson("\"red\"") }
    equal(
        "{\"hash\":1,\"class\":2,\"to_h\":3,\"deconstruct_keys\":4}",
        Boundaries.Reserved(n(1), n(2), n(3), n(4)).toJson(),
    )
}

/** The descriptors of this process that refer to [path], on systems that list them. */
private fun descriptors(path: Path): Int {
    val directory = Path.of("/proc/self/fd")
    if (!Files.isDirectory(directory)) return 0
    return Files.list(directory).use { all ->
        all.filter { runCatching { Files.readSymbolicLink(it) }.getOrNull() == path }
            .count()
            .toInt()
    }
}

private fun effects(folder: Path) {
    val path = folder.toRealPath().resolve("file")
    val name = path.toString()
    equal(n(8), Boundaries.base(n(8)))
    equal(n(9), Boundaries.infallible(n(9)))
    check(Boundaries.clock().signum() > 0)
    equal(n(8), Boundaries.bump(n(7)))
    equal(n(3), Boundaries.effect(n(3)))
    equal("works", Boundaries.env("LEANFRAN_KOTLIN_TEST"))
    equal(null, Boundaries.env("LEANFRAN_MISSING"))
    equal(
        "expected",
        throws<LeanIOException>("userError") { Boundaries.failWith("expected") }.message,
    )
    val large = LeanBytes.copyOf(ByteArray(200_000) { (it * 31).toByte() })
    for (bytes in listOf(data, LeanBytes.copyOf(ByteArray(0)), large)) {
        Boundaries.writeBytes(name, bytes)
        equal(bytes, Boundaries.readBytes(name))
    }
    Boundaries.writeText(name, "猫\n")
    equal("猫\n", Boundaries.readText(name))
    equal("猫\na\nb\n", Boundaries.appendLines(name, listOf("a", "b")))
    check(!Boundaries.createNew(name) && Boundaries.createNew("$name.new"))
    val missing = throws<LeanIOException>("a missing file") { Boundaries.readText("$name.missing") }
    check("$name.missing" in missing.message.orEmpty()) { missing.message.orEmpty() }
    Boundaries.writeBytes(name, LeanBytes.copyOf(byteArrayOf(-1)))
    val encoding = throws<LeanIOException>("invalid UTF-8") { Boundaries.readText(name) }
    check(!encoding.message.isNullOrBlank())
    equal(0, descriptors(path))
    for (function in listOf("effect", "failWith")) {
        val declared = Boundaries::class.java.methods.single { it.name == function }.exceptionTypes
        equal(listOf(LeanIOException::class.java), declared.toList())
    }
    for (function in listOf("base", "infallible")) {
        val declared = Boundaries::class.java.methods.single { it.name == function }.exceptionTypes
        equal(0, declared.size)
    }
    Boundaries.say("kotlin-io")
}

private fun schemas() {
    val forest = Boundaries.Forest.More(Boundaries.Grove.ToJson(Boundaries.Forest.Empty()))
    val empty = widths.copy(u8 = 0u, i8 = 0, bound = 0)
    for (target in listOf("draft-2020-12", "draft-07", "openapi-3.0")) {
        fun print(name: String, schema: String, value: String) =
            println("$name\t$target\t$schema\t$value")
        val packet = packet(listOf(Boundaries.Tree.Leaf(data)))
        print("Packet", Boundaries.Packet.jsonSchema(target), packet.toJson())
        print("Limits", Boundaries.Limits.jsonSchema(target), limits.toJson())
        print("Mixed", Boundaries.Mixed.jsonSchema(target), mixed().toJson())
        print("Widths", Boundaries.Widths.jsonSchema(target), empty.toJson())
        print("Forest", Boundaries.Forest.jsonSchema(target), forest.toJson())
        print("Color", Boundaries.Color.jsonSchema(target), Boundaries.Color.Green.toJson())
    }
    equal(Boundaries.Packet.jsonSchema("draft-2020-12"), Boundaries.Packet.jsonSchema())
    for (target in listOf("", "draft-04", "openapi-3.1")) {
        val e = throws<IllegalArgumentException>(target) { Boundaries.Packet.jsonSchema(target) }
        check(e !is ValidationException && target in e.message.orEmpty())
    }
}

private fun modelChecks() {
    val runs = System.getenv("LEANFRAN_RUNS").orEmpty().ifEmpty { "200" }.toInt()
    var attempts = 0L
    val boundary = { _: Array<Any?> -> ++attempts > 100L * runs }
    check(ModelTester.check("boundary", emptyArray(), { 1 }, boundary, { 1 }))
    check(attempts == 101L * runs)
    check(!ModelTester.check("empty", emptyArray(), { 1 }, null, null))
    val expected =
        object {
            override fun toString(): String = "failed: IllegalStateException: bad"
        }
    check(!ModelTester.check("throws", emptyArray(), { error("bad") }, null, { expected }))
}

fun main(args: Array<String>) {
    modelChecks()
    characters()
    options()
    constructors()
    functions()
    depth()
    json()
    effects(Path.of(args[0]))
    schemas()
}
