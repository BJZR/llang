import "str.ll";

fn write(fd: i64, buf: i64, n: i64) -> i64 {
  return syscall(1, fd, buf, n);
}

fn read(fd: i64, buf: i64, n: i64) -> i64 {
  return syscall(0, fd, buf, n);
}

fn putc(fd: i64, c: i64) -> i64 {
  let b: [u8; 1];
  b[0] = c;
  return write(fd, &b[0], 1);
}

fn print_str(s: i64) -> i64 {
  return write(1, s, strlen(s));
}

fn println(s: i64) -> i64 {
  print_str(s);
  return write(1, "\n", 1);
}

fn print_int(n: i64) -> i64 {
  let buf: [u8; 24];
  let i = 23;
  let neg = 0;
  let v = n;
  buf[23] = 0;
  if v < 0 {
    neg = 1;
    v = 0 - v;
  }
  if v == 0 {
    i = 22;
    buf[22] = 48;
  }
  while v > 0 {
    i = i - 1;
    buf[i] = 48 + v % 10;
    v = v / 10;
  }
  if neg == 1 {
    i = i - 1;
    buf[i] = 45;
  }
  return write(1, &buf[i], 23 - i);
}
