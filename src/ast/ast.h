#ifndef LLANG_AST_H
#define LLANG_AST_H

typedef enum {
  SC_I64, SC_I32, SC_I16, SC_I8,
  SC_U64, SC_U32, SC_U16, SC_U8,
  SC_BOOL, SC_STR, SC_VOID
} ScalarKind;

typedef enum { TYK_SCALAR, TYK_ARRAY, TYK_STRUCT } TypeKind;

typedef struct Type Type;
typedef struct StructDef StructDef;

struct Type {
  TypeKind kind;
  ScalarKind scalar;
  int size;
  Type *elem;
  int count;
  StructDef *st;
};

struct StructDef {
  char *name;
  int nlen;
  char **fnames;
  Type **ftypes;
  int *foffs;
  int nfields;
  int size;
  Type type;
};

typedef enum {
  E_NUM,
  E_STR,
  E_IDENT,
  E_BIN,
  E_UNARY,
  E_CALL,
  E_ASSIGN,
  E_DEREF,
  E_ADDR,
  E_INDEX,
  E_MEMBER
} ExprKind;

typedef struct Expr Expr;
struct Expr {
  ExprKind kind;
  int op;
  long num;
  char *sval;
  int slen;
  char *name;
  int nlen;
  Expr *lhs;
  Expr *rhs;
  Expr **args;
  int nargs;
};

typedef enum {
  S_LET,
  S_RETURN,
  S_EXPR,
  S_IF,
  S_WHILE,
  S_BLOCK,
  S_BREAK,
  S_CONTINUE
} StmtKind;

typedef struct Stmt Stmt;
struct Stmt {
  StmtKind kind;
  char *name;
  int nlen;
  Type *type;
  Expr *expr;
  Stmt *body;
  Stmt *els;
  Stmt *next;
};

typedef struct {
  char *name;
  int nlen;
  char **params;
  Type **ptypes;
  int nparams;
  Type *ret;
  Stmt *body;
  int line;
} Func;

typedef struct {
  char *path;
  int line;
} Import;

typedef struct {
  Func **funcs;
  int nfuncs;
  StructDef **sdefs;
  int nsdefs;
  Import *imports;
  int nimports;
} Program;

#endif
