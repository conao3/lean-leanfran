//! The inputs of the tests of `#[model]` and `#[opaque]` without a strategy: the values at the
//! boundaries of a type, small values, which are often equal, and the values of `any`.

use proptest::arbitrary::{any, Arbitrary};
use proptest::collection::vec;
use proptest::prelude::{prop_oneof, Just};
use proptest::sample::select;
use proptest::strategy::{BoxedStrategy, Strategy};
use std::fmt::Debug;
use std::marker::PhantomData;

/// A type whose boundaries are known.
pub trait Values: Debug + Clone + Sized + 'static {
    fn values() -> BoxedStrategy<Self>;
}

macro_rules! unsigned {
    ($($t:ty),*) => {$(
        impl Values for $t {
            fn values() -> BoxedStrategy<Self> {
                let bits = <$t>::BITS as $t;
                let near = [8u32, 16, 31, 32, 53, 63, 64].into_iter().filter(|b| *b < <$t>::BITS);
                let near = near.flat_map(|b| [(1 << b) - 1, 1 << b, (1 << b) + 1]);
                let edges: Vec<$t> = [bits - 1, bits, bits + 1, <$t>::MAX / 2, <$t>::MAX / 2 + 1].into_iter().chain(near).collect();
                prop_oneof![
                    4 => select(vec![0, 1, 2, <$t>::MAX - 1, <$t>::MAX]),
                    1 => select(edges),
                    2 => 0..=8 as $t,
                    3 => any::<$t>(),
                ]
                .boxed()
            }
        }
    )*};
}

macro_rules! signed {
    ($($t:ty),*) => {$(
        impl Values for $t {
            fn values() -> BoxedStrategy<Self> {
                let bits = <$t>::BITS as $t;
                let near = [8u32, 16, 31, 32, 53, 63].into_iter().filter(|b| *b + 1 < <$t>::BITS);
                let near = near.flat_map(|b| [(1 << b) - 1, 1 << b, (1 << b) + 1]);
                let near = near.flat_map(|x: $t| [x, -x]);
                let edges: Vec<$t> = [bits - 1, bits, bits + 1, -bits, <$t>::MIN + 1, <$t>::MAX - 1].into_iter().chain(near).collect();
                prop_oneof![
                    4 => select(vec![0, 1, -1, <$t>::MIN, <$t>::MAX]),
                    1 => select(edges),
                    2 => -4..=8 as $t,
                    3 => any::<$t>(),
                ]
                .boxed()
            }
        }
    )*};
}

unsigned!(u8, u16, u32, u64, u128, usize);
signed!(i8, i16, i32, i64, i128, isize);

macro_rules! any_value {
    ($($t:ty),*) => {$(
        impl Values for $t {
            fn values() -> BoxedStrategy<Self> {
                any::<$t>().boxed()
            }
        }
    )*};
}

any_value!(bool, char, String, ());

impl<T: Values> Values for Box<T> {
    fn values() -> BoxedStrategy<Self> {
        T::values().prop_map(Box::new).boxed()
    }
}

impl<T: Values> Values for Option<T> {
    fn values() -> BoxedStrategy<Self> {
        prop_oneof![1 => Just(None), 3 => T::values().prop_map(Some)].boxed()
    }
}

impl<T: Values, E: Values> Values for Result<T, E> {
    fn values() -> BoxedStrategy<Self> {
        prop_oneof![T::values().prop_map(Ok), E::values().prop_map(Err)].boxed()
    }
}

/// `n` values, of which many are equal in a half of the results.
fn elements<T: Values>(
    n: impl Into<proptest::collection::SizeRange> + Clone + 'static,
) -> BoxedStrategy<Vec<T>> {
    let equal = (vec(T::values(), 1..=3), vec(any::<u8>(), n.clone())).prop_map(|(pool, at)| {
        at.iter()
            .map(|i| pool[*i as usize % pool.len()].clone())
            .collect()
    });
    prop_oneof![vec(T::values(), n), equal].boxed()
}

impl<T: Values> Values for Vec<T> {
    fn values() -> BoxedStrategy<Self> {
        prop_oneof![1 => elements(0..=3), 1 => elements(0..=100)].boxed()
    }
}

impl<T: Values, const N: usize> Values for [T; N] {
    fn values() -> BoxedStrategy<Self> {
        elements(N)
            .prop_map(|v: Vec<T>| v.try_into().expect("the length of an array"))
            .boxed()
    }
}

macro_rules! tuple {
    ($($t:ident),*) => {
        impl<$($t: Values),*> Values for ($($t,)*) {
            fn values() -> BoxedStrategy<Self> {
                ($($t::values(),)*).boxed()
            }
        }
    };
}

tuple!(A, B);
tuple!(A, B, C);
tuple!(A, B, C, D);

/// The inputs of a type: `(&Inputs::<T>::new()).strategy()` has those of [`Values`] when the type
/// has them ([`InputsKnown`]), and those of `any` otherwise ([`InputsAny`]).
pub struct Inputs<T>(PhantomData<T>);

impl<T> Inputs<T> {
    #[allow(clippy::new_without_default)]
    pub fn new() -> Self {
        Inputs(PhantomData)
    }
}

pub trait InputsKnown<T> {
    fn strategy(&self) -> BoxedStrategy<T>;
}

impl<T: Values> InputsKnown<T> for Inputs<T> {
    fn strategy(&self) -> BoxedStrategy<T> {
        T::values()
    }
}

pub trait InputsAny<T: Arbitrary> {
    fn strategy(&self) -> T::Strategy;
}

impl<T: Arbitrary> InputsAny<T> for &Inputs<T> {
    fn strategy(&self) -> T::Strategy {
        any::<T>()
    }
}

#[cfg(test)]
mod tests {
    use super::*;
    use proptest::strategy::ValueTree;
    use proptest::test_runner::{Config, RngSeed, TestRunner};

    fn draw<T: Values>(n: usize) -> Vec<T> {
        let mut runner = TestRunner::new(Config {
            rng_seed: RngSeed::Fixed(1),
            failure_persistence: None,
            ..Config::default()
        });
        let strategy = T::values();
        let mut next = || strategy.new_tree(&mut runner).unwrap().current();
        (0..n).map(|_| next()).collect()
    }

    #[test]
    fn the_boundaries_of_the_integers() {
        macro_rules! check {
            ($($t:ty: $($x:expr),*;)*) => {$(
                let drawn = draw::<$t>(200);
                for x in [<$t>::MIN, <$t>::MAX, 0, 1 $(, $x)*] {
                    assert!(drawn.contains(&x), "{x}: {}", stringify!($t));
                }
            )*};
        }
        check! {
            u8: 2, 254; u16: 2; u32: 2; u64: 2; u128: 2; usize: 2;
            i8: -1; i16: -1; i32: -1; i64: -1; i128: -1; isize: -1;
        }
        let drawn = draw::<u64>(2000);
        for x in [(1 << 53) - 1, (1 << 53) + 1, 1 << 63, 63, 64, 65] {
            assert!(drawn.contains(&x), "{x}");
        }
    }

    #[test]
    fn equal_arguments_and_elements() {
        assert!(draw::<(u64, u64)>(200).iter().any(|(a, b)| a == b));
        assert!(draw::<(i32, i32)>(200).contains(&(i32::MIN, -1)));
        let lists = draw::<Vec<u64>>(200);
        assert!(lists.contains(&Vec::new()));
        let equal = |v: &&Vec<u64>| v.len() > 3 && v.iter().all(|x| *x == v[0]);
        assert!(lists.iter().any(|v| equal(&v)));
        assert!(draw::<[u32; 2]>(200).iter().any(|[a, b]| a == b));
        assert!(draw::<Option<u8>>(200).contains(&None));
    }
}
