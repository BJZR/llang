fn strlen(s: i64) -> i64 {
  let n = 0;
  while load8(s + n) != 0 {
    n = n + 1;
  }
  return n;
}

fn strcmp(a: i64, b: i64) -> i64 {
  let i = 0;
  while load8(a + i) != 0 {
    if load8(a + i) != load8(b + i) {
      return load8(a + i) - load8(b + i);
    }
    i = i + 1;
  }
  if load8(b + i) != 0 {
    return 0 - load8(b + i);
  }
  return 0;
}

fn streq(a: i64, b: i64) -> i64 {
  return strcmp(a, b) == 0;
}
