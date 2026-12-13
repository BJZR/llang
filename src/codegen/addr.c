#include "codegen/internals.h"

void scale_rcx(int esize) {
  if (esize <= 1)
    return;
  if ((esize & (esize - 1)) == 0) {
    int sh = 0;
    while ((1 << sh) < esize)
      sh++;
    emit1(0x48); emit1(0xC1); emit1(0xE1); emit1((uint8_t)sh);
  } else {
    emit1(0x48); emit1(0x69); emit1(0xC9); emit4((uint32_t)esize);
  }
}

void gen_addr(Expr *e) {
  switch (e->kind) {
  case E_IDENT: {
    Bind *b = find_bind(e->name, e->nlen);
    if (!b)
      die("variable no definida");
    emit1(0x48); emit1(0x8D); emit1(0x85); emit4((uint32_t)b->off);
    break;
  }
  case E_DEREF:
    gen_expr(e->lhs);
    break;
  case E_INDEX: {
    Type *bt = expr_type(e->lhs);
    int raw = bt->kind != TYK_ARRAY;
    int esize = raw ? 8 : bt->elem->size;
    if (raw)
      gen_expr(e->lhs);
    else
      gen_addr(e->lhs);
    emit1(0x50);
    gen_expr(e->rhs);
    emit1(0x48); emit1(0x89); emit1(0xC1);
    scale_rcx(esize);
    emit1(0x58);
    emit1(0x48); emit1(0x01); emit1(0xC8);
    break;
  }
  case E_MEMBER: {
    Type *bt = expr_type(e->lhs);
    if (bt->kind != TYK_STRUCT)
      die("acceso '.' sobre un tipo que no es struct");
    int fi = struct_field_index(bt->st, e->name, e->nlen);
    if (fi < 0)
      die("campo inexistente");
    gen_addr(e->lhs);
    add_rax_imm(bt->st->foffs[fi]);
    break;
  }
  default:
    die("se esperaba una direccion");
  }
}
