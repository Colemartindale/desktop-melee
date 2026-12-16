<!-- SPDX-License-Identifier: GPL-3.0-or-later -->
# Zero (ACE)

All seven files from Melee Unlocked, `sourceport/game/ace/zero/`, commit
`6bd5b51516051761228e386d79a7589cb346fd0a`. Copyright (C) 2026 Hero88go and
the Melee Unlocked contributors, GPL-3.0-or-later. No upstream notes (MU's
comments cite a `run-source/.../zero/NOTES.md` that is not in the pin).

## Adaptations

- Added credit and SPDX, formatted the sources, dropped `mu_disc.h`. Typed DP
  and DiscU32 for the article list, DISC_STRUCT for both attribute blocks,
  x2210 for the throw flags, x44_flag.x0 for the spawn flag, ftLib_GetECBCenter.
  The ACE glob generates MU_AK_FIGHTER(mu_ak_zero). Removed MU's bounded
  "Zero shot" spawn log.
- ACE 2.0.1 MxDt: PlZx.dat, ftDataZero, internal 51, external 50, kind 58,
  effect file 51 (EfZxData.dat), wall jump byte 1, item lookup 336 and 337
  (MU's 2.0.0 comments: 338, 339), no MxDt item default for either. His MxDt
  function row is Link's (internal 6) word for word, plus slot 30 = 0xE (not
  wired by the registry, as for every fighter). PlZx exports 0, 1, 3, 4, 5, 7,
  24, 25, 34 and 45 at the offsets MU names.
- The state table is written with the file's own words. All 22 rows from
  +0148 were compared with Link's table at 0x803C7E18 on the disc: animation,
  flags and move ids are Link's but row 360 (00340414, move 0x15); every
  retail callback address matches the Link function named in the row.
- Fighter variables: Link's `ftLk_FighterVars` comes first in its host layout
  (1 byte bools, 8 byte pointers, 0x38 bytes on arm64), then padding, then his
  two words at their console offsets +CC and +D0. MU kept a console u32 at
  +4 for Link's `x4`; on the host Link's bool is at +1, so his ondeath now
  clears `lk.x4` (what the console's store at fp+2230 clears).
- CPU: +0098 passes 0x14, an m-ex internal id, resolved through
  `mu_ak_kind_from_mex` (Young Link, 20) for the priority 2 CPU step only.
- Wall jump: set from MxDt in onload, as the Metal Mario, Fay and Sonic BM
  ports do (m-ex's load does it; the file does not).
- Both item blocks (it+0000 to +0150, exports 0, 2, 6, 9, 10, 12, 13) and both
  spawn routines (+24C8, +23A0, 0x128 bytes) are identical to Blastoise's
  Hydro Pump block and spawns, relocations included (compared on the disc).
  This file follows the play tested `blastoise_items.c`.

### Link's code

- Slots he does not export take Link's retail functions: side
  (ftLk_SpecialS_Enter), up and air up, down and air down, the six item
  events, the two knockback events, the common double jump.
- Items: his onload hands articles 0 and 1 to 336 and 337 only
  (`mu_ak_register_article`). No ftLk_Init_OnLoad, no it_8026B3F8, so Link's
  bow, arrow, boomerang, bomb and hookshot kinds never get his data. His file
  carries three more Link style articles (x48 entries 2 to 4) that nothing
  registers. Link's side and down entries install accessory callbacks that
  create a boomerang or a bomb only when the script raises throw flag b0
  (subaction 0x18). Walking PlZx's scripts for animations 302 to 307 and
  310 to 312: no such command (neutral 296 and 299 have it, at the shot).
  So neither item is ever created for him.
- Attributes: his block is 0x10 bytes; Link's code reads ftLk_DatAttrs past
  it. The 0x424 byte buffer is zeroed for added kinds (fighter.c), so on load
  every Link field reads 0. Reads that happen: x34 and x40 (air up entry
  velocity, overwritten by his own physics the same frame), x44 and x3C/x38
  (gravity and drift multipliers of Link's air up physics, 0), x30 (landing
  lag of ftLk_SpecialAirHi_Coll, 0), x38 and x30 in ftLk_SpecialAirHi_Anim
  (anim ends at 39, his physics enters special fall at 38 first). x2C, x14 to
  x24 and x48 only on the item paths above.
- Color reset: the inlined copy reads ftKindCalcIndiviParamTable[51 - 33],
  Marth's LoadSpecialAttrs, which copies 0x98 bytes of his file over the
  buffer. His 0x10 bytes are unchanged; the rest becomes his ftFunction
  header (+30 stays 0). Kept, as the console does.
- Up special effect 1211/1212 (Link's bank 6): spawns only when a Link has
  loaded EfLkData; otherwise the generator lookup returns NULL. Not loaded
  for him, matching the console.
- Nothing keyed on fp->kind leaks: the up accessory picks L3rdNa (not Link),
  and Link's code only writes this fighter's own vars.

## Checked

Play tests (2026-12-14, scripted, ACE 2.0.1): at close range the buster shot hits Mario for
5%, the down slide 8% and forward smash 14%; the side dash has no hitbox (as designed).
Rechecked 2026-12-15 stepping into range: the up special hits for 12% (2, 2, 2 and 6, as its
script). Specials ground and air, four throws, KO and respawn, costumes 0 to 5 distinct and
15 falling back, results win and loss naming him, a 4 CPU match with him and one with two of
him, Mario and mod fighters (B. Falcon, Chun-Li, Fay, Luigi & Boo) next to him, Kirby
swallowing him (no copy ability), Link (6), Young Link (21) and Marth (9) next to him in
both load orders and as CPU, the Players tab tile and an overlay match. Every run exited 0
with no panic or fatal.

- ninja melee_game: all six objects compiled with no diagnostics; library
  rc 0. tools/check_style.py on the seven files: PASS. disc_check_test.sh:
  12 passed, 0 failed.
- Every float and double MU uses is in the constant pool at +1DAC to +1E30
  and +2090 to +20FF (2.2, 0.6, 1.6, 0.1, 0.81, 0.67, 0.31, 0.3, 1.75, 0.05,
  0.65, 0.11, frames 3, 4, 6, 10, 12, 13, 18 to 26, 37 to 41, 44).
- No Kirby hat: no PlKbCpZx.dat, MxDt cap entry empty, Kirby effect 255, all
  nine kbFunction words zero. The shared swallow path keeps Kirby's ability.
- Statics: the trail block (read only) and nothing else. No host pointer in a
  32-bit slot; the item owner sits at host +8 (nothing reads it).

## Known gaps

- Win pose 1 is not used: his camera row for it is all zero and his Win2 animation scales
  joint 2 to 0.001, so he had beamed out before the results screen copied the portrait, which
  came out blank (inferred to match the console; not compared). The results screen now takes
  the next pose a fighter's camera row frames (`mu_ak_results_variant`), pose 2 for him; checked
  2026-12-15 with the pose forced to 0, 1 and 2.
- Landing in the air up special before frame 38 runs Link's
  ftCo_LandingFallSpecial_Enter with lag 0: rate (0.1 + x2EC) / 0, infinite.
  Inferred to end the landing at once; not seen. Test up special onto a
  platform.
- The air down special's own landing (362) is followed by Link's
  ftLk_SpecialAirLw_Coll, which can move him on to 358 (inferred, as MU says).
  362's hitbox is then seen only after the ground dive ran off an edge (360).
- Neutral: holding B loops frames 37 and 38; release on 38 fires the charged
  shot, on 37 the plain one (source reading).
- Not checked: per instruction use of each constant, the CPU helper beyond
  its entry words, the trail colors' effect.

## Play inputs

DISC=ace, DESKTOP_MELEE_AK_P1=PlZx.dat. Z is B. No special needs the stick
moved while B stays held. Air: `C 100`, short wait, then the line.

- Neutral `Z 80`: buster shot (336) at about frame 40, straight ahead at 2.7,
  lives 25 frames; the hit comes from the article. `Z 1500`: holds the pose,
  release fires shot or charged shot (337). Try reflect and shield.
- Side `Right+Z 80`: a dash, 2.2 from frame 4, 0.6 from 18; no hitbox in the
  script. `X` or `C` from frame 4 cancels. Air: one dash (1.6 forward), a
  second only turns him.
- Up `Up+Z 80`, then `Left 200` or `Right 200` to steer: rise 1.75 a frame.
  Ground: 2% at frames 5, 8, 11 (85 degrees), 6% at 14 (75 degrees, bkb 40,
  kbg 110). Air: looped 2% from frame 3, 6% at 15. Special fall at 38, lag 20.
- Down `Down+Z 80`: ground slide 3 from frame 10; looped 3% then 6% (75
  degrees, large body hitbox). Air: dive 2 forward, 3 down, same hits.
