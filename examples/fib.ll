fn fib(n: i64) -> i64 {
    if n < 2 {
        return n;
    }
    return fib(n - 1) + fib(n - 2);
}

fn main() -> i64 {
    let v = fib(10);
    if v == 55 {
        print("fib ok\n");
    } else {
        print("fib mal\n");
        exit(1);
    }
    return 7;
}
