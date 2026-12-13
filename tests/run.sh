#!/bin/sh
set -u
ROOT=$(cd "$(dirname "$0")/.." && pwd)
TMP=$(mktemp -d)
trap 'rm -rf "$TMP"' EXIT

fail() {
  echo "FALLO: $1"
  exit 1
}

compile() {
  "$ROOT/llang" "$1" -o "$2" || fail "compilar $1"
}

compile "$ROOT/examples/hello.ll" "$TMP/hello"
out=$("$TMP/hello")
rc=$?
[ "$out" = "Hola Linux" ] || fail "salida hello: '$out'"
[ "$rc" = 0 ] || fail "exit hello: $rc"

compile "$ROOT/examples/factorial.ll" "$TMP/fact"
out=$("$TMP/fact")
rc=$?
[ "$out" = "factorial ok" ] || fail "salida factorial: '$out'"
[ "$rc" = 0 ] || fail "exit factorial: $rc"

compile "$ROOT/examples/fib.ll" "$TMP/fib"
out=$("$TMP/fib")
rc=$?
[ "$out" = "fib ok" ] || fail "salida fib: '$out'"
[ "$rc" = 7 ] || fail "exit fib: $rc"

compile "$ROOT/examples/raw.ll" "$TMP/raw"
out=$("$TMP/raw")
rc=$?
[ "$out" = "raw syscall ok" ] || fail "salida raw: '$out'"
[ "$rc" = 0 ] || fail "exit raw: $rc"

compile "$ROOT/examples/ptr.ll" "$TMP/ptr"
out=$("$TMP/ptr")
rc=$?
[ "$out" = "ptr ok" ] || fail "salida ptr: '$out'"
[ "$rc" = 0 ] || fail "exit ptr: $rc"

compile "$ROOT/examples/mem.ll" "$TMP/mem"
out=$("$TMP/mem")
rc=$?
[ "$out" = "mem ok" ] || fail "salida mem: '$out'"
[ "$rc" = 0 ] || fail "exit mem: $rc"

compile "$ROOT/examples/bytes.ll" "$TMP/bytes"
out=$("$TMP/bytes")
rc=$?
[ "$out" = "bytes ok" ] || fail "salida bytes: '$out'"
[ "$rc" = 0 ] || fail "exit bytes: $rc"

compile "$ROOT/examples/argv.ll" "$TMP/argv"
out=$("$TMP/argv" hola mundo)
rc=$?
[ "$out" = "hola" ] || fail "salida argv: '$out'"
[ "$rc" = 0 ] || fail "exit argv: $rc"
out=$("$TMP/argv")
rc=$?
[ "$out" = "uso: prog <texto>" ] || fail "salida argv uso: '$out'"
[ "$rc" = 1 ] || fail "exit argv uso: $rc"

compile "$ROOT/examples/types.ll" "$TMP/types"
out=$("$TMP/types")
rc=$?
[ "$out" = "types ok" ] || fail "salida types: '$out' (rc=$rc)"
[ "$rc" = 0 ] || fail "exit types: $rc"

compile "$ROOT/examples/structs.ll" "$TMP/structs"
out=$("$TMP/structs")
rc=$?
[ "$out" = "structs ok" ] || fail "salida structs: '$out' (rc=$rc)"
[ "$rc" = 0 ] || fail "exit structs: $rc"

compile "$ROOT/examples/modules.ll" "$TMP/modules"
out=$("$TMP/modules")
rc=$?
[ "$out" = "modulos ok" ] || fail "salida modules: '$out' (rc=$rc)"
[ "$rc" = 0 ] || fail "exit modules: $rc"

compile "$ROOT/examples/ops.ll" "$TMP/ops"
out=$("$TMP/ops")
rc=$?
[ "$out" = "ops ok" ] || fail "salida ops: '$out' (rc=$rc)"
[ "$rc" = 0 ] || fail "exit ops: $rc"

compile "$ROOT/examples/loops.ll" "$TMP/loops"
out=$("$TMP/loops")
rc=$?
[ "$out" = "loops ok" ] || fail "salida loops: '$out' (rc=$rc)"
[ "$rc" = 0 ] || fail "exit loops: $rc"

printf 'import "no_existe.ll";\nfn main() -> i64 { return 0; }\n' > "$TMP/bad.ll"
if "$ROOT/llang" "$TMP/bad.ll" -o "$TMP/bad" 2>/dev/null; then
  fail "import inexistente aceptado"
fi

echo "todos los tests OK"
