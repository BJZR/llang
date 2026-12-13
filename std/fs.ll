fn fs_open(path: i64, flags: i64, mode: i64) -> i64 {
  return syscall(2, path, flags, mode);
}

fn fs_open_ro(path: i64) -> i64 {
  return fs_open(path, 0, 0);
}

fn fs_create(path: i64, mode: i64) -> i64 {
  return fs_open(path, 577, mode);
}

fn fs_close(fd: i64) -> i64 {
  return syscall(3, fd);
}

fn fs_unlink(path: i64) -> i64 {
  return syscall(87, path);
}
