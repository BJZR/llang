fn main() -> i64 {
    let i = 0;
    let sum = 0;
    while i < 100 {
        i = i + 1;
        if i > 20 {
            break;
        }
        if i % 2 == 1 {
            continue;
        }
        sum = sum + i;
    }

    let ok = 0;
    if i == 21 {
        ok = ok + 1;
    }
    if sum == 110 {
        ok = ok + 1;
    }

    let n = 0;
    let count = 0;
    while n < 5 {
        n = n + 1;
        let j = 0;
        while j < 5 {
            j = j + 1;
            if j == 2 {
                continue;
            }
            if j == 4 {
                break;
            }
            count = count + 1;
        }
    }
    if count == 10 {
        ok = ok + 1;
    }

    let w = 0;
    while 1 {
        w = w + 1;
        if w == 3 {
            break;
        }
    }
    if w == 3 {
        ok = ok + 1;
    }

    if ok == 4 {
        print("loops ok\n");
    } else {
        exit(ok);
    }
    return 0;
}
