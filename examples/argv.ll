fn strlen(p: i64) -> i64 {
    let n = 0;
    while load8(p + n) != 0 {
        n = n + 1;
    }
    return n;
}

fn main(argc: i64, argv: i64) -> i64 {
    if argc < 2 {
        print("uso: prog <texto>\n");
        return 1;
    }
    let s = argv[1];
    syscall(1, 1, s, strlen(s));
    print("\n");
    return 0;
}
