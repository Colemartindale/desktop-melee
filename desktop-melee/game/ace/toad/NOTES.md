<!-- SPDX-License-Identifier: GPL-3.0-or-later -->
# Toad (ACE)

All eight files from Melee Unlocked, `sourceport/game/ace/toad/`, pin
`6bd5b51516051761228e386d79a7589cb346fd0a`. Copyright (C) 2026 Hero88go and the
Melee Unlocked contributors, GPL-3.0-or-later. No upstream notes.

## Adaptations

- Added attribution, formatted the sources, removed `mu_disc.h`. DiscU32 and typed DP
  for the article list and the meter model, DISC_STRUCT for the 0x70-byte attribute
  block (PUSH_ATTRS), `itMarioFireballAttributes` for the shot, `fmaf`/`fma` for the
  fused products, native `x2210.x0` throw flags. The ACE glob generates
  MU_AK_FIGHTER(mu_ak_toad).
- Removed the load and spawn traces and the file's own "Cleared meter in on destroy"
  line (once per fighter destroy). The missing-item-kind, failed-spawn and missing-meter
  lines are logged once.
- ACE 2.0.1 MxDt: PlTd.dat (ftDataToad), internal 57, external 56, PlTdAJ.dat with 303
  animations, effect file 54 EfTdData.dat (MU: 55), wall jump byte 1, items 349 to 351
  (MU: 354 to 356) with no MxDt item defaults. Row 57 equals Mario's row 0 in every
  function table. PlTd exports 0, 1, 2, 3 (+0144), 4 to 11 and 23, as MU says; all ten
  state rows (animation 295 to 302, flags, move ids, callback offsets) match. itFunction
  exports 0, 6, 9, 12, 13. Attribute and shot values match MU.
- Two MU numbers differ from 2.0.1's code: the up special's degree constant (+16E0) is
  0.0174533 (MU: 0.017453292519943295, the same constant Metal Mario uses), and the meter
  sits at damage display x - 4.6 (+1728; MU: 2.6). Both taken from the disc.
- Articles: only article 0 is registered, by `mu_ak_register_article` (the console's
  MEX_IndexFighterItem). No retail item kind is written: Mario's onload is replaced by
  Toad's and never runs, Mario's ondeath (the only Mario special routine he calls) has
  no item call. Articles 1 and 2 point at one codeless article nothing spawns.
- Meter base: the file keeps the seven load-time attributes in one block of its data,
  written by every Toad's load. Here each Toad keeps them after his meter words in
  Mario's fighter variables (static assert: they fit). Same values whenever the loads
  agree, no cross-talk otherwise, nothing kept across matches.
- 64-bit: the meter words overlay Mario's `x2240`, an 8-byte pointer here, so Mario's
  ondeath clears level and timer together, as the console's two words. The meter pointer
  and base follow at +8; nothing of Mario's writes there. Mario's ondeath runs from
  Fighter_Spawn after onload, before the first frame, so the uncleared fighter block is
  zeroed in time. The HUD user data is the port's own allocation (native pointer).
- The destroy event frees the meter only while it is still in process link 0 and
  tolerates NULL (two native guards).
- Hard checks (source and disc only):
  - CPU: no MexCPU helper in the file (no proc setup among its relocations), so no
    spoof. PlCo's CPU tables x04 to x18 have 32 rows; row 57 reads row 25 of the next
    table, a valid list into PlCo.dat, so the guard passes and CPU Toad uses Ganondorf's
    (internal 25) neighbouring lists, all ftCo_AttackEntry lists ending in cmd 0. x1C
    row 57 is the float 24.0, an empty list. x20 row 57 reads a pointer word as a float
    (2.05e-40), effectively 0. All as on the console.
  - Color reset: the inlined copy reads ftKindCalcIndiviParamTable[57 - 33] =
    ftGw_Init_LoadSpecialAttrs, a plain 0x94-byte copy of his ext_attr (0x1F700, next
    data at 0x1F7A0), which rewrites his 0x70 bytes with the same values. No scaling, no
    onload, no items. Mario's slot 25 copies 0x84 bytes the same way.
  - Results: rows by native character kind and MxDt external id, both in range.
  - Kirby: no PlKbCpTd.dat on the disc, MxDt hat file and symbol null, effect 0xFF,
    all nine kbFunction words zero. Shared Kirby support keeps Kirby's current ability.
  - Borrowed retail code: ftMr_Init_OnDeath, ftMr_SpecialHi_Phys, Mario's MxDt slots
    13 to 18, 21, 22, 25, 32, 38 to 40, and common routines. None tests fp->kind or
    touches Mario's item kinds or globals. The tornado charge flag and cape fields of
    `u.mr` are per fighter.

## Checked

Play tests (2026-12-14, scripted, ACE 2.0.1): at close range the shot hits Mario for 5%, the
side spin 5%, the up special 12% then 10%, forward smash 12% and jab 3%; the down special
(the meter) has no hitbox; the meter bar draws beside his damage display in a stock match.
Down special on the ground four times in a stock match (2026-12-15): the bar went from dark
(level 0) to purple, mauve and orange red, one level per use, and the fourth use kept it at
orange red (the cap of 3), the tints the level formula gives. Dash speed was not measured.
Specials ground and air, four throws, KO and respawn, costumes 0 to 8 distinct and 15
falling back, results win and loss naming him, a 4 CPU match with him and one with two of
him, Mario next to him, mod fighters (B. Falcon, Chun-Li, Fay, Luigi & Boo) next to him, the
Players tab tile and an overlay match. Kirby swallowing him (no copy ability). Dr. Mario
(22), Mr. Game & Watch (3) and Ganondorf (25) next to him, in both load orders and as CPU.
Every run exited 0 with no panic or fatal.

All eight files compiled into melee_game (ninja_locked.sh) with no diagnostics; the
generated registry has MU_AK_FIGHTER(mu_ak_toad). check_style.py: PASS. Disc check
test: 12 passed.

The meter model (Meters.dat, "Relax_scene_models") has a bump mapped texture (TObj flags
0x01440010) on a mesh with no NBT normals. It draws only in stock matches (the meter hides
while the player has 0 stocks, as in a time match), and aurora stopped there with a fatal
("GX_TG_BINRM/TANGENT requires GX_NRM_NBT"). The desktop-melee hook in
extern/aurora/lib/gx/shader.cpp now uses zero binormal and tangent vectors instead; a stock
match with Toad then draws the meter bar beside the damage display.

## Known gaps

- Nothing ran: boot line, specials, meter HUD, CPU, results, picker are untested.
- The side special leans part 0 by a Z rotation, but its hit and death callbacks reset
  the X rotation (Mario's routine, as the file names it). A hit mid-lean may leave the
  lean until the next side special. Kept as on the disc.
- The tornado charge flag (fp+2234) clears only on a side special landing or death.
- Test against Mario (external 8), Dr. Mario (22), Game & Watch (3, color reset), Ganondorf
  (25, CPU lists), Kirby (4), and two Toads (meter per fighter). Mod fighters: Metal Mario
  (Mario defaults), Fay and Super Mewtwo (other HUD objects on link 0). No other fighter
  uses effect file 54 or items 349 to 351.
- Taken from MU without checking each instruction: the swap flag sets, cmd_vars roles,
  pre/post hitlag callbacks, HUD class 14, draw link 11, user data kind 4, the pause-flag
  compare, the double rounding of the powers, and which retail routine each file copy
  equals (only +128C was compared). Verified on 2.0.1: bone 0x17, effects 5000/5001,
  0.6, 0.83, 1.05, 0.2, 0.00645, 0.15, 0.8975, 0.9, 1.075, 2.375, 1200, landing lag 8,
  the box (12, 0, -6, 6, 6, 6), timer / 12, the tint formula.

## Play inputs

Use DISC=ace and DESKTOP_MELEE_AK_P1=PlTd.dat. Z is B. No special needs the stick
moved while B is held. Repeat each after `C 100` for the air version.

- Neutral, `Z 60`. A shot from the left hand, 40 degrees down, speed 1.75, bounces,
  37 frames, gone when a bounce leaves it under 0.85. The shot carries the hitbox (gone
  on hit, lives on reflect and shield bounce). Effect 5000.
- Side, `Right+Z 90`. Ground and air both start the air spin (y speed 0.47, x up to
  1.125), lift comes from the script with no mashing, it lands back into the ground spin.
  A second air use before landing gets no lift. Hits come from the script (expect
  Mario-tornado style multi-hit). Effect 5001.
- Up, `Up+Z 80`, optionally `Right 150` during startup to angle and turn. Rising hit
  from the script, then special fall (mobility 0.5), landing lag 44.
- Down, `Down+Z 80` on the ground, three times: each raises the meter (0 to 3, 1200
  frames per level). Watch the bar by the damage display change tint and dash speed
  rise. Air version is a pose only, landing lag 8. No hitbox expected.
