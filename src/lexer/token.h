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
  TK_BREAK,
  TK_CONTINUE,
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
  TK_AMP,
  TK_BOR,
  TK_BXOR,
  TK_BNOT,
  TK_LOGNOT,
  TK_ANDAND,
  TK_OROR,
  TK_SHL,
  TK_SHR,
  TK_PLUS_ASSIGN,
  TK_MINUS_ASSIGN,
  TK_STAR_ASSIGN,
  TK_SLASH_ASSIGN,
  TK_PERCENT_ASSIGN,
  TK_AMP_ASSIGN,
  TK_BOR_ASSIGN,
  TK_BXOR_ASSIGN,
  TK_SHL_ASSIGN,
  TK_SHR_ASSIGN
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
