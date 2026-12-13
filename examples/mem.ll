fn main() -> i64 {
    let p = syscall(9, 0, 4096, 3, 34, -1, 0);
    if p < 0 {
        print("mmap fallo\n");
        exit(1);
    }
    let i = 0;
    while i < 10 {
        p[i] = i * i;
        i = i + 1;
    }
    let s = 0;
    i = 0;
    while i < 10 {
        s = s + p[i];
        i = i + 1;
    }
    if s == 285 {
        print("mem ok\n");
    } else {
        print("mem mal\n");
        exit(1);
    }
    return 0;
}
