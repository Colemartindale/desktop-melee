<!-- SPDX-License-Identifier: GPL-3.0-or-later -->
# Daisy (ACE)

ACE 2.0.1's Daisy (`PlDa.dat`, m-ex `ftDataDaisy`, internal 36, external 35, native kind 43),
native C. The fourth ACE fighter ported and the first that is a clone of Peach: she runs Peach's
retail code for most of her moves and hands two of her articles to Peach's retail item kinds.
Process: `docs/desktop-melee/akaneia-fighters.md`.

## Source

- Melee Unlocked, `sourceport/game/ace/daisy/`, commit
  `6bd5b51516051761228e386d79a7589cb346fd0a`. Copyright (C) 2026 Hero88go and the Melee Unlocked
  contributors, GPL-3.0-or-later.
- Imported: `daisy.h` (Peach's thirty states, her articles, the transition flags), `daisy.c`
  (load, the float, the landing, the death callback, the trail block, the state table and the
  descriptor), `daisy_specialn.c` (the Toad counter), `daisy_speciallw.c` (the ground side
  special entry and the down special pull), `daisy_items.c` (her three articles with code) and
  `daisy_kirby.c`, `daisy_kirby.h` (Kirby's copy ability from `PlKbCpDa.dat`). MU has no notes
  file for her.
- Her own code for the twelve slots `PlDa.dat` exports; the slots she leaves empty take MxDt's
  defaults for internal 36, all Peach's: the up special (ground and air), the item events, the
  two knockback events, the attribute reload, Peach's double jump (`800CC0E8`) and her forward
  smash (`8011C1C0`, `ftPe_AttackS4_Enter`, the club, pan and racket).

## Adaptations

Each is a difference between Melee Unlocked's decomp and build and ours. No behavior changes.

| Change | Where | Why |
|---|---|---|
| SPDX line and Melee Unlocked credit at the top of each file | all | repository rule for ported files |
| `#include "mu_disc.h"` removed; `DP(x)` becomes `DP(T, x)`; the `DISC_PTR(void)` article list becomes `DP(DiscU32, ...)` and `DP(Article, items[i].v)`; the hat's `DISC_GET(Article, ...)` becomes `DP(Article, ...)` | `daisy.h`, `daisy.c`, `daisy_kirby.c` | our `DP` takes the type; Chun-Li's treatment |
| `fp->x221B_b0`, `_b3` become `fp->x221B.x221B_b0`, `_b3`; `fp->x2070.count_thrown_items` becomes `fp->x2070.x0.count_thrown_items`; `x44_flag.b0` becomes `x44_flag.x0.b0`; the turnip variable's `xDD4.b0` becomes `xDD4.x0.b0` | `daisy_specialn.c`, `daisy_kirby.c`, `daisy_speciallw.c`, `daisy_items.c` | our decomp's names |
| The down special's `fp->throw_flags &= 0x00FFFFFF` becomes a clear of the flag byte (`fp->x2210.x0`) | `daisy_speciallw.c` | the console mask clears the first byte of the big-endian word, which holds the eight throw flag bits; on the little-endian host the same mask on our `u32` would clear the last byte and leave the flags set |
| Item kinds in the comments are 2.0.1's, 288 to 294 (MU: 287 to 293), with MU's numbers beside them; comments say ACE where MU wrote ACE 2.0.0 | `daisy.h`, `daisy_items.c`, `daisy_kirby.c`, `daisy_kirby.h` | read from the 2.0.1 disc; the code never had the numbers (`mu_ak_article_kind`) |
| clang-formatted to the repository's `.clang-format` | all | the style check covers `desktop-melee/` |
| MU's descriptor comment said she had not run yet and was not marked ready, while its flags said `MU_AK_READY`; the comment now points at the play tests here | `daisy.c` | the comment contradicted the code |

Kept from MU: the `[ak] Daisy load` line (once), `[ak] Daisy toad`, `[ak] Daisy spore` and
`[ak] Daisy pull` (first four each), and MU's native additions: the pull tests the item
creator's result (`[ak] Daisy pull: item kind N was not created`), and the Kirby Toad and spore
spawns return when the article has no item kind. The mod's own debug `OSReport` calls ("Kirby
ran" and "Daisy ran" in `PlDa.dat` at code+0x1FEC, and four more in the hat's article block 3)
were already left out by MU; nothing of hers prints unbounded.

Peach's retail item kinds: her load hands her articles 0 and 2 to Peach's retail explosion (98)
and parasol (103) kinds, as MU and the console do (`PlDa.dat` code+0x64 and +0x80 call
`it_8026B3F8`), because her side special and up special are Peach's retail code, which creates
those two kinds. So in a match with both, whichever of Peach and Daisy loads last gives both of
them its two articles. Unlike Chun-Li's Sheik case this is kept as is: leaving the calls out
would leave her side and up specials with no article (or Peach's from an earlier match), and her
two articles are Peach's word for word. A structural compare of `PlDa.dat` and `PlPe.dat` on
the 2.0.1 disc, following every relocation from `x48_items` 0 and 2 (common and special
attributes, hurtboxes, the model's joints, display lists and textures), found no differing word,
only different block neighbors. Peach checked next to her in both load orders (below).

Checked for the 64-bit class of bug: her attribute block is Peach's `ftPe_DatAttrs`, a
`DISC_STRUCT` read through `DP` (her load writes its two float fall frames into her own file's
block, as Peach's does); the article list is read as `DiscU32`; the trail block is a
`DISC_STRUCT` built in the code (static, big-endian, the 32 bytes at code+0x148C equal MU's
initializer); no host pointer is stored in a disc slot (the Toad goes to `fp->u.pe.toad_gobj`
and `fp->x1984_heldItemSpec`, the pulled article to `fp->item_gobj`, Kirby's to `fp->u.kb.xD0`);
she has no MexCPU code, so no kind spoof; the one endian trap is the throw flag mask above. Her
float hook returns `bool` with the `(HSD_GObj*, int)` signature the float sites call.

Read from the ACE 2.0.1 disc (MU's comments say 2.0.0):

- `PlDa.dat` is 333410 bytes. It exports ftFunction slots 0, 1, 3, 4, 5, 6, 7, 10, 11, 31, 34 and
  45, the twelve MU names. 31 (onFloat) and 34 (onLanding) go through the registry's hooks
  (`MU_AK_HOOK_FLOAT`, `MU_AK_HOOK_LANDING`) and 45 through `MU_AK_HOOK_TRAILDATA` (read by
  `ft/ftafterimage.c`); she is the first fighter to fill 45, and the slot was already wired
  generically; no slot was added. Its move_logic has 30 entries (341 to 370), compared word for
  word with retail `ftPe_Init_MotionStateTable` (main.dol `803CCCB8`, read from the 1.02 disc):
  every animation id, flag word and move id is Peach's, and so is every callback but 26 in 8
  rows (341, 352 to 354, 365 to 368), which are offsets into her own code, the ones MU names.
- MxDt's defaults for internal 36 (all Peach's functions at Peach's addresses): slots 0, 1, 6,
  7, 8, 9, 13 to 18, 21, 22, 25, 32 (`800CC0E8`) and 35 (`8011C1C0`). Slots 29 and 30, set for
  Peach, are empty for her.
- **Item kinds:** MxDt's item lookup for internal 36 has seven entries, 288 to 294, and MxDt has
  no default logic for any (all 15 words zero). `x48_items` holds five articles. `itFunction`
  holds five article slots: 1, 3 and 4 with the exports MU names (1: 0, 2, 3, 4, 5, 6, 9, 12, 13,
  14, six states; 3: 0, 2, 3, 14, two states; 4: 0, 6, 9, 11, 12, 13, 14, one state), 0 and 2
  empty (`[ak] Daisy load: article kinds veg 289, toad 291, spore 292; retail kinds 98
  (explosion) and 103 (parasol) take her articles 0 and 2`).
- Effect file 15 (`EfPeData.dat`, Peach's retail file, which ACE extends); her pull's effect
  5000 is its model effect 0 (`[ak] effect: fighter kind 43 id 5000 -> model 15000 of effect
  file 15`). Sound bank `daisy.ssm` (`[ak] sound: bank 79 load /audio/us/daisy.ssm`).
- **Kirby:** MxDt names `PlKbCpDa.dat` (69933 bytes) as her hat (`kirby_function` tables 0 to 8
  empty for internal 36). Its kbFunction exports 0, 1, 2, 3, 5 and 6, the six MU names.

## Checked (2026-12-12, ACE 2.0.1, macOS, windowed play tests with scripted input)

Screenshots and logs are in the play harness's `out/da_*/` and `out/pe_*/` folders. A temporary
trace of every motion state change of hers (from an onframe callback) and of Peach's two retail
article registrations (`it_8026B3F8` with kinds 98 and 103) told the states and the load order
apart; both were removed.

- Boot on ACE: `[ak] kind 43: PlDa.dat (ftDataDaisy), PlDaAJ.dat with 318 animations, 9
  costumes, effect file 15 (EfPeData.dat)` and `[ak] Daisy (PlDa.dat): kind 43, ready`
  (`out/da_smoke_final/`).
- Neutral B (365 ground, 367 air): the Toad (item kind 291) on the ground and in the air; against
  a level 9 CPU Mario the counter was hit (366), the spores (item kind 292) scattered and hit him
  to 29% (`out/da_specials/`, `out/da_counter/`).
- Side B (354, 360, 355 or 358; air 357): the ground dash starting upward, the air one; into an
  idle Mario its explosion (Peach's retail kind 98 with her article) hit him to 18% and KO'd him
  (`out/da_specials/`, `out/da_sideb/`).
- Up B (361 to 364): ground and air, the parasol (retail kind 103 with her article) opening,
  the special fall (144, 146) and landing (`out/da_specials/`, `out/da_specials2/`).
- Down B (352): the pull (item kind 289, effect 5000 from `EfPeData.dat`), held; thrown with A
  (109), with down B on the ground (108) and in the air (112); air down B with nothing held does
  nothing (`out/da_specials/`, `out/da_specials2/`).
- The float (341, then 342 when jump is let go) after a double jump and from a short hop
  (`out/da_moves/`, `out/da_moves2/`).
- Jab (44), dash attack (50), forward smash with each of Peach's three items (349, 350, 351),
  up and down smash, the five aerials, taunt (264), one midair jump (a third jump press does
  nothing) (`out/da_moves/`, `out/da_dash/`).
- Dash grab and grab, pummel (3%), forward (219), back (220), up (221) and down throw (222)
  (`out/da_throw_Right/`, `_Left/`, `_Up/`, `_Down/`, sheet `out/da_throws/`).
- KO and respawn: KO'd by the level 9 CPU, the respawn platform, back on stage (`out/da_counter/`).
- Costumes `PlDa.dat:0` to `:8`: nine different colors with their stock icons; `:9` and `:12`
  log `costume N, but character kind 43 has 9; costume 0` (`out/da_costume0/` to `8`, `9`, `12`,
  sheet `out/da_costumes/`).
- Kirby (`MELEE_DEBUG_VS_CKIND=4`, Daisy in port 2): Kirby swallows her and wears her hat
  (`[ak] Kirby: hat of kind 43 from PlKbCpDa.dat (ftDataKirbyCopyDaisy): hat data loaded, ftcmd
  found`, `Kirby copied added fighter kind 43 (native ability)`); his copied neutral B, ground and
  air (states 0 and 2, motion ids 400 and 402), holds out her Toad (item kind 291)
  (`out/da_kirby/`, `out/da_kirby_cpu2/`).
- Results (`MELEE_DEBUG_VS_STOCKS=1`): winning in port 2 (Link walks off in port 1), the results screen shows DAISY over the banner, her portrait and her model on the winner pose, camera row from her results file (`y 1.58, x 25, zoom 4, clap 1.6`), `name call: character kind 43, sound 510054` (`out/da_results_win/`); losing in port 1, DAISY with her portrait under Mario's win (`out/da_results_loss/`).
- Peach next to her, Peach loaded first (Peach port 1, `MELEE_DEBUG_VS_CKIND=12`, Daisy port 2):
  the trace showed Peach's two registrations, then Daisy's over them; Peach's side B explosion
  hit Daisy to 18% and KO'd her, Toad, turnip pulled and thrown, up B with the parasol, float,
  forward smash, all as on the 1.02 disc (`out/pe_da_after/`, `out/pe_da_after_final/`).
  Daisy loaded first (Daisy port 1, a level 9 CPU Peach port 2): Peach's registrations after
  hers, 5400 frames, exit 0, Daisy's side B and up B on Peach's articles
  (`out/pe_da_before/`, `out/pe_da_before_final/`).
- Peach on the 1.02 disc (`DESKTOP_MELEE_MOD_DISC=`, no `[ak]` or `[mex]` line) and on the
  Akaneia disc, the same script: the same explosion (18%), parasol, Toad, turnip and float
  (`out/pe_vanilla/`, `out/pe_akaneia/`).
- Daisy as a level 9 CPU in four-CPU matches (`MELEE_DEBUG_VS=cpu4`, port 2), costume 0 with the
  trace and costume 3 on the final build: `reached frame 5400`, exit 0, no `CPU table row` line;
  she pulled (352), used side B (354, 359) and up B in the air (363) (`out/da_cpu1/`,
  `out/da_cpu2/`).

## Known gaps

- Not reached with the scripted keyboard: the tilts (the full stick gives smashes); the float
  aerials (344 to 348: the key driver releases jump between lines, which ends the float);
  Kirby's counter being hit (his states 1 and 3, the spores from his copy): a level 9 CPU Daisy
  did not hit his Toad in the two runs.
- Not seen: the trail block (slot 45; its widths are 0.0, so the trail may draw nothing);
  voice and sound effects were not checked by ear (`daisy.ssm`); the Toad, spores or pull
  reflected or shielded.
- Not compared with the console: Peach and Daisy sharing kinds 98 and 103 (kept as the console
  does; the data is the same word for word, so Peach's explosion and parasol are unchanged).
