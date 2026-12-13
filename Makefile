CC ?= cc
CFLAGS ?= -std=c99 -O2 -Wall -Wextra -pedantic
CPPFLAGS += -Isrc

SRC := $(shell find src -name '*.c')
OBJ := $(SRC:.c=.o)
CORE := $(filter-out src/main.o,$(OBJ))
HDR := $(shell find src -name '*.h')

UNIT_NAMES := types lexer parser
UNIT_BINS := $(addprefix tests/unit/bin/,$(addsuffix _test,$(UNIT_NAMES)))

all: llang

llang: $(OBJ)
	$(CC) $(CFLAGS) -o $@ $(OBJ)

$(OBJ): $(HDR)

%.o: %.c
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

tests/unit/bin:
	mkdir -p $@

tests/unit/bin/%_test: tests/unit/%_test.c $(CORE) | tests/unit/bin
	$(CC) $(CPPFLAGS) $(CFLAGS) -o $@ $< $(CORE)

unit: $(UNIT_BINS)
	@for t in $(UNIT_BINS); do echo "== $$t"; ./$$t || exit 1; done

test: llang unit
	./tests/run.sh

clean:
	rm -rf $(OBJ) llang a.out tests/unit/bin

.PHONY: all test unit clean
