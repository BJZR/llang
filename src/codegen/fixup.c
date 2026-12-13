#include "codegen/internals.h"

#include <string.h>

int add_fix(int type, size_t pos) {
  if (nfix == capfix) {
    capfix = capfix ? capfix * 2 : 32;
    fixes = xrealloc(fixes, (size_t)capfix * sizeof(Fix));
  }
  Fix *f = &fixes[nfix];
  memset(f, 0, sizeof(*f));
  f->type = type;
  f->pos = pos;
  return nfix++;
}

void add_gfunc(const char *name, size_t off) {
  gfuncs = xrealloc(gfuncs, (size_t)(ngfuncs + 1) * sizeof(GFunc));
  gfuncs[ngfuncs].name = name;
  gfuncs[ngfuncs].off = off;
  ngfuncs++;
}

long find_gfunc(const char *name) {
  for (int i = 0; i < ngfuncs; i++)
    if (strcmp(gfuncs[i].name, name) == 0)
      return (long)gfuncs[i].off;
  return -1;
}
