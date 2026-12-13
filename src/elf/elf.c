#include "elf.h"
#include "util/util.h"

#include <fcntl.h>
#include <string.h>
#include <unistd.h>

typedef struct {
  unsigned char e_ident[16];
  uint16_t e_type;
  uint16_t e_machine;
  uint32_t e_version;
  uint64_t e_entry;
  uint64_t e_phoff;
  uint64_t e_shoff;
  uint32_t e_flags;
  uint16_t e_ehsize;
  uint16_t e_phentsize;
  uint16_t e_phnum;
  uint16_t e_shentsize;
  uint16_t e_shnum;
  uint16_t e_shstrndx;
} __attribute__((packed)) Ehdr;

typedef struct {
  uint32_t p_type;
  uint32_t p_flags;
  uint64_t p_offset;
  uint64_t p_vaddr;
  uint64_t p_paddr;
  uint64_t p_filesz;
  uint64_t p_memsz;
  uint64_t p_align;
} __attribute__((packed)) Phdr;

#define ELF_BASE 0x400000ULL
#define PT_LOAD 1u
#define PF_X 1u
#define PF_W 2u
#define PF_R 4u

static int write_all(int fd, const void *p, size_t n) {
  const uint8_t *b = p;
  while (n) {
    ssize_t w = write(fd, b, n);
    if (w <= 0)
      return -1;
    b += w;
    n -= (size_t)w;
  }
  return 0;
}

static int pad_to(int fd, uint64_t target, uint64_t *cur) {
  static const uint8_t zeros[4096];
  while (*cur < target) {
    uint64_t chunk = target - *cur;
    if (chunk > sizeof(zeros))
      chunk = sizeof(zeros);
    if (write_all(fd, zeros, (size_t)chunk) != 0)
      return -1;
    *cur += chunk;
  }
  return 0;
}

int write_executable(const char *path, const uint8_t *text, size_t textlen,
                     const uint8_t *rodata, size_t rodatalen, uint64_t text_off,
                     uint64_t rodata_off, uint64_t entry_off) {
  Ehdr h;
  memset(&h, 0, sizeof(h));
  h.e_ident[0] = 0x7f;
  h.e_ident[1] = 'E';
  h.e_ident[2] = 'L';
  h.e_ident[3] = 'F';
  h.e_ident[4] = 2;
  h.e_ident[5] = 1;
  h.e_ident[6] = 1;
  h.e_type = 2;
  h.e_machine = 62;
  h.e_version = 1;
  h.e_entry = ELF_BASE + entry_off;
  h.e_phoff = sizeof(Ehdr);
  h.e_ehsize = sizeof(Ehdr);
  h.e_phentsize = sizeof(Phdr);
  h.e_phnum = (uint16_t)(rodatalen ? 2 : 1);

  Phdr ph[2];
  memset(ph, 0, sizeof(ph));
  ph[0].p_type = PT_LOAD;
  ph[0].p_flags = PF_R | PF_X;
  ph[0].p_offset = 0;
  ph[0].p_vaddr = ELF_BASE;
  ph[0].p_paddr = ELF_BASE;
  ph[0].p_filesz = text_off + textlen;
  ph[0].p_memsz = text_off + textlen;
  ph[0].p_align = 0x1000;
  if (rodatalen) {
    ph[1].p_type = PT_LOAD;
    ph[1].p_flags = PF_R;
    ph[1].p_offset = rodata_off;
    ph[1].p_vaddr = ELF_BASE + rodata_off;
    ph[1].p_paddr = ELF_BASE + rodata_off;
    ph[1].p_filesz = rodatalen;
    ph[1].p_memsz = rodatalen;
    ph[1].p_align = 0x1000;
  }

  int fd = open(path, O_CREAT | O_TRUNC | O_WRONLY, 0755);
  if (fd < 0)
    return -1;

  uint64_t cur = 0;
  if (write_all(fd, &h, sizeof(h)) != 0)
    goto fail;
  cur += sizeof(h);
  size_t phbytes = (size_t)h.e_phnum * sizeof(Phdr);
  if (write_all(fd, ph, phbytes) != 0)
    goto fail;
  cur += phbytes;
  if (pad_to(fd, text_off, &cur) != 0)
    goto fail;
  if (write_all(fd, text, textlen) != 0)
    goto fail;
  cur += textlen;
  if (rodatalen) {
    if (pad_to(fd, rodata_off, &cur) != 0)
      goto fail;
    if (write_all(fd, rodata, rodatalen) != 0)
      goto fail;
    cur += rodatalen;
  }
  if (close(fd) != 0)
    return -1;
  return 0;

fail:
  close(fd);
  return -1;
}
