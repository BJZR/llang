#ifndef LLANG_ELF_H
#define LLANG_ELF_H

#include <stddef.h>
#include <stdint.h>

int write_executable(const char *path, const uint8_t *text, size_t textlen,
                     const uint8_t *rodata, size_t rodatalen, uint64_t text_off,
                     uint64_t rodata_off, uint64_t entry_off);

#endif
