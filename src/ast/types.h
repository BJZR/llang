#ifndef LLANG_AST_TYPES_H
#define LLANG_AST_TYPES_H

#include "ast/ast.h"

int scalar_size(ScalarKind k);
Type *type_scalar(ScalarKind k);
int type_unsigned(Type *t);
int align8(int n);
int struct_field_index(StructDef *d, const char *name, int len);

#endif
