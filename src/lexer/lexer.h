#ifndef LLANG_LEXER_H
#define LLANG_LEXER_H

#include "token.h"

Token *lex(const char *src, int *out_count);

#endif
