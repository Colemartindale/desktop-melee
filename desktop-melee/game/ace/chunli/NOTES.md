<!-- SPDX-License-Identifier: GPL-3.0-or-later -->
# Chun-Li (ACE)

ACE 2.0.1's Chun-Li (`PlCn.dat`, m-ex `ftDataChunLi`, internal 55, external 54), native C. The
third ACE fighter ported, the first MxDt calls a clone of Zelda and the first ACE fighter with a
Kirby copy ability. Process: `docs/desktop-melee/akaneia-fighters.md`.

## Source

- Melee Unlocked, `sourceport/game/ace/chunli/`, commit
  `6bd5b51516051761228e386d79a7589cb346fd0a`. Copyright (C) 2026 Hero88go and the Melee Unlocked
  contributors, GPL-3.0-or-later.
- Imported: `chunli.h` (her 27 states, attributes, fighter variables, articles), `chunli.c`
  (descriptor, load, the per-fighter events, the m-ex MexCPU spoof, the state table),
  `chunli_attacks.c` (the onframe cancels, the light down tilt 364 and state 366),
  `chunli_specialn.c`, `chunli_specials.c`, `chunli_specialhi.c`, `chunli_speciallw.c` (the four
  specials and the B + A shot 367), `chunli_items.c` (her two shots, spawn and itFunction
  callbacks) and `chunli_kirby.c` (Kirby's copy ability from `PlKbCpCn.dat`, and the article it
  fires). MU has no notes file for her.
- Her own code for every slot `PlCn.dat` exports; the slots she leaves empty take MxDt's defaults
  for internal 55: Zelda's ondeath (`801392DC`, `ftZd_Init_OnDeath`), the common double jump
  (`800CBBC0`) and the costume lookup word (slot 30, `0xE`). Eleven state rows are retail Zelda's
  (animation -1, nothing of hers enters them).

## Adaptations

Each is a difference between Melee Unlocked's decomp and build and ours. No behavior changes,
except where marked.

| Change | Where | Why |
|---|---|---|
| SPDX line and Melee Unlocked credit at the top of each file | all | repository rule for ported files |
| `#include "mu_disc.h"` removed; `DP(x)` becomes `DP(T, x)`; the `DISC_PTR(void)` article list becomes `DP(DiscU32, ...)` and `DP(Article, items[i].v)` | `chunli.c`, `chunli_items.c`, `chunli_kirby.c` | our `DP` takes the type; Blastoise's treatment |
| `fp->throw_flags_b0`, `_b3` become `fp->x2210.x0.throw_flags_b0`, `_b3`; `ftLib_80086990` becomes `ftLib_GetECBCenter`; `x44_flag.b0` becomes `x44_flag.x0.b0` | all | our decomp's names |
| `MU_NO_CONTRACT` dropped | `chunli_specialhi.c`, `chunli_speciallw.c` | MU's `mu_native.h` macro (`fp-contract=off`); our game C is built with `-ffp-contract=off` for every file |
| Four articles, item kinds 344 to 347 (MU: five, 346 to 350); `ftCn_Article_Count` 4 and the table's fifth `NULL` entry dropped; comments give both numberings | `chunli.h`, `chunli_items.c` | read from the 2.0.1 disc; the code never had the numbers (`mu_ak_article_kind`) |
| Her load runs Sheik's onload (`ftSk_Init_OnLoad`, `801100EC`) without its four `it_8026B3F8` calls: the wall jump and Sheik's attribute copy only (**behavior change**) | `chunli.c` | on the console a Sheik loaded before her in the same match then throws her articles under its retail needle, chain and vanish kinds. Here MU's code (calling `ftSk_Init_OnLoad` as is) made Sheik's needle charge fail `assertion "jobj" failed` (`jobj.h:386`) in a Sheik (port 1) and Chun-Li (port 2) match (`out/cn_sheik_after/`, first build). Nothing of hers creates those kinds; the rule is that a retail fighter is unaffected |
| The Kirby shot's creator result is tested; a failed creation logs `[ak] Kirby (Chun-Li) shot: item kind N was not created` and returns (native addition) | `chunli_kirby.c` | the hat's code (`+04C4`) does not test it, then passes NULL on; MU's own spawn in `chunli_items.c` already does the same |
| `<dolphin/os.h>` included | `chunli_kirby.c` | for the line above |
| Comments say ACE 2.0.1 where MU wrote 2.0.0 | `chunli.h` | |
| The mod's own `OSReport("Going to light DTilt")` and two `OSReport("FEIN-UH")` lines dropped | `chunli_attacks.c` | debug chatter, unbounded, printed on every light down tilt and every cancel into up or down special; it only fills the log |
| clang-formatted to the repository's `.clang-format` | all | the style check covers `desktop-melee/` |

Kept from MU: the `[ak] Chun-Li load` line (once) and the `[ak] Chun-Li shot` line (first four
shots).

Checked for the 64-bit class of bug: her attribute block, both shot attribute blocks and the
hat's shot attributes are `DISC_STRUCT` (big-endian, read through `DP`), including the integer
words at +0C and +88; the article list is read as `DiscU32`; no host pointer is stored in a disc
slot (the shot callbacks go to `fp->accessory4_cb` and `fp->deal_dmg_cb`); her fighter variables
are two `s32` at console `fp+2240` and `fp+2244`, past the 8-byte host pointer Zelda's ondeath
clears at `fp->u` (static asserts in `chunli.h`). The MexCPU spoof writes
`mu_ak_kind_from_mex(0x1C)`: `PlCn.dat` stores `0x1C` in its spoof word (`+17F0`, written once by
the load at `+00F0`), an m-ex internal id, Diddy Kong (`PlDd.dat`) on ACE 2.0.1, native kind 35
(`[ak] Chun-Li load: ... CPU poses as kind 35`). Its custom CPU table word (`+1750`) is 0 in the
file and only read (five relocations, all `lwz`), so the custom branch MU leaves out is never
reached.

Read from the ACE 2.0.1 disc (MU's comments say 2.0.0):

- `PlCn.dat` is 366515 bytes, the size MU's `ftCn_SpecialAirN_Coll` tests for 2.0.1 (the shot
  callback is put back below frame 17, not 15).
- It exports ftFunction slots 0, 3 to 11, 21, 23, 24, 25 and 34, the fifteen MU names; all are
  dispatched by the registry (34 through `MU_AK_HOOK_LANDING`); no slot was added. Its move_logic
  has 27 entries (states 341 to 367) whose animation ids, flag words, move ids and callback
  offsets equal MU's table; the eleven retail rows (343, 344, 346, 347, 350, 351, 353, 354, 356,
  358, 365) hold the addresses of retail `ftZd_Init_MotionStateTable` (main.dol `803CFA58`) at
  the same index (365: Zelda's 356), read from the 1.02 disc's main.dol, so the decomp names MU
  uses are the right ones; every camera callback is `800761C8`.
- The load calls `801100EC` (`lis`/`ori`, `bctrl` at `+003C`): the 1.02 main.dol has Sheik's
  onload there (wall jump bit, a 0x74-byte attribute copy, `it_8026B3F8` with kinds 0x4F, 0x50,
  0x55, 0x61), the function after it being `ftSk_Init_80110198`.
- Attributes (`ftDataChunLi` +4, 0x8C bytes) equal MU's comment values; +0C is the integer 23 and
  +88 the integer 4.
- **Item kinds:** MxDt's item lookup for internal 55 has four entries, 344 to 347, and MxDt has no
  default logic for any (all 15 words zero). `itFunction` holds four article slots: 0 and 1
  empty, 2 and 3 with the exports MU names (0 to 10, 12, 13; article 2's shield bounce calls
  `itColl_BounceOffShield` (`80273078`), article 3's does nothing). Special attributes: article 2
  50, 2.65; article 3 60, 2.8 (`[ak] Chun-Li load: shot kinds 346 and 347`).
- No effect file (`effect file -1 (none)`); sound bank 93 (`chun-li.ssm`, 371584 bytes).
- **Kirby:** MxDt names `PlKbCpCn.dat` as her hat (effect 255; `kirby_function` tables 0 to 8 are
  empty for internal 55). Its kbFunction exports 0, 1, 2, 3 and 6 (two states, ground and air,
  `0x00340211` and `0x00340611`); its itFunction holds article 1 only (exports 0 to 9, 12, 13),
  the code MU's `ftKbCn_ShotLogic` carries; the hat's spawn calls the item creator `8026862C`
  (`mu_ak_item_create`).

## Checked (2026-12-12, ACE 2.0.1, macOS, windowed play tests with scripted input)

Screenshots and logs are in the play harness's `out/cn_*/` folders. A temporary trace of every
motion state change (with the last frame, the hit flag and the buttons) and of each hit and A/B
press (removed) told the states apart.

- Boot on ACE: `[ak] kind 62: PlCn.dat (ftDataChunLi), PlCnAJ.dat with 311 animations, 6
  costumes, effect file -1 (none)` and `[ak] Chun-Li (PlCn.dat): kind 62, ready`
  (`out/cn_smoke/`).
- Neutral B (341 ground, 342 air): the shot (item kind 346, speed 2.65, 50 frames) hit Mario (8%);
  the air one landing into 341 (`out/cn_specials/`).
- B + A (367): B, then A with B held in the shot's first frames: the second shot (item kind 347,
  speed 2.8, 60 frames) (`out/cn_moves1/`).
- Side B (345 ground, 348 air, then 359 or 360, then 361 or 362): the ground kick hit Mario off
  the stage; running off the edge it goes on as 360 and 362; the air one carries her off the
  stage when aimed at the edge (`out/cn_specials/`, `out/cn_airtime/`).
- Up B (349 ground, 352 air): rising, the special fall (35) and its landing (43)
  (`out/cn_specials/`, `out/cn_jab_hi/`).
- Down B (355 ground, 357 air): the ground kick, the air hop landing into 71
  (`out/cn_specials/`, `out/cn_airtime/`).
- The onframe cancels, each with a hit landed: jab 1 into neutral B at its frame 6 (341, the shot
  fired), into down B (355), up B (349) and side B (345 from frame 12) (`out/cn_jab_n/`,
  `_lw/`, `_hi/`, `_s/`); neutral air into air neutral B at frame 14 (342, landing into 341 at
  frame 13), neutral air into air side B (348 from frame 12), up air into air up B (352), down air
  into air down B (357) (`out/cn_aircx_hi/`, `out/cn_aircx2_n/`, `_s/`, `_lw/`).
- Jab, forward, up and down smash, the five aerials with their landings, taunt (264), one midair
  jump (`out/cn_moves/`).
- Grab, pummel (3%), forward (219), back (220), up (221) and down throw (222)
  (`out/cn_throw_Right/`, `_Left/`, `_Up/`, `_Down/`).
- KO and respawn: walked off the edge, the respawn platform, back on stage (`out/cn_ko/`).
- Costumes `PlCn.dat:0` to `:5`: six different colors with their stock icons; `:6` and `:9` log
  `costume N, but character kind 62 has 6; costume 0` (`out/cn_costume0/` to `5`, `6`, `9`,
  sheet `out/cn_costumes.png`).
- Kirby (`MELEE_DEBUG_VS_CKIND=4`, Chun-Li in port 2): Kirby swallows her and wears her hat
  (`[ak] Kirby: hat of kind 62 from PlKbCpCn.dat ... ftcmd found`, `Kirby copied added fighter
  kind 62 (native ability)`); his copied neutral B, ground and air (states 0 and 1, motion ids
  400 and 401), fires her shot (item kind 345), which hit her (8% to 14%) (`out/cn_kirby/`,
  `out/cn_kirby2/`).
- Results (`MELEE_DEBUG_VS_STOCKS=1`): winning in port 2, her win pose, the CHUN-LI banner, name
  and portrait, camera row from her results file (`y 3.3, x 24.3, zoom 4, clap 1.6`), `name call:
  character kind 62, sound 510054` (`out/cn_results_win/`); losing in port 1, CHUN-LI with her
  portrait under Mario's win (`out/cn_results_loss/`).
- Sheik next to her: Sheik in port 1, Chun-Li in port 2 (`MELEE_DEBUG_VS_CKIND=19`), Sheik's
  needle charge and throw (hitting her to 15%), chain and down B (into Zelda); Zelda in port 1
  turning into Sheik, then needles (15%), chain and up B (`out/cn_sheik_after/`, `out/cn_zelda/`); with MU's
  load this match ended in the assert above. Chun-Li in port 1 with a level 9 CPU Sheik: 5400
  frames, exit 0 (`out/cn_sheik_before/`).
- Chun-Li as a level 9 CPU in four-CPU matches (`MELEE_DEBUG_VS=cpu4`, port 2), costume 0 with
  the trace and costume 3 on the final build: `reached frame 5400`, exit 0, no `CPU table row`
  line; through the MexCPU spoof she used neutral B (5 shots), side B, up B ground and air, was
  KO'd and respawned (`out/cn_cpu1/`, `out/cn_cpu2/`). She did not use a tilt, so 364 and 366
  were not seen from the CPU either.

## Known gaps

- Not reached with the scripted keyboard: the tilts (the keyboard's full stick gives smashes; the
  key driver releases the stick between lines), so the down tilt, the light down tilt 364, its
  chain and cancels, state 366 and its cancels, and the forward, up and down tilt cancels were not
  played by hand; the dash attack; B and A pressed on the same frame.
- Not seen: voice and sound effects were not checked by ear (`chun-li.ssm`, bank 93).
- Not compared with the console: what the CPU code does with `fp->kind` set to the native kind
  behind internal 0x1C (Diddy Kong's) where it compares kinds by name (inferred from MU's and
  m-ex's code, as for Tails, B. Falcon and Blastoise); a Sheik loaded before her on the console
  (her articles under Sheik's kinds, see Adaptations).
- MU has no notes for her; MU's own comment calls her ready after "the 0.9 scripted matches".
