# The build

How `./build.sh` turns the sources into the retail image, and the facts about the retail ELF it
relies on.

## Steps

1. `tools/setup.sh` (only when `.venv` or `tools/cc/` is missing): a Python venv from
   `tools/requirements.txt`; the compilers (CodeWarrior builds, ee-gcc 2.9 and 2.96) from
   decompme's releases; wibo, which runs the Win32 CodeWarrior tools; GNU ld 2.10 with the
   R5900/DVP patches and dvp-as, built from source; objdiff-cli.
2. `tools/extract_elf.py` (only when `baserom/jp/` is missing) reads the disc image
   `baserom/sta_jp.iso` and writes `baserom/jp/SLPS_252.17` and `baserom/jp/sta.rom` (the
   ELF's load segment), checking both SHA-1s.
3. `tools/split.py` (only when `asm/` is missing) runs splat with `config/sta.jp.yaml` and the
   symbol files. Its output is not linked: it gives each C unit a target object for objdiff,
   and `config/undefined_*_auto.txt`.
4. `tools/gen_ninja.py` writes `build.ninja` and `objdiff.json` from
   `config/link_order.jp.txt` and the linker script template `config/sta.jp.ld.in`. Ninja then
   compiles every unit (`tools/compile_c.sh`), writes `build/rel_syms.ld`
   (`tools/rel_syms.py`), links with ld 2.10, writes the ROM view of the ELF and checks its
   SHA-1 against `config/sha1sums.txt` (`tools/check.py`).

After a change under `config/` or to a symbol name, rebuild from a fresh split:
`rm -rf asm build && ./build.sh`.

Other targets: `ninja build/report.json` (objdiff-cli's report over every unit; every function
matches), `ninja progress` (the summary; `tools/progress.py --write` refreshes
`docs/progress/`), `ninja shift` (below).

## Memory map (retail ELF)

`mwldps2` merged every loadable section into one unnamed PROGBITS section
(0x00100000-0x00201E80), so these boundaries come from the code and from where the library
units' sections lie.

| section | VMA | size | how it was found |
| --- | --- | --- | --- |
| .text | 0x00100000 | 0xEDE80 | the last game function ends at 0x1EDE58, nop fill to 0x1EDE80 |
| .data | 0x001EDE80 | 0xAA00 | starts with libgraph's `PsIIlibgraph2500` string |
| .rodata | 0x001F8880 | 0x9300 | in the same output range as .data; starts with libgraph's `rom0:ROMVER` |
| .sdata | 0x00201B80 | 0x300 | `_gp` - 0x7FF0, the lowest gp-relative address |
| .sbss | 0x00201E80 | 0x600 | `_fbss`, which crt0 clears from |
| .bss | 0x00202480 | 0x2BBD00 | starts with crt0's .bss; to 0x4BE180 |

`_gp` = 0x00209B70 (`.reginfo`). The libraries come first in every section, right after crt0,
and the game last:

| range | contents |
| --- | --- |
| 0x100000 | crt0 (`_start` = 0x100008) |
| 0x1003A0-0x11A000 | libgraph, libdma, libdev, libvu0, libmpeg, libipu, libkernl, libpad, libcdvd, libmc |
| 0x11C470-0x128204 | libm, libgcc, libc (newlib, members in archive order) |
| 0x128210-0x1EDE58 | the game |

| section | the game starts at | evidence |
| --- | --- | --- |
| .text | 0x128210 | the first function that saves registers with `sq` (CodeWarrior; ee-gcc uses `sd`) |
| .data | 0x1F1AF0 | the first address game code references |
| .rodata | 0x1FAAE8 | `sta_abyss.ico` |
| .bss | 0x209700 | the first address game code references |

`GAME_START` in `tools/lib_layout.py` holds these. Three runs of the game's code are ee-gcc
output, FromSoftware's own modules linked among the game objects: 0x1D3A90-0x1D7EC0 (the memory
card, pad and file wrappers), 0x1DC328-0x1DC900 (VU0 helpers) and 0x1E1E08-0x1E5E80 (GS packet
and image upload helpers). They are `src/game/ee/`.

## Linking

- `config/link_order.jp.txt` lists every unit in link order; each unit's `.text` and `.data`
  are placed in that order, and the small sections follow command-line order, which is the
  same.
- CodeWarrior gives every function its own `.text` section; ld 2.10 places them in object
  order.
- `config/sta.jp.ld.in` fixes only `.text`'s load address (0x100000); `.data`, `.sdata`,
  `.sbss` and `.bss` each start 0x80-aligned after the previous one, `_gp` is
  `ADDR(.sdata) + 0x7FF0` and `_fbss` is `ADDR(.sbss)`.
- `tools/rel_syms.py` gives ld `config/linker_syms.txt`, `config/data_aliases.txt` and splat's
  undefined symbols relative to the object they lie in (`OWNER + offset`), keeping only
  out-of-image addresses and the load address absolute. `linker_syms.txt` holds the few
  addresses code uses that no object defines; `data_aliases.txt` names words inside a data
  object.

## Shiftable image

Every pointer follows what it points at, so the image can move: a function that grows, a table
that gets longer, an object inserted. Data is C with relocated initialisers, and words that
only look like pointers (packed data, ASCII) are listed as `ignored_` numbers in
`config/symbol_addrs.txt`. `ninja shift` checks it: it links four shifted variants (0x100 and 4
at the start of `.data`, 0x40 at the start of `.bss`, 0x100 before the game's first `.text`)
and `tools/shift_check.py` checks every data word, `jal` target and `%hi/%lo` pair that names an
image address. All four variants report nothing.

## Notes

- Assembly is assembled with SCE ee-as 2.10, not ee-as 2.9: 2.9 inserts nops into R5900 short
  loops and has no option to stop.
- The build needs 32-bit glibc 2.42 or newer: with an older i386 glibc SCE ee-as 2.10 emits a
  wrong `lw` for a `lui` in two jump tables of the memory-card module (seen with Ubuntu 24.04's
  2.39). `tools/period_env.sh` preloads `tools/period_obstack.c` for the period binaries.
- The checkout path must not contain spaces (binutils' autoconf trees and `LD_PRELOAD` both
  break on them).
- The ROM view is the one non-empty PT_LOAD; the retail ELF has a second, empty PT_LOAD at the
  end of `.bss`.
- splat writes its own linker script to `build/splat.ld`, unused; ld 2.10 has no `INCLUDE`
  inside an output section, so `gen_ninja.py` expands the template itself. ld 2.10 rejects an
  empty implicit linker script, so `split.py` writes a comment into an empty
  `config/undefined_*_auto.txt`.
- The libc r5900 string routines are `.align 3` here (hand-written asm in
  `src/sce/libc/machine/r5900/`).
