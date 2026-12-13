import "std/io.ll";
import "std/mem.ll";

fn main() -> i64 {
  println("modulos ok");
  if strlen("hola") != 4 {
    return 1;
  }
  if streq("abc", "abc") != 1 {
    return 2;
  }
  let p = mmap_anon(4096);
  if p < 0 {
    return 3;
  }
  mem_zero(p, 16);
  store8(p, 65);
  if load8(p) != 65 {
    return 4;
  }
  munmap(p, 4096);
  return 0;
}
