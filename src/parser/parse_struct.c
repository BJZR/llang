#include "parser/internal.h"
#include "util/util.h"

#include <stdio.h>
#include <string.h>

StructDef *find_struct(P *p, Token *t) {
  for (int i = p->prog->nsdefs - 1; i >= 0; i--) {
    StructDef *d = p->prog->sdefs[i];
    if (d->nlen == t->len && memcmp(d->name, t->start, (size_t)t->len) == 0)
      return d;
  }
  return NULL;
}

void parse_struct(P *p) {
  if (p_cur(p)->kind != TK_IDENT)
    die_at(p_cur(p)->line, "se esperaba el nombre del struct");
  int line = p_cur(p)->line;
  StructDef *d = xmalloc(sizeof(StructDef));
  memset(d, 0, sizeof(*d));
  d->name = xstrndup(p_cur(p)->start, (size_t)p_cur(p)->len);
  d->nlen = p_cur(p)->len;
  d->type.kind = TYK_STRUCT;
  d->type.st = d;
  for (int i = 0; i < p->prog->nsdefs; i++) {
    StructDef *o = p->prog->sdefs[i];
    if (o->nlen == d->nlen && memcmp(o->name, d->name, (size_t)d->nlen) == 0) {
      char msg[256];
      snprintf(msg, sizeof msg, "el struct '%.*s' ya esta definido", d->nlen,
               d->name);
      die_at(line, msg);
    }
  }
  p->i++;
  p_expect(p, TK_LBRACE, "se esperaba '{'");
  while (p_cur(p)->kind != TK_RBRACE) {
    if (p_cur(p)->kind == TK_EOF)
      die_at(p_cur(p)->line, "struct sin cerrar");
    if (p_cur(p)->kind != TK_IDENT)
      die_at(p_cur(p)->line, "se esperaba el nombre del campo");
    char *fn = xstrndup(p_cur(p)->start, (size_t)p_cur(p)->len);
    int fnlen = p_cur(p)->len;
    p->i++;
    p_expect(p, TK_COLON, "se esperaba ':'");
    Type *ft = parse_type(p);
    p_expect(p, TK_SEMI, "se esperaba ';' tras el campo");
    for (int i = 0; i < d->nfields; i++)
      if ((int)strlen(d->fnames[i]) == fnlen &&
          memcmp(d->fnames[i], fn, (size_t)fnlen) == 0)
        die_at(p_cur(p)->line, "campo duplicado");
    if (ft->kind == TYK_STRUCT && ft->st == d)
      die_at(p_cur(p)->line, "struct recursivo por valor");
    int idx = d->nfields;
    d->fnames = xrealloc(d->fnames, (size_t)(idx + 1) * sizeof(char *));
    d->ftypes = xrealloc(d->ftypes, (size_t)(idx + 1) * sizeof(Type *));
    d->foffs = xrealloc(d->foffs, (size_t)(idx + 1) * sizeof(int));
    d->fnames[idx] = fn;
    d->ftypes[idx] = ft;
    d->foffs[idx] = d->size;
    d->size += ft->size;
    d->nfields = idx + 1;
  }
  p_expect(p, TK_RBRACE, "se esperaba '}'");
  d->type.size = d->size;
  p->prog->sdefs = xrealloc(p->prog->sdefs,
                            (size_t)(p->prog->nsdefs + 1) * sizeof(StructDef *));
  p->prog->sdefs[p->prog->nsdefs++] = d;
}
