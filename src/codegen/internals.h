#ifndef LLANG_CODEGEN_INTERNAL_H
#define LLANG_CODEGEN_INTERNAL_H

#include "ast/ast.h"
#include "ast/types.h"
#include "lexer/token.h"
#include "util/util.h"

#include <stddef.h>
#include <stdint.h>

enum { FX_JMP = 1, FX_CALL, FX_STR };

typedef struct {
  int type;
  size_t pos;
  long target;
  const char *name;
  size_t roff;
} Fix;

typedef struct {
  const char *name;
  size_t off;
} GFunc;

typedef struct {
  const char *name;
  int nlen;
  int off;
  Type *ty;
} Bind;

#define LLANG_MAX_BINDS 1024

extern Buf text;
extern Buf rodata;
extern Fix *fixes;
extern int nfix, capfix;
extern GFunc *gfuncs;
extern int ngfuncs;
extern Bind binds[LLANG_MAX_BINDS];
extern int nbinds;
extern int cursor_bytes;
extern Func *gcur;

extern const int ARGREG[6];
extern const int SYSCALLREG[7];

void reset_state(void);
Bind *find_bind(const char *name, int len);

void emit1(int b);
void emit4(uint32_t v);
void emit8(uint64_t v);
void mov_rax_imm(long v);
void mov_rax_reg(int reg);
void pop_reg(int reg);
void add_rax_imm(int v);

int add_fix(int type, size_t pos);
void add_gfunc(const char *name, size_t off);
long find_gfunc(const char *name);

size_t add_string(const char *s, int len);
void emit_lea_rodata(size_t roff);

int emit_je(void);
int emit_jne(void);
int emit_jmp(void);

#define LLANG_MAX_LOOPS 64

typedef struct {
  size_t cont;
  int *breaks;
  int nbreaks;
} LoopCtx;

extern LoopCtx loops[LLANG_MAX_LOOPS];
extern int nloops;

void loop_push(size_t cont);
void loop_pop(void);
void loop_break(void);
void loop_continue(void);

void load_typed(Type *ty, int off);
void store_typed(Type *ty, int off);
void load_at_rax(Type *ty);
void store_at_rcx(Type *ty);
void zero_store(int off, int size);
void normalize_rax(Type *ty);

Type *expr_type(Expr *e);
void scale_rcx(int esize);
void gen_addr(Expr *e);

void gen_expr(Expr *e);
void gen_bin(Expr *e);
void gen_call(Expr *e);
void gen_block(Stmt *s);
void gen_stmt(Stmt *s);
int let_bytes(Stmt *s);
void gen_func(Func *f);
void gen_start(void);

#endif
