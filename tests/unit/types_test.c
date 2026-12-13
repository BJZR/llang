#include "test.h"

#include "ast/types.h"

#include <string.h>

static void test_scalar_sizes(void) {
  CHECK_EQ(scalar_size(SC_I8), 1);
  CHECK_EQ(scalar_size(SC_U8), 1);
  CHECK_EQ(scalar_size(SC_BOOL), 1);
  CHECK_EQ(scalar_size(SC_I16), 2);
  CHECK_EQ(scalar_size(SC_U16), 2);
  CHECK_EQ(scalar_size(SC_I32), 4);
  CHECK_EQ(scalar_size(SC_U32), 4);
  CHECK_EQ(scalar_size(SC_I64), 8);
  CHECK_EQ(scalar_size(SC_U64), 8);
  CHECK_EQ(scalar_size(SC_STR), 8);
  CHECK_EQ(scalar_size(SC_VOID), 0);
}

static void test_scalar_types(void) {
  Type *a = type_scalar(SC_I64);
  Type *b = type_scalar(SC_I64);
  CHECK_EQ(a->kind, TYK_SCALAR);
  CHECK_EQ(a->scalar, SC_I64);
  CHECK_EQ(a->size, 8);
  CHECK(a == b);

  CHECK(type_unsigned(type_scalar(SC_U8)));
  CHECK(type_unsigned(type_scalar(SC_U16)));
  CHECK(type_unsigned(type_scalar(SC_U32)));
  CHECK(type_unsigned(type_scalar(SC_U64)));
  CHECK(type_unsigned(type_scalar(SC_BOOL)));
  CHECK(!type_unsigned(type_scalar(SC_I8)));
  CHECK(!type_unsigned(type_scalar(SC_I16)));
  CHECK(!type_unsigned(type_scalar(SC_I32)));
  CHECK(!type_unsigned(type_scalar(SC_I64)));
}

static void test_align8(void) {
  CHECK_EQ(align8(0), 0);
  CHECK_EQ(align8(1), 8);
  CHECK_EQ(align8(8), 8);
  CHECK_EQ(align8(9), 16);
  CHECK_EQ(align8(12), 16);
  CHECK_EQ(align8(33), 40);
}

static void test_struct_field_index(void) {
  StructDef d;
  char *names[] = {(char *)"x", (char *)"yy"};
  memset(&d, 0, sizeof(d));
  d.name = (char *)"P";
  d.nlen = 1;
  d.fnames = names;
  d.nfields = 2;
  d.size = 16;
  CHECK_EQ(struct_field_index(&d, "x", 1), 0);
  CHECK_EQ(struct_field_index(&d, "yy", 2), 1);
  CHECK_EQ(struct_field_index(&d, "z", 1), -1);
  CHECK_EQ(struct_field_index(&d, "y", 1), -1);
}

int main(void) {
  test_scalar_sizes();
  test_scalar_types();
  test_align8();
  test_struct_field_index();
  return t_done("types");
}
