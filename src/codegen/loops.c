#include "codegen/internals.h"

#include <stdlib.h>

LoopCtx loops[LLANG_MAX_LOOPS];
int nloops;

void loop_push(size_t cont) {
  if (nloops >= LLANG_MAX_LOOPS)
    die("demasiados bucles anidados");
  loops[nloops].cont = cont;
  loops[nloops].breaks = NULL;
  loops[nloops].nbreaks = 0;
  nloops++;
}

void loop_pop(void) {
  nloops--;
  LoopCtx *l = &loops[nloops];
  for (int i = 0; i < l->nbreaks; i++)
    fixes[l->breaks[i]].target = (long)text.len;
  free(l->breaks);
  l->breaks = NULL;
  l->nbreaks = 0;
}

void loop_break(void) {
  if (nloops == 0)
    die("break fuera de un bucle");
  int f = emit_jmp();
  LoopCtx *l = &loops[nloops - 1];
  l->breaks = xrealloc(l->breaks, (size_t)(l->nbreaks + 1) * sizeof(int));
  l->breaks[l->nbreaks++] = f;
}

void loop_continue(void) {
  if (nloops == 0)
    die("continue fuera de un bucle");
  int f = emit_jmp();
  fixes[f].target = (long)loops[nloops - 1].cont;
}
