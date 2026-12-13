#include "parser/internal.h"
#include "util/util.h"

Stmt *parse_block(P *p) {
  p_expect(p, TK_LBRACE, "se esperaba '{'");
  Stmt *head = NULL;
  Stmt *tail = NULL;
  while (p_cur(p)->kind != TK_RBRACE) {
    if (p_cur(p)->kind == TK_EOF)
      die_at(p_cur(p)->line, "bloque sin cerrar");
    Stmt *s;
    if (p_accept(p, TK_LET)) {
      s = new_stmt(S_LET);
      if (p_cur(p)->kind != TK_IDENT)
        die_at(p_cur(p)->line, "se esperaba un nombre");
      s->name = xstrndup(p_cur(p)->start, (size_t)p_cur(p)->len);
      s->nlen = p_cur(p)->len;
      p->i++;
      s->type = type_scalar(SC_I64);
      if (p_accept(p, TK_COLON))
        s->type = parse_type(p);
      if (s->type->size <= 0)
        die_at(p_cur(p)->line, "tipo void no puede ser variable");
      if (p_accept(p, TK_ASSIGN))
        s->expr = parse_expr(p);
    } else if (p_accept(p, TK_RETURN)) {
      s = new_stmt(S_RETURN);
      if (p_cur(p)->kind != TK_RBRACE && p_cur(p)->kind != TK_SEMI &&
          p_cur(p)->kind != TK_EOF)
        s->expr = parse_expr(p);
    } else if (p_accept(p, TK_IF)) {
      s = new_stmt(S_IF);
      s->expr = parse_expr(p);
      s->body = parse_block(p);
      if (p_accept(p, TK_ELSE)) {
        if (p_cur(p)->kind == TK_IF) {
          Stmt *inner = new_stmt(S_IF);
          p->i++;
          inner->expr = parse_expr(p);
          inner->body = parse_block(p);
          Stmt *holder = new_stmt(S_BLOCK);
          holder->body = inner;
          s->els = holder;
        } else {
          s->els = parse_block(p);
        }
      }
    } else if (p_accept(p, TK_WHILE)) {
      s = new_stmt(S_WHILE);
      s->expr = parse_expr(p);
      p->loops++;
      s->body = parse_block(p);
      p->loops--;
    } else if (p_accept(p, TK_BREAK)) {
      if (p->loops == 0)
        die_at(p_cur(p)->line, "break fuera de un bucle");
      s = new_stmt(S_BREAK);
    } else if (p_accept(p, TK_CONTINUE)) {
      if (p->loops == 0)
        die_at(p_cur(p)->line, "continue fuera de un bucle");
      s = new_stmt(S_CONTINUE);
    } else if (p_cur(p)->kind == TK_LBRACE) {
      s = new_stmt(S_BLOCK);
      s->body = parse_block(p);
    } else {
      s = new_stmt(S_EXPR);
      s->expr = parse_expr(p);
    }
    p_accept(p, TK_SEMI);
    if (tail)
      tail->next = s;
    else
      head = s;
    tail = s;
  }
  p_expect(p, TK_RBRACE, "se esperaba '}'");
  return head;
}
