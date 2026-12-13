#ifndef LLANG_PARSER_INTERNAL_H
#define LLANG_PARSER_INTERNAL_H

#include "ast/ast.h"
#include "ast/types.h"
#include "lexer/token.h"

typedef struct {
  Token *t;
  int n;
  int i;
  Program *prog;
  int loops;
} P;

Token *p_cur(P *p);
int p_accept(P *p, TokKind k);
void p_expect(P *p, TokKind k, const char *msg);
int p_tok_is(Token *t, const char *s);
Expr *new_expr(ExprKind k);
Stmt *new_stmt(StmtKind k);

StructDef *find_struct(P *p, Token *t);
Type *parse_type(P *p);
void parse_struct(P *p);
Expr *parse_expr(P *p);
Stmt *parse_block(P *p);

#endif
