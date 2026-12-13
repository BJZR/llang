fn mmap_anon(n: i64) -> i64 {
  return syscall(9, 0, n, 3, 34, 0 - 1, 0);
}

fn munmap(p: i64, n: i64) -> i64 {
  return syscall(11, p, n);
}

fn mem_zero(p: i64, n: i64) -> i64 {
  let i = 0;
  while i < n {
    store8(p + i, 0);
    i = i + 1;
  }
  return 0;
}

fn mem_copy(dst: i64, src: i64, n: i64) -> i64 {
  let i = 0;
  while i < n {
    store8(dst + i, load8(src + i));
    i = i + 1;
  }
  return 0;
}
