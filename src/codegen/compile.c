#include "codegen/codegen.h"
#include "codegen/internals.h"
#include "elf/elf.h"

#include <stdio.h>
#include <string.h>

int compile(Program *p, const char *outpath) {
  reset_state();

  int has_main = 0;
  for (int i = 0; i < p->nfuncs; i++)
    if (strcmp(p->funcs[i]->name, "main") == 0)
      has_main = 1;
  if (!has_main)
    die("falta la funcion main");

  gen_start();
  for (int i = 0; i < p->nfuncs; i++)
    gen_func(p->funcs[i]);

  uint64_t text_off = 0x1000;
  uint64_t rodata_off = (text_off + text.len + 0xFFFULL) & ~0xFFFULL;

  for (int i = 0; i < nfix; i++) {
    Fix *f = &fixes[i];
    long disp = 0;
    if (f->type == FX_JMP) {
      disp = f->target - (long)(f->pos + 4);
    } else if (f->type == FX_CALL) {
      long t = find_gfunc(f->name);
      if (t < 0) {
        fprintf(stderr, "llang: error: funcion no definida '%s'\n", f->name);
        die("enlazado fallido");
      }
      disp = t - (long)(f->pos + 4);
    } else if (f->type == FX_STR) {
      disp = (long)(rodata_off + f->roff) - (long)(text_off + f->pos + 4);
    }
    buf_patch_u32(&text, f->pos, (uint32_t)disp);
  }

  if (write_executable(outpath, text.d, text.len, rodata.d, rodata.len, text_off,
                       rodata_off, text_off) != 0)
    die("no se pudo escribir el binario");

  return 0;
}
