mod external;
mod generated;

use generated::{choice, nested, report, same, shapes, shapes_area};

pub fn check(point: shapes::Point) -> bool {
    let template = shapes::Template {
        seed: shapes::AreaSeed { point },
    };
    let count = shapes_area::count(shapes::Counter { value: 4 });
    let rect: shapes_area::Rect = shapes_area::place(template.seed);
    let line = report::Line {
        label: String::new(),
        origin: rect.origin.clone(),
        size: rect,
    };
    let _ = report::total(vec![line]);
    let packet = shapes_area::packet(shapes::Status::Ready);
    let main_flag: choice::Flag = shapes_area::main_flag(choice::Flag { enabled: true });
    let external_flag: external::choice::Flag =
        report::external_flag(external::choice::Flag { enabled: true });
    let setting: external::settings::Level =
        report::setting(external::settings::Level { value: 3 });
    let into: external::deep_inner::Point = nested::into(external::deep::Point { x: 1u64.into() });
    let out: external::deep::Point = nested::out(into);
    let _ = (same::same(1u64.into()), same::twice(1u64.into()), out);
    count.value == 5
        && matches!(report::status(packet), shapes::Status::Ready)
        && report::boolean(report::ShapesPacketBool { payload: true })
        && main_flag.enabled
        && external_flag.enabled
        && setting.value == 3
        && report::grams(shapes_area::weigh(7)) == 7
        && shapes_area::shape_count(shapes::Shapes { count: 6 }) == 6
}

#[cfg(test)]
mod contract;

#[test]
fn boundaries() {
    assert_eq!(contract::finite(0), 0);
    assert_eq!(contract::finite(255), 255);
    assert!(std::panic::catch_unwind(|| contract::finite(256)).is_err());
    assert_eq!(contract::nested(Some(None)), Some(None));
    assert_eq!(
        contract::widths(255, -128, u64::MAX, i64::MIN),
        (255, (-128, (u64::MAX, i64::MIN)))
    );
}
