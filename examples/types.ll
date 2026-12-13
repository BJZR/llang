fn low(v: u8) -> u8 {
    return v;
}

fn main() -> i64 {
    let ok = 0;
    let a: u8 = 300;
    if a == 44 {
        ok = ok + 1;
    }
    let b: i8 = 0 - 1;
    if b == -1 {
        ok = ok + 1;
    }
    let c: u16 = 65535;
    if c == 65535 {
        ok = ok + 1;
    }
    let d: i16 = 0 - 2;
    if d < 0 {
        ok = ok + 1;
    }
    let e: u32 = 4000000000;
    if e == 4000000000 {
        ok = ok + 1;
    }
    let f: u64 = 0 - 1;
    if f > 0 {
        ok = ok + 1;
    }
    let g: u64 = 0 - 1;
    if g % 10 == 5 {
        ok = ok + 1;
    }
    if low(300) == 44 {
        ok = ok + 1;
    }
    if ok == 8 {
        print("types ok\n");
    } else {
        exit(ok);
    }
    return 0;
}
