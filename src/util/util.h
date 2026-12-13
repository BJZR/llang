#ifndef LLANG_UTIL_H
#define LLANG_UTIL_H

#include <stddef.h>
#include <stdint.h>

void *xmalloc(size_t n);
void *xrealloc(void *p, size_t n);
char *xstrndup(const char *s, size_t n);
void die(const char *msg);
void die_at(int line, const char *msg);
void util_set_source(const char *name);
char *read_file(const char *path);

typedef struct {
  uint8_t *d;
  size_t len;
  size_t cap;
} Buf;

void buf_reserve(Buf *b, size_t need);
void buf_byte(Buf *b, int x);
void buf_u32(Buf *b, uint32_t v);
void buf_u64(Buf *b, uint64_t v);
void buf_bytes(Buf *b, const void *p, size_t n);
void buf_patch_u32(Buf *b, size_t pos, uint32_t v);

#endif
