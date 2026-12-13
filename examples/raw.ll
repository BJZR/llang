fn main() -> i64 {
    let msg = "raw syscall ok\n";
    syscall(1, 1, msg, 15);
    return 0;
}
