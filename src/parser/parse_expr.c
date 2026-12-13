#include "parser/internal.h"
#include "util/util.h"

static Expr *parse_cmp(P *p);

static Expr *parse_primary(P *p) {
  Token *t = p_cur(p);
  if (t->kind == TK_NUM) {
    p->i++;
    Expr *e = new_expr(E_NUM);
    e->num = t->ival;
    return e;
  }
  if (t->kind == TK_STR) {
    p->i++;
    Expr *e = new_expr(E_STR);
    e->sval = t->sval;
    e->slen = t->len;
    return e;
  }
  if (t->kind == TK_TRUE || t->kind == TK_FALSE) {
    p->i++;
    Expr *e = new_expr(E_NUM);
    e->num = (t->kind == TK_TRUE) ? 1 : 0;
    return e;
  }
  if (t->kind == TK_IDENT) {
    p->i++;
    char *name = xstrndup(t->start, (size_t)t->len);
    if (p_accept(p, TK_LPAREN)) {
      Expr *e = new_expr(E_CALL);
      e->name = name;
      e->nlen = t->len;
      Expr **args = NULL;
      int n = 0;
      if (p_cur(p)->kind != TK_RPAREN) {
        for (;;) {
          Expr *a = parse_expr(p);
          args = xrealloc(args, (size_t)(n + 1) * sizeof(Expr *));
          args[n++] = a;
          if (!p_accept(p, TK_COMMA))
            break;
        }
      }
      p_expect(p, TK_RPAREN, "se esperaba ')'");
      e->args = args;
      e->nargs = n;
      return e;
    }
    Expr *e = new_expr(E_IDENT);
    e->name = name;
    e->nlen = t->len;
    return e;
  }
  if (p_accept(p, TK_LPAREN)) {
    Expr *e = parse_expr(p);
    p_expect(p, TK_RPAREN, "se esperaba ')'");
    return e;
  }
  die_at(t->line, "expresion invalida");
  return NULL;
}

static Expr *parse_postfix(P *p) {
  Expr *e = parse_primary(p);
  for (;;) {
    if (p_accept(p, TK_LBRACK)) {
      Expr *idx = parse_expr(p);
      p_expect(p, TK_RBRACK, "se esperaba ']'");
      Expr *n = new_expr(E_INDEX);
      n->lhs = e;
      n->rhs = idx;
      e = n;
    } else if (p_accept(p, TK_DOT)) {
      if (p_cur(p)->kind != TK_IDENT)
        die_at(p_cur(p)->line, "se esperaba el nombre del campo");
      Expr *n = new_expr(E_MEMBER);
      n->lhs = e;
      n->name = xstrndup(p_cur(p)->start, (size_t)p_cur(p)->len);
      n->nlen = p_cur(p)->len;
      p->i++;
      e = n;
    } else {
      break;
    }
  }
  return e;
}

static Expr *parse_unary(P *p) {
  if (p_cur(p)->kind == TK_MINUS || p_cur(p)->kind == TK_BNOT ||
      p_cur(p)->kind == TK_LOGNOT) {
    int op = p_cur(p)->kind;
    p->i++;
    Expr *e = new_expr(E_UNARY);
    e->op = op;
    e->lhs = parse_unary(p);
    return e;
  }
  if (p_cur(p)->kind == TK_STAR) {
    p->i++;
    Expr *e = new_expr(E_DEREF);
    e->lhs = parse_unary(p);
    return e;
  }
  if (p_cur(p)->kind == TK_AMP) {
    p->i++;
    Expr *e = new_expr(E_ADDR);
    e->lhs = parse_unary(p);
    return e;
  }
  return parse_postfix(p);
}

static Expr *parse_mul(P *p) {
  Expr *e = parse_unary(p);
  while (p_cur(p)->kind == TK_STAR || p_cur(p)->kind == TK_SLASH ||
         p_cur(p)->kind == TK_PERCENT) {
    int op = p_cur(p)->kind;
    p->i++;
    Expr *b = new_expr(E_BIN);
    b->op = op;
    b->lhs = e;
    b->rhs = parse_unary(p);
    e = b;
  }
  return e;
}

static Expr *parse_add(P *p) {
  Expr *e = parse_mul(p);
  while (p_cur(p)->kind == TK_PLUS || p_cur(p)->kind == TK_MINUS) {
    int op = p_cur(p)->kind;
    p->i++;
    Expr *b = new_expr(E_BIN);
    b->op = op;
    b->lhs = e;
    b->rhs = parse_mul(p);
    e = b;
  }
  return e;
}

static Expr *parse_shift(P *p) {
  Expr *e = parse_add(p);
  while (p_cur(p)->kind == TK_SHL || p_cur(p)->kind == TK_SHR) {
    int op = p_cur(p)->kind;
    p->i++;
    Expr *b = new_expr(E_BIN);
    b->op = op;
    b->lhs = e;
    b->rhs = parse_add(p);
    e = b;
  }
  return e;
}

static Expr *parse_bitand(P *p) {
  Expr *e = parse_cmp(p);
  while (p_cur(p)->kind == TK_AMP) {
    p->i++;
    Expr *b = new_expr(E_BIN);
    b->op = TK_AMP;
    b->lhs = e;
    b->rhs = parse_cmp(p);
    e = b;
  }
  return e;
}

static Expr *parse_bitxor(P *p) {
  Expr *e = parse_bitand(p);
  while (p_cur(p)->kind == TK_BXOR) {
    p->i++;
    Expr *b = new_expr(E_BIN);
    b->op = TK_BXOR;
    b->lhs = e;
    b->rhs = parse_bitand(p);
    e = b;
  }
  return e;
}

static Expr *parse_bitor(P *p) {
  Expr *e = parse_bitxor(p);
  while (p_cur(p)->kind == TK_BOR) {
    p->i++;
    Expr *b = new_expr(E_BIN);
    b->op = TK_BOR;
    b->lhs = e;
    b->rhs = parse_bitxor(p);
    e = b;
  }
  return e;
}

static Expr *parse_land(P *p) {
  Expr *e = parse_bitor(p);
  while (p_cur(p)->kind == TK_ANDAND) {
    p->i++;
    Expr *b = new_expr(E_BIN);
    b->op = TK_ANDAND;
    b->lhs = e;
    b->rhs = parse_bitor(p);
    e = b;
  }
  return e;
}

static Expr *parse_lor(P *p) {
  Expr *e = parse_land(p);
  while (p_cur(p)->kind == TK_OROR) {
    p->i++;
    Expr *b = new_expr(E_BIN);
    b->op = TK_OROR;
    b->lhs = e;
    b->rhs = parse_land(p);
    e = b;
  }
  return e;
}

static Expr *parse_cmp(P *p) {
  Expr *e = parse_shift(p);
  while (p_cur(p)->kind == TK_EQ || p_cur(p)->kind == TK_NE ||
         p_cur(p)->kind == TK_LT || p_cur(p)->kind == TK_GT ||
         p_cur(p)->kind == TK_LE || p_cur(p)->kind == TK_GE) {
    int op = p_cur(p)->kind;
    p->i++;
    Expr *b = new_expr(E_BIN);
    b->op = op;
    b->lhs = e;
    b->rhs = parse_shift(p);
    e = b;
  }
  return e;
}

static int compound_op(TokKind k) {
  switch (k) {
  case TK_PLUS_ASSIGN: return TK_PLUS;
  case TK_MINUS_ASSIGN: return TK_MINUS;
  case TK_STAR_ASSIGN: return TK_STAR;
  case TK_SLASH_ASSIGN: return TK_SLASH;
  case TK_PERCENT_ASSIGN: return TK_PERCENT;
  case TK_AMP_ASSIGN: return TK_AMP;
  case TK_BOR_ASSIGN: return TK_BOR;
  case TK_BXOR_ASSIGN: return TK_BXOR;
  case TK_SHL_ASSIGN: return TK_SHL;
  case TK_SHR_ASSIGN: return TK_SHR;
  default: return 0;
  }
}

Expr *parse_expr(P *p) {
  Expr *e = parse_lor(p);
  if (p_cur(p)->kind == TK_ASSIGN) {
    p->i++;
    Expr *b = new_expr(E_ASSIGN);
    b->lhs = e;
    b->rhs = parse_expr(p);
    return b;
  }
  int op = compound_op(p_cur(p)->kind);
  if (op) {
    p->i++;
    Expr *b = new_expr(E_BIN);
    b->op = op;
    b->lhs = e;
    b->rhs = parse_expr(p);
    Expr *a = new_expr(E_ASSIGN);
    a->lhs = e;
    a->rhs = b;
    return a;
  }
  return e;
}
