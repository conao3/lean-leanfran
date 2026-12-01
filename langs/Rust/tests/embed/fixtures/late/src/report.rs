//! Reports with the types of the block.

use crate::spec::counter::{self, Level::*, Report};
use crate::Counter;
use std::fmt;

#[derive(Clone, Debug, PartialEq)]
pub struct Named {
    pub name: String,
    pub report: Report,
}

impl fmt::Display for Report {
    fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result {
        write!(f, "{} left, full: {}", self.left, self.full)
    }
}

impl Named {
    pub fn new(name: &str, c: &Counter) -> Named {
        let report = counter::report(c.clone());
        println!(
            "{} {}",
            report.left.leading_zeros(),
            counter::left(c.clone())
        );
        Named {
            name: name.to_string(),
            report,
        }
    }

    pub fn left(&self) -> u32 {
        self.report.left
    }
}

pub fn level(c: &Counter) -> &'static str {
    match counter::level(c.clone()) {
        Low => "low",
        High => "high",
    }
}
