//! The functions that replace specs take the references to the arguments that the specs take: a
//! freed object panics in the runtime with debug assertions, and a kept one grows the heap.

use leanfran_verify_test::counter::Counter;
use leanfran_verify_test::spec::{counters, specs};
use std::alloc::{GlobalAlloc, Layout, System};
use std::sync::atomic::{AtomicIsize, Ordering};

static LIVE: AtomicIsize = AtomicIsize::new(0);

struct Counting;

unsafe impl GlobalAlloc for Counting {
    unsafe fn alloc(&self, layout: Layout) -> *mut u8 {
        LIVE.fetch_add(layout.size() as isize, Ordering::Relaxed);
        System.alloc(layout)
    }
    unsafe fn dealloc(&self, p: *mut u8, layout: Layout) {
        LIVE.fetch_sub(layout.size() as isize, Ordering::Relaxed);
        System.dealloc(p, layout)
    }
}

#[global_allocator]
static ALLOCATOR: Counting = Counting;

#[test]
fn the_references_to_the_arguments_are_those_of_the_spec() {
    let v = vec![u64::MAX; 8];
    let c = Counter {
        count: u32::MAX,
        active: true,
    };
    let run = |times: usize| {
        for _ in 0..times {
            assert_eq!(specs::kept_twice(v.clone()).1 .1, v);
            assert_eq!(counters::reset_and_kept(c.clone()).1, c);
            assert_eq!(counters::taken_twice(c.clone()), (u32::MAX, 0));
            assert_eq!(specs::half_or_same(7), 7);
            assert_eq!(specs::limits(1).0, 100);
        }
        LIVE.load(Ordering::Relaxed)
    };
    let before = run(20_000);
    let after = run(20_000);
    assert!(after - before < 20_000, "{before} bytes, then {after}");
}
