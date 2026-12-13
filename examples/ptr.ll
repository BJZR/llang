fn main() -> i64 {
    let x = 41;
    let p = &x;
    *p = *p + 1;
    if x == 42 {
        print("ptr ok\n");
    } else {
        print("ptr mal\n");
        exit(1);
    }
    return 0;
}
