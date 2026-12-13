#ifndef LLANG_PARSER_H
#define LLANG_PARSER_H

#include "ast/ast.h"
#include "lexer/token.h"

Program *new_program(void);
Program *parse(Token *toks, int count);
Program *parse_into(Program *prog, Token *toks, int count);
int parse_imports(Program *prog, Token *toks, int count);
void parse_decls(Program *prog, Token *toks, int count, int start);

#endif
