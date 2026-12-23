package model

import io.github.conao3.leanfran.kotlin.Model

@Model(refines = "spec.byteArith") fun byteArith(x: Byte, y: Byte): Int = (x + y) * (x - y) + x

@Model(refines = "spec.byteDiv") fun byteDiv(x: Byte, y: Byte): Int = x / y

@Model(refines = "spec.byteRem") fun byteRem(x: Byte, y: Byte): Int = x % y

@Model(refines = "spec.byteCompare")
fun byteCompare(x: Byte, y: Byte): Int =
    x.compareTo(y) + if (x < y) 10 else if (x >= y && x != y) 20 else 30

@Model(refines = "spec.byteNegate") fun byteNegate(x: Byte): Int = -x + +x - -x

@Model(refines = "spec.byteStep") fun byteStep(x: Byte): Byte = x.inc().inc().dec()

@Model(refines = "spec.byteToShort") fun byteToShort(x: Byte): Short = x.toShort()

@Model(refines = "spec.byteToInt") fun byteToInt(x: Byte): Int = x.toInt()

@Model(refines = "spec.byteToLong") fun byteToLong(x: Byte): Long = x.toLong()

@Model(refines = "spec.byteToUByte") fun byteToUByte(x: Byte): UByte = x.toUByte()

@Model(refines = "spec.byteToUShort") fun byteToUShort(x: Byte): UShort = x.toUShort()

@Model(refines = "spec.byteToUInt") fun byteToUInt(x: Byte): UInt = x.toUInt()

@Model(refines = "spec.byteToULong") fun byteToULong(x: Byte): ULong = x.toULong()

@Model(refines = "spec.shortArith") fun shortArith(x: Short, y: Short): Int = (x + y) * (x - y) + x

@Model(refines = "spec.shortDiv") fun shortDiv(x: Short, y: Short): Int = x / y

@Model(refines = "spec.shortRem") fun shortRem(x: Short, y: Short): Int = x % y

@Model(refines = "spec.shortCompare")
fun shortCompare(x: Short, y: Short): Int =
    x.compareTo(y) + if (x < y) 10 else if (x >= y && x != y) 20 else 30

@Model(refines = "spec.shortNegate") fun shortNegate(x: Short): Int = -x + +x - -x

@Model(refines = "spec.shortStep") fun shortStep(x: Short): Short = x.inc().inc().dec()

@Model(refines = "spec.shortToByte") fun shortToByte(x: Short): Byte = x.toByte()

@Model(refines = "spec.shortToInt") fun shortToInt(x: Short): Int = x.toInt()

@Model(refines = "spec.shortToLong") fun shortToLong(x: Short): Long = x.toLong()

@Model(refines = "spec.shortToUByte") fun shortToUByte(x: Short): UByte = x.toUByte()

@Model(refines = "spec.shortToUShort") fun shortToUShort(x: Short): UShort = x.toUShort()

@Model(refines = "spec.shortToUInt") fun shortToUInt(x: Short): UInt = x.toUInt()

@Model(refines = "spec.shortToULong") fun shortToULong(x: Short): ULong = x.toULong()

@Model(refines = "spec.intArith") fun intArith(x: Int, y: Int): Int = (x + y) * (x - y) + x

@Model(refines = "spec.intDiv") fun intDiv(x: Int, y: Int): Int = x / y

@Model(refines = "spec.intRem") fun intRem(x: Int, y: Int): Int = x % y

@Model(refines = "spec.intCompare")
fun intCompare(x: Int, y: Int): Int =
    x.compareTo(y) + if (x < y) 10 else if (x >= y && x != y) 20 else 30

@Model(refines = "spec.intNegate") fun intNegate(x: Int): Int = -x + +x - -x

@Model(refines = "spec.intStep") fun intStep(x: Int): Int = x.inc().inc().dec()

@Model(refines = "spec.intToByte") fun intToByte(x: Int): Byte = x.toByte()

@Model(refines = "spec.intToShort") fun intToShort(x: Int): Short = x.toShort()

@Model(refines = "spec.intToLong") fun intToLong(x: Int): Long = x.toLong()

@Model(refines = "spec.intToUByte") fun intToUByte(x: Int): UByte = x.toUByte()

@Model(refines = "spec.intToUShort") fun intToUShort(x: Int): UShort = x.toUShort()

@Model(refines = "spec.intToUInt") fun intToUInt(x: Int): UInt = x.toUInt()

@Model(refines = "spec.intToULong") fun intToULong(x: Int): ULong = x.toULong()

@Model(refines = "spec.longArith") fun longArith(x: Long, y: Long): Long = (x + y) * (x - y) + x

@Model(refines = "spec.longDiv") fun longDiv(x: Long, y: Long): Long = x / y

@Model(refines = "spec.longRem") fun longRem(x: Long, y: Long): Long = x % y

@Model(refines = "spec.longCompare")
fun longCompare(x: Long, y: Long): Int =
    x.compareTo(y) + if (x < y) 10 else if (x >= y && x != y) 20 else 30

@Model(refines = "spec.longNegate") fun longNegate(x: Long): Long = -x + +x - -x

@Model(refines = "spec.longStep") fun longStep(x: Long): Long = x.inc().inc().dec()

@Model(refines = "spec.longToByte") fun longToByte(x: Long): Byte = x.toByte()

@Model(refines = "spec.longToShort") fun longToShort(x: Long): Short = x.toShort()

@Model(refines = "spec.longToInt") fun longToInt(x: Long): Int = x.toInt()

@Model(refines = "spec.longToUByte") fun longToUByte(x: Long): UByte = x.toUByte()

@Model(refines = "spec.longToUShort") fun longToUShort(x: Long): UShort = x.toUShort()

@Model(refines = "spec.longToUInt") fun longToUInt(x: Long): UInt = x.toUInt()

@Model(refines = "spec.longToULong") fun longToULong(x: Long): ULong = x.toULong()

@Model(refines = "spec.ubyteArith") fun ubyteArith(x: UByte, y: UByte): UInt = (x + y) * (x - y) + x

@Model(refines = "spec.ubyteDiv") fun ubyteDiv(x: UByte, y: UByte): UInt = x / y

@Model(refines = "spec.ubyteRem") fun ubyteRem(x: UByte, y: UByte): UInt = x % y

@Model(refines = "spec.ubyteCompare")
fun ubyteCompare(x: UByte, y: UByte): Int =
    x.compareTo(y) + if (x < y) 10 else if (x >= y && x != y) 20 else 30

@Model(refines = "spec.ubyteStep") fun ubyteStep(x: UByte): UByte = x.inc().inc().dec()

@Model(refines = "spec.ubyteToByte") fun ubyteToByte(x: UByte): Byte = x.toByte()

@Model(refines = "spec.ubyteToShort") fun ubyteToShort(x: UByte): Short = x.toShort()

@Model(refines = "spec.ubyteToInt") fun ubyteToInt(x: UByte): Int = x.toInt()

@Model(refines = "spec.ubyteToLong") fun ubyteToLong(x: UByte): Long = x.toLong()

@Model(refines = "spec.ubyteToUShort") fun ubyteToUShort(x: UByte): UShort = x.toUShort()

@Model(refines = "spec.ubyteToUInt") fun ubyteToUInt(x: UByte): UInt = x.toUInt()

@Model(refines = "spec.ubyteToULong") fun ubyteToULong(x: UByte): ULong = x.toULong()

@Model(refines = "spec.ushortArith")
fun ushortArith(x: UShort, y: UShort): UInt = (x + y) * (x - y) + x

@Model(refines = "spec.ushortDiv") fun ushortDiv(x: UShort, y: UShort): UInt = x / y

@Model(refines = "spec.ushortRem") fun ushortRem(x: UShort, y: UShort): UInt = x % y

@Model(refines = "spec.ushortCompare")
fun ushortCompare(x: UShort, y: UShort): Int =
    x.compareTo(y) + if (x < y) 10 else if (x >= y && x != y) 20 else 30

@Model(refines = "spec.ushortStep") fun ushortStep(x: UShort): UShort = x.inc().inc().dec()

@Model(refines = "spec.ushortToByte") fun ushortToByte(x: UShort): Byte = x.toByte()

@Model(refines = "spec.ushortToShort") fun ushortToShort(x: UShort): Short = x.toShort()

@Model(refines = "spec.ushortToInt") fun ushortToInt(x: UShort): Int = x.toInt()

@Model(refines = "spec.ushortToLong") fun ushortToLong(x: UShort): Long = x.toLong()

@Model(refines = "spec.ushortToUByte") fun ushortToUByte(x: UShort): UByte = x.toUByte()

@Model(refines = "spec.ushortToUInt") fun ushortToUInt(x: UShort): UInt = x.toUInt()

@Model(refines = "spec.ushortToULong") fun ushortToULong(x: UShort): ULong = x.toULong()

@Model(refines = "spec.uintArith") fun uintArith(x: UInt, y: UInt): UInt = (x + y) * (x - y) + x

@Model(refines = "spec.uintDiv") fun uintDiv(x: UInt, y: UInt): UInt = x / y

@Model(refines = "spec.uintRem") fun uintRem(x: UInt, y: UInt): UInt = x % y

@Model(refines = "spec.uintCompare")
fun uintCompare(x: UInt, y: UInt): Int =
    x.compareTo(y) + if (x < y) 10 else if (x >= y && x != y) 20 else 30

@Model(refines = "spec.uintStep") fun uintStep(x: UInt): UInt = x.inc().inc().dec()

@Model(refines = "spec.uintToByte") fun uintToByte(x: UInt): Byte = x.toByte()

@Model(refines = "spec.uintToShort") fun uintToShort(x: UInt): Short = x.toShort()

@Model(refines = "spec.uintToInt") fun uintToInt(x: UInt): Int = x.toInt()

@Model(refines = "spec.uintToLong") fun uintToLong(x: UInt): Long = x.toLong()

@Model(refines = "spec.uintToUByte") fun uintToUByte(x: UInt): UByte = x.toUByte()

@Model(refines = "spec.uintToUShort") fun uintToUShort(x: UInt): UShort = x.toUShort()

@Model(refines = "spec.uintToULong") fun uintToULong(x: UInt): ULong = x.toULong()

@Model(refines = "spec.ulongArith")
fun ulongArith(x: ULong, y: ULong): ULong = (x + y) * (x - y) + x

@Model(refines = "spec.ulongDiv") fun ulongDiv(x: ULong, y: ULong): ULong = x / y

@Model(refines = "spec.ulongRem") fun ulongRem(x: ULong, y: ULong): ULong = x % y

@Model(refines = "spec.ulongCompare")
fun ulongCompare(x: ULong, y: ULong): Int =
    x.compareTo(y) + if (x < y) 10 else if (x >= y && x != y) 20 else 30

@Model(refines = "spec.ulongStep") fun ulongStep(x: ULong): ULong = x.inc().inc().dec()

@Model(refines = "spec.ulongToByte") fun ulongToByte(x: ULong): Byte = x.toByte()

@Model(refines = "spec.ulongToShort") fun ulongToShort(x: ULong): Short = x.toShort()

@Model(refines = "spec.ulongToInt") fun ulongToInt(x: ULong): Int = x.toInt()

@Model(refines = "spec.ulongToLong") fun ulongToLong(x: ULong): Long = x.toLong()

@Model(refines = "spec.ulongToUByte") fun ulongToUByte(x: ULong): UByte = x.toUByte()

@Model(refines = "spec.ulongToUShort") fun ulongToUShort(x: ULong): UShort = x.toUShort()

@Model(refines = "spec.ulongToUInt") fun ulongToUInt(x: ULong): UInt = x.toUInt()

@Model(refines = "spec.byteLong") fun byteLong(x: Byte, y: Long): Long = x * y - x / (y - y / 2 + 1)

@Model(refines = "spec.intShort") fun intShort(x: Int, y: Short): Int = x % y + (x - y)

@Model(refines = "spec.longInt") fun longInt(x: Long, y: Int): Boolean = x < y || y > x

@Model(refines = "spec.ubyteULong") fun ubyteULong(x: UByte, y: ULong): ULong = x * y + y

@Model(refines = "spec.uintUShort") fun uintUShort(x: UInt, y: UShort): UInt = x % y

@Model(refines = "spec.ubyteUInt") fun ubyteUInt(x: UByte, y: UInt): Boolean = x <= y

@Model(refines = "spec.intShifts")
fun intShifts(x: Int, y: Int): Int = (x shl y) xor (x shr y) xor (x ushr y)

@Model(refines = "spec.intBits") fun intBits(x: Int, y: Int): Int = (x and y) or (x.inv() xor y)

@Model(refines = "spec.intLimits")
fun intLimits(x: Int, y: Int): Int =
    maxOf(x, y) - minOf(x, y) + x.coerceAtLeast(y) - x.coerceAtMost(y)

@Model(refines = "spec.intCoerceIn") fun intCoerceIn(x: Int, y: Int): Int = x.coerceIn(y, 7)

@Model(refines = "spec.longShifts")
fun longShifts(x: Long, y: Int): Long = (x shl y) xor (x shr y) xor (x ushr y)

@Model(refines = "spec.longBits")
fun longBits(x: Long, y: Long): Long = (x and y) or (x.inv() xor y)

@Model(refines = "spec.longLimits")
fun longLimits(x: Long, y: Long): Long =
    maxOf(x, y) - minOf(x, y) + x.coerceAtLeast(y) - x.coerceAtMost(y)

@Model(refines = "spec.longCoerceIn") fun longCoerceIn(x: Long, y: Long): Long = x.coerceIn(y, 7L)

@Model(refines = "spec.uintShifts") fun uintShifts(x: UInt, y: Int): UInt = (x shl y) xor (x shr y)

@Model(refines = "spec.uintBits")
fun uintBits(x: UInt, y: UInt): UInt = (x and y) or (x.inv() xor y)

@Model(refines = "spec.uintLimits")
fun uintLimits(x: UInt, y: UInt): UInt =
    maxOf(x, y) - minOf(x, y) + x.coerceAtLeast(y) - x.coerceAtMost(y)

@Model(refines = "spec.uintCoerceIn") fun uintCoerceIn(x: UInt, y: UInt): UInt = x.coerceIn(y, 7u)

@Model(refines = "spec.ulongShifts")
fun ulongShifts(x: ULong, y: Int): ULong = (x shl y) xor (x shr y)

@Model(refines = "spec.ulongBits")
fun ulongBits(x: ULong, y: ULong): ULong = (x and y) or (x.inv() xor y)

@Model(refines = "spec.ulongLimits")
fun ulongLimits(x: ULong, y: ULong): ULong =
    maxOf(x, y) - minOf(x, y) + x.coerceAtLeast(y) - x.coerceAtMost(y)

@Model(refines = "spec.ulongCoerceIn")
fun ulongCoerceIn(x: ULong, y: ULong): ULong = x.coerceIn(y, 7uL)

@Model(refines = "spec.ubyteBits")
fun ubyteBits(x: UByte, y: UByte): UByte = (x and y) or (x.inv() xor y)

@Model(refines = "spec.ushortBits")
fun ushortBits(x: UShort, y: UShort): UShort = (x and y) or (x.inv() xor y)

@Model(refines = "spec.intMod") fun intMod(x: Int, y: Int): Int = x.mod(y)

@Model(refines = "spec.intFloorDiv") fun intFloorDiv(x: Int, y: Int): Int = x.floorDiv(y)

@Model(refines = "spec.intAbs") fun intAbs(x: Int): Int = kotlin.math.abs(x)

@Model(refines = "spec.longMod") fun longMod(x: Long, y: Long): Long = x.mod(y)

@Model(refines = "spec.longFloorDiv") fun longFloorDiv(x: Long, y: Long): Long = x.floorDiv(y)

@Model(refines = "spec.longAbs") fun longAbs(x: Long): Long = kotlin.math.abs(x)

@Model(refines = "spec.constants")
fun constants(x: Int): Long =
    Int.MAX_VALUE + 1 + x + Long.MIN_VALUE + Byte.MIN_VALUE + LIMIT + UInt.MAX_VALUE.toLong() -
        UByte.MAX_VALUE.toInt()

@Model(refines = "spec.unsignedConstants")
fun unsignedConstants(x: ULong): ULong =
    x + ULong.MAX_VALUE + 18446744073709551615uL + 4294967295u + UShort.MIN_VALUE

@Model(refines = "spec.bigArith")
fun bigArith(x: Long, y: Long): String =
    "${(x.toBigInteger() * y.toBigInteger() - x.toBigInteger()) / y.toBigInteger()} ${-x.toBigInteger() % y.toBigInteger()}"

@Model(refines = "spec.bigCompare")
fun bigCompare(x: Long, y: ULong): Boolean =
    x.toBigInteger() < y.toBigInteger() || x.toBigInteger() == y.toBigInteger()
