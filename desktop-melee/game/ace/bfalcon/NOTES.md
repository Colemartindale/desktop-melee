<!-- SPDX-License-Identifier: GPL-3.0-or-later -->
# Blood Falcon (ACE)

ACE 2.0.1's Blood Falcon (`PlBF.dat`, m-ex `ftDataBloodF`, internal 45, external 44), native C.
The first ACE fighter ported. Process: `docs/desktop-melee/akaneia-fighters.md`.

## Source

- Melee Unlocked, `sourceport/game/ace/bfalcon/`, commit
  `6bd5b51516051761228e386d79a7589cb346fd0a`. Copyright (C) 2026 Hero88go and the Melee Unlocked
  contributors, GPL-3.0-or-later.
- Imported: `bfalcon.h` (his six added states, his fighter variables), `bfalcon.c` (descriptor,
  load, respawn, frame, move_logic, the m-ex MexCPU spoof) and `bfalcon_specials.c` (the
  callbacks that are his own: the chargeable neutral special, the aerial side special's ledge
  grab, the down special's rebound). MU has no notes file for him.
- A clone of Captain Falcon: every slot `PlBF.dat` does not export takes the m-ex default, which
  MxDt names as Captain Falcon's retail function (the registry finds it, `mu_ak_fighters.c`
  `default_kind`; no `[ak] m-ex default ... left empty` line for him), and his state table is
  Captain Falcon's 23 rows with seven callbacks replaced plus six of his own.

## Adaptations

Each is a difference between Melee Unlocked's decomp and build and ours. No behavior changes,
except where a value would not survive our kind numbering (marked).

| Change | Where | Why |
|---|---|---|
| SPDX line and Melee Unlocked credit at the top of each file | all | repository rule for ported files |
| `unifdef` and `mu_disc.h` treatment: nothing to do (no such branches, no disc reads) | all | same treatment as the other fighters |
| While his CPU step runs he poses as `mu_ak_kind_from_mex(2)` instead of `Ft_Kind_Captain` (kind numbering) | `bfalcon.c` | m-ex's 2 is an internal id; the native kind behind it is the one `MU_AK_CPU_KIND` maps back to row 2. For a retail id the two are the same kind, so the value is unchanged; written this way so the spoof does not depend on that (Tails's case, `akaneia/tails/NOTES.md`) |
| clang-formatted to the repository's `.clang-format` | all | the style check covers `desktop-melee/` |

Checked for the 64-bit class of bug: his fighter variables are two `s32` words at console
`fp+22F8` and `fp+22FC` inside `fp->u` (static asserts in `bfalcon.h`); he reads nothing from the
disc himself (Captain Falcon's code reads his `ftCaptain_DatAttrs` through `PUSH_ATTRS`, as for
the retail file); no host pointer is stored anywhere.

Read from the ACE 2.0.1 disc (MU's comments say 2.0.0): `PlBF.dat` exports ftFunction slots 0, 1,
3 and 23 (onload, ondeath, move_logic, onframe), all already dispatched; no slot was added. His
move_logic has 29 entries (states 341 to 369, animation ids 295 to 323) and its relocations put
his own code at the offsets MU names (+04B0, +088C, +0C68, +0CD0, +0D38, +0D4C, +0DC0, +0E18,
+0E58, +0ECC, +0F44), the rest at retail addresses, and the camera callback of every row at
`800761C8` (`ftCamera_UpdateCameraBox`). Effect file 43 (`EfBfData.dat`); his sound bank is the
retail `captain.ssm` (MxDt ssm id 6), which ACE enlarges (448000 sample bytes against 443328,
sized from the disc at boot); no articles; MxDt gives him no Kirby hat file and no Kirby
functions (internal 45 is empty in `kirby_function` tables 0 to 8, cap file `-`, effect 255).

Captain Falcon's retail code picks effects and the side special's flag by `ftLib_GetKind`
(`Ft_Kind_Captain`, `Ft_Kind_Ganon`, `default`); B. Falcon's kind takes the `default` branch here
as his internal id 45 does on the console (inferred from the code, not compared on Dolphin), so
those code-spawned retail effects (1167, 1169, 0x490) are skipped for him; his own effects come
from his animation scripts (5000 + n, effect file 43). Unchanged.

## Checked (2026-12-12, ACE 2.0.1, macOS, windowed play tests with scripted input)

Screenshots and logs of each run are in the play harness's `out/bf_*/` folders. A temporary trace
of every motion state change with its last frame, percent, charge and jump count (removed) told
the states apart.

- Boot on ACE: `[ak] kind 52: PlBF.dat (ftDataBloodF), PlBFAJ.dat with 324 animations, 6
  costumes, effect file 43 (EfBfData.dat)` and `[ak] B. Falcon (PlBF.dat): kind 52, ready`;
  effect 5001 resolves to model 43001 of effect file 43 (`out/bf_smoke/`).
- Neutral B (`out/bf_specials/`, `out/bf_keep/`): the punch (347) with no input runs to frame 190,
  costs 1 + 1 + 1 + 2 percent (frames 30, 60, 90, 120) and keeps a charge of 3, after which he wears the charged color; B in
  the first window goes to 366 (hit Mario, 6%), B at about frame 75 to 368 (17%), B past frame
  120 to 364 (KO'd Mario); with a kept charge the aerial punch (348) releases at once into 365,
  which lands into 364, and the charge is cleared; the aerial punch landing into 347.
- Side B: ground start (349) and the hit (350, the uppercut, 7%) (`out/bf_sb2/`); ground start
  missing and running off the edge into the special fall (`out/bf_specials/`); air start (351)
  and its hit (352) (`out/bf_airs2/`).
- Up B: ground (353), catching Mario (355) and the throw (356, 5% then 10%) (`out/bf_hi2/`);
  air (354) (`out/bf_specials/`).
- Down B: ground (357) hitting Mario (12%) into his rebound (363, the backflip, then fall and
  landing) (`out/bf_lw/`); air (359) and its landing (360) (`out/bf_airlw/`).
- Jab (2%), forward smash (22%), up and down smash, the five aerials (back air KO'd Mario),
  taunt (264), one midair jump (a third jump press does nothing; `max_jumps` 2)
  (`out/bf_moves/`).
- Grab, pummel (3%), forward (219, KO'd Mario off the edge), back (220), up (221, Mario from 0% to 7%) and
  down throw (222, Mario from 3% to 12%) (`out/bf_throwq_Right/`, `out/bf_grab2/`, `out/bf_throwq_Up/`,
  `out/bf_throw_Down/`); with a pummel first, the idle Mario breaks out (218) before a forward or
  up throw (`out/bf_throw_Right/`, `out/bf_throw_Up3/`).
- KO and respawn (side B off the edge, `out/bf_specials/`).
- Costumes `PlBF.dat:0` to `:5`: six different colors with their stock icons; `:6` and `:9` log
  `costume N, but character kind 52 has 6; costume 0` (`out/bf_costume0/` to `5`, `6`, `9`,
  sheet `out/bf_costumes.png`).
- Kirby (`MELEE_DEBUG_VS_CKIND=4`, B. Falcon in port 2, 2026-12-15): Kirby inhales and swallows
  him (8%) and gets Captain Falcon's hat and Falcon Punch, which hits him (8% to 31%, 8% to 35%
  with the fire): `[ak] Kirby: added fighter kind 52 has no Kirby entry; he copies retail kind 2`
  (`out/kby_bf/`, `out/kby_bf2/`); the air Falcon Punch hits too (8% to 31%,
  `out/kby_bf6/`, a temporary trace showed ground and air entries with copied kind 2). The disc has no hat file and no Kirby
  functions for him; the descriptor's `MU_AK_KIRBY_FROM_BASE` makes Kirby copy the retail
  fighter his MxDt defaults name (`mu_ak_base_kind`, Captain Falcon), and Captain Falcon's hat
  file loads with his (see Known gaps for the console).
- Results (`MELEE_DEBUG_VS_STOCKS=1`): winning in port 2, his win pose, the B.FALCON banner,
  name and portrait, `name call: character kind 52, sound 510054`, camera row from his results
  file (`y -2.6, x 15.6, zoom 3.8, clap 1.48`) (`out/bf_results_win/`); losing in port 1,
  B.FALCON with his portrait under Mario's win (`out/bf_results_loss/`).
- B. Falcon as a level 9 CPU in a four-CPU match (`MELEE_DEBUG_VS=cpu4`,
  `DESKTOP_MELEE_AK_P2`), twice with the trace and once on the final build: `reached frame
  5400`, exit 0 (`out/bf_cpu1/`, `out/bf_cpu2/`, `out/bf_cpu3/`). Through the MexCPU spoof he
  reads Captain Falcon's CPU rows and used side B (hitting), up B (catches and throws), down B,
  was KO'd and respawned; no `CPU table row` line.
- The CPU row guard (`MU_AK_CPU_LIST`, first exercised here): a build with the spoof switched off
  (temporary, reverted) let him read the rows of his own internal id 45, past PlCo.dat's 32:
  `[ak] CPU table row 41B40000 is no list in PlCo.dat; read as an empty list` (41B40000 is the
  float 22.5 of the x20 table), and the four-CPU match ran 5400 frames, exit 0, with him using
  neutral B (347, 348, 366), side B, up B with catches and throws (`out/bf_cpu_noguardspoof/`).

## Known gaps

- Not reached with the scripted keyboard: the aerial side B's own ledge grab (his +0C68 and
  +0CD0 callbacks past frames 39 and 25; three tries fell short or went off the wrong side), the
  dash attack (the run ended before the press), the tilts (the keyboard's full stick gives
  smashes), a ground punch released straight from a kept charge (the aerial one was seen), the
  hit that clears the charge in the punch's first window.
- Not seen: the punch's jump cancel from frame 145, the Z/R/L drop; the down B rebound off a
  shield; voice and sound effects were not checked by ear (`captain.ssm`, retail ids).
- Kirby's copy of him differs from the console on purpose. On the console Kirby stores his
  internal id as the ability: with every `kirby_function` slot empty and cap file `-`, he gets no
  hat and his neutral special stays the inhale (inferred from m-ex's Kirby patches and the retail
  code they hook, not run on Dolphin). Here he gets Captain Falcon's copy instead.
- Not compared with the console: the retail effects Captain Falcon's code skips for a kind it does
  not name (see above).
- MU has no notes for him; MU's own comment calls him ready after "the 0.9 scripted matches".
