#include "parser/internal.h"
#include "util/util.h"

#include <string.h>

Type *parse_type(P *p) {
  Token *t = p_cur(p);
  if (t->kind == TK_LBRACK) {
    p->i++;
    Type *elem = parse_type(p);
    p_expect(p, TK_SEMI, "se esperaba ';' en el tipo array");
    if (p_cur(p)->kind != TK_NUM)
      die_at(p_cur(p)->line, "se esperaba el tamano del array");
    long n = p_cur(p)->ival;
    p->i++;
    if (n <= 0)
      die_at(t->line, "tamano de array invalido");
    p_expect(p, TK_RBRACK, "se esperaba ']'");
    Type *ty = xmalloc(sizeof(Type));
    memset(ty, 0, sizeof(*ty));
    ty->kind = TYK_ARRAY;
    ty->elem = elem;
    ty->count = (int)n;
    ty->size = elem->size * (int)n;
    return ty;
  }
  if (t->kind != TK_IDENT)
    die_at(t->line, "se esperaba un tipo");
  p->i++;
  if (p_tok_is(t, "i64"))
    return type_scalar(SC_I64);
  if (p_tok_is(t, "i32"))
    return type_scalar(SC_I32);
  if (p_tok_is(t, "i16"))
    return type_scalar(SC_I16);
  if (p_tok_is(t, "i8"))
    return type_scalar(SC_I8);
  if (p_tok_is(t, "u64") || p_tok_is(t, "usize"))
    return type_scalar(SC_U64);
  if (p_tok_is(t, "u32"))
    return type_scalar(SC_U32);
  if (p_tok_is(t, "u16"))
    return type_scalar(SC_U16);
  if (p_tok_is(t, "u8"))
    return type_scalar(SC_U8);
  if (p_tok_is(t, "bool"))
    return type_scalar(SC_BOOL);
  if (p_tok_is(t, "str"))
    return type_scalar(SC_STR);
  if (p_tok_is(t, "void"))
    return type_scalar(SC_VOID);
  StructDef *d = find_struct(p, t);
  if (d)
    return &d->type;
  die_at(t->line, "tipo desconocido");
  return NULL;
}
