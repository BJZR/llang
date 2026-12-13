#include "codegen/internals.h"

#include <string.h>

static int is_name(const char *n, int len, const char *s) {
  int m = (int)strlen(s);
  return len == m && memcmp(n, s, (size_t)m) == 0;
}

void gen_call(Expr *e) {
  if (is_name(e->name, e->nlen, "sizeof")) {
    if (e->nargs != 1)
      die("sizeof requiere 1 argumento");
    mov_rax_imm(expr_type(e->args[0])->size);
    return;
  }
  if (is_name(e->name, e->nlen, "syscall")) {
    if (e->nargs < 1 || e->nargs > 7)
      die("syscall requiere entre 1 y 7 argumentos");
    for (int i = 0; i < e->nargs; i++) {
      gen_expr(e->args[i]);
      emit1(0x50);
    }
    for (int i = e->nargs - 1; i >= 0; i--)
      pop_reg(SYSCALLREG[i]);
    emit1(0x0F);
    emit1(0x05);
    return;
  }
  if (is_name(e->name, e->nlen, "print")) {
    if (e->nargs != 1 || e->args[0]->kind != E_STR)
      die("print requiere un string literal");
    gen_expr(e->args[0]);
    emit1(0x48); emit1(0x89); emit1(0xC6);
    emit1(0x48); emit1(0xC7); emit1(0xC7); emit4(1);
    emit1(0x48); emit1(0xC7); emit1(0xC2); emit4((uint32_t)e->args[0]->slen);
    emit1(0x48); emit1(0xC7); emit1(0xC0); emit4(1);
    emit1(0x0F); emit1(0x05);
    return;
  }
  if (is_name(e->name, e->nlen, "exit")) {
    if (e->nargs != 1)
      die("exit requiere un argumento");
    gen_expr(e->args[0]);
    emit1(0x48); emit1(0x89); emit1(0xC7);
    emit1(0x48); emit1(0xC7); emit1(0xC0); emit4(60);
    emit1(0x0F); emit1(0x05);
    return;
  }
  if (is_name(e->name, e->nlen, "load8") ||
      is_name(e->name, e->nlen, "load16") ||
      is_name(e->name, e->nlen, "load32")) {
    if (e->nargs != 1)
      die("load8/load16/load32 requieren 1 argumento");
    gen_expr(e->args[0]);
    if (is_name(e->name, e->nlen, "load8")) {
      emit1(0x0F); emit1(0xB6); emit1(0x00);
    } else if (is_name(e->name, e->nlen, "load16")) {
      emit1(0x0F); emit1(0xB7); emit1(0x00);
    } else {
      emit1(0x8B); emit1(0x00);
    }
    return;
  }
  if (is_name(e->name, e->nlen, "store8") ||
      is_name(e->name, e->nlen, "store16") ||
      is_name(e->name, e->nlen, "store32")) {
    if (e->nargs != 2)
      die("store8/store16/store32 requieren 2 argumentos");
    gen_expr(e->args[0]);
    emit1(0x50);
    gen_expr(e->args[1]);
    emit1(0x59);
    if (is_name(e->name, e->nlen, "store8")) {
      emit1(0x88); emit1(0x01);
    } else if (is_name(e->name, e->nlen, "store16")) {
      emit1(0x66); emit1(0x89); emit1(0x01);
    } else {
      emit1(0x89); emit1(0x01);
    }
    return;
  }
  if (e->nargs > 6)
    die("maximo 6 argumentos por llamada");
  for (int i = 0; i < e->nargs; i++) {
    gen_expr(e->args[i]);
    emit1(0x50);
  }
  for (int i = e->nargs - 1; i >= 0; i--)
    pop_reg(ARGREG[i]);
  emit1(0xE8);
  size_t p = text.len;
  emit4(0);
  int f = add_fix(FX_CALL, p);
  fixes[f].name = e->name;
}
