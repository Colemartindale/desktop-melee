<!-- SPDX-License-Identifier: GPL-3.0-or-later -->
# Sonic (Akaneia)

Akaneia's Sonic (`PlSn.dat`, m-ex `ftDataSonic`), native C. Process:
`docs/desktop-melee/akaneia-fighters.md`. Not ACE's "Sonic (BM)" (`PlSc.dat`) or "Metal Sonic"
(`PlNm.dat`), separate fighters not ported yet: their ports need their own folders and prefixes
(for example `sonicbm/`, `mu_ak_sonicbm`; `metalsonic/`, `mu_ak_metalsonic`) so they do not
collide with the names here (`sonic/`, `mu_ak_sonic`, `ftSn_`, `ftKbSn_`, `ftSonic_`). The
services table `mu_ak_sonic_hooks` (`sonic.h`) is shared on purpose: MU's ACE Knuckles code uses
it too.

## Source

- Melee Unlocked, `sourceport/game/akaneia/sonic/`, commit
  `6bd5b51516051761228e386d79a7589cb346fd0a`. Copyright (C) 2026 Hero88go and the Melee Unlocked
  contributors, GPL-3.0-or-later.
- Imported: `sonic.c` (descriptor, move_logic, load, frame and draw hooks), `sonic.h`,
  `sonic_effects.c`, `sonic_specialn.c` (homing attack), `sonic_specials.c` (spin dash),
  `sonic_specialhi.c` (spring jump), `sonic_speciallw.c` (spin charge), `sonic_spring.c` (the
  spring article) and `sonic_kirby.c` (Kirby's copy ability, `PlKbCpSn.dat`). Their `NOTES.md` is
  kept as `NOTES.upstream.md` (unchanged).

## Adaptations

Each is a difference between Melee Unlocked's decomp and build and ours; no behavior changes.

| Change | Where | Why |
|---|---|---|
| SPDX line and Melee Unlocked credit at the top of each file | all | repository rule for ported files |
| `#include <mu_disc.h>` removed | `sonic.h` | their disc pointer header; ours is `pc/disc.h`, force-included |
| `ftCollisionBox_BE` becomes `ftCollisionBoxDisc`; `ftSn_CollBox` copies it with `ftCollisionBox_FromDisc(&box, &x)`; `box = ftCollisionBox_FromDisc(&x)` becomes `ftCollisionBox_FromDisc(&box, &x)` | `sonic.h`, `sonic_kirby.c` | our decomp's disc-layout type and our helper's signature |
| `ftSn_DiscSlot` is `DiscU32` instead of `DISC_PTR(void)`; `DP(x)` with one argument becomes `DP(T, x)` (`DP(void, items[0].v)`, `DP(struct Fighter_804D653C_t, items[1].v)`, `DP(ftSonic_SpringAttrs, ...)`); `DISC_GET(T, x)` becomes `DP(T, x)`; `DISC_NULL(x)` becomes `DP(T, x) == NULL` | `sonic.h`, `sonic.c`, `sonic_spring.c`, `sonic_kirby.c` | our `DP` takes the target type; same as the other fighters |
| `dynamics->dynamicsNum` becomes `dynamics->x0.dynamicsNum`; `&DP(dynamics->ftDynamicBones)->array[i]` (`BoneDynamicsDescDisc`) becomes `&DP(BoneDynamicsTemplate, dynamics->x0.ftDynamicBones)[i]` | `sonic_kirby.c` | our decomp's dynamics types |
| `xDAA_flag.b7` becomes `xDAA.xDAA_flag.x0.b7`; `x21FC_flag.b6` becomes `x21FC_flag.x0.b6`; `x44_flag.b0` becomes `x44_flag.x0.b0`; `xDD0_flag.b0` becomes `xDD0_flag.x0.b0` | `sonic.c`, `sonic_specialhi.c`, `sonic_spring.c` | our `Fighter`, `SpawnItem` and `Item` bitfield names |
| `<melee/gm/gmresultplayer.static.h>` becomes `<melee/gm/gmresultplayer.h>` | `sonic.c` | our decomp's header |
| clang-formatted to the repository's `.clang-format` | all | the style check covers `desktop-melee/` |

Outside this folder, `common/mu_ak_services.c` gets MU's Sonic services back
(`mu_ak_services_apply`, filling `mu_ak_sonic_hooks` with the costume archive, article registry,
article kind and fighter name services), declared in `mu_ak_fighter.h` and called from
`mu_ak_apply` in `mu_ak_fighters.c` as in MU. No `src/` file changed for Sonic.

`PlSn.dat` exports ftFunction slots 0 to 11, 13 to 18, 21 to 25, 32 and 36 (read from the file's
`ftFunction` table); all were already dispatched (32 through `MU_AK_HOOK_DOUBLEJUMP`, 36 through
`MU_AK_HOOK_USMASH`). His move_logic table matches the file's (animation ids and flags). Effect
file 26 (`EfSnData.dat`), sound bank 66 (`sonic.ssm`), the spring is item kind 277.

Upstream's `OSReport` lines (`sonic_kirby.c` bring-up log) are kept.

## Checked (2026-12-12, Akaneia 1.0.1, macOS, windowed play tests with scripted input)

Screenshots and logs of each run are in the play harness's `out/sonic_*/` folder.

- Boot: `[ak] kind 38: PlSn.dat (ftDataSonic), PlSnAJ.dat with 321 animations, 7 costumes,
  effect file 26 (EfSnData.dat)` and `[ak] Sonic (PlSn.dat): kind 38, ready`; `sonic.ssm`
  (bank 66) loads and his 5000 + n sounds play as 660000 + n; effects 5000 to 5007 and 6001
  resolve to effect file 26.
- Neutral B, homing attack: with no target, the charge ball and the dive with its dust; with Mario
  in range, the charge, the homing dash, the hit (8%) and the rebound (`out/sonic_specials/`).
- Side B, spin dash: hold (ball with dust), release on B, shield cancel, full charge stored (blue
  glow on his feet) and released straight into the dash next time, air version; the dash hits
  Mario (5%) (`out/sonic_sb/`, `out/sonic_sdash3/`).
- Up B, spring: the spring (item kind 277) appears on the ground, he bounces off it; the air
  version drops the spring to the floor; it goes away after its 100 frame lifetime; he bounces on
  his own spring when he falls onto it (a temporary trace, removed, logged the bounce)
  (`out/sonic_spring/`, `out/sonic_spring2/`).
- Down B, spin charge: charge, roll (ball with trail, hit Mario 4%), jump out of the roll (hit
  Mario 3%), air version dives and lands into the roll (`out/sonic_lw/`, `out/sonic_lw2/`).
- Jab, forward, up and down smash, neutral, forward, back, up and down air, taunt
  (`out/sonic_moves/`, `out/sonic_moves2/`); run speed from a trace (dash 2.5, initial 1.75, walk
  1.4).
- Dash attack: four tries with `!Right 50` then `!Right+X 60` (and three other timings) each
  went dash, run and dash attack (motions 20, 50), in both directions (`out/sonic_da2/`).
- Grab, pummel (3%), forward (10%, KO off the right edge), back (10%), up (6%) and down throw (3%
  then 10%) (`out/sonic_grab/`, `out/sonic_throw_*/`, sheet `out/sonic_throws.png`).
- Costumes `PlSn.dat:0` to `:6`: seven different colors on screen, each with its stock icon; `:9`
  logs `costume 9, but character kind 38 has 7; costume 0` (`out/sonic_costumes.png`).
- KO and respawn: `SCORE -1`, the respawn platform (`out/sonic_lw/`, `out/sonic_specials/`).
- Kirby (`MELEE_DEBUG_VS_CKIND=4`, Sonic in port 2): Kirby inhales Sonic, wears his quills
  (`PlKbCpSn.dat`, 6 dynamic bones), and his homing attack charges, homes onto Sonic, hits (8% to
  16%) and rebounds (states 400 to 408); the air version charges (`out/sonic_kirby/`).
- Results (`MELEE_DEBUG_VS_STOCKS=1`): Sonic losing in port 1 shows SONIC with his portrait;
  Sonic winning in port 2 shows him in the win pose, the SONIC banner, his voice (660013) and the
  name call (sound 510059); camera row from his results file (`y -0.9, x 14.3, zoom 3.35`)
  (`out/sonic_results_loss/`, `out/sonic_results_win/`).
- Sonic as a level 9 CPU in a four-CPU match (`MELEE_DEBUG_VS=cpu4`, `DESKTOP_MELEE_AK_P2`):
  `reached frame 5400`, exit 0, no panic; he used the homing attack, the spring (four times) and
  the spin charge, fought, was KO'd and respawned (`out/sonic_cpu/`).

## Known gaps

- Not seen: another fighter bouncing on Sonic's spring. The bounce is the generic stomp path
  (`ftSn_Spring_JumpedOn`). With a temporary trace in it (removed), three four-CPU matches with
  Sonic in port 2 (5400 frames each, 4 to 5 springs a match), a run with a CPU Mario next to 14
  springs, and a scripted try at up-throwing Mario onto a spring logged no bounce by any other
  fighter (`out/sonic_cpu/`, `out/sonic_spring_cpu/`, `out/sonic_cpu_s2/`, `out/sonic_cpu_s3/`,
  `out/sonic_spring_mario2/`).
- Not reached with the scripted keyboard: mashing B to raise the spin charge level, and jumping
  straight out of the charge. Each input line releases every key for 100 ms before the next, so
  back-to-back `Down+Z` lines go spin charge start, end, Wait, and again (motions 360, 361, 14),
  never the mash state 364; `Z` lines alone start the homing attack (341) (`out/sonic_mash/`).
- Up smash draws a wide band in the costume's color under the ball (`out/sonic_moves/09_usmash_a.png`).
  This is the console's look too, not a port difference: on Akaneia 1.0.1 in Dolphin, read through
  the GDB stub at the frame on screen, the trail joints carry the same rotate.z (about 1.56 rising)
  and the same matrices as here, and four Dolphin captures show the same band
  (`work/gdb/f_zoom.png`, `work/gdb/live_sheet.png`, `work/gdb/live2_sheet.png`). It is the trail,
  effect 5001 (26001): an additive hexagonal tube of radius 5 skinned to two joints rotated to the
  travel angle (`ftSn_SpawnTrailEffectAt`). An earlier screen recording (`out/dolphin/vf3`) that
  showed a thin line was not reproducible and is set aside.
- Not checked: the homing attack's wall or ledge rebounds, the spring hit by an attack, the
  second win pose variant, the victory theme.
- Behavior notes in `NOTES.upstream.md` apply unchanged.
