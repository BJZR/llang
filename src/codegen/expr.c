#include "codegen/internals.h"

void gen_expr(Expr *e) {
  switch (e->kind) {
  case E_NUM:
    mov_rax_imm(e->num);
    break;
  case E_STR: {
    size_t off = add_string(e->sval, e->slen);
    emit_lea_rodata(off);
    break;
  }
  case E_IDENT: {
    Bind *b = find_bind(e->name, e->nlen);
    if (!b)
      die("variable no definida");
    if (b->ty->kind != TYK_SCALAR)
      die("usa '&', '.' o '[]' para valores compuestos");
    load_typed(b->ty, b->off);
    break;
  }
  case E_ASSIGN: {
    Type *lt = expr_type(e->lhs);
    if (lt->kind != TYK_SCALAR)
      die("asignacion de valores compuestos no soportada");
    gen_addr(e->lhs);
    emit1(0x50);
    gen_expr(e->rhs);
    emit1(0x59);
    store_at_rcx(lt);
    break;
  }
  case E_DEREF:
    gen_addr(e);
    load_at_rax(type_scalar(SC_I64));
    break;
  case E_INDEX:
    gen_addr(e);
    load_at_rax(expr_type(e));
    break;
  case E_MEMBER:
    gen_addr(e);
    load_at_rax(expr_type(e));
    break;
  case E_ADDR:
    gen_addr(e->lhs);
    break;
  case E_UNARY:
    gen_expr(e->lhs);
    if (e->op == TK_MINUS) {
      emit1(0x48); emit1(0xF7); emit1(0xD8);
    } else if (e->op == TK_BNOT) {
      emit1(0x48); emit1(0xF7); emit1(0xD0);
    } else {
      emit1(0x48); emit1(0x85); emit1(0xC0);
      emit1(0x0F); emit1(0x94); emit1(0xC0);
      emit1(0x48); emit1(0x0F); emit1(0xB6); emit1(0xC0);
    }
    break;
  case E_BIN:
    gen_bin(e);
    break;
  case E_CALL:
    gen_call(e);
    break;
  }
}
