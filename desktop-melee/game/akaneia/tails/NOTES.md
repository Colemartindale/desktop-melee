<!-- SPDX-License-Identifier: GPL-3.0-or-later -->
# Tails (Akaneia)

Akaneia's Tails (`PlTs.dat`, m-ex `ftDataTails`), native C. Process:
`docs/desktop-melee/akaneia-fighters.md`.

## Source

- Melee Unlocked, `sourceport/game/akaneia/tails/`, commit
  `6bd5b51516051761228e386d79a7589cb346fd0a`. Copyright (C) 2026 Hero88go and the Melee Unlocked
  contributors, GPL-3.0-or-later.
- Imported: `tails.c` (descriptor, move_logic, load, respawn, destroy, item and eye callbacks,
  landing, double jump), `ftTs.h`, `ftTs_types.h`, `ftTs_hooks.h`, `ftTs_specialn.c` (energy
  shot), `itTs_shot.c` (the shot article, Tails's and Kirby's), `ftTs_specials.c` (tail spin),
  `ftTs_specialhi.c` (flight), `ftTs_speciallw.c` (spin dash), `ftTs_visual.c` (tail ball, spin
  trail, effect and particle colors, mouth, win voice), `ftTs_cpu.c` (m-ex MexCPU: his own CPU
  tables and special steering) and `tails_kirby.c` (Kirby's copy ability, `PlKbCpTs.dat`). Their
  `NOTES.md` is kept as `NOTES.upstream.md` (unchanged).

## Adaptations

Each is a difference between Melee Unlocked's decomp and build and ours. No behavior changes,
except where a value would not survive a 64-bit host or our kind numbering (marked).

| Change | Where | Why |
|---|---|---|
| SPDX line and Melee Unlocked credit at the top of each file | all | repository rule for ported files |
| `unifdef -DMU_AKANEIA_FIGHTERS -DMU_AK_HAVE_ITEM_CREATE -DMU_NATIVE` (no effect: these files have no such branches) | all | same treatment as the other fighters |
| `#include <mu_disc.h>` removed | `ftTs_types.h` | their disc pointer header; ours is `pc/disc.h`, force-included |
| `ftCollisionBox_BE` becomes `ftCollisionBoxDisc`; `box = ftCollisionBox_FromDisc(&x)` becomes `ftCollisionBox_FromDisc(&box, &x)` | `ftTs_types.h`, `ftTs_specialn.c`, `ftTs_specials.c`, `ftTs_speciallw.c`, `tails_kirby.c` | our decomp's disc-layout type and our helper's signature |
| `DP(x)` with one argument becomes `DP(T, x)`; `DISC_GET(T, x)` becomes `DP(T, x)`; `DISC_NULL(x)` becomes `DP(T, x) == NULL`; the article list `ft_data->x48_items` (MU: `Fighter_VoidSlot`) and the part animation list `ft_data->x1C` are read as `DiscU32` and their entries as `DP(T, list[i].v)` | `tails.c`, `itTs_shot.c`, `ftTs_visual.c`, `tails_kirby.c` | our `DP` takes the target type; same as the other fighters |
| `fp->x594_s32`, `fp->x597_bits`, `x3E4_fighterCmdScript.u` become `fp->x594.x594_s32`, `fp->x594.x0_1.x597_bits`, `x3E4_fighterCmdScript.x8.u`; `dynamics->dynamicsNum` becomes `dynamics->x0.dynamicsNum`; `&DP(dynamics->ftDynamicBones)->array[i]` (`BoneDynamicsDescDisc`) becomes `&DP(BoneDynamicsTemplate, dynamics->x0.ftDynamicBones)[i]` | `tails_kirby.c` | our field names and dynamics types (as in `sonic_kirby.c`, `dedede_kirby.c`) |
| `xDAA_flag.b7` becomes `xDAA.xDAA_flag.x0.b7` | `ftTs_visual.c` | our `Item` bitfield names |
| `<melee/gm/gmresultplayer.static.h>` becomes `<melee/gm/gmresultplayer.h>` | `ftTs_visual.c` | our decomp's header |
| The CPU table slots are `DiscU32`/`DiscF32` read and restored through `.v` (MU: `Fighter_VoidSlot`, `be_f32`, `BEV`, `.raw`); Tails's own tables go in with `DP_SET`, which registers a host address above 4 GB and `DP` resolves it (64-bit) | `ftTs_cpu.c` | MU's `DISC_SET` stores the address in 32 bits; Tails's tables are static host data, outside MEM1 |
| While his CPU step runs, Tails poses as `mu_ak_kind_from_mex(0x20)` instead of kind `0x20` (kind numbering) | `ftTs_cpu.c` | m-ex's `0x20` is an internal id (the console's `fp->kind`; King Dedede on Akaneia), and the borrowed PlCo rows are written at index `0x20`. Our native kind `0x20` is Sandbag, whose rows `MU_AK_CPU_KIND` reads at `0x28`, so the borrowed rows would not be the ones read. The kind behind internal `0x20` reads them at `0x20`, as on the console |
| `#include "../mu_ak_fighter.h"` | `ftTs_cpu.c` | `mu_ak_kind_from_mex` |
| A static assert that the shot's variables fit `ip->xDD4_itemVar` (64-bit) | `itTs_shot.c` | `owner` is a host pointer; the fighter and motion variables already had theirs |
| clang-formatted to the repository's `.clang-format` | all | the style check covers `desktop-melee/` |

Outside this folder: `mu_ak_cpu_process` (m-ex MexCPU_Process: the game's CPU step with Tails's
decision code after the floor checks, without the Ice Climbers partner sync) is MU's
`ftCo_0A01.c` hunk, added at the end of `ftCo_800B3900` in
`src/melee/ft/kinds/ftCommon/ftCo_0A01.c` (tagged `desktop-melee`; the file was already listed in
`licenses/LICENSE.md`) because the steps it calls are file-private there, and declared in
`akaneia.h`. Nothing else outside this folder changed.

Checked for the 64-bit class of bug: the fighter, motion and item variables hold host pointers
(`HSD_GObj*`, the trail buffers) and fit `fp->u`, `fp->mv` and `ip->xDD4_itemVar` (static
asserts in `tails.c`, `ftTs_types.h` and `itTs_shot.c`; the last one added here); Kirby's shot slot (`ftKbTs_ShotSlot`, 8 bytes) fits
`fp->u.kb.x44`; every structure read from the disc (attributes, shot attributes, Kirby ftcmd
entries, CPU records) is `DISC_STRUCT`, and the costume color table is bytes only.

`PlTs.dat` exports ftFunction slots 0 to 11, 13 to 18, 21 to 26, 32 and 34 (read from the file's
`ftFunction` table; `PlKbCpTs.dat` has none); all were already dispatched (32 through
`MU_AK_HOOK_DOUBLEJUMP`, 34 through `MU_AK_HOOK_LANDING`); no slot was added. His move_logic table
matches the file's (33 entries: animation ids 0x127 to 0x148 and 0xE, flags and move ids). Effect
file 28 (`EfTsData.dat`), sound bank 74 (`tails.ssm`); the shot is item kind 284, Kirby's shot
285.

Upstream's `OSReport` lines (`tails_kirby.c` bring-up log) are kept.

## Checked (2026-12-12, Akaneia 1.0.1, macOS, windowed play tests with scripted input)

Screenshots and logs of each run are in the play harness's `out/tails_*/` folder. A temporary
trace of every motion state change and of the costume color table (removed) told the states
apart.

- Boot: `[ak] kind 40: PlTs.dat (ftDataTails), PlTsAJ.dat with 329 animations, 7 costumes,
  effect file 28 (EfTsData.dat)` and `[ak] Tails (PlTs.dat): kind 40, ready`; `tails.ssm` (bank
  74) loads and his 5000 + n sounds play as 740000 + n; effect 5005 resolves to model 28005,
  6009 and 6010 to particles of effect file 28.
- Neutral B, energy shot: ground (341) and air (342); the shot (item kind 284) flies and hits
  Mario (6%) (`out/tails_specials3/`, `out/tails_specials/`).
- Side B, tail spin: ground start, loops and end (360, 362, 361), air (367, 369, 368)
  (`out/tails_specials/`, `out/tails_smoke/`); on the final build, the ground spin hit Mario
  several times, 0 to 4 to 15%, and launched him (`out/tails_sideb/`).
- Up B, flight: ground and air start (343, 344), flying (345), flapping on B down to an empty
  tank and the tired fall (346), the special landing (`out/tails_specials2/`).
- Down B, spin dash: start, charge, end without a level (348, 352, 349); charge to level 0 and
  release into the roll (353), which hit Mario (4%, 7%); rolling off the edge into the roll jump
  (355); the air version's start, charge and end without a level (350, 352, 351)
  (`out/tails_specials/`, `out/tails_specials2/`, `out/tails_specials3/`).
- Jab, dash attack (four tries, both directions, motion 50), forward, up and down smash, neutral,
  forward, back, up and down air, taunt (`out/tails_moves/`, `out/tails_da/`); one midair jump
  (`max_jumps` 2 in his file) (`out/tails_mj/`).
- Dash grab, pummel (3%), forward (6%), back (6%), up (6%) and down throw (9%)
  (`out/tails_throw_Right/`, `_Left/`, `_Up/`, `_Down/`, sheet `out/tails_throws_bd.png`).
- Costumes `PlTs.dat:0` to `:6`: seven different colors on screen, each with its stock icon; `:7`
  and `:9` log `costume N, but character kind 40 has 7; costume 0` (`out/tails_costumes/`).
- KO and respawn: off the edge and the respawn platform (`out/tails_specials2/`,
  `out/tails_specials3/`).
- Kirby (`MELEE_DEBUG_VS_CKIND=4`, Tails in port 2): Kirby inhales Tails and wears his ears and
  tails (`PlKbCpTs.dat`, 2 dynamic bones); his energy shot, air (401) and ground (400) twice, with
  the helicopter effect on the hat, creates item kind 285 and hits Tails (8%, 6%)
  (`out/tails_kirby/`).
- Results (`MELEE_DEBUG_VS_STOCKS=1`): Tails losing in port 1 shows TAILS with his portrait;
  Tails winning in port 2 shows him flying into the win pose, the TAILS banner and the name call
  (sound 510061); camera row from his results file (`y 0, x 11.6, zoom 3.35`); the same against
  Sonic in port 1 (`out/tails_results_loss/`, `out/tails_results_win/`,
  `out/tails_results_win2/`, `out/tails_results_sonic/`).
- Tails as a level 9 CPU in a four-CPU match (`MELEE_DEBUG_VS=cpu4`, `DESKTOP_MELEE_AK_P2`),
  twice on the final build: `reached frame 5400`, exit 0, no panic (`out/tails_cpu/`,
  `out/tails_cpu2/`). In a third run with the trace (`out/tails_cpu_trace/`) he used the energy
  shot, the spin dash with turns and roll jumps (the MexCPU steering), the ground and air tail
  spin, was KO'd and respawned.

## Known gaps

- Not reached with the scripted keyboard: spin dash levels 1 and 2 (revving needs B pressed while
  down is held; each input line releases every key for 100 ms, and the stick going neutral
  releases the charge), so the charge particles 6004 to 6006 and the level damage scaling past
  level 0 were not seen; jumping straight out of the charge; the tilts (the keyboard's full stick
  gives smashes).
- Not seen: the side B's spin trail drawn (not told apart in screenshots); the air spin dash's dive (356); the shot reflected, hitting a shield or bouncing; the
  wall bonk (358, 359); the flight's ledge grab; the flight cut short by a hit
  (`hi_fuel_on_hit`).
- Not checked: the win voice line (the sound log is bounded and was spent before the results
  screen), including the alternative line against Sonic; the second win pose variant; the victory
  theme.
- Behavior notes under "Uncertain or deliberately different" in `NOTES.upstream.md` apply
  unchanged.
