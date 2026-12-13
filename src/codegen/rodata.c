#include "codegen/internals.h"

size_t add_string(const char *s, int len) {
  size_t off = rodata.len;
  buf_bytes(&rodata, s, (size_t)len);
  buf_byte(&rodata, 0);
  return off;
}

void emit_lea_rodata(size_t roff) {
  emit1(0x48);
  emit1(0x8D);
  emit1(0x05);
  size_t p = text.len;
  emit4(0);
  int f = add_fix(FX_STR, p);
  fixes[f].roff = roff;
}
