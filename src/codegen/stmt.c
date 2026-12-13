#include "codegen/internals.h"

void gen_block(Stmt *s) {
  for (; s; s = s->next)
    gen_stmt(s);
}

void gen_stmt(Stmt *s) {
  switch (s->kind) {
  case S_LET: {
    int sz = s->type->size;
    if (sz <= 0)
      die("tipo void no puede ser variable");
    int alloc = align8(sz);
    cursor_bytes += alloc;
    int off = -cursor_bytes;
    if (s->expr) {
      if (s->type->kind != TYK_SCALAR)
        die("inicializador para valor compuesto no soportado");
      gen_expr(s->expr);
      store_typed(s->type, off);
    } else if (s->type->kind == TYK_SCALAR) {
      mov_rax_imm(0);
      store_typed(s->type, off);
    } else {
      zero_store(off, sz);
    }
    binds[nbinds].name = s->name;
    binds[nbinds].nlen = s->nlen;
    binds[nbinds].off = off;
    binds[nbinds].ty = s->type;
    nbinds++;
    break;
  }
  case S_EXPR:
    gen_expr(s->expr);
    break;
  case S_RETURN:
    if (s->expr)
      gen_expr(s->expr);
    else
      mov_rax_imm(0);
    normalize_rax(gcur->ret);
    emit1(0xC9);
    emit1(0xC3);
    break;
  case S_IF: {
    gen_expr(s->expr);
    emit1(0x48); emit1(0x85); emit1(0xC0);
    int j = emit_je();
    int save = nbinds;
    gen_block(s->body);
    nbinds = save;
    if (s->els) {
      int jend = emit_jmp();
      fixes[j].target = (long)text.len;
      int save2 = nbinds;
      gen_block(s->els);
      nbinds = save2;
      fixes[jend].target = (long)text.len;
    } else {
      fixes[j].target = (long)text.len;
    }
    break;
  }
  case S_WHILE: {
    size_t start = text.len;
    gen_expr(s->expr);
    emit1(0x48); emit1(0x85); emit1(0xC0);
    int j = emit_je();
    loop_push(start);
    int save = nbinds;
    gen_block(s->body);
    nbinds = save;
    int jb = emit_jmp();
    fixes[jb].target = (long)start;
    loop_pop();
    fixes[j].target = (long)text.len;
    break;
  }
  case S_BLOCK: {
    int save = nbinds;
    gen_block(s->body);
    nbinds = save;
    break;
  }
  case S_BREAK:
    loop_break();
    break;
  case S_CONTINUE:
    loop_continue();
    break;
  }
}
