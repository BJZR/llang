# llang

Lenguaje de propósito general, estático y explícito, pensado para Linux.
Compila a ELF64 x86_64 estático con **syscalls directas** (sin libc).

```
fn main() -> i64 {
    print("Hola Linux\n");
    return 0;
}
```

## Decisiones de diseño

| Área | Decisión |
|------|----------|
| Implementación | C99, sin dependencias externas |
| Backend | AOT nativo a ELF64 x86_64 |
| Tipado | Estático, fuerte, explícito |
| Plataforma | Linux; runtime freestanding sobre `syscall` |
| Runtime | Cero biblioteca: solo `_start` + syscalls inline |

## Uso

```
make
./llang examples/hello.ll -o hello
./hello
./llang examples/modules.ll -o modulos
make test
```

Por defecto el binario de salida es `a.out`.

Opciones:

- `-o salida`: nombre del binario.
- `-I dir`: añade `dir` a la búsqueda de módulos (repetible, o `-Idir`).
- `LLANG_PATH`: lista de directorios separados por `:` (como `PATH`).

## Subconjunto actual

- Funciones: `fn nombre(a: i64, b: i64) -> i64 { ... }`
- Variables locales: `let x = expr;` (i64) / `let x: u8 = expr;`
- Tipos escalares con ancho real: `i8/i16/i32/i64`, `u8/u16/u32/u64` (`usize`=u64), `bool`
  - carga con signo/zero-extend, truncado al asignar, retorno normalizado
  - división/módulo y comparaciones usan signo o sin signo según el tipo
- Control: `if` / `else` (incluye `else if`), `while`; `break` / `continue` en bucles
- Compuestos: `struct Nombre { campo: Tipo; ... }` y arrays `[Tipo; N]` con tamaño en bytes
  - layout empaquetado (sin padding), `sizeof(expr)` en tiempo de compilación
  - lvalues: `s.campo`, `s.campo.sub`, `a[i]`, `a[i].campo`; `let` sin inicializador se pone a cero
- Operadores: `+ - * / %`, bitwise `& | ^ << >> ~`, lógicos `&& || !` con
  cortocircuito, comparaciones `== != < > <= >=`, negación unaria
- Asignación: `x = expr` y compuesta `+= -= *= /= %= &= |= ^= <<= >>=`
- Builtins: `print("texto")`, `exit(codigo)`, `syscall(n, a1..a6)`
- Memoria cruda: `&x` (dirección), `*p` (leer/escribir 8 bytes), `p[i]` (slot i de 8 bytes)
- Bytes: `load8/load16/load32(addr)`, `store8/16/32(addr, val)` (cargas sin signo)
- `main` puede declararse `fn main(argc: i64, argv: i64) -> i64` (vienen del kernel)
- Literales: enteros decimales, strings con escapes `\n \t \r \0 \\ \"`
- Hasta 6 argumentos por llamada, retorno en `rax` (ABI SysV simplificada)
- Recursión y llamadas entre funciones
- Módulos: `import "ruta.ll";` al inicio del archivo (ver abajo)

## Arquitectura

```
src/util/       buffers, allocación, lectura de archivos y errores
src/lexer/      tokens, strings y escapes
src/ast/        AST, tipos y layout (scalar_size, struct_field_index)
src/parser/     gramática: imports, tipos, structs, expresiones, sentencias
src/module/     cargador de módulos (realpath, dedupe, búsqueda de rutas)
src/codegen/    x86_64: emisión, memoria, direcciones, llamadas, statements
src/elf/        ELF64 estático (2 PT_LOAD: text R+X, rodata R)
src/main.c      driver CLI
std/            stdlib en llang (str, io, mem, fs)
tests/run.sh    tests e2e (compila y ejecuta examples/)
tests/unit/     tests unitarios por módulo (make unit)
```

Cada módulo expone su header público y un `internal.h` para el estado y las
funciones compartidas dentro del módulo. `make test` corre unitarios + e2e.

El binario generado tiene dos segmentos: `text` (R+X) y `rodata` (R).
El punto de entrada `_start` llama a `main` y sale con su valor de retorno.

## Sin runtime

No hay biblioteca de runtime ni allocator ni GC ni libc. El único código que
acompaña al programa es `_start` (llama a `main` y hace `exit`). Todo acceso al
kernel se emite inline:

```
fn main() -> i64 {
    let msg = "raw syscall ok\n";
    syscall(1, 1, msg, 15);   // write(2)
    return 0;
}
```

`syscall(n, a1..a6)` usa la ABI de syscalls de Linux: número en `rax` y
argumentos en `rdi, rsi, rdx, r10, r8, r9` (el cuarto va en `r10`, no `rcx`).
Devuelve el resultado en `rax`. Todo lo demás (allocator, I/O, hilos, red) se
construye llamando syscalls directo, sin capa de runtime.

## Memoria cruda

Un puntero es un `i64` con una dirección. `*p` carga/guarda 8 bytes y `p[i]`
equivale a la dirección `p + i*8`. Así se arma memoria a mano con `mmap`:

```
fn main() -> i64 {
    let p = syscall(9, 0, 4096, 3, 34, -1, 0); // mmap RW anónimo, 1 página
    if p < 0 { exit(1); }
    p[0] = 42;
    return p[0];
}
```

No hay chequeo de tipos de puntero ni bounds: es memoria cruda, bajo tu control.

## Argumentos y bytes

`_start` lee `argc`/`argv` del stack y los pasa a `main` según SysV. `argv` es un
puntero a un arreglo de punteros a strings C:

```
fn strlen(p: i64) -> i64 {
    let n = 0;
    while load8(p + n) != 0 { n = n + 1; }
    return n;
}

fn main(argc: i64, argv: i64) -> i64 {
    if argc < 2 { return 1; }
    let s = argv[1];
    syscall(1, 1, s, strlen(s)); // write(1, s, len)
    return 0;
}
```

`load8` permite recorrer bytes; `store8` escribir buffers. Sin runtime de strings.

## Tipos

Escalares con ancho real y semántica de signo:

```
let a: u8 = 300;      // se trunca a 44
let b: i8 = 0 - 1;    // -1 (sign-extend al leer)
let c: u64 = 0 - 1;   // 0xFFFF...FFFF
if c > 0 { }          // comparación SIN signo
let d = c % 10;       // módulo SIN signo = 5
```

- `let x = e;` sin anotación es `i64`; los literales también.
- La asignación trunca al ancho del destino; las cargas extienden según signo.
- Parámetros y retornos usan su tipo declarado (retorno normalizado en `rax`).
- No hay chequeos de overflow ni promociones implícitas: el ancho es tu contrato.

Structs y arrays (tamaño en tiempo de compilación, sin runtime):

```
struct Point { x: i64; y: i64; }

let p: Point;
p.x = 3;              // acceso a campo
let pts: [Point; 3];
pts[1].y = 4;         // array de structs
if sizeof(p) == 16 { }   // 16 bytes
```

- Layout **empaquetado**: sin padding; el tamaño es la suma de los campos.
- `sizeof(expr)` devuelve el tamaño del tipo de la expresión (no se evalúa).
- `let` sin inicializador rellena a cero (también structs y arrays).
- Parámetros/retornos compuestos no se pasan por valor: pasa `&x` (dirección).

## Módulos y stdlib

`import` va al inicio del archivo y comparte el espacio global de nombres
(funciones y structs). El `;` es opcional:

```
import "std/io.ll";
import "std/mem.ll"

fn main() -> i64 {
    println("hola desde la stdlib");
    let p = mmap_anon(4096);
    mem_zero(p, 16);
    munmap(p, 4096);
    return 0;
}
```

Resolución de `"ruta"`, en orden:

1. relativa al archivo que importa (permite imports entre módulos vecinos);
2. cada `-I dir`;
3. `LLANG_PATH` (separado por `:`);
4. directorio del ejecutable `llang` (así se encuentra `std/`).

Cada archivo se carga una sola vez (dedupe por `realpath`), los ciclos no se
repiten y los imports son transitivos. Definir dos funciones o structs con el
mismo nombre es error de compilación, con `archivo:línea`.

Stdlib actual (`std/`):

| Módulo | Contenido |
|--------|-----------|
| `std/str.ll` | `strlen`, `strcmp`, `streq` |
| `std/io.ll` | `write`, `read`, `putc`, `print_str`, `println`, `print_int` |
| `std/mem.ll` | `mmap_anon`, `munmap`, `mem_zero`, `mem_copy` |
| `std/fs.ll` | `fs_open`, `fs_open_ro`, `fs_create`, `fs_close`, `fs_unlink` |

## Roadmap

- [x] Punteros crudos: `&x`, `*p`, `p[i]` (load/store de 8 bytes)
- [x] Memoria con `mmap`/`munmap` vía `syscall`, acceso por bytes
- [x] `argc`/`argv` pasados por el kernel a `main`
- [x] Tipos escalares con ancho real (`u8..u64`, `bool`) y semántica con/sin signo
- [x] Structs y arrays con tamaño
- [x] Sistema de módulos e imports (`import` + `-I`/`LLANG_PATH`)
- [x] Stdlib base: `str`, `io`, `mem`, `fs`
- [x] Operadores bitwise/lógicos, `break`/`continue` y asignación compuesta
- [ ] Stdlib Linux avanzada: `env`, `epoll`, `io_uring`, signals
- [ ] Mensajes de error con posición (línea/columna)
- [ ] Auto-hospedaje (escribir llang en llang)
