# Matching ledger

Breakthroughs and tricks worth reusing, and functions given up on (with why).
Game functions are matched smallest first.

## Tricks

- **Function names carry a certainty.** Kept in `docs/FUNCTION_NAMES.md`
  (0 = a guess from shape and callees, 3 = clear evidence in the function),
  with the evidence and a log of changes. Until 2026-12-01 it was part of the
  symbol, `<Name>_<certainty>_<ADDR>`, on a 0-5 scale whose 4 and 5 meant a
  KFIV match.
- **m2c batch first.** `tools/m2c_batch.py --max-size N --accept` runs m2c on
  every unmatched game function and keeps whatever compiles to the retail
  bytes unchanged. On functions up to 0x80 bytes, 279 of 915 matched with no
  hand edits.
- **%hi/%lo means "bigger than 8 bytes".** CodeWarrior (like gcc -G 8) reaches
  objects of 8 bytes or less through $gp. A global the retail code reaches
  with lui/%lo is an array or struct: declare it `extern T D_X[];`.
- **Feed m2c the prototypes.** Without context m2c drops arguments set
  before a tail call (`j func` with `$a0` in the delay slot). A context of
  the signatures m2c infers for every function fixes most of these.
- **128-bit moves.** `lq`/`sq` copies come from `__int128` under CodeWarrior
  (`s128`/`u128` in include/common.h); under ee-gcc from `mode(TI)` ints.
- **Gap units start at the 16-byte boundary.** Zero fill after a C unit
  is the next function's alignment; carve.py no longer turns it into a fake
  `nop; nop` function.
- **Split audit.** `tools/check_split.py` checks every game function's
  bounds (alignment, terminating jump, fill, branch/call targets, stack frame,
  unreachable code). It found one merge, the VU0 helper at 0x1DC8D0 (now
  split in symbol_addrs.txt). CodeWarrior often branches to just past a copy
  of the branch's delay slot, leaving one unreachable word: not a split error.
- **Callee parameter types steer scheduling.** Passing a byte load to a
  `u8` parameter (not `s32`) makes CodeWarrior load the arguments in the
  retail order (the 0x154 getter wrappers around 0x143920).
- **Near-duplicates.** `tools/dupes.py` groups functions that differ only in
  symbols and immediates, rewrites a matched one's C for each unmatched
  member and keeps what matches. Families it cannot rewrite (bitfield
  setters: the immediates are bit positions) are quicker to generate from
  the asm with a short script.
- **m2c misses returns.** A value left in $v0 at `jr $ra` may be the
  return value: `return D++;` matched where `D++;` did not.
- **`ldl`/`ldr` pairs on a global = an 8-byte struct passed by value.**
  `typedef struct { s32 a, b; } Pair;` passed as an argument loads into one
  64-bit register unaligned (PlayTime_DiffNow).
- **`daddu` argument copies / dsll32-dsra32 extensions point at 64-bit or
  narrow parameter types.** `tools/typeperm.py` tries every type assignment
  for @T0@.. slots on all cores; a wrapper's callee prototype usually falls
  out in under a second.
- **Small gp arrays.** A global indexed off `addiu $r, $gp, X` is an array
  of 8 bytes or less (`s32 D[2]`).
- **SndDrv_CallArgs is variadic** `(s32, s32, s32, ...)`: its wrappers pass
  u16 values zero-extended and the rest as is.
- **Load order against hardware registers**: a global read after a
  `*(volatile s32 *)0x10000000` (T0_COUNT) is itself volatile
  (Timer_GetTicks).
- **A byte-pair copy loop counting down from N is a struct assignment**
  (`*p = D` of an 8-byte, byte-aligned struct: PlayTime_CopyClock).
- **Stack frame size tells the local's size**: a local struct handed to a
  callee may be bigger than the part read back (Actor_GetDir, 0x60 frame).
- **m2c_rules.py** (applied by m2c_batch.py, kept only when it scores
  better): callee prototypes from argument casts, typed array indexing for
  m2c's byte-scaled pointer arithmetic, base-first indexing.
- **Branch on the argument register, copy in the delay slot**: the
  parameter is `void *`, copied to a typed local, and the `if` tests the
  parameter (`Obj *o = a; if (a && p) o->v = ...`: Sfx_SetOwner,
  Sfx_GetMatrix).
- **`slti $at` vs `slti $v0`**: CodeWarrior compares into $at for `x > N`
  and into a temp for `x >= N+1` (bounds checks 0x195420 family).
- **Field offset in the load, not the relocation**: when retail keeps the
  array base symbol and puts the field offset in the load/store, take a
  pointer to the element first (`E *e = &D[i]; e->v = v;`); indexing
  straight to the field folds the offset into %lo (both compilers).
- **`sqrt.s`** shows as `c1 0x140004` in the disassembly: `sqrtf()`.
- **The second ee-gcc module ends at 0x1E5E80**, not 0x1E5E40: its last
  function (Sjis_IsLead, a Shift-JIS lead-byte test) is gcc code.
- **Unused-looking `$a0` at an indirect call**: the caller passes its own
  argument through (`fp(a)`, MenuProc_CheckReady); m2c drops it.
- **Locals are laid out in reverse declaration order** on the stack
  (EnemyType_LoadTable); load-all-then-store sequences come from loading into
  locals first (MapCmd_WarpPlayer).
- **`slt $at, x, $zero` + `bnez`** is `0 > x`; `x < 0` gives `bltz`
  (Inventory_GetSlot).
- **Operand order of a pointer sum** follows the C: `(u8 *)(i * 64) +
  (s32)base + 16` put the index first (EnemyType_Get).
- **A small struct passed by value** shows as the argument stored to the
  stack and its bits read back from there (ItemObj_FilterOpaque, ItemObj_FilterTranslucent).
- **CodeWarrior unrolls simple loops by 8** at -O4,p (GlowFx_Init: a
  16-entry fill written as a plain `for`).
- **Branch layout follows the return style**: a single result variable
  (`r = ...; else r = ...; return r;`) vs early returns decides where the
  `b` to the epilogue lands (Enemy_GetTargetHandle, Hud_IsHidden).
- **`bne`/`beq` operand order is the C operand order** (`id == e->id` vs
  `e->id == id`: DbMap_GetKillRate).
- **Division by a constant** shows as a `multu`/`mfhi` magic sequence;
  the divisor is 2^(32+shift)/magic (Sfx_GetFreeSlots: /1728).
- **A 4-byte value spilled to the stack and passed in a register** is a
  4-byte struct (an RGBA colour) passed by value (Pause_DrawText).
- **ee-gcc: a value used after a call that the asm takes from $v0** is the
  call's return assigned back (`p = f(p, 16)`, Credits_Alloc area).
- **movz vs movn is the ternary's sense**: `x ? A : B` vs `!x ? B : A`
  (MapObj_SendEvent); m2c_rules.ternary_sense tries the flip.
- **Function-pointer tables** of 12-byte records are indexed straight to the
  field (`D[i].b(v)`), which folds the field into the symbol's %lo
  (FxTable_CallA family).
- **ee-gcc stores constants in reverse source order** when several are
  materialised together (Mc_StartCheck: write `state = 9` before `x98 = 0x33`
  to get retail's order).
- **`sltu` loop compares on a u16 count mean an unsigned index** (`u32 i`,
  Map_InitObjects).
- **Range-checked returns**: whether retail branches to the value or to the
  zero first follows `if (in range) return v; return 0;` vs
  `if (out of range) return 0; return v;` (Item_GetMotionId, Inventory_GetEntry).
- **A global pointer reloaded before every store is `T *volatile`**
  (Snd_PlaySeAt).
- **The player-record getter** (player_sbss_002022E4 -> +0x518 -> +0x180, NULL at
  each step) is inlined everywhere: write it as m2c's nested if/else into a
  local, then `if (t == NULL) return 0; return t->...;` (Player_GetPosB,
  Player_GetHpS16, Player_IsCrouching, Player_IsMoving).
- **`T t = { 0 };` is CodeWarrior's byte-clearing loop** on a stack struct
  (EnemyCmd_ShakeCamera).
- **Stack slots size the locals**: m2c types a vector temp as `s32 spXX`;
  a 16-byte `f32 v[4]` gives retail's offsets (Enemy_PickWaypointDir).
- **A value stored then passed on**: retail passes the register when the
  C uses a temp (`h = f(); o->x = h; g(h);`) and reloads the field when the
  C passes `o->x` (Res_Open).
- **A sign-extension of a call's result** in the caller means the callee
  returns `s32` and the caller casts (`while ((s8)f(...))`, EnemyScr_Event2022);
  declaring the callee `s8` drops the extension.
- **ee-gcc state setters (0x1D6910 family)**: `tools/stmtperm.py` found the
  order in 1.4 s over 3,024 candidates: constant fields first (`state`, the
  zeroed ones), then the parameters, and the second constant last.
- **`beq x, K, body; b end` is a one-case `switch`** (Bgm_RpcCallback); an
  `if (x == K)` gives `bne x, K, end`.
- **Declaration order of locals also picks registers** (Msg_GetText:
  declaring `i`, `e` before `t` moved `t` from $a3 to $a1), besides the
  reverse stack layout.
- **Make m2c's output compile before tuning rules**: `void *` -> `u8 *`
  (m2c relies on GNU byte arithmetic) and casts on assignments to pointer
  temps cut compile failures from 1,029 to 690 and matched 12 functions
  with no hand edits.
- **A `relaxed-match` from m2c_batch** compiles to the retail bytes only
  with -relax_pointers: give the calls real prototypes (SIF RPC setup,
  SndDrv_RpcServerThread) and it matches strictly.
- **`daddiu $r, $0, K` vs `addiu`**: CodeWarrior loads a constant into a
  u8/s8 variable with daddiu and into an int with addiu (MapCmd_GetObjectName:
  the result variable is s32, not u8).
- **Float compare operand order is the C order**: `c.eq.s $f0(zero), $fX`
  comes from `0.0f != x` (FxProc_FollowPlayer, Vec2_Angle).
- **A switch's compare chain runs in reverse source order**: retail testing
  19, 18, ... 2 (ItemType_IsTwoHanded) or 2, 1, 0 (Option_MapKeyTypeA family) comes from
  cases written ascending.
- **`D_X + 0x8` in a gp-relative splat operand is a separate small global**
  (map_sbss_00201E88, Map_FreeAll); declaring one struct makes CodeWarrior
  address it with lui/%lo.
- **`fptodp` ... `dptofp` around a call is double arithmetic**: CodeWarrior
  does doubles in software (dpmul at 0x120040): `x = -1.0 * (s * s);`
  with a float `s` (Glow_OffsetAll).
- **`if (!(p = f()))`** tests the call's $v0 directly; `p = f(); if (!p)`
  copies it to $a0 first (MapCmd_GetEnemyPosition).

- **String literals in .rodata.** CodeWarrior puts literals in .data by
  default; `#pragma readonly_strings on` moves them to .rodata
  (ItemObj_BindCaps's "CAPS" FOURCC).
- **Jump table rotated by one entry** (entry 0 points at the last body):
  case 0 shares the default body, written after the other cases
  (Shop_Update's second switch).
- **Address-ordered global stores.** A run of constant stores to separate
  globals matched in address order although the retail schedule interleaves
  them (ScreenFx_SetFlashParams).
- **ee-gcc `andi 0xFF` on a compare with a stored byte**: declare the u8
  local it is compared with as `s32` (Pad_Read).

- **A call that skips an argument reload = a static callee in the same file.**
  CodeWarrior tracks which registers a static function defined earlier in the
  translation unit leaves alone, and its callers stop reloading them.
  Enemy_StartIdleMotion/Enemy_UpdateMotion (no `$a0` reload after Enemy_SetMotion) matched
  once Enemy_SetMotion through Enemy_UpdateMotion became one file with
  Enemy_SetMotion static (src/game/Enemy_SetMotion.c); a global definition in the
  same file is not enough.

- **ee-gcc: a callee's return type moves registers around it.** Declaring
  `sceGsSyncPath` as `u64` instead of `void` freed `$v0`/`$v1` for the
  following hardware-register stores, so they came out in retail's
  registers (Gs_DrawSpriteDirect, found by the permuter).
- **ee-gcc: `*(&G.f)` instead of a pointer local.** `u8 **pd = &G.data;
  *pd + b` was the near-miss; `*(&credits_load_bss_004BC2F0.data) + b` matched
  (Credits_Load, found by the permuter).

## Aborted

- Vu0_CopyQword, Vu0_CopyQwordB (lq/sq through $a2), Vu0_LoadVf12Vf13 (lqc2
  only): VU0 helper module; the code is libvu0's inline asm (sceVu0CopyVector
  shape). Matched with the macros of include/game/vu0.h (docs/MATCHING.md,
  "Inline asm policy").
- MapSe_GetState (ee-gcc): retail loads a >8-byte global as `lui $at` (gas
  macro expansion); gcc 2.96 emits explicit %hi/%lo through $v1 for arrays
  and structs, and $gp for scalars. Unknown declaration.
- DegToRad: deg-to-rad; one word off: retail `c.eq.s $f12,$f0`, every
  form tried gives `c.eq.s $f0,$f12`.
- VU0 distance helpers Vec_DistSqXZ, Vec_DistXZ, Vec_DistSq,
  Vec_DistB, Vec_Distance (lqc2/vsub/vmul/vsqrt) and Timer_IntrHandler
  (`sync`, `ei`): matched with the macros of game/vu0.h and ExitHandler() of
  game/interrupt.h.
- FxTable_GetEntry, GsPkt_AddRegData, GsPkt_SetReg, Gfx_EndScene: a local written directly, then read back
  through `addiu $r, $sp, X` + load; every local/union/cast/volatile form
  folds the address into the load.
- Script_SetArgF32, Script_SetArgS8, Script_SetArgU8, Script_SetArgU16: two stores
  into o->e[i][j] (0x36C/0x370, rows of 0x258); retail adds the row, then
  the column, and keeps 0x36C in the store; no form tried does both.
- Mdl_AnimateCur, Mdl_AnimateSel, Mdl_AnimateWrap: wrappers of Mdl_Animate
  computing o+0x40 + n*(o->h6*0x140+0x200); evaluation order differs.- Player_PlayLevelUpSe: `if (on) f(0x140, 0x7F) else f(0x13C, 0x7F)`; retail puts
  the epilogue's `ld $ra` in the branch delay slot, no form tried does.
- GsText_SetVertex (ee-gcc): SOLVED, the vertex is two float arrays (pos[4], uv[2])
  indexed through packet->vertices[index] at every use, which keeps the duplicate address
  arithmetic; the 8-byte alignment places the color; found by reading the `-da` RTL dumps.
- FxProc_StopLight: `i = (s32)o->fb0; if (i != -1) f(i, o->f68)`; retail keeps
  i in $a1 and o in $a0, CodeWarrior swaps them in every form tried.
- GsPkt_AllocDirect, GsPkt_Alloc: lazy init of a gp-less pointer then += n*16; $v0/$v1
  allocation differs in every form tried.- Proj_ReleaseEffect, FxProc_ReleaseChild: o->a8 goes through a stack slot and is
  reloaded straight into $a0 for the test and the call; volatile locals and
  4-byte struct copies reload differently.- Se_IsVoiceActive, Se_FindFreeBank (bounded table scans) and MapSe_Request
  (ee-gcc, three globals): branch layout differs; not yet retried.- Option_MapKeyTypeA, Option_MapKeyTypeB, Option_MapKeyTypeC: small switches on 0/1/2;
  retail tests 2, 1, 0 in that order, CodeWarrior's switch and if chains
  tried test in another order.
- Waypoint_Get: returns &o->e[i] unless its float <= 0; retail recomputes
  the field address with a second `lui $at`, forms tried fold it.
- ItemType_GetRangedKind: SOLVED, the `addi` range check comes from mwccps2 3.0b38
  (b50/b52 emit `addiu`); now built with it via config/game_cflags.txt.
- GsText_PackColor (ee-gcc): compares a u8 with -6 and -1, which gcc 2.96
  folds away for every declaration tried.- Sfx_ReleaseOwned: `if (D[i].v == v) D[i].v = 0` over 256 records; `bne`
  operand order stays reversed with both operand orders.
- Pad_RequestAnalog, Credits_Alloc, Credits_BindCallbacks (ee-gcc): register allocation
  ($v0/$v1, saved-register order) differs; logic matches.- SndCh_IsPlaying, SndCh_SetPitch, SndCh_GetPosition, SndCh_Stop: lookups through a bounds-checked record
  getter that retail has inlined (result in $v0, then tested); a `static`
  getter is folded away and an explicit if/else is laid out differently.
- Script_ResetSlot (empty u8 loop), MapCmd_SetObjectNode, MapCmd_GetItemName,
  Ui_IsImageLoading: register or branch layout differs after two tries each.- Attack_GetParams (address sum of three byte-scaled indices), Se_FindFreeSlot
  (free-slot scan, result branch), SaveSys_GetCardKind (movz/movn select; also SaveSys_IsCardReady): operand
  or branch order differs after two tries each.- Sfx_Spawn (7-argument wrapper), TexAnim_GetFrame (4-record search;
  CodeWarrior unrolls the loop retail keeps): not matched in one try.- Inventory_FindItem (nested 42x16 count), Pad_IsAnalog (ee-gcc, two bitfield tests merged into one 64-bit
  mask compare): not matched in one or two tries.
- Combat_ResolveHit: a two-case switch on a u8 argument; retail copies the
  argument to $t2 first.
- GameFlag_GetHalf: two calls in an if/else returning the high or low half.
- EnemyCmd_StopEffect: clamp of a table byte to 0x80 into a slot; branch layout
  differs.
- Mdl_GetMotionLength (offset-table float read), DbTable_FindA, DbTable_FindB,
  DbChar_FindEntry, DbChar_GetName, DbMap_GetName (tagged-entry search, the last
  three through an inlined handle getter; a static inline `find` got to 7
  words, registers differ), Map_UpdateBones: not matched
  in two tries.
- Strm_SetVolume (clamp to 0x7FFF + store + call), Enemy_StartIdleMotion,
  MapSe_Flush (ee-gcc store order): not matched in one try.
- OptionProc_Back: not matched in one try.
- Pad_Init: SOLVED, an ascending `for (i = 0; i < 8; i++)` (gcc turns
  it into the count-down loop with the right registers; the count-down
  source swaps them). MapSe_Flush, Credits_BindCallbacks failed tools/stmtperm.py.
- Lz_StreamDone, Event_CheckTalk (stack struct init: order of the stores),
  MapCmd_SetLightPos (two stack vectors): not matched in one try; candidates for
  tools/stmtperm.py.
- GameFlag_SetBit (bit set through two calls), EnemyCmd_ClampHpFromFlag (u16 compare
  of two call results): register order differs.
- SndBank_RegisterSet, Enemy_GetCollider, Bgm_Poll: not matched in one try.
- PlayerData_GetStatusLevel: guarded read of a top byte; branch layout differs.
- Item_LoadTableB (resource header check + aligned pointer): not matched in one try.
- Enemy_GetMotionFrame (an inlined record getter evaluated twice; a static
  function is CSE'd to one call), MapCmd_CopyVar: not matched.
- MapState_IsVisited, MapState_SetVisited, MapState_SetWord (index search over
  D_001F37B0 inlined before a record access), Tex_FindAnim: not matched.
- Player_IsHitTarget: one word: `bne` operand order in a u16 search; both C
  orders and a hoisted value give the reverse.
- Trap_Attack (two-case switch to callees), Mc_SetErrorStatus (ee-gcc
  error-code switch), Bgm_Update/Bgm_Stop (SIF DMA status; the
  status byte is read through its own symbol, the struct through $s0):
  not matched in one try.
- MapCmd_SetEffectPos (three stack vectors to one call; store schedule), and
  MapCmd_SetLightPos like it: not matched.
- Vec_YawAngle (heading wrap after atan2), MapSe_Init (ee-gcc store
  order, like MapSe_Flush): not matched.
- Enemy_UpdateTimers (round 5): 3 of 93 words; the else branch schedules `negu`
  before the `andi`/`sw` of `*q`. Retail needs c as one node across both branches and dead at
  the `andi`; a two-argument call gives every retail register but hoists `negu` (6 words), the
  real one-argument call splits c (18-28). ~23,000 variants built (wip/).
- Vram_AllocBlock: SOLVED in round 6, the owner read through a static inline accessor at
  every use (decomp-permuter), the merge through an inline with s16 parameters and the successor
  read as `*(s16 *)((char *)&blk->next + i * 16)` (texture.c).
- Mdl_Animate: SOLVED in round 6, an empty loop at the end of the bone loop keeps that
  loop unoptimised, and Mdl_DecodeVerts is a static callee in the same file (the
  merged model_layer.c).
- Round 6 on Enemy_UpdateTimers (and on Player_UseItem and
  Credits_BindCallbacks before their matches below): a same-file callee test, a
  per-unit ee-gcc option sweep (128 single options and 1,046 pairs), an MWCC opt_* pragma sweep
  and a ~7.5 h decomp-permuter run found nothing (option and pragma results in the wip header).
- Sjis_DecodeChar (ee-gcc, round 5): SOLVED (merged in #60). Retail keeps the
  parameter (a1) for the NUL test and the final single-byte case and a cursor copy (a2) for the
  rest, which is the first cse pass's output: the plain source (`p = s` after the NUL test,
  every case on p) matches with `-fno-gcse -fno-rerun-cse-after-loop` for this one object; with
  the module's usual options gcse and the second cse pass fold the copy (11 of 82 words, 550
  source forms). Per-unit ee-gcc options are accepted (config/game_cflags.txt).

- Player_UseItem now matches all 676 words. Indexing the item table for
  the flag fields and refill capacity gives the retail address and register choices.
  The refill numerator is shared between the two equipment categories.

- Credits_BindCallbacks matches all 19 words with the color-key field
  typed as an entry-relative pointer and strict aliasing enabled for this unit.

- Enemy_UpdateTimers matches all 93 words with the one-argument
  idle-motion call. A guarded copy of the damage keeps the retail registers
  for both the HP subtraction and the following damage store.
