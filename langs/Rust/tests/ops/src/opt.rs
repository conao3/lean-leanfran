#[leanfran::model]
pub fn unwrap(a: Option<u8>) -> u8 {
    a.unwrap()
}

#[leanfran::model]
pub fn unwrap_or(a: Option<u8>, b: u8) -> u8 {
    a.unwrap_or(b)
}

#[leanfran::model]
pub fn is_some_and(a: Option<u8>, k: u8) -> bool {
    a.is_some_and(|x| x / k == 1)
}

#[leanfran::model]
pub fn map(a: Option<u8>, k: u8) -> Option<u8> {
    a.map(|x| x / k)
}

#[leanfran::model]
pub fn ok_or(a: Option<u8>, e: u16) -> Result<u8, u16> {
    a.ok_or(e)
}

#[leanfran::model]
pub fn take(a: Option<u8>) -> (Option<u8>, Option<u8>) {
    let mut x = a;
    let y = x.take();
    (x, y)
}

#[leanfran::model]
pub fn question_r(a: Result<u8, u16>, b: Result<u8, u16>) -> Result<u8, u16> {
    let x = a?;
    let y = b?;
    Ok(x / y)
}

#[leanfran::model]
pub fn question_conv(a: Result<u8, u8>) -> Result<u8, u16> {
    let x = a?;
    Ok(x / 2)
}

#[leanfran::model]
pub fn r_map(a: Result<u8, u16>, k: u8) -> Result<u8, u16> {
    a.map(|x| x / k)
}

#[leanfran::model]
pub fn r_map_err(a: Result<u8, u16>, k: u16) -> Result<u8, u16> {
    a.map_err(|x| x / k)
}

#[leanfran::model]
pub fn bool_then(a: bool, k: u8) -> Option<u8> {
    a.then(|| 10 / k)
}

#[leanfran::model]
pub fn opt_if_let_mut(a: Option<u8>) -> Option<u8> {
    let mut x = a;
    if let Some(y) = &mut x {
        *y /= 2;
    }
    x
}

#[leanfran::model]
pub fn opt_nested(a: Option<Option<u8>>) -> u8 {
    match a {
        None => 0,
        Some(None) => 1,
        Some(Some(x)) => x,
    }
}

#[leanfran::model]
pub fn let_else(a: Option<u8>) -> u8 {
    let Some(x) = a else { return 7 };
    x
}
