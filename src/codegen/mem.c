#include "codegen/internals.h"

void load_typed(Type *ty, int off) {
  uint32_t d = (uint32_t)off;
  if (ty->kind != TYK_SCALAR)
    die("carga de valor compuesto");
  switch (ty->scalar) {
  case SC_I8:
    emit1(0x48); emit1(0x0F); emit1(0xBE); emit1(0x85); emit4(d); break;
  case SC_U8:
  case SC_BOOL:
    emit1(0x0F); emit1(0xB6); emit1(0x85); emit4(d); break;
  case SC_I16:
    emit1(0x48); emit1(0x0F); emit1(0xBF); emit1(0x85); emit4(d); break;
  case SC_U16:
    emit1(0x0F); emit1(0xB7); emit1(0x85); emit4(d); break;
  case SC_I32:
    emit1(0x48); emit1(0x63); emit1(0x85); emit4(d); break;
  case SC_U32:
    emit1(0x8B); emit1(0x85); emit4(d); break;
  default:
    emit1(0x48); emit1(0x8B); emit1(0x85); emit4(d); break;
  }
}

void store_typed(Type *ty, int off) {
  uint32_t d = (uint32_t)off;
  if (ty->kind != TYK_SCALAR)
    die("asignacion de valor compuesto");
  switch (ty->scalar) {
  case SC_I8:
  case SC_U8:
  case SC_BOOL:
    emit1(0x88); emit1(0x85); emit4(d); break;
  case SC_I16:
  case SC_U16:
    emit1(0x66); emit1(0x89); emit1(0x85); emit4(d); break;
  case SC_I32:
  case SC_U32:
    emit1(0x89); emit1(0x85); emit4(d); break;
  default:
    emit1(0x48); emit1(0x89); emit1(0x85); emit4(d); break;
  }
}

void load_at_rax(Type *ty) {
  if (ty->kind != TYK_SCALAR)
    die("carga de valor compuesto");
  switch (ty->scalar) {
  case SC_I8: emit1(0x48); emit1(0x0F); emit1(0xBE); emit1(0x00); break;
  case SC_U8:
  case SC_BOOL: emit1(0x0F); emit1(0xB6); emit1(0x00); break;
  case SC_I16: emit1(0x48); emit1(0x0F); emit1(0xBF); emit1(0x00); break;
  case SC_U16: emit1(0x0F); emit1(0xB7); emit1(0x00); break;
  case SC_I32: emit1(0x48); emit1(0x63); emit1(0x00); break;
  case SC_U32: emit1(0x8B); emit1(0x00); break;
  default: emit1(0x48); emit1(0x8B); emit1(0x00); break;
  }
}

void store_at_rcx(Type *ty) {
  if (ty->kind != TYK_SCALAR)
    die("asignacion de valor compuesto");
  switch (ty->scalar) {
  case SC_I8:
  case SC_U8:
  case SC_BOOL: emit1(0x88); emit1(0x01); break;
  case SC_I16:
  case SC_U16: emit1(0x66); emit1(0x89); emit1(0x01); break;
  case SC_I32:
  case SC_U32: emit1(0x89); emit1(0x01); break;
  default: emit1(0x48); emit1(0x89); emit1(0x01); break;
  }
}

void zero_store(int off, int size) {
  int p = off;
  int rem = size;
  while (rem >= 8) {
    emit1(0x48); emit1(0xC7); emit1(0x85); emit4((uint32_t)p);
    emit4(0);
    p += 8;
    rem -= 8;
  }
  if (rem >= 4) {
    emit1(0xC7); emit1(0x85); emit4((uint32_t)p); emit4(0);
    p += 4;
    rem -= 4;
  }
  if (rem >= 2) {
    emit1(0x66); emit1(0xC7); emit1(0x85); emit4((uint32_t)p); emit1(0);
    emit1(0);
    p += 2;
    rem -= 2;
  }
  if (rem >= 1) {
    emit1(0xC6); emit1(0x85); emit4((uint32_t)p); emit1(0);
  }
}

void normalize_rax(Type *ty) {
  if (ty->kind != TYK_SCALAR)
    return;
  switch (ty->scalar) {
  case SC_I8: emit1(0x48); emit1(0x0F); emit1(0xBE); emit1(0xC0); break;
  case SC_U8:
  case SC_BOOL: emit1(0x0F); emit1(0xB6); emit1(0xC0); break;
  case SC_I16: emit1(0x48); emit1(0x0F); emit1(0xBF); emit1(0xC0); break;
  case SC_U16: emit1(0x0F); emit1(0xB7); emit1(0xC0); break;
  case SC_I32: emit1(0x48); emit1(0x63); emit1(0xC0); break;
  case SC_U32: emit1(0x89); emit1(0xC0); break;
  default: break;
  }
}
