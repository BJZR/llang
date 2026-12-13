#include "codegen/internals.h"

const int ARGREG[6] = {7, 6, 2, 1, 8, 9};
const int SYSCALLREG[7] = {0, 7, 6, 2, 10, 8, 9};

void emit1(int b) {
  buf_byte(&text, b);
}

void emit4(uint32_t v) {
  buf_u32(&text, v);
}

void emit8(uint64_t v) {
  buf_u64(&text, v);
}

void mov_rax_imm(long v) {
  emit1(0x48);
  emit1(0xB8);
  emit8((uint64_t)v);
}

void mov_rax_reg(int reg) {
  if (reg < 8) {
    emit1(0x48);
    emit1(0x89);
    emit1(0xC0 | (reg << 3));
  } else {
    emit1(0x4C);
    emit1(0x89);
    emit1(0xC0 | ((reg - 8) << 3));
  }
}

void pop_reg(int reg) {
  switch (reg) {
  case 0: emit1(0x58); break;
  case 7: emit1(0x5F); break;
  case 6: emit1(0x5E); break;
  case 2: emit1(0x5A); break;
  case 1: emit1(0x59); break;
  case 10: emit1(0x41); emit1(0x5A); break;
  case 8: emit1(0x41); emit1(0x58); break;
  case 9: emit1(0x41); emit1(0x59); break;
  default: die("registro de argumento no soportado");
  }
}

void add_rax_imm(int v) {
  if (v == 0)
    return;
  emit1(0x48);
  emit1(0x05);
  emit4((uint32_t)v);
}
