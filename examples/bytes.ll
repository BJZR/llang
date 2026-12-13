fn main() -> i64 {
    let b = syscall(9, 0, 4096, 3, 34, -1, 0);
    if b < 0 {
        exit(1);
    }
    store8(b, 65);
    store8(b + 1, 66);
    store8(b + 2, 0);
    let ok = 0;
    if load8(b) == 65 {
        ok = ok + 1;
    }
    if load8(b + 1) == 66 {
        ok = ok + 1;
    }
    if load8(b + 2) == 0 {
        ok = ok + 1;
    }
    store32(b, 1094861636);
    if load32(b) == 1094861636 {
        ok = ok + 1;
    }
    if ok == 4 {
        print("bytes ok\n");
    } else {
        exit(1);
    }
    return 0;
}
