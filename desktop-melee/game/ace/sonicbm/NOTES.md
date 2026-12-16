<!-- SPDX-License-Identifier: GPL-3.0-or-later -->
# Sonic BM (ACE)

All 7 files from Melee Unlocked, `sourceport/game/ace/sonicbm/`, pin
`6bd5b51516051761228e386d79a7589cb346fd0a`. Copyright (C) 2026 Hero88go and the
Melee Unlocked contributors, GPL-3.0-or-later. No upstream notes.

## Adaptations

- Kept MU's descriptor for the ACE build glob and generated registry. Native throw
  and spawn flag paths (x2210, x44_flag.x0, xDD0_flag.x0), ftLib_GetECBCenter,
  `__builtin_fmaf` for MU_FMADDS, typed DP and DiscU32 for the article list.
  Removed MU's bring-up log and its `mu_ak_test_motion` trace. Kept three bounded
  one-time logs (item not created, spin ball or afterimage not painted).
- 2.0.1 only. MU keeps both ACE versions apart by PlSc.dat's size; the disc here is
  374139 bytes, MU's 2.0.1 size, so only MU's 2.0.1 branches are kept: no sounds
  from code, 100 roll frames, turn state 372 and spring air roll state 373, the air
  roll's jump from frame 10 on, spin ball effect 5011, the afterimage mask
  0x6021A803. Each was checked against the file's code (`li` immediates 0x64 at
  +17CC and +3DCC, 0x174 at +1AEC, 0x175 at +3DB4, 0x1393 at +3AF0).
- ACE 2.0.1 MxDt: PlSc.dat (ftDataBSonic), internal 43, external 42, native kind 50,
  6 costumes (Nr, Re, Gr, Bk, Wh, We files), 322 animations in PlScAJ.dat, wall jump 1,
  effect file 26 (EfSnData.dat, shared with Akaneia Sonic, internal 31), sound bank
  85 (bmsonic.ssm, his alone). Item kinds 321, 322, 323 (MU's 2.0.0: 320 to 322),
  owned only by internal 43. Exports 0, 3 to 11, 23, 24, 25, 34. All 33 state rows
  match the disc (animation, flags, move id, retail callbacks); rows 372 and 373
  relocate to the same callbacks as 358 and 359.
- Mario's defaults from MxDt: ondeath 0x800E08CC, item events 0x800E0A20/0B00/0B48/0B90,
  knockback 0x800E0C24/0C68, double jump 0x800CBBC0, demo hooks 0x800E0CAC/0CE0 and
  demo table 0x803C7260. Mario's onload (slot 0) and attribute reload (slot 25) are
  replaced by his exports, so Mario's fireball and cape kinds are never touched.
  Mario's ondeath writes only Mario's words at the start of the union (static assert).
- Articles: the onload registers indices 0 to 2 through `mu_ak_register_article`;
  every spawn resolves `mu_ak_article_kind`. No retail item kind, no `it_8026B3F8`.
- His copy of the common state table is one static table per player slot, as in
  Meta Knight's port, instead of MU's HSD_MemAlloc. A results fighter (14 rows) keeps
  its list. Two Sonic BMs never share a table.
- Two use after free guards: a later afterimage link only follows its previous link
  while that link is still in the item list; the spin ball is hidden only while it is
  still an effect of this fighter (the console reads the stale pointer).
- CPU: the file stores 0x1C, an m-ex internal id (Diddy Kong, PlDd.dat on ACE), mapped
  with `mu_ak_kind_from_mex` for the priority 2 CPU step only.
- Attributes are read in place from PlSc.dat (big-endian struct): 3.0, 5, 1.9, 0.3, 8, 2
  read from the disc. TEV records are DISC_STRUCT.

## Checked

Play tests (2026-12-14, scripted, ACE 2.0.1): at close range the homing attack hits Mario
for 8%, the side spin dash 8% and the down roll 8%; the up spring places its spring and
launches him. Rechecked 2026-12-15 stepping into range: forward smash hits for 16% and jab
3% then 2% (the first script left Mario out of reach). Specials ground and air, four throws,
KO and respawn, costumes 0 to 5 distinct and 15 falling back, results win and loss naming
him ("SONIC", the disc's name), his face in the winner portrait in all three win poses
(forced one at a time, 2026-12-15: his results file has no camera row; pose 2 tips his head
down, and aiming at the head bone, at the base of the head, showed his shoulder until the
aim took his head hurt capsule), a 4 CPU match with him and one with two of him, Mario and
Dr. Mario (22) next to him in both load orders and as CPU, mod fighters (B. Falcon, Chun-Li,
Fay, Luigi & Boo) next to him, Kirby swallowing him (no copy ability), the Players tab tile
and an overlay match. Every run exited 0 with no panic or fatal.

The generated registry contains MU_AK_FIGHTER(mu_ak_sonicbm). All six C files compile
in the melee_game library with no diagnostics; their global symbols (ftSc_, itSc_,
mu_ak_sonicbm) appear nowhere else in the library, so none collide with Akaneia
Sonic. No Kirby hat on the disc (no PlKbCpSc file, MxDt cap entry empty), so Kirby
swallowing him keeps his own ability through the shared Kirby support.

## Known gaps

- The disc's own select icon for him (icon 57, joint 0x3A of mexSelectChr) is a copy of Mario's,
  a placeholder in a grid slot below the visible area of ACE's select screen. The Players tab
  sees that it matches a retail icon and draws his tile from the top of his first portrait under
  a "SONIC BM" strip instead (`desktop-melee/src/assets.c`, `PlayersTab.swift`; checked
  2026-12-15 on ACE 2.0.1).
- MxDt counts 322 animations but rows 372 and 373 use animations 322 and 323 (the
  file's table has them, on the same figatrees as 308 and 309). As on the console,
  those states load their scripts but keep the figatree already playing. Not fixed.
- EfSnData.dat is shared with Akaneia Sonic: test both in one match, both orders.
- Test against Mario (8) and Dr. Mario (22) for the Mario defaults, Kirby (4)
  swallowing him, Diddy Kong for the CPU spoof, another Sonic BM (shared spring
  bounce), Akaneia Sonic and Knuckles. Level 9 CPU twice.
- From MU, unverified on 2.0.1: homing range 45 and 30 frames, dash speed 3, spring
  lifetime 175, pop -100/1.0/60/0.7, jump lift 4.5 and 4.0, up launch 3.75, spin
  dash speed 2.6465 and stick 0.275, roll ease 0.25/0.15, air roll damage 6/8/9/11,
  part overrides 1 to 9. Script hit damages (homing 8, roll 8, spin dash 12) are
  read from script words, not seen in play.
- The side taunt is on the D-pad (states 370, 371): the keyboard harness has no D-pad.

## Play inputs

Z is B. Start on the ground; air versions after `C 100`.

- Neutral, `Z 80` next to an opponent (within 45). Wind up with afterimages, a mark
  on the target, dash and hit (8), bounce back. With no target he dashes ahead and
  down and ends in special fall. Once per air time.
- Side, `Right+Z 80`, then `Right 600`. Holding the stick forward keeps the spin dash
  going into a run; letting go brakes. Hitbox in the charge (12). Air: start stands
  still, then end in special fall. No B held needed.
- Up, `Up+Z 80`. Spring at his feet (kind 321), launch up; no fighter hitbox seen in
  the script. Walk an opponent onto the spring for its bounce.
- Down, `Down+Z 300`, then release. Charge, then roll for 100 frames (8 at level 0);
  `C` during the roll jumps into the air roll. Raising the level needs B pressed
  again while the stick stays down: the harness cannot do that. Air, `Down+Z 300`
  after `C 100`: air roll, ends on B or a shield button.
