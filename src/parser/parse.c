#include "parser/parser.h"
#include "parser/internal.h"
#include "util/util.h"

#include <stdio.h>
#include <string.h>

Program *new_program(void) {
  Program *prog = xmalloc(sizeof(Program));
  memset(prog, 0, sizeof(*prog));
  return prog;
}

static void add_import(Program *prog, const char *path, int line) {
  prog->imports = xrealloc(prog->imports,
                           (size_t)(prog->nimports + 1) * sizeof(Import));
  Import *im = &prog->imports[prog->nimports++];
  im->path = xstrndup(path, strlen(path));
  im->line = line;
}

int parse_imports(Program *prog, Token *toks, int count) {
  int i = 0;
  while (i < count && toks[i].kind == TK_IMPORT) {
    int line = toks[i].line;
    i++;
    if (i >= count || toks[i].kind != TK_STR)
      die_at(toks[i - 1].line, "import requiere una ruta entre comillas");
    add_import(prog, toks[i].sval, line);
    i++;
    if (i < count && toks[i].kind == TK_SEMI)
      i++;
  }
  return i;
}

static int func_defined(Program *prog, const char *name, int len) {
  for (int i = 0; i < prog->nfuncs; i++)
    if (prog->funcs[i]->nlen == len &&
        memcmp(prog->funcs[i]->name, name, (size_t)len) == 0)
      return 1;
  return 0;
}

void parse_decls(Program *prog, Token *toks, int count, int start) {
  P p = {toks, count, start, prog, 0};
  while (p_cur(&p)->kind != TK_EOF) {
    if (p_cur(&p)->kind == TK_IMPORT)
      die_at(p_cur(&p)->line, "import debe ir al inicio del archivo");
    int line = p_cur(&p)->line;
    if (p_accept(&p, TK_STRUCT)) {
      parse_struct(&p);
      continue;
    }
    p_expect(&p, TK_FN, "se esperaba 'fn' o 'struct'");
    if (p_cur(&p)->kind != TK_IDENT)
      die_at(p_cur(&p)->line, "se esperaba el nombre de la funcion");
    if (func_defined(prog, p_cur(&p)->start, p_cur(&p)->len)) {
      char msg[256];
      snprintf(msg, sizeof msg, "la funcion '%.*s' ya esta definida",
               p_cur(&p)->len, p_cur(&p)->start);
      die_at(line, msg);
    }
    Func *f = xmalloc(sizeof(Func));
    memset(f, 0, sizeof(*f));
    f->name = xstrndup(p_cur(&p)->start, (size_t)p_cur(&p)->len);
    f->nlen = p_cur(&p)->len;
    f->line = line;
    p.i++;
    p_expect(&p, TK_LPAREN, "se esperaba '('");
    if (p_cur(&p)->kind != TK_RPAREN) {
      for (;;) {
        if (p_cur(&p)->kind != TK_IDENT)
          die_at(p_cur(&p)->line, "se esperaba un parametro");
        int idx = f->nparams;
        f->params = xrealloc(f->params, (size_t)(idx + 1) * sizeof(char *));
        f->ptypes = xrealloc(f->ptypes, (size_t)(idx + 1) * sizeof(Type *));
        f->params[idx] = xstrndup(p_cur(&p)->start, (size_t)p_cur(&p)->len);
        p.i++;
        Type *pt = type_scalar(SC_I64);
        if (p_accept(&p, TK_COLON))
          pt = parse_type(&p);
        if (pt->kind != TYK_SCALAR)
          die_at(p_cur(&p)->line,
                 "parametros compuestos no soportados; pasa la direccion");
        if (pt->size <= 0)
          die_at(p_cur(&p)->line, "parametro void invalido");
        f->ptypes[idx] = pt;
        f->nparams = idx + 1;
        if (!p_accept(&p, TK_COMMA))
          break;
      }
    }
    p_expect(&p, TK_RPAREN, "se esperaba ')'");
    f->ret = type_scalar(SC_I64);
    if (p_accept(&p, TK_ARROW))
      f->ret = parse_type(&p);
    if (f->ret->kind != TYK_SCALAR)
      die_at(p_cur(&p)->line,
             "retorno compuesto no soportado; devuelve una direccion");
    f->body = parse_block(&p);
    prog->funcs = xrealloc(prog->funcs,
                           (size_t)(prog->nfuncs + 1) * sizeof(Func *));
    prog->funcs[prog->nfuncs++] = f;
  }
}

Program *parse_into(Program *prog, Token *toks, int count) {
  if (!prog)
    prog = new_program();
  int start = parse_imports(prog, toks, count);
  parse_decls(prog, toks, count, start);
  return prog;
}

Program *parse(Token *toks, int count) { return parse_into(NULL, toks, count); }
