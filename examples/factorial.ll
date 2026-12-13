fn fact(n: i64) -> i64 {
    let r = 1;
    let i = 2;
    while i <= n {
        r = r * i;
        i = i + 1;
    }
    return r;
}

fn main() -> i64 {
    let x = fact(10);
    if x == 3628800 {
        print("factorial ok\n");
    } else {
        print("factorial mal\n");
        exit(1);
    }
    return 0;
}
