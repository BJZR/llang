#ifndef LLANG_TOKEN_H
#define LLANG_TOKEN_H

typedef enum {
  TK_EOF,
  TK_NUM,
  TK_STR,
  TK_IDENT,
  TK_FN,
  TK_LET,
  TK_RETURN,
  TK_IF,
  TK_ELSE,
  TK_WHILE,
  TK_STRUCT,
  TK_IMPORT,
  TK_TRUE,
  TK_FALSE,
  TK_LPAREN,
  TK_RPAREN,
  TK_LBRACE,
  TK_RBRACE,
  TK_COMMA,
  TK_SEMI,
  TK_COLON,
  TK_DOT,
  TK_ARROW,
  TK_PLUS,
  TK_MINUS,
  TK_STAR,
  TK_SLASH,
  TK_PERCENT,
  TK_ASSIGN,
  TK_EQ,
  TK_NE,
  TK_LT,
  TK_GT,
  TK_LE,
  TK_GE,
  TK_LBRACK,
  TK_RBRACK,
  TK_AMP
} TokKind;

typedef struct {
  TokKind kind;
  const char *start;
  int len;
  char *sval;
  long ival;
  int line;
} Token;

#endif
