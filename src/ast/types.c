#include "ast/types.h"

#include <string.h>

int scalar_size(ScalarKind k) {
  switch (k) {
  case SC_I8:
  case SC_U8:
  case SC_BOOL:
    return 1;
  case SC_I16:
  case SC_U16:
    return 2;
  case SC_I32:
  case SC_U32:
    return 4;
  case SC_I64:
  case SC_U64:
  case SC_STR:
    return 8;
  default:
    return 0;
  }
}

static Type scalars[11];
static int scalars_ready;

Type *type_scalar(ScalarKind k) {
  if (!scalars_ready) {
    for (int i = 0; i < 11; i++) {
      scalars[i].kind = TYK_SCALAR;
      scalars[i].scalar = (ScalarKind)i;
      scalars[i].size = scalar_size((ScalarKind)i);
    }
    scalars_ready = 1;
  }
  return &scalars[(int)k];
}

int type_unsigned(Type *t) {
  if (!t || t->kind != TYK_SCALAR)
    return 0;
  switch (t->scalar) {
  case SC_U8:
  case SC_U16:
  case SC_U32:
  case SC_U64:
  case SC_BOOL:
  case SC_STR:
    return 1;
  default:
    return 0;
  }
}

int align8(int n) {
  return (n + 7) & ~7;
}

int struct_field_index(StructDef *d, const char *name, int len) {
  for (int i = 0; i < d->nfields; i++)
    if ((int)strlen(d->fnames[i]) == len &&
        memcmp(d->fnames[i], name, (size_t)len) == 0)
      return i;
  return -1;
}
