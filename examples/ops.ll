fn main() -> i64 {
    let ok = 0;
    if (6 & 3) == 2 {
        ok = ok + 1;
    }
    if (6 | 3) == 7 {
        ok = ok + 1;
    }
    if (6 ^ 3) == 5 {
        ok = ok + 1;
    }
    if (1 << 4) == 16 {
        ok = ok + 1;
    }
    if (256 >> 3) == 32 {
        ok = ok + 1;
    }
    if ~0 == -1 {
        ok = ok + 1;
    }
    if !0 == 1 {
        ok = ok + 1;
    }
    if !5 == 0 {
        ok = ok + 1;
    }

    let hit = 0;
    if 0 && (hit = 1) {
        ok = ok + 100;
    }
    if hit == 0 {
        ok = ok + 1;
    }
    if 1 || (hit = 2) {
        ok = ok + 1;
    }
    if hit == 0 {
        ok = ok + 1;
    }

    let x = 1;
    x += 4;
    x *= 3;
    x -= 5;
    x /= 2;
    x %= 3;
    x <<= 4;
    x >>= 2;
    x &= 12;
    x |= 1;
    x ^= 3;
    if x == 10 {
        ok = ok + 1;
    }

    let u: u8 = 250;
    u += 10;
    if u == 4 {
        ok = ok + 1;
    }

    let s = -8 >> 1;
    if s == -4 {
        ok = ok + 1;
    }

    let m: u64 = 0 - 1;
    if (m >> 60) == 15 {
        ok = ok + 1;
    }

    if ok == 15 {
        print("ops ok\n");
    } else {
        exit(ok);
    }
    return 0;
}
