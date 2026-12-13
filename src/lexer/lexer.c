#include "lexer.h"
#include "util/util.h"

#include <ctype.h>
#include <string.h>

typedef struct {
  const char *src;
  size_t len;
  size_t pos;
  int line;
} Lx;

typedef struct {
  Token *t;
  int n;
  int cap;
} Vec;

static int peek(Lx *l) {
  return l->pos < l->len ? (unsigned char)l->src[l->pos] : -1;
}

static int peek2(Lx *l) {
  return l->pos + 1 < l->len ? (unsigned char)l->src[l->pos + 1] : -1;
}

static int adv(Lx *l) {
  int c = peek(l);
  if (c == '\n')
    l->line++;
  if (c >= 0)
    l->pos++;
  return c;
}

static void push(Vec *v, Token t) {
  if (v->n == v->cap) {
    v->cap = v->cap ? v->cap * 2 : 64;
    v->t = xrealloc(v->t, (size_t)v->cap * sizeof(Token));
  }
  v->t[v->n++] = t;
}

static int is_ident_start(int c) {
  return isalpha((unsigned char)c) || c == '_';
}

static int is_ident(int c) {
  return isalnum((unsigned char)c) || c == '_';
}

static TokKind keyword(const char *s, int len) {
  struct {
    const char *w;
    TokKind k;
  } kw[] = {
      {"fn", TK_FN},         {"let", TK_LET},       {"return", TK_RETURN},
      {"if", TK_IF},         {"else", TK_ELSE},     {"while", TK_WHILE},
      {"break", TK_BREAK},   {"continue", TK_CONTINUE},
      {"struct", TK_STRUCT}, {"import", TK_IMPORT}, {"true", TK_TRUE},
      {"false", TK_FALSE},
  };
  for (size_t i = 0; i < sizeof(kw) / sizeof(kw[0]); i++) {
    int wl = (int)strlen(kw[i].w);
    if (wl == len && memcmp(kw[i].w, s, (size_t)len) == 0)
      return kw[i].k;
  }
  return TK_IDENT;
}

static char *read_string(Lx *l) {
  int c = adv(l);
  (void)c;
  Buf b = {0};
  for (;;) {
    int ch = peek(l);
    if (ch < 0)
      die_at(l->line, "string sin cerrar");
    if (ch == '"') {
      adv(l);
      break;
    }
    adv(l);
    if (ch == '\\') {
      int e = adv(l);
      switch (e) {
      case 'n': ch = '\n'; break;
      case 't': ch = '\t'; break;
      case 'r': ch = '\r'; break;
      case '0': ch = '\0'; break;
      case '\\': ch = '\\'; break;
      case '"': ch = '"'; break;
      default: die_at(l->line, "escape invalido");
      }
    }
    buf_byte(&b, ch);
  }
  buf_byte(&b, 0);
  return (char *)b.d;
}

Token *lex(const char *src, int *out_count) {
  Lx l = {src, strlen(src), 0, 1};
  Vec v = {0};
  for (;;) {
    int c = peek(&l);
    if (c < 0)
      break;
    if (c == ' ' || c == '\t' || c == '\r' || c == '\n') {
      adv(&l);
      continue;
    }
    if (c == '/' && peek2(&l) == '/') {
      while (peek(&l) >= 0 && peek(&l) != '\n')
        adv(&l);
      continue;
    }
    Token t;
    memset(&t, 0, sizeof(t));
    t.line = l.line;
    if (isdigit((unsigned char)c)) {
      long val = 0;
      size_t start = l.pos;
      while (isdigit((unsigned char)peek(&l)))
        val = val * 10 + (adv(&l) - '0');
      t.kind = TK_NUM;
      t.ival = val;
      t.start = src + start;
      t.len = (int)(l.pos - start);
      push(&v, t);
      continue;
    }
    if (c == '"') {
      t.kind = TK_STR;
      t.line = l.line;
      t.sval = read_string(&l);
      t.len = (int)strlen(t.sval);
      push(&v, t);
      continue;
    }
    if (is_ident_start(c)) {
      size_t start = l.pos;
      while (is_ident(peek(&l)))
        adv(&l);
      int len = (int)(l.pos - start);
      t.start = src + start;
      t.len = len;
      t.kind = keyword(t.start, len);
      push(&v, t);
      continue;
    }
    adv(&l);
    switch (c) {
    case '(': t.kind = TK_LPAREN; break;
    case ')': t.kind = TK_RPAREN; break;
    case '{': t.kind = TK_LBRACE; break;
    case '}': t.kind = TK_RBRACE; break;
    case '[': t.kind = TK_LBRACK; break;
    case ']': t.kind = TK_RBRACK; break;
    case '&':
      if (peek(&l) == '&') {
        adv(&l);
        t.kind = TK_ANDAND;
      } else if (peek(&l) == '=') {
        adv(&l);
        t.kind = TK_AMP_ASSIGN;
      } else {
        t.kind = TK_AMP;
      }
      break;
    case '|':
      if (peek(&l) == '|') {
        adv(&l);
        t.kind = TK_OROR;
      } else if (peek(&l) == '=') {
        adv(&l);
        t.kind = TK_BOR_ASSIGN;
      } else {
        t.kind = TK_BOR;
      }
      break;
    case '^':
      if (peek(&l) == '=') {
        adv(&l);
        t.kind = TK_BXOR_ASSIGN;
      } else {
        t.kind = TK_BXOR;
      }
      break;
    case '~': t.kind = TK_BNOT; break;
    case ',': t.kind = TK_COMMA; break;
    case ';': t.kind = TK_SEMI; break;
    case ':': t.kind = TK_COLON; break;
    case '.': t.kind = TK_DOT; break;
    case '+':
      if (peek(&l) == '=') {
        adv(&l);
        t.kind = TK_PLUS_ASSIGN;
      } else {
        t.kind = TK_PLUS;
      }
      break;
    case '*':
      if (peek(&l) == '=') {
        adv(&l);
        t.kind = TK_STAR_ASSIGN;
      } else {
        t.kind = TK_STAR;
      }
      break;
    case '/':
      if (peek(&l) == '=') {
        adv(&l);
        t.kind = TK_SLASH_ASSIGN;
      } else {
        t.kind = TK_SLASH;
      }
      break;
    case '%':
      if (peek(&l) == '=') {
        adv(&l);
        t.kind = TK_PERCENT_ASSIGN;
      } else {
        t.kind = TK_PERCENT;
      }
      break;
    case '-':
      if (peek(&l) == '>') {
        adv(&l);
        t.kind = TK_ARROW;
      } else if (peek(&l) == '=') {
        adv(&l);
        t.kind = TK_MINUS_ASSIGN;
      } else {
        t.kind = TK_MINUS;
      }
      break;
    case '=':
      if (peek(&l) == '=') {
        adv(&l);
        t.kind = TK_EQ;
      } else {
        t.kind = TK_ASSIGN;
      }
      break;
    case '!':
      if (peek(&l) == '=') {
        adv(&l);
        t.kind = TK_NE;
      } else {
        t.kind = TK_LOGNOT;
      }
      break;
    case '<':
      if (peek(&l) == '<') {
        adv(&l);
        if (peek(&l) == '=') {
          adv(&l);
          t.kind = TK_SHL_ASSIGN;
        } else {
          t.kind = TK_SHL;
        }
      } else if (peek(&l) == '=') {
        adv(&l);
        t.kind = TK_LE;
      } else {
        t.kind = TK_LT;
      }
      break;
    case '>':
      if (peek(&l) == '>') {
        adv(&l);
        if (peek(&l) == '=') {
          adv(&l);
          t.kind = TK_SHR_ASSIGN;
        } else {
          t.kind = TK_SHR;
        }
      } else if (peek(&l) == '=') {
        adv(&l);
        t.kind = TK_GE;
      } else {
        t.kind = TK_GT;
      }
      break;
    default:
      die_at(l.line, "caracter inesperado");
    }
    push(&v, t);
  }
  Token eof;
  memset(&eof, 0, sizeof(eof));
  eof.kind = TK_EOF;
  eof.line = l.line;
  push(&v, eof);
  *out_count = v.n;
  return v.t;
}
