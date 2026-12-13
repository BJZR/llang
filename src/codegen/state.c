#include "codegen/internals.h"

#include <string.h>

Buf text;
Buf rodata;
Fix *fixes;
int nfix, capfix;
GFunc *gfuncs;
int ngfuncs;
Bind binds[LLANG_MAX_BINDS];
int nbinds;
int cursor_bytes;
Func *gcur;

void reset_state(void) {
  text.len = text.cap = 0;
  text.d = NULL;
  rodata.len = rodata.cap = 0;
  rodata.d = NULL;
  fixes = NULL;
  nfix = capfix = 0;
  gfuncs = NULL;
  ngfuncs = 0;
  nbinds = 0;
  cursor_bytes = 0;
}

Bind *find_bind(const char *name, int len) {
  for (int i = nbinds - 1; i >= 0; i--)
    if (binds[i].nlen == len && memcmp(binds[i].name, name, (size_t)len) == 0)
      return &binds[i];
  return NULL;
}
