package leantest.replaced

import io.github.conao3.leanfran.rt.Rt

/** The function that `LeanKotlinTest/Replaced.lean` names. */
public object Host {
    public var calls: Int = 0
        private set

    public fun total(x: Any?, y: Any?): Any? {
        calls++
        return Rt.lean_nat_add(x, y)
    }
}
