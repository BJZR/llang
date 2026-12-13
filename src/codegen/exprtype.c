#include "codegen/internals.h"

Type *expr_type(Expr *e) {
  switch (e->kind) {
  case E_NUM:
    return type_scalar(SC_I64);
  case E_STR:
    return type_scalar(SC_STR);
  case E_IDENT: {
    Bind *b = find_bind(e->name, e->nlen);
    if (!b)
      die("variable no definida");
    return b->ty;
  }
  case E_MEMBER: {
    Type *bt = expr_type(e->lhs);
    if (bt->kind != TYK_STRUCT)
      die("acceso '.' sobre un tipo que no es struct");
    int fi = struct_field_index(bt->st, e->name, e->nlen);
    if (fi < 0)
      die("campo inexistente");
    return bt->st->ftypes[fi];
  }
  case E_INDEX: {
    Type *bt = expr_type(e->lhs);
    if (bt->kind == TYK_ARRAY)
      return bt->elem;
    return type_scalar(SC_I64);
  }
  case E_DEREF:
  case E_ADDR:
    return type_scalar(SC_I64);
  case E_BIN:
    if (e->op == TK_EQ || e->op == TK_NE || e->op == TK_LT ||
        e->op == TK_GT || e->op == TK_LE || e->op == TK_GE ||
        e->op == TK_ANDAND || e->op == TK_OROR)
      return type_scalar(SC_BOOL);
    if (type_unsigned(expr_type(e->lhs)) || type_unsigned(expr_type(e->rhs)))
      return type_scalar(SC_U64);
    return type_scalar(SC_I64);
  case E_UNARY:
    if (e->op == TK_LOGNOT)
      return type_scalar(SC_BOOL);
    return expr_type(e->lhs);
  case E_ASSIGN:
    return expr_type(e->lhs);
  default:
    return type_scalar(SC_I64);
  }
}
