#include "codegen/codegen.h"
#include "module/module.h"
#include "parser/parser.h"
#include "util/util.h"

#include <stdio.h>
#include <string.h>

int main(int argc, char **argv) {
  const char *in = NULL;
  const char *out = "a.out";
  IncPath ip;
  incpath_init(&ip);

  for (int i = 1; i < argc; i++) {
    if (strcmp(argv[i], "-o") == 0 && i + 1 < argc) {
      out = argv[++i];
    } else if (strcmp(argv[i], "-I") == 0 && i + 1 < argc) {
      incpath_add(&ip, argv[++i]);
    } else if (strncmp(argv[i], "-I", 2) == 0 && argv[i][2] != '\0') {
      incpath_add(&ip, argv[i] + 2);
    } else if (argv[i][0] == '-' && argv[i][1] != '\0') {
      fprintf(stderr, "llang: opcion desconocida '%s'\n", argv[i]);
      return 1;
    } else if (!in) {
      in = argv[i];
    } else {
      fprintf(stderr, "llang: argumento inesperado '%s'\n", argv[i]);
      return 1;
    }
  }
  if (!in) {
    fprintf(stderr, "uso: llang <archivo.ll> [-I dir]... [-o salida]\n");
    return 1;
  }

  incpath_add_env(&ip);
  incpath_add_exedir(&ip);

  Program *prog = load_program(in, &ip);
  compile(prog, out);
  return 0;
}
