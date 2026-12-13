#include "codegen/internals.h"

static void gen_cmp(int op, int unsign) {
  emit1(0x48);
  emit1(0x39);
  emit1(0xC8);
  int cc;
  switch (op) {
  case TK_EQ: cc = 0x94; break;
  case TK_NE: cc = 0x95; break;
  case TK_LT: cc = unsign ? 0x92 : 0x9C; break;
  case TK_GT: cc = unsign ? 0x97 : 0x9F; break;
  case TK_LE: cc = unsign ? 0x96 : 0x9E; break;
  case TK_GE: cc = unsign ? 0x93 : 0x9D; break;
  default: die("operador desconocido"); return;
  }
  emit1(0x0F);
  emit1(cc);
  emit1(0xC0);
  emit1(0x48);
  emit1(0x0F);
  emit1(0xB6);
  emit1(0xC0);
}

void gen_bin(Expr *e) {
  int unsign = type_unsigned(expr_type(e->lhs)) || type_unsigned(expr_type(e->rhs));
  gen_expr(e->lhs);
  emit1(0x50);
  gen_expr(e->rhs);
  emit1(0x48);
  emit1(0x89);
  emit1(0xC1);
  emit1(0x58);
  switch (e->op) {
  case TK_PLUS:
    emit1(0x48); emit1(0x01); emit1(0xC8);
    break;
  case TK_MINUS:
    emit1(0x48); emit1(0x29); emit1(0xC8);
    break;
  case TK_STAR:
    emit1(0x48); emit1(0x0F); emit1(0xAF); emit1(0xC1);
    break;
  case TK_SLASH:
    if (unsign) {
      emit1(0x31); emit1(0xD2);
      emit1(0x48); emit1(0xF7); emit1(0xF1);
    } else {
      emit1(0x48); emit1(0x99);
      emit1(0x48); emit1(0xF7); emit1(0xF9);
    }
    break;
  case TK_PERCENT:
    if (unsign) {
      emit1(0x31); emit1(0xD2);
      emit1(0x48); emit1(0xF7); emit1(0xF1);
    } else {
      emit1(0x48); emit1(0x99);
      emit1(0x48); emit1(0xF7); emit1(0xF9);
    }
    emit1(0x48); emit1(0x89); emit1(0xD0);
    break;
  default:
    gen_cmp(e->op, unsign);
    break;
  }
}
