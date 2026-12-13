#ifndef LLANG_MODULE_H
#define LLANG_MODULE_H

#include "ast/ast.h"

typedef struct {
  char **dirs;
  int ndirs;
} IncPath;

void incpath_init(IncPath *ip);
void incpath_add(IncPath *ip, const char *dir);
void incpath_add_env(IncPath *ip);
void incpath_add_exedir(IncPath *ip);
Program *load_program(const char *entry, IncPath *ip);

#endif
