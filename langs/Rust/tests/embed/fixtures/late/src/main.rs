use late::report::{level, Named};
use late::Counter;

fn main() {
    let c = Counter { count: 2, max: 5 };
    let named = Named::new("c", &c);
    println!("{} {} {}", named.report, level(&c), late::room_of_spec(&c));
}
