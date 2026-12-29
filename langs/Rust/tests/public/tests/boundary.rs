#![allow(dead_code, non_snake_case, unused_parens, clippy::all)]
use leanfran::{LeanJson, Nat};
use leanfran_public_test as p;

#[rustfmt::skip]
#[path = "../../../test-out/keyword/generated/mod.rs"]
mod generated;

#[test]
fn keyword_module() {
    let row = generated::r#type::Row { value: 1u64.into() };
    assert_eq!(generated::user::echo_row(row.clone()), row);
}

mod contract {
    include!(concat!(
        env!("CARGO_MANIFEST_DIR"),
        "/../../test-out/contract.rs"
    ));
}

#[test]
fn actions_and_bytes() {
    assert_eq!(p::increment_byte(255), 0);
    assert_eq!(p::lean::append_byte(vec![0, 255], 1).get(), vec![0, 255, 1]);
    let bytes = vec![0, 255, 128, 42];
    assert_eq!(contract::binary(bytes.clone()).unwrap(), bytes);
    assert_eq!(contract::binary(vec![]).unwrap(), vec![]);
    assert_eq!(contract::basic(Nat::from(5u64)), Nat::from(5u64));
}

#[test]
fn invariants() {
    assert_eq!(p::positive().val(), &Nat::from(1u64));
    assert_eq!(p::local::positive().get(), p::positive());
    assert!(p::Limit::bounded(7u64.into()).is_err());
    let limit = p::Limit::bounded(6u64.into()).unwrap();
    assert_eq!(p::limit(limit.clone()), limit);
    use contract::*;
    for (count, label) in [(0, "ok"), (4, "ok"), (8, "ok"), (1, "long")] {
        assert!(Ticket::new(Nat::from(count as u64), label.into()).is_err());
    }
    let t = Ticket::new(Nat::from(7u64), "abc".into()).unwrap();
    assert_eq!(checked(t.clone()), t);
    assert_eq!(local::checked(lean::checked(t.clone())).get(), t);
    assert_eq!(t.count(), &Nat::from(7u64));
    assert!(Ticket::from_json(r#"{"count":4,"label":"a"}"#).is_err());
    assert_eq!(Ticket::from_json(&t.to_json()).unwrap(), t);
    assert!(Ticket::json_schema().contains("maximum"));
    assert!(Subtype0::try_from(Nat::from(5u64)).is_err());
    let n = Subtype0::from_json("3").unwrap();
    assert_eq!(refined(n.clone()).val(), &Nat::from(3u64));
    assert_eq!(lean::refined(n).get().to_json(), "3");
}

#[test]
fn views_and_docs() {
    assert!(p::Admission::accepted(0u64.into()).is_err());
    let a = p::Admission::accepted(1u64.into()).unwrap();
    assert_eq!(a.to_json(), r#"{"accepted":{"count":1}}"#);
    assert!(matches!(
        p::admit(a).view(),
        p::AdmissionView::Accepted { .. }
    ));
    assert!(p::Admission::from_json(r#"{"accepted":{"count":0}}"#).is_err());
    assert_eq!(p::Admission::denied().unwrap().to_json(), r#""denied""#);
    assert!(p::Level::new(10).is_err());
    assert_eq!(*p::brightness(p::Level::new(9).unwrap()).brightness(), 9);
    for line in [
        "An admission decision.",
        "An approved request.",
        "Preserve a validated decision.",
        "The brightness.",
    ] {
        assert!(p::SOURCE.contains(&format!("/// {line}")));
    }
}

#[test]
fn strict_json() {
    use leanfran::runtime::json::Value;
    for bad in [
        "",
        "01",
        "1.",
        "1e+",
        "--1",
        "[1,]",
        "{}{}",
        "NaN",
        "\u{a0}0",
        "\"\n\"",
        r#""\ud800""#,
        r#""\udfff""#,
        r#"{"a":1,"\u0061":2}"#,
    ] {
        assert!(Value::parse(bad).is_err(), "{bad}");
    }
    assert_eq!(String::from_json(r#""\ud83d\ude80""#).unwrap(), "🚀");
    for depth in [128, 129] {
        let s = format!("{}0{}", "[".repeat(depth), "]".repeat(depth));
        assert_eq!(Value::parse(&s).is_ok(), depth == 128);
    }
    let big = "9".repeat(4096);
    assert_eq!(Nat::from_json(&big).unwrap().to_json(), big);
    assert!(Nat::from_json(&(big + "0")).is_err());
    for text in [r#"{"data":[0,255]}"#, r#"{"pair":[1,"abc"]}"#] {
        assert_eq!(
            p::packet(p::Packet::from_json(text).unwrap()).to_json(),
            text
        );
    }
    assert!(p::Packet::from_json(r#"{"data":[-1]}"#).is_err());
    assert!(p::Packet::from_json(r#"{"pair":[256,"abc"]}"#).is_err());
    assert!(f64::INFINITY.try_to_json().is_err());
    assert!(f64::from_json("1e999").is_err());
    let shape = p::Shape::Circle {
        radius: 3u64.into(),
    };
    assert_eq!(shape.to_json(), r#"{"circle":{"radius":3}}"#);
    assert_eq!(p::Shape::from_json(&shape.to_json()).unwrap(), shape);
    assert!(p::Shape::from_json(r#"{"circle":{"radius":3,"x":2}}"#).is_err());
    assert!(Value::parse(&p::Tree::json_schema()).is_ok());
}
