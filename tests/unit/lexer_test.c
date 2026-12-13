#include "test.h"

#include "lexer/lexer.h"
#include "lexer/token.h"

#include <string.h>

static void expect_seq(const char *src, const TokKind *ks, int n) {
  int count = 0;
  Token *t = lex(src, &count);
  CHECK_EQ(count, n + 1);
  for (int i = 0; i < n; i++)
    CHECK_EQ(t[i].kind, ks[i]);
  CHECK_EQ(t[count - 1].kind, TK_EOF);
  free(t);
}

static void test_keywords(void) {
  const TokKind ks[] = {TK_FN,    TK_IDENT,   TK_LET,      TK_RETURN,
                        TK_IF,    TK_ELSE,    TK_WHILE,    TK_BREAK,
                        TK_CONTINUE, TK_STRUCT, TK_TRUE,   TK_FALSE,
                        TK_IMPORT};
  expect_seq("fn main let return if else while break continue struct true "
             "false import",
             ks, 13);
}

static void test_numbers(void) {
  int count = 0;
  Token *t = lex("0 42 12345", &count);
  CHECK_EQ(count, 4);
  CHECK_EQ(t[0].kind, TK_NUM);
  CHECK_EQ(t[0].ival, 0);
  CHECK_EQ(t[1].ival, 42);
  CHECK_EQ(t[2].ival, 12345);
  CHECK_EQ(t[1].len, 2);
  CHECK_EQ(t[2].len, 5);
  free(t);
}

static void test_strings(void) {
  int count = 0;
  Token *t = lex("\"hi\" \"a\\nb\\t\\\\\\\"\"", &count);
  CHECK_EQ(count, 3);
  CHECK_EQ(t[0].kind, TK_STR);
  CHECK_EQ(t[0].len, 2);
  CHECK(strcmp(t[0].sval, "hi") == 0);
  CHECK_EQ(t[1].len, 6);
  CHECK(strcmp(t[1].sval, "a\nb\t\\\"") == 0);
  free(t[0].sval);
  free(t[1].sval);
  free(t);
}

static void test_operators(void) {
  const TokKind ks[] = {
      TK_LPAREN,  TK_RPAREN,  TK_LBRACE,  TK_RBRACE,
      TK_LBRACK,  TK_RBRACK,  TK_AMP,     TK_COMMA,
      TK_SEMI,    TK_COLON,   TK_DOT,     TK_ARROW,
      TK_PLUS,    TK_MINUS,   TK_STAR,    TK_SLASH,
      TK_PERCENT, TK_ASSIGN,  TK_EQ,      TK_NE,
      TK_LT,      TK_LE,      TK_GT,      TK_GE,
      TK_ANDAND,  TK_OROR,    TK_BOR,     TK_BXOR,
      TK_BNOT,    TK_LOGNOT,  TK_SHL,     TK_SHR,
      TK_PLUS_ASSIGN,  TK_MINUS_ASSIGN, TK_STAR_ASSIGN,
      TK_SLASH_ASSIGN, TK_PERCENT_ASSIGN, TK_AMP_ASSIGN,
      TK_BOR_ASSIGN,   TK_BXOR_ASSIGN,  TK_SHL_ASSIGN,
      TK_SHR_ASSIGN};
  expect_seq("(){}[]&,;:.->+-*/% = == != < <= > >= && || | ^ ~ ! << >> "
             "+= -= *= /= %= &= |= ^= <<= >>=",
             ks, 42);
}

static void test_lines_and_comments(void) {
  int count = 0;
  Token *t = lex("fn // comentario\nmain", &count);
  CHECK_EQ(count, 3);
  CHECK_EQ(t[0].line, 1);
  CHECK_EQ(t[1].line, 2);
  CHECK_EQ(t[1].kind, TK_IDENT);
  CHECK_EQ(t[1].len, 4);
  CHECK(strncmp(t[1].start, "main", 4) == 0);
  free(t);
}

int main(void) {
  test_keywords();
  test_numbers();
  test_strings();
  test_operators();
  test_lines_and_comments();
  return t_done("lexer");
}
