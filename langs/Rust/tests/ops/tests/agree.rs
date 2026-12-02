//! The models of the functions against the functions, on the boundaries of their arguments.

use leanfran_ops_test::spec::models;
use leanfran_ops_test::*;
use std::fmt::Debug;
use std::panic::{catch_unwind, AssertUnwindSafe};
use std::sync::Mutex;

trait Edges: Clone + Debug {
    fn edges() -> Vec<Self>;
}

macro_rules! integers {
    ($($t:ty),*) => {$(
        impl Edges for $t {
            fn edges() -> Vec<Self> {
                let bits = <$t>::BITS as $t;
                let mut out = vec![<$t>::MIN, <$t>::MIN + 1, 0, 1, 2, 3, 4, bits - 1, bits, <$t>::MAX - 1, <$t>::MAX];
                out.extend((0 as $t).checked_sub(1));
                out.extend((0 as $t).checked_sub(7));
                out.extend((0 as $t).checked_sub(bits));
                out.sort();
                out.dedup();
                out
            }
        }
    )*};
}

integers!(u8, u16, u32, u64, u128, usize, i8, i16, i32, i64, i128, isize);

impl Edges for bool {
    fn edges() -> Vec<Self> {
        vec![false, true]
    }
}

impl Edges for () {
    fn edges() -> Vec<Self> {
        vec![()]
    }
}

impl<T: Edges> Edges for Option<T> {
    fn edges() -> Vec<Self> {
        let some = T::edges().into_iter().map(Some);
        std::iter::once(None).chain(some).collect()
    }
}

impl<T: Edges, E: Edges> Edges for Result<T, E> {
    fn edges() -> Vec<Self> {
        let ok = T::edges().into_iter().map(Ok);
        ok.chain(E::edges().into_iter().map(Err)).collect()
    }
}

impl<T: Edges> Edges for Vec<T> {
    fn edges() -> Vec<Self> {
        let x = T::edges();
        let at = |i: &[usize]| i.iter().map(|i| x[*i % x.len()].clone()).collect();
        [
            &[][..],
            &[0],
            &[1, 1],
            &[2, 0],
            &[1, 0, 1],
            &[0, 1, 2, 3],
            &[7, 3, 3, 2, 1, 0],
        ]
        .map(at)
        .into()
    }
}

impl<T: Edges, const N: usize> Edges for [T; N] {
    fn edges() -> Vec<Self> {
        let x = T::edges();
        let one =
            |i: usize| std::array::from_fn(|j| x[(i * 3 + j * (1 + i % 3)) % x.len()].clone());
        (0..5).map(one).collect()
    }
}

macro_rules! tuples {
    ($(($($t:ident $i:tt),*))*) => {$(
        impl<$($t: Edges),*> Edges for ($($t,)*) {
            fn edges() -> Vec<Self> {
                let all = ($($t::edges(),)*);
                let count = 1 $(* all.$i.len())*;
                let step = 1 + count / 4000;
                let mut out = Vec::new();
                for i in (0..count).step_by(step) {
                    let mut rest = i;
                    out.push(($({
                        let at = rest % all.$i.len();
                        rest /= all.$i.len();
                        all.$i[at].clone()
                    },)*));
                    let _ = rest;
                }
                out
            }
        }
    )*};
}

tuples! { (A 0) (A 0, B 1) (A 0, B 1, C 2) (A 0, B 1, C 2, D 3) }

impl Edges for shapes::One {
    fn edges() -> Vec<Self> {
        vec![shapes::One::V]
    }
}

impl Edges for shapes::Three {
    fn edges() -> Vec<Self> {
        vec![shapes::Three::A, shapes::Three::B, shapes::Three::C]
    }
}

impl Edges for shapes::Tuple {
    fn edges() -> Vec<Self> {
        u32::edges().into_iter().map(shapes::Tuple).collect()
    }
}

impl Edges for shapes::Only {
    fn edges() -> Vec<Self> {
        u64::edges().into_iter().map(shapes::Only::V).collect()
    }
}

/// The value at `i`, again from the start after the last one.
fn at<T: Edges>(i: usize) -> T {
    let all = T::edges();
    all[i % all.len()].clone()
}

impl Edges for shapes::Mixed {
    fn edges() -> Vec<Self> {
        let one = |i| shapes::Mixed {
            a: at(i),
            b: at(i + 1),
            c: at(i),
            d: at(i + 2),
            e: at(i),
            f: at(i),
            g: at(i + 3),
            h: at(i),
        };
        (0..40).map(one).collect()
    }
}

impl Edges for shapes::Fields {
    fn edges() -> Vec<Self> {
        use shapes::Fields::{A, B, C, D};
        let one = |i: usize| match i % 4 {
            0 => A(at(i / 4), at(i)),
            1 => B {
                x: at(i / 4),
                y: at(i / 8),
            },
            2 => C,
            _ => D(Box::new(at(i))),
        };
        (0..80).map(one).collect()
    }
}

impl Edges for shapes::Nested {
    fn edges() -> Vec<Self> {
        let one = |i: usize| shapes::Nested {
            o: at(i),
            r: at(i),
            t: (at(i), at(i + 1)),
            u: at(i),
            v: (0..i % 4).map(|j| (at(j), at(i + j))).collect(),
            w: at(i),
        };
        (0..60).map(one).collect()
    }
}

impl Edges for shapes::Both {
    fn edges() -> Vec<Self> {
        let one = |i| shapes::Both::V {
            a: at(i),
            b: at(i / 2),
            c: at(i),
            d: at(i / 3),
        };
        (0..40).map(one).collect()
    }
}

impl Edges for shapes::Units {
    fn edges() -> Vec<Self> {
        let one = |i| shapes::Units {
            a: at(i),
            b: at(i),
            c: (),
            d: at(i / 2),
            e: at(i / 3),
        };
        (0..40).map(one).collect()
    }
}

impl Edges for shapes::Pair<i8> {
    fn edges() -> Vec<Self> {
        (0..20)
            .map(|i| shapes::Pair {
                a: at(i),
                b: at(i + 3),
            })
            .collect()
    }
}

fn agree<A: Edges, R: PartialEq + Debug>(
    name: &str,
    rust: impl Fn(A) -> R,
    model: impl Fn(A) -> R,
) {
    static HOOK: Mutex<()> = Mutex::new(());
    let lock = HOOK.lock().unwrap_or_else(|e| e.into_inner());
    let hook = std::panic::take_hook();
    std::panic::set_hook(Box::new(|_| {}));
    let call =
        |f: &dyn Fn(A) -> R, args: &A| catch_unwind(AssertUnwindSafe(|| f(args.clone()))).ok();
    let differs = |args: &A| call(&rust, args) != call(&model, args);
    let found = A::edges().into_iter().find(differs);
    let found = found.map(|args| {
        format!(
            "{name}{args:?}: the model {:?}, Rust {:?}",
            call(&model, &args),
            call(&rust, &args)
        )
    });
    std::panic::set_hook(hook);
    drop(lock);
    assert_eq!(found, None);
}

#[test]
fn int_() {
    agree(
        "int::add8",
        |(a, b): (u8, u8)| int::add8(a, b),
        |(a, b)| models::int_add8(a, b),
    );
    agree(
        "int::sub_i8",
        |(a, b): (i8, i8)| int::sub_i8(a, b),
        |(a, b)| models::int_sub_i8(a, b),
    );
    agree(
        "int::sub_u32",
        |(a, b): (u32, u32)| int::sub_u32(a, b),
        |(a, b)| models::int_sub_u32(a, b),
    );
    agree(
        "int::mul_i64",
        |(a, b): (i64, i64)| int::mul_i64(a, b),
        |(a, b)| models::int_mul_i64(a, b),
    );
    agree(
        "int::mul_u128",
        |(a, b): (u128, u128)| int::mul_u128(a, b),
        |(a, b)| models::int_mul_u128(a, b),
    );
    agree(
        "int::add_isize",
        |(a, b): (isize, isize)| int::add_isize(a, b),
        |(a, b)| models::int_add_isize(a, b),
    );
    agree(
        "int::div_i32",
        |(a, b): (i32, i32)| int::div_i32(a, b),
        |(a, b)| models::int_div_i32(a, b),
    );
    agree(
        "int::rem_i32",
        |(a, b): (i32, i32)| int::rem_i32(a, b),
        |(a, b)| models::int_rem_i32(a, b),
    );
    agree(
        "int::rem_i8",
        |(a, b): (i8, i8)| int::rem_i8(a, b),
        |(a, b)| models::int_rem_i8(a, b),
    );
    agree(
        "int::rem_isize",
        |(a, b): (isize, isize)| int::rem_isize(a, b),
        |(a, b)| models::int_rem_isize(a, b),
    );
    agree(
        "int::rem_u8",
        |(a, b): (u8, u8)| int::rem_u8(a, b),
        |(a, b)| models::int_rem_u8(a, b),
    );
    agree(
        "int::neg_i128",
        |(a,): (i128,)| int::neg_i128(a),
        |(a,)| models::int_neg_i128(a),
    );
    agree(
        "int::not_i8",
        |(a,): (i8,)| int::not_i8(a),
        |(a,)| models::int_not_i8(a),
    );
    agree(
        "int::and_i8",
        |(a, b): (i8, i8)| int::and_i8(a, b),
        |(a, b)| models::int_and_i8(a, b),
    );
    agree(
        "int::xor_i128",
        |(a, b): (i128, i128)| int::xor_i128(a, b),
        |(a, b)| models::int_xor_i128(a, b),
    );
    agree(
        "int::bxor",
        |(a, b): (bool, bool)| int::bxor(a, b),
        |(a, b)| models::int_bxor(a, b),
    );
    agree(
        "int::shl_i8",
        |(a, b): (i8, i32)| int::shl_i8(a, b),
        |(a, b)| models::int_shl_i8(a, b),
    );
    agree(
        "int::shr_i32",
        |(a, b): (i32, u32)| int::shr_i32(a, b),
        |(a, b)| models::int_shr_i32(a, b),
    );
    agree(
        "int::shr_u64",
        |(a, b): (u64, i8)| int::shr_u64(a, b),
        |(a, b)| models::int_shr_u64(a, b),
    );
    agree(
        "int::shl_u128",
        |(a, b): (u128, u128)| int::shl_u128(a, b),
        |(a, b)| models::int_shl_u128(a, b),
    );
    agree(
        "int::shl_usize",
        |(a, b): (usize, usize)| int::shl_usize(a, b),
        |(a, b)| models::int_shl_usize(a, b),
    );
    agree(
        "int::eq",
        |(a, b): (i32, i32)| int::eq(a, b),
        |(a, b)| models::int_eq(a, b),
    );
    agree(
        "int::lt",
        |(a, b): (i8, i8)| int::lt(a, b),
        |(a, b)| models::int_lt(a, b),
    );
    agree(
        "int::ge",
        |(a, b): (i128, i128)| int::ge(a, b),
        |(a, b)| models::int_ge(a, b),
    );
    agree(
        "int::lt_bool",
        |(a, b): (bool, bool)| int::lt_bool(a, b),
        |(a, b)| models::int_lt_bool(a, b),
    );
    agree(
        "int::eq_unit",
        |(a, b): ((), ())| int::eq_unit(a, b),
        |(a, b)| models::int_eq_unit(a, b),
    );
    agree(
        "int::cast_i8_u128",
        |(a,): (i8,)| int::cast_i8_u128(a),
        |(a,)| models::int_cast_i8_u128(a),
    );
    agree(
        "int::cast_u64_i32",
        |(a,): (u64,)| int::cast_u64_i32(a),
        |(a,)| models::int_cast_u64_i32(a),
    );
    agree(
        "int::cast_u128_i16",
        |(a,): (u128,)| int::cast_u128_i16(a),
        |(a,)| models::int_cast_u128_i16(a),
    );
    agree(
        "int::cast_i32_usize",
        |(a,): (i32,)| int::cast_i32_usize(a),
        |(a,)| models::int_cast_i32_usize(a),
    );
    agree(
        "int::cast_bool_i32",
        |(a,): (bool,)| int::cast_bool_i32(a),
        |(a,)| models::int_cast_bool_i32(a),
    );
    agree(
        "int::from_i8",
        |(a,): (i8,)| int::from_i8(a),
        |(a,)| models::int_from_i8(a),
    );
    agree(
        "int::from_bool",
        |(a,): (bool,)| int::from_bool(a),
        |(a,)| models::int_from_bool(a),
    );
    agree(
        "int::try_into_u32",
        |(a,): (usize,)| int::try_into_u32(a),
        |(a,)| models::int_try_into_u32(a),
    );
    agree(
        "int::usize_max",
        |(a,): (usize,)| int::usize_max(a),
        |(a,)| models::int_usize_max(a),
    );
    agree(
        "int::isize_min",
        |(a,): (isize,)| int::isize_min(a),
        |(a,)| models::int_isize_min(a),
    );
    agree(
        "int::usize_bits",
        |(a,): (u32,)| int::usize_bits(a),
        |(a,)| models::int_usize_bits(a),
    );
}

#[test]
fn num_() {
    agree(
        "num::wsub",
        |(a, b): (i8, i8)| num::wsub(a, b),
        |(a, b)| models::num_wsub(a, b),
    );
    agree(
        "num::wmul",
        |(a, b): (i64, i64)| num::wmul(a, b),
        |(a, b)| models::num_wmul(a, b),
    );
    agree(
        "num::wshl",
        |(a, b): (u8, u32)| num::wshl(a, b),
        |(a, b)| models::num_wshl(a, b),
    );
    agree(
        "num::wshr",
        |(a, b): (i8, u32)| num::wshr(a, b),
        |(a, b)| models::num_wshr(a, b),
    );
    agree(
        "num::cadd",
        |(a, b): (u8, u8)| num::cadd(a, b),
        |(a, b)| models::num_cadd(a, b),
    );
    agree(
        "num::csub",
        |(a, b): (i8, i8)| num::csub(a, b),
        |(a, b)| models::num_csub(a, b),
    );
    agree(
        "num::cmul",
        |(a, b): (u64, u64)| num::cmul(a, b),
        |(a, b)| models::num_cmul(a, b),
    );
    agree(
        "num::cdiv",
        |(a, b): (i8, i8)| num::cdiv(a, b),
        |(a, b)| models::num_cdiv(a, b),
    );
    agree(
        "num::crem",
        |(a, b): (i8, i8)| num::crem(a, b),
        |(a, b)| models::num_crem(a, b),
    );
    agree(
        "num::sadd_i",
        |(a, b): (i8, i8)| num::sadd_i(a, b),
        |(a, b)| models::num_sadd_i(a, b),
    );
    agree(
        "num::ssub",
        |(a, b): (u32, u32)| num::ssub(a, b),
        |(a, b)| models::num_ssub(a, b),
    );
    agree(
        "num::ssub_i",
        |(a, b): (i128, i128)| num::ssub_i(a, b),
        |(a, b)| models::num_ssub_i(a, b),
    );
    agree(
        "num::oadd_i",
        |(a, b): (i8, i8)| num::oadd_i(a, b),
        |(a, b)| models::num_oadd_i(a, b),
    );
    agree(
        "num::osub",
        |(a, b): (u16, u16)| num::osub(a, b),
        |(a, b)| models::num_osub(a, b),
    );
    agree(
        "num::omul_i",
        |(a, b): (i128, i128)| num::omul_i(a, b),
        |(a, b)| models::num_omul_i(a, b),
    );
    agree(
        "num::odiv",
        |(a, b): (i8, i8)| num::odiv(a, b),
        |(a, b)| models::num_odiv(a, b),
    );
    agree(
        "num::lz_i",
        |(a,): (i32,)| num::lz_i(a),
        |(a,)| models::num_lz_i(a),
    );
    agree(
        "num::lz128",
        |(a,): (u128,)| num::lz128(a),
        |(a,)| models::num_lz128(a),
    );
    agree(
        "num::rl",
        |(a, b): (u8, u32)| num::rl(a, b),
        |(a, b)| models::num_rl(a, b),
    );
    agree(
        "num::rr128",
        |(a, b): (u128, u32)| num::rr128(a, b),
        |(a, b)| models::num_rr128(a, b),
    );
    agree(
        "num::is_pow2",
        |(a,): (u8,)| num::is_pow2(a),
        |(a,)| models::num_is_pow2(a),
    );
    agree(
        "num::div_ceil",
        |(a, b): (u8, u8)| num::div_ceil(a, b),
        |(a, b)| models::num_div_ceil(a, b),
    );
    agree(
        "num::mult_of",
        |(a, b): (u8, u8)| num::mult_of(a, b),
        |(a, b)| models::num_mult_of(a, b),
    );
    agree(
        "num::cast_u",
        |(a,): (i128,)| num::cast_u(a),
        |(a,)| models::num_cast_u(a),
    );
    agree(
        "num::to_le",
        |(a,): (u32,)| num::to_le(a),
        |(a,)| models::num_to_le(a),
    );
    agree(
        "num::from_be",
        |(a,): ([u8; 4],)| num::from_be(a),
        |(a,)| models::num_from_be(a),
    );
    agree(
        "num::min",
        |(a, b): (i8, i8)| num::min(a, b),
        |(a, b)| models::num_min(a, b),
    );
    agree(
        "num::cmax",
        |(a, b): (u8, u8)| num::cmax(a, b),
        |(a, b)| models::num_cmax(a, b),
    );
    agree(
        "num::clamp",
        |(a, b, c): (i8, i8, i8)| num::clamp(a, b, c),
        |(a, b, c)| models::num_clamp(a, b, c),
    );
    agree(
        "num::cmp",
        |(a, b): (i8, i8)| num::cmp(a, b),
        |(a, b)| models::num_cmp(a, b),
    );
}

#[test]
fn opt_() {
    agree(
        "opt::unwrap",
        |(a,): (Option<u8>,)| opt::unwrap(a),
        |(a,)| models::opt_unwrap(a),
    );
    agree(
        "opt::unwrap_or",
        |(a, b): (Option<u8>, u8)| opt::unwrap_or(a, b),
        |(a, b)| models::opt_unwrap_or(a, b),
    );
    agree(
        "opt::is_some_and",
        |(a, k): (Option<u8>, u8)| opt::is_some_and(a, k),
        |(a, k)| models::opt_is_some_and(a, k),
    );
    agree(
        "opt::map",
        |(a, k): (Option<u8>, u8)| opt::map(a, k),
        |(a, k)| models::opt_map(a, k),
    );
    agree(
        "opt::ok_or",
        |(a, e): (Option<u8>, u16)| opt::ok_or(a, e),
        |(a, e)| models::opt_ok_or(a, e),
    );
    agree(
        "opt::take",
        |(a,): (Option<u8>,)| opt::take(a),
        |(a,)| models::opt_take(a),
    );
    agree(
        "opt::question_r",
        |(a, b): (Result<u8, u16>, Result<u8, u16>)| opt::question_r(a, b),
        |(a, b)| models::opt_question_r(a, b),
    );
    agree(
        "opt::question_conv",
        |(a,): (Result<u8, u8>,)| opt::question_conv(a),
        |(a,)| models::opt_question_conv(a),
    );
    agree(
        "opt::r_map",
        |(a, k): (Result<u8, u16>, u8)| opt::r_map(a, k),
        |(a, k)| models::opt_r_map(a, k),
    );
    agree(
        "opt::r_map_err",
        |(a, k): (Result<u8, u16>, u16)| opt::r_map_err(a, k),
        |(a, k)| models::opt_r_map_err(a, k),
    );
    agree(
        "opt::bool_then",
        |(a, k): (bool, u8)| opt::bool_then(a, k),
        |(a, k)| models::opt_bool_then(a, k),
    );
    agree(
        "opt::opt_if_let_mut",
        |(a,): (Option<u8>,)| opt::opt_if_let_mut(a),
        |(a,)| models::opt_opt_if_let_mut(a),
    );
    agree(
        "opt::opt_nested",
        |(a,): (Option<Option<u8>>,)| opt::opt_nested(a),
        |(a,)| models::opt_opt_nested(a),
    );
    agree(
        "opt::let_else",
        |(a,): (Option<u8>,)| opt::let_else(a),
        |(a,)| models::opt_let_else(a),
    );
}

#[test]
fn seq_() {
    agree(
        "seq::idx",
        |(s, i): (Vec<u8>, usize)| seq::idx(&s, i),
        |(s, i)| models::seq_idx(s, i),
    );
    agree(
        "seq::set_arr",
        |(s, i): ([u8; 3], usize)| seq::set_arr(s, i),
        |(s, i)| models::seq_set_arr(s, i),
    );
    agree(
        "seq::get",
        |(s, i): (Vec<u8>, usize)| seq::get(&s, i),
        |(s, i)| models::seq_get(s, i),
    );
    agree(
        "seq::get_r",
        |(s, i, j): (Vec<u8>, usize, usize)| seq::get_r(&s, i, j),
        |(s, i, j)| models::seq_get_r(s, i, j),
    );
    agree(
        "seq::get_mut",
        |(s, i): (Vec<u8>, usize)| seq::get_mut(s, i),
        |(s, i)| models::seq_get_mut(s, i),
    );
    agree(
        "seq::get_mut_rf",
        |(s, i): ([u8; 4], usize)| seq::get_mut_rf(s, i),
        |(s, i)| models::seq_get_mut_rf(s, i),
    );
    agree(
        "seq::get_mut_rf_noop",
        |(s, i): (Vec<u8>, usize)| seq::get_mut_rf_noop(s, i),
        |(s, i)| models::seq_get_mut_rf_noop(s, i),
    );
    agree(
        "seq::get_mut_rt",
        |(s, i): ([u8; 4], usize)| seq::get_mut_rt(s, i),
        |(s, i)| models::seq_get_mut_rt(s, i),
    );
    agree(
        "seq::get_mut_r",
        |(s, i, j): ([u8; 4], usize, usize)| seq::get_mut_r(s, i, j),
        |(s, i, j)| models::seq_get_mut_r(s, i, j),
    );
    agree(
        "seq::range",
        |(s, i, j): (Vec<u8>, usize, usize)| seq::range(&s, i, j),
        |(s, i, j)| models::seq_range(s, i, j),
    );
    agree(
        "seq::range_to",
        |(s, j): (Vec<u8>, usize)| seq::range_to(&s, j),
        |(s, j)| models::seq_range_to(s, j),
    );
    agree(
        "seq::range_from",
        |(s, i): (Vec<u8>, usize)| seq::range_from(&s, i),
        |(s, i)| models::seq_range_from(s, i),
    );
    agree(
        "seq::range_val",
        |(s, i, j, k): (Vec<u8>, usize, usize, usize)| seq::range_val(&s, i, j, k),
        |(s, i, j, k)| models::seq_range_val(s, i, j, k),
    );
    agree(
        "seq::range_mut",
        |(s, i, j): (Vec<u8>, usize, usize)| seq::range_mut(s, i, j),
        |(s, i, j)| models::seq_range_mut(s, i, j),
    );
    agree(
        "seq::range_mut_from",
        |(s, i): (Vec<u8>, usize)| seq::range_mut_from(s, i),
        |(s, i)| models::seq_range_mut_from(s, i),
    );
    agree(
        "seq::range_mut_arr",
        |(s, i, j): ([u8; 4], usize, usize)| seq::range_mut_arr(s, i, j),
        |(s, i, j)| models::seq_range_mut_arr(s, i, j),
    );
    agree(
        "seq::arr_range_from",
        |(s, i): ([u8; 4], usize)| seq::arr_range_from(s, i),
        |(s, i)| models::seq_arr_range_from(s, i),
    );
    agree(
        "seq::split_at",
        |(s, i): (Vec<u8>, usize)| seq::split_at(&s, i),
        |(s, i)| models::seq_split_at(s, i),
    );
    agree(
        "seq::split_at_mut",
        |(s, i): (Vec<u8>, usize)| seq::split_at_mut(s, i),
        |(s, i)| models::seq_split_at_mut(s, i),
    );
    agree(
        "seq::contains",
        |(s, x): (Vec<u8>, u8)| seq::contains(&s, x),
        |(s, x)| models::seq_contains(s, x),
    );
    agree(
        "seq::swap",
        |(s, i, j): (Vec<u8>, usize, usize)| seq::swap(s, i, j),
        |(s, i, j)| models::seq_swap(s, i, j),
    );
    agree(
        "seq::reverse",
        |(s,): (Vec<u8>,)| seq::reverse(s),
        |(s,)| models::seq_reverse(s),
    );
    agree(
        "seq::fill",
        |(s, x): (Vec<u8>, u8)| seq::fill(s, x),
        |(s, x)| models::seq_fill(s, x),
    );
    agree(
        "seq::copy",
        |(s, t): ([u8; 3], Vec<u8>)| seq::copy(s, &t),
        |(s, t)| models::seq_copy(s, t),
    );
    agree(
        "seq::push",
        |(s, x): (Vec<u8>, u8)| seq::push(s, x),
        |(s, x)| models::seq_push(s, x),
    );
    agree(
        "seq::insert",
        |(s, i, x): (Vec<u8>, usize, u8)| seq::insert(s, i, x),
        |(s, i, x)| models::seq_insert(s, i, x),
    );
    agree(
        "seq::resize",
        |(s, i, x): (Vec<u8>, u8, u8)| seq::resize(s, i, x),
        |(s, i, x)| models::seq_resize(s, i, x),
    );
    agree(
        "seq::extend",
        |(s, t): (Vec<u8>, Vec<u8>)| seq::extend(s, &t),
        |(s, t)| models::seq_extend(s, t),
    );
    agree(
        "seq::from_elem",
        |(x, n): (u8, u8)| seq::from_elem(x, n),
        |(x, n)| models::seq_from_elem(x, n),
    );
    agree(
        "seq::to_vec",
        |(s,): (Vec<u8>,)| seq::to_vec(&s),
        |(s,)| models::seq_to_vec(s),
    );
    agree(
        "seq::arr_repeat",
        |(x,): (u8,)| seq::arr_repeat(x),
        |(x,)| models::seq_arr_repeat(x),
    );
    agree(
        "seq::arr_eq",
        |(s, t): ([u8; 3], [u8; 3])| seq::arr_eq(s, t),
        |(s, t)| models::seq_arr_eq(s, t),
    );
    agree(
        "seq::sl_ne",
        |(s, t): (Vec<u8>, Vec<u8>)| seq::sl_ne(&s, &t),
        |(s, t)| models::seq_sl_ne(s, t),
    );
    agree(
        "seq::v_eq",
        |(s, t): (Vec<u8>, Vec<u8>)| seq::v_eq(s, t),
        |(s, t)| models::seq_v_eq(s, t),
    );
    agree(
        "seq::v_ne",
        |(s, t): (Vec<u8>, Vec<u8>)| seq::v_ne(s, t),
        |(s, t)| models::seq_v_ne(s, t),
    );
    agree(
        "seq::arr_try",
        |(s,): (Vec<u8>,)| seq::arr_try(&s),
        |(s,)| models::seq_arr_try(s),
    );
    agree(
        "seq::arr_try_mut",
        |(s,): (Vec<u8>,)| seq::arr_try_mut(s),
        |(s,)| models::seq_arr_try_mut(s),
    );
    agree(
        "seq::arr_from_fn",
        |(x,): (u8,)| seq::arr_from_fn(x),
        |(x,)| models::seq_arr_from_fn(x),
    );
    agree(
        "seq::arr_as_mut2",
        |(s,): ([u8; 3],)| seq::arr_as_mut2(s),
        |(s,)| models::seq_arr_as_mut2(s),
    );
    agree(
        "seq::vec_from_arr",
        |(s,): ([u8; 3],)| seq::vec_from_arr(s),
        |(s,)| models::seq_vec_from_arr(s),
    );
    agree(
        "seq::chunks_exact",
        |(s, n): (Vec<u8>, u8)| seq::chunks_exact(&s, n),
        |(s, n)| models::seq_chunks_exact(s, n),
    );
    agree(
        "seq::arr_pat",
        |(s,): ([u8; 3],)| seq::arr_pat(s),
        |(s,)| models::seq_arr_pat(s),
    );
    agree(
        "seq::arr2",
        |(s, i, j): ([[u8; 2]; 2], usize, usize)| seq::arr2(s, i, j),
        |(s, i, j)| models::seq_arr2(s, i, j),
    );
    agree(
        "seq::zst",
        |(n,): (u8,)| seq::zst(n),
        |(n,)| models::seq_zst(n),
    );
    agree(
        "seq::deref_mut",
        |(s,): (Vec<u8>,)| seq::deref_mut(s),
        |(s,)| models::seq_deref_mut(s),
    );
}

#[test]
fn loops_() {
    agree(
        "loops::range_i",
        |(a, b): (i8, i8)| loops::range_i(a, b),
        |(a, b)| models::loops_range_i(a, b),
    );
    agree(
        "loops::range_inc",
        |(a, b): (u8, u8)| loops::range_inc(a, b),
        |(a, b)| models::loops_range_inc(a, b),
    );
    agree(
        "loops::range_inc_i",
        |(a, b): (i8, i8)| loops::range_inc_i(a, b),
        |(a, b)| models::loops_range_inc_i(a, b),
    );
    agree(
        "loops::range_rev",
        |(a, b): (u8, u8)| loops::range_rev(a, b),
        |(a, b)| models::loops_range_rev(a, b),
    );
    agree(
        "loops::range_rev_i",
        |(a, b): (i8, i8)| loops::range_rev_i(a, b),
        |(a, b)| models::loops_range_rev_i(a, b),
    );
    agree(
        "loops::range_inc_rev",
        |(a, b): (u8, u8)| loops::range_inc_rev(a, b),
        |(a, b)| models::loops_range_inc_rev(a, b),
    );
    agree(
        "loops::range_inc_rev_i",
        |(a, b): (i8, i8)| loops::range_inc_rev_i(a, b),
        |(a, b)| models::loops_range_inc_rev_i(a, b),
    );
    agree(
        "loops::step_by",
        |(a, b, n): (u8, u8, u8)| loops::step_by(a, b, n),
        |(a, b, n)| models::loops_step_by(a, b, n),
    );
    agree(
        "loops::step_by_inc",
        |(a, b, n): (u8, u8, u8)| loops::step_by_inc(a, b, n),
        |(a, b, n)| models::loops_step_by_inc(a, b, n),
    );
    agree(
        "loops::take",
        |(a, b, n): (u8, u8, u8)| loops::take(a, b, n),
        |(a, b, n)| models::loops_take(a, b, n),
    );
    agree(
        "loops::enumerate",
        |(s,): (Vec<u8>,)| loops::enumerate(&s),
        |(s,)| models::loops_enumerate(s),
    );
    agree(
        "loops::zip",
        |(s, u): (Vec<u8>, Vec<u8>)| loops::zip(&s, &u),
        |(s, u)| models::loops_zip(s, u),
    );
    agree(
        "loops::iter",
        |(s,): (Vec<u8>,)| loops::iter(&s),
        |(s,)| models::loops_iter(s),
    );
    agree(
        "loops::iter_rev",
        |(s,): (Vec<u8>,)| loops::iter_rev(&s),
        |(s,)| models::loops_iter_rev(s),
    );
    agree(
        "loops::iter_mut",
        |(s,): (Vec<u8>,)| loops::iter_mut(s),
        |(s,)| models::loops_iter_mut(s),
    );
    agree(
        "loops::into_iter",
        |(s,): (Vec<u8>,)| loops::into_iter(s),
        |(s,)| models::loops_into_iter(s),
    );
    agree(
        "loops::arr_ref",
        |(s,): ([u8; 3],)| loops::arr_ref(s),
        |(s,)| models::loops_arr_ref(s),
    );
    agree(
        "loops::take_while",
        |(s,): (Vec<u8>,)| loops::take_while(&s),
        |(s,)| models::loops_take_while(s),
    );
    agree(
        "loops::next_back",
        |(s,): (Vec<u8>,)| loops::next_back(&s),
        |(s,)| models::loops_next_back(s),
    );
    agree(
        "loops::range_next",
        |(a, b): (u8, u8)| loops::range_next(a, b),
        |(a, b)| models::loops_range_next(a, b),
    );
    agree(
        "loops::shadow_end",
        |(a,): (u8,)| loops::shadow_end(a),
        |(a,)| models::loops_shadow_end(a),
    );
    agree(
        "loops::step_step",
        |(a,): (u8,)| loops::step_step(a),
        |(a,)| models::loops_step_step(a),
    );
    agree(
        "loops::step_next",
        |(a, n): (u8, u8)| loops::step_next(a, n),
        |(a, n)| models::loops_step_next(a, n),
    );
    agree(
        "loops::range_isize_rev",
        |(a,): (isize,)| loops::range_isize_rev(a),
        |(a,)| models::loops_range_isize_rev(a),
    );
}

#[test]
fn types_() {
    agree(
        "types::enum_lt",
        |(a, b): (u8, u8)| types::enum_lt(a, b),
        |(a, b)| models::types_enum_lt(a, b),
    );
    agree(
        "types::enum_max",
        |(a, b): (u8, u8)| types::enum_max(a, b),
        |(a, b)| models::types_enum_max(a, b),
    );
    agree(
        "types::enum_as",
        |(a,): (u8,)| types::enum_as(a),
        |(a,)| models::types_enum_as(a),
    );
    agree(
        "types::enum_g_as_u64",
        |(a,): (bool,)| types::enum_g_as_u64(a),
        |(a,)| models::types_enum_g_as_u64(a),
    );
    agree(
        "types::enum_h_eq",
        |(a, b, x, y): (u8, u8, u8, u8)| types::enum_h_eq(a, b, x, y),
        |(a, b, x, y)| models::types_enum_h_eq(a, b, x, y),
    );
    agree(
        "types::enum_h_lt",
        |(a, b, x, y): (u8, u8, u8, u8)| types::enum_h_lt(a, b, x, y),
        |(a, b, x, y)| models::types_enum_h_lt(a, b, x, y),
    );
    agree(
        "types::struct_eq",
        |(a, b, c, d): (u8, i8, u8, i8)| types::struct_eq(a, b, c, d),
        |(a, b, c, d)| models::types_struct_eq(a, b, c, d),
    );
    agree(
        "types::struct_lt",
        |(a, b, c, d): (u8, i8, u8, i8)| types::struct_lt(a, b, c, d),
        |(a, b, c, d)| models::types_struct_lt(a, b, c, d),
    );
    agree(
        "types::struct_max",
        |(a, b, c, d): (u8, i8, u8, i8)| types::struct_max(a, b, c, d),
        |(a, b, c, d)| models::types_struct_max(a, b, c, d),
    );
    agree(
        "types::struct_default",
        |(a,): (u8,)| types::struct_default(a),
        |(a,)| models::types_struct_default(a),
    );
    agree(
        "types::struct_update",
        |(a,): (u8,)| types::struct_update(a),
        |(a,)| models::types_struct_update(a),
    );
    agree(
        "types::user_ne",
        |(a, b): (u8, u8)| types::user_ne(a, b),
        |(a, b)| models::types_user_ne(a, b),
    );
    agree(
        "types::user_arr_eq",
        |(a, b): (u8, u8)| types::user_arr_eq(a, b),
        |(a, b)| models::types_user_arr_eq(a, b),
    );
    agree(
        "types::user_vec_eq",
        |(a, b): (u8, u8)| types::user_vec_eq(a, b),
        |(a, b)| models::types_user_vec_eq(a, b),
    );
    agree(
        "types::n_ne",
        |(a, b): (u8, u8)| types::n_ne(a, b),
        |(a, b)| models::types_n_ne(a, b),
    );
    agree(
        "types::n_arr_eq",
        |(a, b): (u8, u8)| types::n_arr_eq(a, b),
        |(a, b)| models::types_n_arr_eq(a, b),
    );
    agree(
        "types::n_slice_ne",
        |(a, b): (u8, u8)| types::n_slice_ne(a, b),
        |(a, b)| models::types_n_slice_ne(a, b),
    );
    agree(
        "types::trait_d",
        |(a,): (u8,)| types::trait_d(a),
        |(a,)| models::types_trait_d(a),
    );
    agree(
        "types::trait_o",
        |(a,): (u8,)| types::trait_o(a),
        |(a,)| models::types_trait_o(a),
    );
    agree(
        "types::consts",
        |(a,): (u8,)| types::consts(a),
        |(a,)| models::types_consts(a),
    );
    agree(
        "types::statics",
        |(a,): (usize,)| types::statics(a),
        |(a,)| models::types_statics(a),
    );
    agree(
        "types::op_index",
        |(a,): (u8,)| types::op_index(a),
        |(a,)| models::types_op_index(a),
    );
    agree(
        "types::op_from",
        |(a,): (u8,)| types::op_from(a),
        |(a,)| models::types_op_from(a),
    );
    agree(
        "types::box_mut",
        |(a,): (u8,)| types::box_mut(a),
        |(a,)| models::types_box_mut(a),
    );
}

#[test]
fn flow_() {
    agree(
        "flow::dbg_assert",
        |(a,): (u8,)| flow::dbg_assert(a),
        |(a,)| models::flow_dbg_assert(a),
    );
    agree(
        "flow::assert_eq_",
        |(a, b): (u8, u8)| flow::assert_eq_(a, b),
        |(a, b)| models::flow_assert_eq_(a, b),
    );
    agree(
        "flow::order_args",
        |(a, b): (u8, u8)| flow::order_args(a, b),
        |(a, b)| models::flow_order_args(a, b),
    );
    agree(
        "flow::order_bin",
        |(a, b): (u8, u8)| flow::order_bin(a, b),
        |(a, b)| models::flow_order_bin(a, b),
    );
    agree(
        "flow::short_and",
        |(a, b): (u8, u8)| flow::short_and(a, b),
        |(a, b)| models::flow_short_and(a, b),
    );
    agree(
        "flow::strict_and",
        |(a, b): (u8, u8)| flow::strict_and(a, b),
        |(a, b)| models::flow_strict_and(a, b),
    );
    agree(
        "flow::guards",
        |(a, b): (u8, u8)| flow::guards(a, b),
        |(a, b)| models::flow_guards(a, b),
    );
    agree(
        "flow::guard_or",
        |(a, k): (u8, u8)| flow::guard_or(a, k),
        |(a, k)| models::flow_guard_or(a, k),
    );
    agree(
        "flow::ranges",
        |(a,): (i8,)| flow::ranges(a),
        |(a,)| models::flow_ranges(a),
    );
    agree(
        "flow::ranges128",
        |(a,): (i128,)| flow::ranges128(a),
        |(a,)| models::flow_ranges128(a),
    );
    agree(
        "flow::binding",
        |(a,): (u8,)| flow::binding(a),
        |(a,)| models::flow_binding(a),
    );
    agree(
        "flow::nested",
        |(a,): (Option<(u8, bool)>,)| flow::nested(a),
        |(a,)| models::flow_nested(a),
    );
    agree(
        "flow::reborrow",
        |(a, b, c): (u8, u8, bool)| flow::reborrow(a, b, c),
        |(a, b, c)| models::flow_reborrow(a, b, c),
    );
    agree(
        "flow::two_phase",
        |(a,): (u8,)| flow::two_phase(a),
        |(a,)| models::flow_two_phase(a),
    );
    agree(
        "flow::mem_swap",
        |(a, b): (u8, u8)| flow::mem_swap(a, b),
        |(a, b)| models::flow_mem_swap(a, b),
    );
    agree(
        "flow::mem_replace",
        |(a,): (u8,)| flow::mem_replace(a),
        |(a,)| models::flow_mem_replace(a),
    );
    agree(
        "flow::while_",
        |(a,): (u8,)| flow::while_(a),
        |(a,)| models::flow_while_(a),
    );
    agree(
        "flow::while_let",
        |(a,): (u8,)| flow::while_let(a),
        |(a,)| models::flow_while_let(a),
    );
    agree(
        "flow::recur",
        |(a,): (u8,)| flow::recur(a),
        |(a,)| models::flow_recur(a),
    );
    agree(
        "flow::mutual",
        |(a,): (u8,)| flow::mutual(a),
        |(a,)| models::flow_mutual(a),
    );
    agree(
        "flow::const_generic",
        |(a,): ([u8; 3],)| flow::const_generic(a),
        |(a,)| models::flow_const_generic(a),
    );
    agree(
        "flow::closure",
        |(a, b): (u8, u8)| flow::closure(a, b),
        |(a, b)| models::flow_closure(a, b),
    );
    agree(
        "flow::closure_move",
        |(a,): (u8,)| flow::closure_move(a),
        |(a,)| models::flow_closure_move(a),
    );
    agree(
        "flow::closure_direct",
        |(a,): (u8,)| flow::closure_direct(a),
        |(a,)| models::flow_closure_direct(a),
    );
    agree(
        "flow::const_fn",
        |(a,): (u32,)| flow::const_fn(a),
        |(a,)| models::flow_const_fn(a),
    );
    agree(
        "flow::uninit",
        |(a,): (u8,)| flow::uninit(a),
        |(a,)| models::flow_uninit(a),
    );
    agree(
        "flow::ret_early",
        |(a,): (u8,)| flow::ret_early(a),
        |(a,)| models::flow_ret_early(a),
    );
    agree(
        "flow::int_overflow_branch",
        |(a,): (u8,)| flow::int_overflow_branch(a),
        |(a,)| models::flow_int_overflow_branch(a),
    );
    agree(
        "flow::unused_div",
        |(a,): (u8,)| flow::unused_div(a),
        |(a,)| models::flow_unused_div(a),
    );
    agree(
        "flow::discard_idx",
        |(s,): (Vec<u8>,)| flow::discard_idx(&s),
        |(s,)| models::flow_discard_idx(s),
    );
    agree(
        "flow::wild_ref",
        |(s,): (Vec<u8>,)| flow::wild_ref(&s),
        |(s,)| models::flow_wild_ref(s),
    );
    agree(
        "flow::usize_const",
        |(a,): (u64,)| flow::usize_const(a),
        |(a,)| models::flow_usize_const(a),
    );
}

#[test]
fn user_() {
    agree(
        "user::c_arr",
        |(a,): (u8,)| user::c_arr(a),
        |(a,)| models::user_c_arr(a),
    );
    agree(
        "user::c_vec",
        |(a,): (u8,)| user::c_vec(a),
        |(a,)| models::user_c_vec(a),
    );
    agree(
        "user::k_box",
        |(a,): (u8,)| user::k_box(a),
        |(a,)| models::user_k_box(a),
    );
    agree(
        "user::k_derive",
        |(a,): (u8,)| user::k_derive(a),
        |(a,)| models::user_k_derive(a),
    );
    agree(
        "user::m_from",
        |(a,): (u8,)| user::m_from(a),
        |(a,)| models::user_m_from(a),
    );
    agree(
        "user::o_lt",
        |(a, b): (u8, u8)| user::o_lt(a, b),
        |(a, b)| models::user_o_lt(a, b),
    );
    agree(
        "user::o_max",
        |(a, b): (u8, u8)| user::o_max(a, b),
        |(a, b)| models::user_o_max(a, b),
    );
    agree(
        "user::o_clamp",
        |(a, b, c): (u8, u8, u8)| user::o_clamp(a, b, c),
        |(a, b, c)| models::user_o_clamp(a, b, c),
    );
    agree(
        "user::o2_le",
        |(a, b): (u8, u8)| user::o2_le(a, b),
        |(a, b)| models::user_o2_le(a, b),
    );
    agree(
        "user::w_max",
        |(a, b): (u8, u8)| user::w_max(a, b),
        |(a, b)| models::user_w_max(a, b),
    );
    agree(
        "user::z_eq",
        |(a, b): (u8, u8)| user::z_eq(a, b),
        |(a, b)| models::user_z_eq(a, b),
    );
    agree(
        "user::z_derive",
        |(a, b, c): (u8, u8, u8)| user::z_derive(a, b, c),
        |(a, b, c)| models::user_z_derive(a, b, c),
    );
    agree(
        "user::z_arr",
        |(a, b, c): (u8, u8, u8)| user::z_arr(a, b, c),
        |(a, b, c)| models::user_z_arr(a, b, c),
    );
}

#[test]
fn shapes_() {
    agree(
        "shapes::one",
        |(x,): (shapes::One,)| shapes::one(x),
        |(x,)| models::shapes_one(x),
    );
    agree(
        "shapes::three",
        |(x,): (shapes::Three,)| shapes::three(x),
        |(x,)| models::shapes_three(x),
    );
    agree(
        "shapes::only",
        |(x,): (shapes::Only,)| shapes::only(x),
        |(x,)| models::shapes_only(x),
    );
    agree(
        "shapes::mixed",
        |(x,): (shapes::Mixed,)| shapes::mixed(x),
        |(x,)| models::shapes_mixed(x),
    );
    agree(
        "shapes::fields",
        |(x,): (shapes::Fields,)| shapes::fields(x),
        |(x,)| models::shapes_fields(x),
    );
    agree(
        "shapes::nested",
        |(x,): (shapes::Nested,)| shapes::nested(x),
        |(x,)| models::shapes_nested(x),
    );
    agree(
        "shapes::both",
        |(x,): (shapes::Both,)| shapes::both(x),
        |(x,)| models::shapes_both(x),
    );
    agree(
        "shapes::units",
        |(x,): (shapes::Units,)| shapes::units(x),
        |(x,)| models::shapes_units(x),
    );
    agree(
        "shapes::pair",
        |(x,): (shapes::Pair<i8>,)| shapes::pair(x),
        |(x,)| models::shapes_pair(x),
    );
}

#[test]
fn names_() {
    agree(
        "names::id",
        |(x,): (u8,)| names::id(x),
        |(x,)| models::names_id(x),
    );
    agree(
        "names::wrapped",
        |(x,): (u8,)| names::wrapped(x),
        |(x,)| models::names_wrapped(x),
    );
    agree(
        "names::asserted",
        |(x,): (u8,)| names::asserted(x),
        |(x,)| models::names_asserted(x),
    );
}
