#include "test.h"

#include "ast/ast.h"
#include "ast/types.h"
#include "lexer/lexer.h"
#include "lexer/token.h"
#include "parser/parser.h"

#include <string.h>

static Program *parse_src(const char *src) {
  int count = 0;
  Token *t = lex(src, &count);
  return parse(t, count);
}

static StructDef *find_sd(Program *p, const char *name) {
  for (int i = 0; i < p->nsdefs; i++)
    if (strcmp(p->sdefs[i]->name, name) == 0)
      return p->sdefs[i];
  return NULL;
}

static int field_off(StructDef *sd, const char *name) {
  return sd->foffs[struct_field_index(sd, name, (int)strlen(name))];
}

static const char *SRC =
    "struct Point { x: i64; y: i32; }\n"
    "struct Line { a: Point; b: Point; }\n"
    "fn main() -> i64 {\n"
    "  let p: Point;\n"
    "  let l: Line;\n"
    "  let grid: [[i64; 3]; 2];\n"
    "  p.x = 7;\n"
    "  l.b.y = p.x;\n"
    "  grid[1][2] = l.a.x;\n"
    "  return sizeof(p);\n"
    "}\n";

static void test_struct_layout(void) {
  Program *p = parse_src(SRC);
  CHECK_EQ(p->nsdefs, 2);
  CHECK_EQ(p->nfuncs, 1);

  StructDef *pt = find_sd(p, "Point");
  CHECK(pt != NULL);
  CHECK_EQ(pt->nfields, 2);
  CHECK_EQ(pt->size, 12);
  CHECK_EQ(field_off(pt, "x"), 0);
  CHECK_EQ(field_off(pt, "y"), 8);
  CHECK_EQ(pt->ftypes[0]->size, 8);
  CHECK_EQ(pt->ftypes[1]->size, 4);

  StructDef *ln = find_sd(p, "Line");
  CHECK(ln != NULL);
  CHECK_EQ(ln->size, 24);
  CHECK_EQ(field_off(ln, "a"), 0);
  CHECK_EQ(field_off(ln, "b"), 12);
}

static void test_function_and_body(void) {
  Program *p = parse_src(SRC);
  Func *main_fn = p->funcs[0];
  CHECK(strcmp(main_fn->name, "main") == 0);
  CHECK_EQ(main_fn->nparams, 0);
  CHECK_EQ(main_fn->ret->scalar, SC_I64);

  Stmt *s = main_fn->body;
  CHECK_EQ(s->kind, S_LET);
  CHECK_EQ(s->type->kind, TYK_STRUCT);
  CHECK(strcmp(s->type->st->name, "Point") == 0);

  s = s->next;
  CHECK_EQ(s->kind, S_LET);
  CHECK_EQ(s->type->size, 24);

  s = s->next;
  CHECK_EQ(s->kind, S_LET);
  CHECK_EQ(s->type->kind, TYK_ARRAY);
  CHECK_EQ(s->type->count, 2);
  CHECK_EQ(s->type->elem->kind, TYK_ARRAY);
  CHECK_EQ(s->type->elem->count, 3);
  CHECK_EQ(s->type->elem->elem->kind, TYK_SCALAR);
  CHECK_EQ(s->type->size, 48);

  s = s->next;
  CHECK_EQ(s->kind, S_EXPR);
  CHECK_EQ(s->expr->kind, E_ASSIGN);
  CHECK_EQ(s->expr->lhs->kind, E_MEMBER);
  CHECK_EQ(s->expr->lhs->nlen, 1);

  s = s->next;
  CHECK_EQ(s->expr->kind, E_ASSIGN);
  CHECK_EQ(s->expr->lhs->kind, E_MEMBER);
  CHECK_EQ(s->expr->lhs->lhs->kind, E_MEMBER);

  s = s->next;
  CHECK_EQ(s->expr->kind, E_ASSIGN);
  CHECK_EQ(s->expr->lhs->kind, E_INDEX);
  CHECK_EQ(s->expr->lhs->lhs->kind, E_INDEX);
  CHECK_EQ(s->expr->rhs->kind, E_MEMBER);

  s = s->next;
  CHECK_EQ(s->kind, S_RETURN);
  CHECK_EQ(s->expr->kind, E_CALL);
  CHECK_EQ(s->expr->nargs, 1);
  CHECK_EQ(s->expr->args[0]->kind, E_IDENT);
  CHECK(s->next == NULL);
}

static void test_default_type_and_control(void) {
  Program *p = parse_src(
      "fn f() -> i64 {\n"
      "  let z = 5;\n"
      "  if z > 3 { z = 1; } else { z = 2; }\n"
      "  while z < 10 { z = z + 1; }\n"
      "  return z;\n"
      "}\n");
  Func *f = p->funcs[0];
  Stmt *s = f->body;
  CHECK_EQ(s->kind, S_LET);
  CHECK_EQ(s->type->scalar, SC_I64);

  s = s->next;
  CHECK_EQ(s->kind, S_IF);
  CHECK(s->body != NULL);
  CHECK(s->els != NULL);

  s = s->next;
  CHECK_EQ(s->kind, S_WHILE);

  s = s->next;
  CHECK_EQ(s->kind, S_RETURN);
}

static void test_imports(void) {
  Program *p = parse_src("import \"std/io.ll\";\n"
                         "import \"std/str.ll\"\n"
                         "fn main() -> i64 { return 0; }\n");
  CHECK_EQ(p->nimports, 2);
  CHECK(strcmp(p->imports[0].path, "std/io.ll") == 0);
  CHECK_EQ(p->imports[0].line, 1);
  CHECK(strcmp(p->imports[1].path, "std/str.ll") == 0);
  CHECK_EQ(p->imports[1].line, 2);
  CHECK_EQ(p->nfuncs, 1);
}

static void test_operators_and_control(void) {
  Program *p = parse_src(
      "fn f() -> i64 {\n"
      "  let a = 1;\n"
      "  a += 2;\n"
      "  a <<= 3;\n"
      "  let b = a & 7 | 1 ^ 2;\n"
      "  let c = ~a;\n"
      "  let d = !c;\n"
      "  if a > 0 && b != 0 || a == 0 { a = a + 1; }\n"
      "  while a < 100 {\n"
      "    a = a + 1;\n"
      "    if a == 50 { break; }\n"
      "    if a == 40 { continue; }\n"
      "  }\n"
      "  return d;\n"
      "}\n");
  Func *f = p->funcs[0];
  Stmt *s = f->body;
  CHECK_EQ(s->kind, S_LET);
  s = s->next;
  CHECK_EQ(s->kind, S_EXPR);
  CHECK_EQ(s->expr->kind, E_ASSIGN);
  CHECK_EQ(s->expr->rhs->kind, E_BIN);
  CHECK_EQ(s->expr->rhs->op, TK_PLUS);
  s = s->next;
  CHECK_EQ(s->expr->kind, E_ASSIGN);
  CHECK_EQ(s->expr->rhs->op, TK_SHL);
  s = s->next;
  CHECK_EQ(s->kind, S_LET);
  CHECK_EQ(s->expr->kind, E_BIN);
  CHECK_EQ(s->expr->op, TK_BOR);
  CHECK_EQ(s->expr->lhs->op, TK_AMP);
  CHECK_EQ(s->expr->rhs->op, TK_BXOR);
  s = s->next;
  CHECK_EQ(s->expr->kind, E_UNARY);
  CHECK_EQ(s->expr->op, TK_BNOT);
  s = s->next;
  CHECK_EQ(s->expr->kind, E_UNARY);
  CHECK_EQ(s->expr->op, TK_LOGNOT);
  s = s->next;
  CHECK_EQ(s->kind, S_IF);
  CHECK_EQ(s->expr->kind, E_BIN);
  CHECK_EQ(s->expr->op, TK_OROR);
  CHECK_EQ(s->expr->lhs->op, TK_ANDAND);
  s = s->next;
  CHECK_EQ(s->kind, S_WHILE);
  Stmt *body = s->body;
  CHECK_EQ(body->kind, S_EXPR);
  body = body->next;
  CHECK_EQ(body->kind, S_IF);
  CHECK_EQ(body->body->kind, S_BREAK);
  body = body->next;
  CHECK_EQ(body->kind, S_IF);
  CHECK_EQ(body->body->kind, S_CONTINUE);
  s = s->next;
  CHECK_EQ(s->kind, S_RETURN);
}

int main(void) {
  test_struct_layout();
  test_function_and_body();
  test_default_type_and_control();
  test_imports();
  test_operators_and_control();
  return t_done("parser");
}
