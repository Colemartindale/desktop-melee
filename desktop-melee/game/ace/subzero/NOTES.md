<!-- SPDX-License-Identifier: GPL-3.0-or-later -->
# Sub-Zero (ACE)

ACE 2.0.1, `PlSz.dat`, `ftDataSubZero`. MxDt internal 59, external 58, native kind 66
by the registry mapping (inferred from Liu Kang's 58 to 65, not seen in a log). The build
glob picks up all three C files and generates `MU_AK_FIGHTER(mu_ak_subzero)`.

## Source

Melee Unlocked, `sourceport/game/ace/subzero/`, commit
`6bd5b51516051761228e386d79a7589cb346fd0a`. Copyright (C) 2026 Hero88go and the Melee
Unlocked contributors, GPL-3.0-or-later. Imported `subzero.h`, `subzero.c`,
`subzero_items.c` and `subzero_kirby.c`. No upstream notes. MU already describes this
fighter as ACE 2.0.1.

## Adaptations

- Added SPDX and credit, removed MU's disc include, its test motion hook and its
  `MU_NO_CONTRACT` marker, formatted for this repository. Attributes use DISC_STRUCT and
  typed DP. The article list is DiscU32 with DP(Article, ...). Throw flags are
  `x2210.x0`, the spawn flag `x44_flag.x0.b0`, the owner's middle `ftLib_GetECBCenter`.
- Shared with Chun-Li (as Liu Kang does) where the instructions are the same: the shot's
  entry, landing (cutoff 23) and fire (part 54, article 0), the shot spawn and logic, the
  CPU helper, the up special interrupt, the wait, fall and empty callbacks and the side
  special's physics. MU's own copies of those are dropped. Liu Kang's ground shot
  collision is static in his folder, so Sub-Zero keeps his own.
- Wall jump: m-ex answers the wall jump test from MxDt's table (hook at 800816C4), which
  gives him 1, and his onload does not set it. The registry does not apply that table, so
  his load sets `can_walljump` from `mu_mex_fighter_walljump`, as Metal Sonic does.
- Kirby: the hat's InitCopyItems (+020C) hands the hat's article to Sub-Zero's article 0
  kind (353) for the rest of the match. The hat's data is 1.5 frames at -0.1745 where his
  is 50 frames at 2.65, so on the console a Sub-Zero whose Kirby copied him fires the hat's
  shot until the next match. Here there is no `init_items`: Kirby's spawn puts the hat's
  article into 353, creates the shot and puts Sub-Zero's back (the item reads its article
  only at creation, `Item_80267978`). Kirby fires the hat's shot, Sub-Zero always his own,
  in either order. No static state.
- Article 1's destroy event follows a word of the item's variables only when it is a
  fighter of the match and a Sub-Zero (MU's guard, kept). The fp+2234 item pointer is
  eight bytes at host +8 of `fp->u`; the later words keep their console offsets.
- Guard: no spawn when the item kind is negative (fighter and Kirby).

## Checked

Play tests (2026-12-14, scripted, ACE 2.0.1): at close range the ice shot hits Mario for 7%,
the side special 10%, the up special 15%, forward smash 18% and jab 2%. Specials ground and
air, four throws, KO and respawn, costumes 0 to 5 distinct and 15 falling back, results win
and loss naming him, a 4 CPU match with him and one with two of him, Mario next to him, mod
fighters (B. Falcon, Chun-Li, Fay, Luigi & Boo) next to him, the Players tab tile and an
overlay match. Kirby swallowing him takes the hat (a small grey cap) and fires the 1.5-frame
shot the hat data gives (a puff; not compared with a console). Captain Falcon (0) next to
him, in both load orders and as CPU. Every run exited 0 with no panic or fatal.

- Down special article (2026-12-15, ACE 2.0.1): an ice statue of him left where he stood
  (his middle) while he slides back. A temporary log showed it standing still for its 80
  frames with hitbox 0 live the whole time (9%, radius 3.32). Mario standing next to him
  stays about 10 units from it, outside that reach, so the close-range script never hit.
  With the statue moved onto Mario by temporary debug code, Mario took 9% at once and the
  statue went away (gone on hit). A trap the opponent has to touch, not a port bug.
- Read ACE 2.0.1 directly. PlSz.dat 372156 bytes, PlSzAJ.dat 308 animations, six
  costumes, effect 56, sound bank 99, MxDt wall jump 1. Item lookup 353 and 354 (MU's
  numbers match on 2.0.1); MxDt has no item defaults for either.
- ftFunction exports 0, 3 to 11, 23, 24, 25, 34 at the offsets MU names. The 11 rows
  (341 to 351): animation ids 295 to 305, flags, move ids and every callback relocation
  match. MxDt defaults: Captain Falcon's onload (800E2AEC, overridden), ondeath
  (800E2888, kept: clears fp+222C and fp+2230, then a model part), move table (overridden),
  the common double jump (800CBBC0), and a data word 0x0E in slot 30 (not dispatched).
- Onload: 0xAC-byte copy, CPU spoof 0x1C (internal 28, Diddy Kong on ACE), two m-ex item
  registrations at index 0 and 1, no Sheik onload, no `it_8026B3F8`. The custom CPU word
  (+091C) is 0 and nothing stores to it. Attribute values at every named offset match.
- Onframe: constants 8, 30, 2, 22, 29, 23; the jump table at +1860 maps r-6 in fifteens
  to 0x13E3, 0x13E6, 0x13E9, 0x13EC, 0x13EF; rare 0x13F2, state 0xD2 0x13F5.
- Article 0 is Chun-Li's article 2 byte for byte (code, 13 exports, 17 relocations).
  Article 1's callbacks compared instruction for instruction against hers.
- Kirby: PlKbCpSz.dat (74831 bytes, ftDataKirbyCopySubZero) exports kbFunction 0, 1, 2, 3,
  5, 6; +0000 to +011C equal Chun-Li's hat with relocations; part 31 (+02A4), article 0
  (+02B0); its article block equals Chun-Li's article 2. MxDt kirby effect 255.
- Three C objects compiled with no diagnostics in `melee_game`, the library linked. Style
  check PASS. disc_check_test 12 passed.

## Known gaps

- Not run: no boot log, no match, no Players tab, no Kirby copy. Native kind 66 inferred.
- Kirby's copied shot lives 1.5 frames at -0.1745 per frame, from the hat's data. It may
  look like a puff at his hand. Console behavior not compared.
- Taken from MU without tracing each instruction: the down special tilt (the 0.0174533
  compares, the +2C turn), 350's one turn, 344's entry on hit (hitbox 0 live and hit, the
  same test as Liu Kang's up smash voice), the second air down special running a script
  step without a state change, article 1's destroy reading ip+DD4 and fp+2250, and the
  fp+2234 store. Verified: the special fall arguments (1, 0, 1 and 0, 1, 0), 351's landing
  (0x4A, rate 2) and its deal damage speeds (+8C times facing, +90).
- Script hitboxes below were read with the decomp's command size table, not seen in play.

## Play inputs

Use DISC=ace and DESKTOP_MELEE_AK_P1=PlSz.dat. Z is B. No special needs the stick moved
while B is held; the up special turn reads the stick on the first frame of 350, so send
the direction on the next line.

- Neutral, `Z 80`; air after `C 100`. Shot (article 0, kind 353) from bone 54 on the
  script's flag, 2.65 per frame for 50 frames, hitbox on the item. Gone on hit or wall.
  Landing before frame 23 still fires.
- Side, `Right+Z 80`. Ground (343): body hitboxes from frame 6 (10%); a hit goes on to 344.
  Air (345): hitboxes frame 6 (15%), once per air time, then special fall (lag 20). Try a
  second air side B before landing: nothing.
- Up, `Up+Z 80` then `Left 200`. Ground 346 has hitboxes frame 6 (15%), air 347 three
  hitboxes frame 6 (15%), then 350: rise at 2.75, no hitbox, one turn if the stick is past
  0.5, special fall, landing lag 20.
- Down, `Down+Z 80`; air after `C 100`. No body hitbox; article 1 (kind 354) at bone 4 on
  the script's flag, lives 80 frames, hitbox on the item, gone on hit or contact. Air once
  per air time.
- Down air hit: `C 100`, then `Down+X 80` over an opponent. On hit 351: two hitboxes
  frame 5 (12%), bounce back 1.1 and up 1.2 per hit, landing at rate 2.
- Jab chain: `X 100` repeatedly. Up smash hit plays a voice line from frame 22.
- Test with Captain Falcon (ext 0, his ondeath), Kirby (ext 4, copy and both orders),
  Diddy Kong (CPU pose), Chun-Li and Liu Kang (shared code), and two Sub-Zeros.
