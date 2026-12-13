#include "codegen/internals.h"

void gen_start(void) {
  emit1(0x48); emit1(0x8B); emit1(0x3C); emit1(0x24);
  emit1(0x48); emit1(0x8D); emit1(0x74); emit1(0x24); emit1(0x08);
  emit1(0x48); emit1(0x83); emit1(0xE4); emit1(0xF0);
  emit1(0xE8);
  size_t p = text.len;
  emit4(0);
  int fx = add_fix(FX_CALL, p);
  fixes[fx].name = "main";
  emit1(0x89);
  emit1(0xC7);
  emit1(0xB8);
  emit4(60);
  emit1(0x0F);
  emit1(0x05);
}
