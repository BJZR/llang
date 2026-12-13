#include "codegen/internals.h"

int emit_je(void) {
  emit1(0x0F);
  emit1(0x84);
  size_t p = text.len;
  emit4(0);
  return add_fix(FX_JMP, p);
}

int emit_jne(void) {
  emit1(0x0F);
  emit1(0x85);
  size_t p = text.len;
  emit4(0);
  return add_fix(FX_JMP, p);
}

int emit_jmp(void) {
  emit1(0xE9);
  size_t p = text.len;
  emit4(0);
  return add_fix(FX_JMP, p);
}
