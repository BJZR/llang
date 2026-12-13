struct Point {
    x: i64;
    y: i64;
}

struct Line {
    a: Point;
    b: Point;
    tag: u8;
}

fn main() -> i64 {
    let ok = 0;

    let p: Point;
    p.x = 3;
    p.y = 4;
    if p.x + p.y == 7 {
        ok = ok + 1;
    }

    let pts: [Point; 3];
    pts[1].x = 10;
    pts[1].y = 20;
    if pts[1].x + pts[1].y == 30 {
        ok = ok + 1;
    }

    if sizeof(p) == 16 {
        ok = ok + 1;
    }
    if sizeof(pts) == 48 {
        ok = ok + 1;
    }

    let buf: [u8; 16];
    buf[0] = 65;
    buf[15] = 66;
    if buf[0] == 65 {
        if buf[15] == 66 {
            ok = ok + 1;
        }
    }

    let l: Line;
    l.a.x = 1;
    l.b.y = 2;
    l.tag = 255;
    if l.a.x + l.b.y == 3 {
        ok = ok + 1;
    }
    if l.tag == 255 {
        ok = ok + 1;
    }
    if sizeof(l) == 33 {
        ok = ok + 1;
    }

    let px = &p.x;
    *px = 9;
    if p.x == 9 {
        ok = ok + 1;
    }

    let lines: [Line; 3];
    lines[2].a.x = 5;
    lines[2].tag = 7;
    if lines[2].a.x == 5 {
        if lines[2].tag == 7 {
            ok = ok + 1;
        }
    }

    let grid: [[i64; 3]; 2];
    grid[1][2] = 42;
    if grid[1][2] == 42 {
        ok = ok + 1;
    }

    if ok == 11 {
        print("structs ok\n");
    } else {
        exit(ok);
    }
    return 0;
}
