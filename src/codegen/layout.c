#include "codegen/internals.h"

#include <stdint.h>

int let_bytes(Stmt *s) {
  int n = 0;
  for (; s; s = s->next) {
    switch (s->kind) {
    case S_LET: n += align8(s->type->size); break;
    case S_IF:
      n += let_bytes(s->body);
      if (s->els)
        n += let_bytes(s->els);
      break;
    case S_WHILE: n += let_bytes(s->body); break;
    case S_BLOCK: n += let_bytes(s->body); break;
    default: break;
    }
  }
  return n;
}
