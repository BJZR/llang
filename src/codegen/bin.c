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

static void gen_logic(Expr *e) {
  if (e->op == TK_ANDAND) {
    gen_expr(e->lhs);
    emit1(0x48); emit1(0x85); emit1(0xC0);
    int j1 = emit_je();
    gen_expr(e->rhs);
    emit1(0x48); emit1(0x85); emit1(0xC0);
    int j2 = emit_je();
    mov_rax_imm(1);
    int jend = emit_jmp();
    size_t fl = text.len;
    fixes[j1].target = (long)fl;
    fixes[j2].target = (long)fl;
    mov_rax_imm(0);
    fixes[jend].target = (long)text.len;
  } else {
    gen_expr(e->lhs);
    emit1(0x48); emit1(0x85); emit1(0xC0);
    int j1 = emit_jne();
    gen_expr(e->rhs);
    emit1(0x48); emit1(0x85); emit1(0xC0);
    int j2 = emit_jne();
    mov_rax_imm(0);
    int jend = emit_jmp();
    size_t tl = text.len;
    fixes[j1].target = (long)tl;
    fixes[j2].target = (long)tl;
    mov_rax_imm(1);
    fixes[jend].target = (long)text.len;
  }
}

void gen_bin(Expr *e) {
  if (e->op == TK_ANDAND || e->op == TK_OROR) {
    gen_logic(e);
    return;
  }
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
  case TK_AMP:
    emit1(0x48); emit1(0x21); emit1(0xC8);
    break;
  case TK_BOR:
    emit1(0x48); emit1(0x09); emit1(0xC8);
    break;
  case TK_BXOR:
    emit1(0x48); emit1(0x31); emit1(0xC8);
    break;
  case TK_SHL:
    emit1(0x48); emit1(0xD3); emit1(0xE0);
    break;
  case TK_SHR:
    if (type_unsigned(expr_type(e->lhs))) {
      emit1(0x48); emit1(0xD3); emit1(0xE8);
    } else {
      emit1(0x48); emit1(0xD3); emit1(0xF8);
    }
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
