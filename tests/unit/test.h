#ifndef LLANG_TEST_H
#define LLANG_TEST_H

#include <stdio.h>
#include <stdlib.h>

static int t_pass;
static int t_fail;

#define CHECK(cond)                                                            \
  do {                                                                         \
    if (cond) {                                                                \
      t_pass++;                                                                \
    } else {                                                                   \
      t_fail++;                                                                \
      fprintf(stderr, "FALLO %s:%d: %s\n", __FILE__, __LINE__, #cond);         \
    }                                                                          \
  } while (0)

#define CHECK_EQ(a, b)                                                         \
  do {                                                                         \
    long _a = (long)(a);                                                       \
    long _b = (long)(b);                                                       \
    if (_a == _b) {                                                            \
      t_pass++;                                                                \
    } else {                                                                   \
      t_fail++;                                                                \
      fprintf(stderr, "FALLO %s:%d: %s == %s (%ld != %ld)\n", __FILE__,        \
              __LINE__, #a, #b, _a, _b);                                       \
    }                                                                          \
  } while (0)

static int t_done(const char *name) {
  printf("%s: %d ok, %d fallos\n", name, t_pass, t_fail);
  return t_fail ? 1 : 0;
}

#endif
