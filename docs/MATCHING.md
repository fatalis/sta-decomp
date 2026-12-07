# Compiler notes

What the period compilers do with this code, as far as it explains how the tree is written.
Every change is checked by the build: the ROM must stay byte-identical, so a spelling that
looks odd may be there because the plain one compiles differently. Each fact below was found
by building; the example names point at the code.

## The compilers

| code | compiler | flags |
| --- | --- | --- |
| the game (`src/game/`) | Metrowerks CodeWarrior mwccps2 3.0b52 (b38 and b50 give the same code on almost everything) | `-O4,p -str readonly` |
| `src/game/ee/` (three modules) | ee-gcc 2.96-ee-001003-1 | `-O2 -G 8 -fno-strict-aliasing` |
| `src/sce/` (Sony SDK 2.5) | ee-gcc 2.9-ee-991111-01 | `-O2 -G 0` |
| `src/sce/libc`, `libm`, `libgcc` | ee-gcc 2.96-ee-001003-1 | `-O2 -G 0 -fno-builtin` |

`tools/compile_c.sh` picks the compiler by path. `config/game_cflags.txt` lists the units that
differ:

- `-O4` without `,p`: branch targets are not padded to 8 bytes (four units).
- `mwcc=mwcps2-3.0b38-030307`: b38 emits a trapping `addi` for a switch range check whose
  lowest case is not 0, where b50/b52 emit `addiu` (nine units).
- `prime=<unit>`: mwccps2 carries state from one source file to the next within a run (the
  argument registers of the soft-double helper calls it generated). Retail compiled many files
  per run, in link order, and some units show the state the unit before them left. Such a unit
  is compiled in one run after the unit named (whose object is dropped).
- ee-gcc units with other options (`-G 0` for the memory-card module, `-fno-gcse` for one
  routine, `-fstrict-aliasing` for one).

-O4,p unrolls and schedules aggressively, and the retail linker (mwldps2) placed every object in
.text, .data, .rodata and .bss 8-aligned (`ALIGNALL(0x8)` in Metrowerks' stock linker command
file). ld 2.10 has no such directive, so `tools/mwfix.py` raises the alignment of `.rodata`
sections that hold only compiler-local literals to 8 (it also retypes `.mwcats`, which ld 2.10
cannot read).

## Layout of a CodeWarrior unit

- **`.bss` comes out in reverse.** Uninitialised definitions are emitted last, in reverse source
  order, so a unit declares its `.bss` from the highest address down (the files say "Declared
  top down").
- **Initialised objects come out in source order**, each where it is defined. A function's
  string literals come out just before its `.text`; the literals of a file-scope initialiser
  just before that object, pooled with equal literals seen earlier in the unit. Literals are
  8-aligned, 16-aligned from 16 bytes.
- **A local initialiser makes an anonymous template** in the unit's `.data`
  (`UiXform xform = { ... };`). Templates come out in the order of the functions using them,
  ahead of the unit's named objects, so a table that sits between them in retail stays a named
  object.
- **Small data.** Objects of 8 bytes or less are gp-relative (`.sdata`/`.sbss`, default
  threshold 8). Every 1- and 2-byte small-data object sits on a 4-byte boundary. Any `.bss`
  object of 16 bytes or more is 16-aligned.
- **Section hints.** Where an object's owner unit has no other object in that section, or an
  object lies where the compiler would not put it, the definition carries
  `__attribute__((section(".bss")))`, or `__attribute__((section(".sdata")))` for an object above
  the threshold that retail keeps in `.sdata` (`credits_trail_spacing`). These are the only
  section attributes left.

## Code generation facts behind kept spellings

- **`s16`/`u16` in a prototype.** A caller always converts an argument to an `s16`/`u16`
  parameter, even when the value already has that type, and an `s16` variable passed to an
  `s32` parameter is sign-extended. So shared prototypes use `s32` where callers disagree, with
  a `(s16)` cast at the call sites where retail converted, and a few callers keep a file-local
  prototype (an `s16` variable that retail passed untouched).
- **Argument conversions are evaluated first.** An argument that needs any conversion at the
  call (even `int` to `unsigned`) is loaded before the others, so parameter types are fixed by
  the order retail loads the arguments (`Snd_PlaySe` is `(u32 id, s32 volume, ...)`).
- **Casting a global changes its addressing** (`$gp`-relative versus absolute), so every
  declaration of a global agrees with its definition; there are no views by cast.
- **A colour whose bytes are indexed** (`color.b[k]`) is copied with `lwc1`/`swc1`; accessed by
  member name it is copied with `lw`/`sw`. Where retail copies with `lwc1`, the code indexes
  the bytes.
- **Struct copies:** `lq`/`sq` only when the 16-byte rows are `f32[4]`; with `Vec` members the
  copy is `lw`/`sw`. A handful of objects keep `__attribute__((aligned(16)))` where retail
  copies them with quadword moves and no type gives that, or keeps a local in a 16-byte stack
  slot; the ee-gcc modules use `aligned(8)` for records copied with `ld`/`sd`.
- **Index folding:** CodeWarrior does not fold `arr[i + 1]` into the offset; `(arr + 1)[i]` and
  `(base - K)[i]` are different spellings, kept where they are the matching one.
- **Declaration order is register order.** Saved registers go to locals in declaration order;
  stack locals are laid out in reverse declaration order. A local that is never read but keeps
  a stack slot or a register (named `pad` or `unused`) stays.
- **`volatile`** remains (about 40 uses in game code and headers) on values an interrupt or the IOP
  changes, and where removing it changes the code: a value retail reloads after a store through
  another pointer, fields read in strict source order, a local retail keeps on the stack.
- **Static inlines** reproduce code retail inlined (named `<Function>Inline`). Inlining nests
  one level deep: an inline called from an inline is emitted out of line.
- **An empty statement or block** sometimes stands where retail's instruction order needs it
  (`/* empty: keeps the retail instruction order */`).
- **`sqrtf`** inlines to `sqrt.s`. The game does no `double` arithmetic; the few float-to-double
  conversions (a `sprintf` argument) are calls to the soft-double helpers, whose argument
  registers depend on the `prime=` state above.
- **ee-gcc modules** are `-G 8`, so a scalar `extern` of an object in `.bss` may not link there;
  they reload a global pointer after every store through it (`-fno-strict-aliasing`).
- **SDK prototypes are the SDK's own** (`include/sdk/`). A wrong parameter type there changes
  the order of argument loads, so check call sites against the header.
- **Vectors and matrices are `Vec` and `Mtx`**, which `game/libvu0.h` passes to libvu0. `Vec`
  is 16-byte aligned, as `sceVu0FVECTOR` is, so a struct holding one is too; `Float4` is the
  same four floats without that alignment, for the few places retail has them 4-aligned. A
  `float[4]` stays an array only where a loop indexes it, and is cast at the libvu0 call. A
  `sceVu0FVECTOR` parameter is spilled to a 16-byte aligned stack slot, so
  `MapObj_TriggerBySwing` keeps retail's array parameters.

## Inline asm policy

Inline asm is allowed in game code for VU0 (COP2) code only, with three exceptions below. It
must be a macro defined in a header (`include/` or `src/game/`); a `.c` file uses the macro and
holds no asm itself. Each asm statement needs a VU0 instruction, with only the few helper
instructions of `tools/check_inline_asm.py` beside it. The three exceptions are an `lq`/`sq`
quadword copy in `include/game/vu0.h`, `ExitHandler()` (`sync; ei`) in
`include/game/interrupt.h` and the DMA wait (`sync`, `bc0f` loop) in `include/game/dma.h`; a
wait with a label goes in a `static inline`. Any other `sync`, `ei` or `bc0f` is refused.
`tools/compile_c.sh` runs the check on every game unit. VU0 asm in a `static inline` must not
be `volatile` or clobber `"memory"`, or scheduling and saved registers change.
