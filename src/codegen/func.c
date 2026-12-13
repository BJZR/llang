#include "codegen/internals.h"

#include <string.h>

void gen_func(Func *f) {
  add_gfunc(f->name, text.len);
  int nparams = f->nparams;
  int param_bytes = 0;
  for (int i = 0; i < nparams; i++)
    param_bytes += align8(f->ptypes[i]->size);
  int frame = param_bytes + let_bytes(f->body);
  frame = (frame + 15) & ~15;
  if (frame < 16)
    frame = 16;

  nbinds = 0;
  gcur = f;
  emit1(0x55);
  emit1(0x48); emit1(0x89); emit1(0xE5);
  emit1(0x48); emit1(0x81); emit1(0xEC);
  emit4((uint32_t)frame);

  int used = 0;
  for (int i = 0; i < nparams; i++) {
    int alloc = align8(f->ptypes[i]->size);
    used += alloc;
    int off = -used;
    mov_rax_reg(ARGREG[i]);
    store_typed(f->ptypes[i], off);
    binds[nbinds].name = f->params[i];
    binds[nbinds].nlen = (int)strlen(f->params[i]);
    binds[nbinds].off = off;
    binds[nbinds].ty = f->ptypes[i];
    nbinds++;
  }

  cursor_bytes = used;
  for (Stmt *s = f->body; s; s = s->next)
    gen_stmt(s);

  mov_rax_imm(0);
  emit1(0xC9);
  emit1(0xC3);
  nbinds = 0;
}
