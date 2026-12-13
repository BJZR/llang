#define _XOPEN_SOURCE 700

#include "module/module.h"
#include "lexer/lexer.h"
#include "parser/parser.h"
#include "util/util.h"

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

typedef struct {
  char **paths;
  int n;
  int cap;
} Loaded;

static Loaded loaded;

void incpath_init(IncPath *ip) {
  ip->dirs = NULL;
  ip->ndirs = 0;
}

void incpath_add(IncPath *ip, const char *dir) {
  if (!dir || !*dir)
    return;
  ip->dirs = xrealloc(ip->dirs, (size_t)(ip->ndirs + 1) * sizeof(char *));
  ip->dirs[ip->ndirs++] = xstrndup(dir, strlen(dir));
}

void incpath_add_env(IncPath *ip) {
  const char *v = getenv("LLANG_PATH");
  if (!v)
    return;
  const char *s = v;
  while (*s) {
    const char *e = strchr(s, ':');
    size_t n = e ? (size_t)(e - s) : strlen(s);
    if (n > 0) {
      char *d = xstrndup(s, n);
      incpath_add(ip, d);
      free(d);
    }
    if (!e)
      break;
    s = e + 1;
  }
}

void incpath_add_exedir(IncPath *ip) {
  char buf[PATH_MAX];
  ssize_t n = readlink("/proc/self/exe", buf, sizeof(buf) - 1);
  if (n <= 0)
    return;
  buf[n] = '\0';
  char *slash = strrchr(buf, '/');
  if (!slash)
    return;
  if (slash == buf)
    slash[1] = '\0';
  else
    *slash = '\0';
  incpath_add(ip, buf);
}

static int loaded_has(const char *path) {
  for (int i = 0; i < loaded.n; i++)
    if (strcmp(loaded.paths[i], path) == 0)
      return 1;
  return 0;
}

static void loaded_add(char *path) {
  if (loaded.n == loaded.cap) {
    loaded.cap = loaded.cap ? loaded.cap * 2 : 8;
    loaded.paths = xrealloc(loaded.paths, (size_t)loaded.cap * sizeof(char *));
  }
  loaded.paths[loaded.n++] = path;
}

static char *dir_of(const char *path) {
  const char *slash = strrchr(path, '/');
  if (!slash)
    return xstrndup(".", 1);
  if (slash == path)
    return xstrndup("/", 1);
  return xstrndup(path, (size_t)(slash - path));
}

static char *join_path(const char *dir, const char *rel) {
  if (rel[0] == '/')
    return xstrndup(rel, strlen(rel));
  size_t a = strlen(dir), b = strlen(rel);
  char *p = xmalloc(a + b + 2);
  memcpy(p, dir, a);
  size_t k = a;
  if (k > 0 && p[k - 1] != '/')
    p[k++] = '/';
  memcpy(p + k, rel, b + 1);
  return p;
}

static char *try_open(const char *path) {
  if (access(path, R_OK) != 0)
    return NULL;
  return realpath(path, NULL);
}

static char *resolve(const char *from, const char *rel, IncPath *ip) {
  char *d = dir_of(from);
  char *cand = join_path(d, rel);
  free(d);
  char *found = try_open(cand);
  free(cand);
  if (found)
    return found;
  for (int i = 0; i < ip->ndirs; i++) {
    cand = join_path(ip->dirs[i], rel);
    found = try_open(cand);
    free(cand);
    if (found)
      return found;
  }
  return NULL;
}

static void load_file(Program *prog, const char *file, IncPath *ip) {
  char *real = try_open(file);
  if (!real) {
    fprintf(stderr, "llang: no se puede abrir '%s'\n", file);
    exit(1);
  }
  if (loaded_has(real)) {
    free(real);
    return;
  }
  loaded_add(real);

  char *src = read_file(real);
  if (!src) {
    fprintf(stderr, "llang: no se puede leer '%s'\n", real);
    exit(1);
  }
  util_set_source(real);

  int ntok = 0;
  Token *toks = lex(src, &ntok);
  int first = prog->nimports;
  int decl = parse_imports(prog, toks, ntok);
  int last = prog->nimports;

  for (int i = first; i < last; i++) {
    const char *rel = prog->imports[i].path;
    int line = prog->imports[i].line;
    char *res = resolve(real, rel, ip);
    if (!res) {
      fprintf(stderr, "llang: error: %s:%d: no se encuentra el modulo \"%s\"\n",
              real, line, rel);
      exit(1);
    }
    util_set_source(real);
    load_file(prog, res, ip);
    free(res);
  }

  util_set_source(real);
  parse_decls(prog, toks, ntok, decl);
}

Program *load_program(const char *entry, IncPath *ip) {
  Program *prog = new_program();
  load_file(prog, entry, ip);
  return prog;
}
