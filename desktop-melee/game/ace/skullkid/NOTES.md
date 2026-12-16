<!-- SPDX-License-Identifier: GPL-3.0-or-later -->
# Skull Kid (ACE)

All 12 files from Melee Unlocked, `sourceport/game/ace/skullkid/`, commit
`6bd5b51516051761228e386d79a7589cb346fd0a`. Copyright (C) 2026 Hero88go and
the Melee Unlocked contributors, GPL-3.0-or-later. No upstream notes.

## Adaptations

- Added credit and SPDX, formatted the C and headers (the generated `.inc` tables stay as
  MU wrote them), kept MU's descriptor for the build glob and generated registry. Used the
  decomp's names for MU's raw ones: `ftLib_GetECBCenter`, `x2210.x0.throw_flags_b0`,
  `x44_flag.x0.b0`, `HSD_GObj_JObjKind`, typed `DP` with `DiscU32` for the article list and
  `trJoint`. Removed MU's `mu_ak_test_motion` test logging from the up special.
- ACE 2.0.1 MxDt gives PlSd.dat (445601 bytes), ftDataSkul, internal 40, external 39,
  native 47, PlSdAJ.dat with 326 animations, effect file 10 (EfNsData.dat,
  effNessDataTable, Ness's) and items 311, 312, 313. PlSd exports ftFunction 0, 3 to 11,
  23, 24, 31 and 34, all in the descriptor, and three itFunction tables. The 36 move_logic
  rows match the disc: 53 retail callbacks by address, 17 one-instruction stubs that branch
  to `ft_80084F3C` or `ft_80084DB0`, the rest his own code at the offsets MU names.
- Onload (+0000 and +0F18): the console copies the 341 common rows, patches row 60 anim
  (+3124) and input (`ftCo_AttackHi4_IASA`, 8008CAD4), row 63 anim (+3240) and row 244
  input (+335C, the float), and points `x1C_actionStateList` at the copy. One static copy
  serves every Skull Kid (only callbacks differ from the retail table), as in Metal Sonic;
  static asserts pin rows 60, 63 and 244. The console points both attribute pointers at
  the disc block; `PUSH_ATTRS` copies the 0xDC-byte Ness prefix instead (the block is 0xE0,
  identical to PlNs.dat's Ness attributes, then one zero word). The console's word 9 in
  the Ness yoyo slots is cleared by Ness's ondeath at spawn; the port zeroes all variables.
- Fighter variables are 0xE0 bytes on arm64 (static assert), with the Ness block first so
  Ness's ondeath clears only Ness fields. Item variables hold a native owner pointer and the
  blink counter. MU's blink counter was one static for every spell; it is per item now.
- Items: article destruction from inside item callbacks calls `Item_8026A8EC` and returns
  false, as the console's itFunction code does (destroy type stays 4, no destroy effect or
  sound; `HSD_GObjFree` defers the free while the item's own proc runs). Model items set
  their own `destroy_sfx` to -1 instead of writing the shared attribute block (the disc
  already has -1 for the effect). Guarded failed spawns.
- Spell landing (fixed 2026-12-15): on any wall, ceiling or floor contact the console's
  surface handler (itFunction +0700, stores at +086C) zeroes the spell's velocity and sets
  its ground speed (`x64_vec_unk2`) to the summed surface speeds. MU kept only the mirrored
  sum, which nothing reads, so a thrown or dropped spell kept falling, through the stage.
  The port does what the console does and drops the unused sum.
- Float hook (+0E24): returns true on both paths. With the float used the console returns
  with the GObj in r3, which the m-ex caller treats as entered (the caller Daisy's port reads).
- Trails: two controllers per fighter, mediumtrailevil.dat with the three rows at +0FF0
  and mediumtrailevil2.dat with the seven at +12CC (paired at +00F0 and +0130). All ten
  rows match the disc except the unused color words, which the struct drops. Free all
  history and model nodes and both heap-0 archive allocations, initialize the ancestor
  matrix and guard zero-length segments, as in Raichu.

### Retail code, items and Kirby

- MxDt fills his empty slots with Ness's functions: ondeath, OnAbsorb, item pickup,
  visibility and drop, knockback enter and exit, LoadSpecialAttrs (slot 25), plus the
  common double jump. Each reads only `fp->u.ns` or the Ness attribute layout he shares.
  OnAbsorb runs only with an absorb hitbox, which he never sets. Ness's AttackS4/Hi4 and
  SpecialAirHiRebound rows (341 to 344, 366) are in his table but unreachable: no
  smash hooks in MxDt, and his code never enters them. No Ness onload, no Ness item kinds.
- The color reset (`ftCo_800C0200`) indexes `ftKindCalcIndiviParamTable[40 - 33]`, Sheik's
  LoadSpecialAttrs: a plain 0x74-byte copy of his own block, no scaling, so no
  MU_AK_RELOAD_OWN_ATTRS.
- All three articles go through `mu_ak_register_article` into his own kinds 311 to 313;
  spawns use `mu_ak_article_kind` (spell 0 through `mu_ak_item_create`, models 1 and 2
  through `Item_80268B18`, matching the console creators). No retail item slot is touched.
- CPU: onload +017C stores 0x1C at +1608 and installs +156C. `mu_ak_kind_from_mex(0x1C)`
  is Diddy Kong (PlDd.dat, internal 28, external 27), set only around
  `mu_ak_cpu_process`. +0FC0 is zero and never written, so the proc is always installed.
- Kirby: MxDt has no hat file or symbol for internal 40, effect 0xFF, and the disc has no
  PlKbCpSd.dat. The shared swallow path keeps Kirby's current ability.
- Statics: only the shared common-row copy (identical for every copy) and const trail
  rows. Nothing kept across matches.

## Checked

Play tests (2026-12-14, scripted, ACE 2.0.1): the neutral special makes the spell, held as
an item; forward smash hits Mario for 14% at close range; the side and up warps move him.
Rechecked 2026-12-15: jab hits for 3%, 2% and 3%; the down counter hits a level 9 CPU Mario
attacking him; the spell hits for 10% when dropped next to Mario and set off with B again
(only after the landing fix under Adaptations: before it the spell fell through the stage,
so it never sat near Mario). A down throw drops it behind him, so he walked into Mario,
turned his back to him, dropped it and set it off. His results file has no camera row, so
the winner portrait uses the results camera aim (akaneia/common/mu_ak_results.c) and shows
his mask in all three win poses (rechecked 2026-12-15 after the aim moved to the head hurt
capsule). Specials ground and air, four throws, KO and respawn, costumes 0 to 4 distinct and
15 falling back, results win and loss naming him, a 4 CPU match with him and one with two of
him, Mario and mod fighters (B. Falcon, Chun-Li, Fay, Luigi & Boo) next to him, Kirby
swallowing him (no copy ability), Ness (11) and Sheik (19) next to him in both load orders
and as CPU, the Players tab tile and an overlay match. Every run exited 0 with no panic or
fatal.

The generated registry contains MU_AK_FIGHTER(mu_ak_skullkid). All eight C files compiled
in melee_game with no diagnostics. check_style.py passes on the .c and .h files.

## Known gaps

- Test against Ness (effect file, default callbacks), Sheik (color reset), Kirby swallowing
  him, Diddy Kong (CPU spoof), and two Skull Kids, both load orders, then a new match.
- Kept from MU without an instruction-by-instruction recheck on 2.0.1: item states and
  timers (lifetimes 9, 150, 600, 5; scale step 0.1; throw lift 0.8; fall speeds 0.1/3 and
  0.1/2.5; blink 78/600, sound 417), surface masks 0x3F/0xFC0/0x6000/0x18000, recharge 300
  and color animation 42, launch speeds 2 and 1.5, clamp angles 0.5/2.6416 and 1.23/1.9116,
  intangibility 20, drift 0.4, gravity 0.05, float 60 frames and the 0.5 thresholds,
  landing timer 20, the down special window 10 to 35, model bones 31 and 9, spell bone 0x17.
  Rechecked on 2.0.1: the smash model spawner, float entry and IASA, spell hit and spawn,
  model spawn, CPU setup, trail pairing.
- The m-ex float caller's use of the return value is inferred from Daisy's notes, not read.

## Play inputs

Z is B, X is A, C jumps. Start on the ground, then repeat after `C 100`.

- Neutral, `Z 80`: no hitbox on him. Ground 348, air 352 create the spell (article 0)
  in his hand, growing for 10 frames. It is a held item: throw it as one (`X`,
  inferred); it hits in its thrown state and disappears on hit. Neutral `Z` again (stick released) while it is out recalls it.
  A new spell needs 300 frames (he flashes when ready).
- Side, `Right+Z 120`: an attack animation whose script has a 5-damage hitbox, repeated
  three times from about frame 40 (decoded from the disc, unverified), then a 20-frame
  intangible warp at speed 2 aimed by the stick at the end of the animation (neutral goes
  up and forward). Air version slows him and keeps 0.4 drift.
- Up, `Up+Z 120` (keep Up held through the start): no hitbox. Warp at speed 1.5 within
  about 19 degrees of vertical; neutral stick warps downward. 20 intangible frames.
- Down, `Down+Z 80`: a counter. On 2.0.1, a hit between frames 10 and 35 switches to the
  hit state with a 10-damage hitbox. Needs an opponent attacking him.
- Smashes: forward (level) and up smash spawn the two model items on bones 31 and 9.
- Float: in the air after a jump, hold `Down+C` (Peach's float input), up to 60 frames.
  His patched platform drop (row 244) also enters it on Y with the stick down.
