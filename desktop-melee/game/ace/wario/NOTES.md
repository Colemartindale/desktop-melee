<!-- SPDX-License-Identifier: GPL-3.0-or-later -->
# Wario (ACE)

All eight files from Melee Unlocked, `sourceport/game/ace/wario/`, pin
`6bd5b51516051761228e386d79a7589cb346fd0a`. Copyright (C) 2026 Hero88go and the
Melee Unlocked contributors, GPL-3.0-or-later. No upstream notes.

## Adaptations

- Added credit and SPDX, applied repository formatting, kept MU's descriptor for the
  CMake glob and generated registry. `wario_kirby.c` includes `wario.h` from this folder.
- Removed `mu_disc.h`. `DP(x)` becomes `DP(ftWr_DatAttrs, x)`. `ftWr_DatAttrs` is a
  `DISC_STRUCT` (its integer fields are big-endian disc words). MU_FMADDS is defined in
  `wario.h` (MU's `mu_native.h` macro, unchanged, as Fay and Shadow do).
- **Host-order read fixed:** MU typed the "ftColAnim" slot as `DISC_PTR`, a plain
  `uint32_t` here, so `DP(*slot)` would read the pointer in host order. The slot is a
  `DiscU32` and the side special reads `DP(struct Fighter_804D653C_t, slot->v)`.
- The load log ("[ak] Wario load: ftColAnim found") prints once per run (a static
  `logged` flag, log only). MU printed it at every load, with the wall jump bit.
- Kirby's ground physics passes the word at console fp+227C as the friction (MU's
  "mod bug, kept"). A NaN there reads as 0.0. A console word there is never a NaN, but
  half of a native 64-bit pointer (a parts hat's texture list) can be one, and a NaN
  friction would give Kirby a NaN ground speed. Every other value is used as MU has it.
- Static asserts: fighter variables (an `s32` and a native pointer, 16 bytes) fit
  `fp->u`, motion variables (two `s32`) fit `fp->mv`. The colanim pointer is a native
  pointer in native storage, never in a 32-bit slot.

## Checked

Play tests (2026-12-14, scripted, ACE 2.0.1): at close range the neutral special hits Mario
for 3% (held, 7% then 10%), the side dash 13%, the down dive 16% and forward smash 16% (KO);
the up spin and jab missed in the first script (Mario out of reach). Walking 1300 ms after
GO puts him next to Mario (2026-12-15): jab 3%, then the up spin 2% and 9% more (11%,
Mario at 14%), launching Mario off the stage for a KO. Specials ground and air, four
throws, KO and respawn, costumes 0 to 7 distinct and 15 falling back, results win and loss
naming him, a 4 CPU match with him and one with two of him, Mario next to him, mod fighters
(B. Falcon, Chun-Li, Fay, Luigi & Boo) next to him, the Players tab tile and an overlay
match. Kirby swallowing him. Captain Falcon (0) next to him, in both load orders and as CPU.
Every run exited 0 with no panic or fatal.

- ACE 2.0.1 MxDt: internal 35, external 34 ("Wario"), PlWr.dat / ftDataWario,
  PlWrAJ.dat (320 animations), 8 costumes, effect file 29 (EfWrData.dat,
  effWarioDataTable, no other fighter's), sound bank 78 wario.ssm (only external 34),
  wall jump 1. Item lookup: one kind, **287** (MU's 2.0.0 comment says 286).
- PlWr.dat roots ftDataWario, ftFunction, ftColAnim (a relocated pointer slot).
  ftFunction exports 0, 1, 3 to 11, 13, 16, 17, 18, 21, 22, 25 at the offsets MU
  names (+0000 to +0844). ftDataWario+0x48 (articles) is 0: no article in the file.
  MxDt ftFunction defaults for 35 are only table 30 (ontwoentrytable, 0x10, not a
  registry slot) and 32 (0x800CBBC0, the common double jump).
- All 14 move_logic rows (+0094): animation ids 295 to 307 and 239, flags and move ids
  as MU's table; row 13 names 0x800DECF4/ED30/EE44/EE64 (common taunt), every row the
  camera 0x800761C8. The 32 attribute words at ext_attr (+0x2E60) match MU's comments.
  Load (+0000) copies 0x80 bytes, sets halfword fp+2224 bit 0x100, clears fp+2200 to
  220C and 222C, and calls 0x8001819C and 0x80380358 with "PlWr.dat" and "ftColAnim".
  Item pickup (+05AC) is Fighter_OnItemPickup(gobj, catch, 1, 1) case for case; drop
  (+06B0, +072C) and knockback (+07A4, +07F4, constants 3.0 and 0.0) as MU. Constants
  1.2 (double, +1FA0), 35.0 (+1F64), 1.0, 0.0 checked. Every relocated call target of
  the state routines (+0890 to +219C) is the retail function MU calls there; the side
  special's animation routine (+0E28) was compared branch by branch.
- **Articles and retail onloads:** none. No retail onload, no it_8026B3F8, no
  mu_ak_article_set; MxDt's 287 is served by the registry with no data and nothing
  spawns it. No item kind of any retail or mod fighter is touched.
- **Borrowed retail code:** only common code (state changes, physics, collision,
  fall, special fall, landing, ledge, jump input, double jump 0x800CB870, effects
  0x8005B880/0x800676F0, color overlay lb_800144C8/80014498, item hand poses, eye
  textures, ftParts_80074A4C, the common taunt rows, lbDvd_8001819C,
  HSD_ArchiveGetPublicAddress). One retail fighter routine runs on him:
  ftCo_800C0200's inlined color reset reads the retail table at his m-ex internal id
  (mu_ak_colanim_reset_inline_event), 35 - 33 = 2, ftCa_Init_LoadSpecialAttrs
  (Captain Falcon). It copies 0x8C bytes of **his own** ext_attr into his own
  0x424-byte pool: the first 0x80 are his block again, 0xC bytes past it land unread.
  No Falcon variable, global, item or effect. Same on the console (m-ex's copy).
- **CPU:** no CPU export, no spoof. The CPU step keeps his added kind; PlCo.dat rows
  are read at MU_AK_CPU_KIND = 35. Checked on 2.0.1's PlCo.dat: the x4 to x18 rows at
  35 read into the next table's lists (as the console), the x1C row is a zero word
  (an empty list through MU_AK_CPU_LIST), the x20 float reads x24 word 3 (0.0). The
  other kind-indexed tables in the CPU and item callback paths are FT_KIND_TABLE_MAX.
- **Kirby:** PlKbCpWr.dat (ftDataKirbyCopyWario, ftcmd, kbFunction) is on the disc;
  MxDt names it for 35 with effect file 38 (EfKbCa.dat, Kirby's Captain Falcon file,
  loaded idempotently); no kbFunction defaults. Exports 0/+000, 1/+0C0, 2/+11C,
  3/+178, 6/+1D4; two rows (ids 0 and 1, flags 0x340211/0x340611, move 0x12,
  callbacks +224/+318/+408 and +498/+58C/+678, camera). The code reads fp+2270 (int),
  2274, 2278, 227C (floats) as MU says. Enabled through the shared Kirby support.
- Statics: only the load log flag. Two Warios and a Kirby with his hat keep all
  state in their own Fighter.
- Generated MU_AK_FIGHTER(mu_ak_wario). Six C objects built through the locked
  `ninja melee_game` with no diagnostics; a separate GCC 16 `-Wall -Wextra
  -fsyntax-only` pass over them was also clean.

## Known gaps

- Nothing played. Test against Captain Falcon (his reload runs on Wario's color
  reset path), Kirby copying Wario and Kirby copying Falcon in one match (both use
  EfKbCa.dat), and two Warios, in both port orders.
- Kirby's turn and friction read whatever the parts hat list left at fp+2270 (MU's
  mod bug, kept): with a cleared block the punch never turns and the friction is 0.
- Taken from MU without an independent instruction check: the state flags passed to
  each Fighter_ChangeMotionState (only the +0E28 routine was traced), the coll flags
  word 0x0C4C5882, the blend arguments (1.0 or 0.0) per call, the unsigned shift of
  the air landing lag, and the order of tests inside each collision routine. Effect
  ids 5000 (+0EB0) and 6015 (0x177F, +1E5C, joint at parts table +0x10) and frame
  35 (+1F64) were read from the disc.

## Play inputs

Use DISC=ace and DESKTOP_MELEE_AK_P1=PlWr.dat. Z is B. Repeat each after `C 100`
and a short wait. No special needs the stick moved while B is held; the turns read
the stick during the first frames, so press the opposite direction right after Z.

- Neutral `Z 60`: a punch. Script hitboxes: a looped 2%/3% hit from frame 5, then
  3%/5% at frames 21 to 23. Opposite stick in frames 0 to 6 turns it. Air the same
  (ends in fall). Hits at close range.
- Side `Right+Z 60` ground and air: a shoulder dash. The dash has 0% detection boxes
  (element 11); on contact he goes to the hit state, which has a 13% box (frames 1
  to 6), then bounces back. `C` during the dash (while the script allows) leaps
  (2.06 x, 2.8 y). Trail effect 5000 and color animation 0 on the dash. Air ends in
  special fall, air landing lag 8.
- Up `Up+Z 60` ground and air: rising spin steered by the stick (0.9 per unit),
  looped 1% hits, then 4% at frames 38 to 41, then special fall (landing lag 18).
- Down `Down+Z 80` ground and air: a short rise, then a dive at -5.2 with particles
  (6015) and a 16% box until the floor, then a 9% landing burst. Try off a ledge.
