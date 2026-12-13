#include "util.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void *xmalloc(size_t n) {
  void *p = malloc(n ? n : 1);
  if (!p)
    die("sin memoria");
  return p;
}

void *xrealloc(void *p, size_t n) {
  void *q = realloc(p, n ? n : 1);
  if (!q)
    die("sin memoria");
  return q;
}

char *xstrndup(const char *s, size_t n) {
  char *p = xmalloc(n + 1);
  if (n)
    memcpy(p, s, n);
  p[n] = '\0';
  return p;
}

void die(const char *msg) {
  fprintf(stderr, "llang: error: %s\n", msg);
  exit(1);
}

static const char *g_source;

void util_set_source(const char *name) { g_source = name; }

void die_at(int line, const char *msg) {
  if (g_source)
    fprintf(stderr, "llang: error: %s:%d: %s\n", g_source, line, msg);
  else
    fprintf(stderr, "llang: error (linea %d): %s\n", line, msg);
  exit(1);
}

char *read_file(const char *path) {
  FILE *f = fopen(path, "rb");
  if (!f)
    return NULL;
  if (fseek(f, 0, SEEK_END) != 0) {
    fclose(f);
    die("fallo de lectura");
  }
  long n = ftell(f);
  if (n < 0) {
    fclose(f);
    die("fallo de lectura");
  }
  rewind(f);
  char *buf = xmalloc((size_t)n + 1);
  size_t got = fread(buf, 1, (size_t)n, f);
  fclose(f);
  buf[got] = '\0';
  return buf;
}

void buf_reserve(Buf *b, size_t need) {
  if (b->len + need <= b->cap)
    return;
  size_t nc = b->cap ? b->cap * 2 : 256;
  while (nc < b->len + need)
    nc *= 2;
  b->d = xrealloc(b->d, nc);
  b->cap = nc;
}

void buf_byte(Buf *b, int x) {
  buf_reserve(b, 1);
  b->d[b->len++] = (uint8_t)x;
}

void buf_u32(Buf *b, uint32_t v) {
  buf_reserve(b, 4);
  for (int i = 0; i < 4; i++)
    b->d[b->len++] = (uint8_t)((v >> (8 * i)) & 0xff);
}

void buf_u64(Buf *b, uint64_t v) {
  buf_reserve(b, 8);
  for (int i = 0; i < 8; i++)
    b->d[b->len++] = (uint8_t)((v >> (8 * i)) & 0xff);
}

void buf_bytes(Buf *b, const void *p, size_t n) {
  buf_reserve(b, n);
  if (n)
    memcpy(b->d + b->len, p, n);
  b->len += n;
}

void buf_patch_u32(Buf *b, size_t pos, uint32_t v) {
  for (int i = 0; i < 4; i++)
    b->d[pos + (size_t)i] = (uint8_t)((v >> (8 * i)) & 0xff);
}
