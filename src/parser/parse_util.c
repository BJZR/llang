#include "parser/internal.h"
#include "util/util.h"

#include <string.h>

Token *p_cur(P *p) {
  return &p->t[p->i];
}

int p_accept(P *p, TokKind k) {
  if (p_cur(p)->kind == k) {
    p->i++;
    return 1;
  }
  return 0;
}

void p_expect(P *p, TokKind k, const char *msg) {
  if (p_cur(p)->kind != k)
    die_at(p_cur(p)->line, msg);
  p->i++;
}

int p_tok_is(Token *t, const char *s) {
  int n = (int)strlen(s);
  return t->kind == TK_IDENT && t->len == n && memcmp(t->start, s, (size_t)n) == 0;
}

Expr *new_expr(ExprKind k) {
  Expr *e = xmalloc(sizeof(Expr));
  memset(e, 0, sizeof(*e));
  e->kind = k;
  return e;
}

Stmt *new_stmt(StmtKind k) {
  Stmt *s = xmalloc(sizeof(Stmt));
  memset(s, 0, sizeof(*s));
  s->kind = k;
  return s;
}
