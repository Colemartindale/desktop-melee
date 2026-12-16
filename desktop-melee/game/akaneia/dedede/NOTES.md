<!-- SPDX-License-Identifier: GPL-3.0-or-later -->
# King Dedede (Akaneia)

Akaneia's King Dedede (`PlDe.dat`, m-ex `ftDataDedede`), native C. Process:
`docs/desktop-melee/akaneia-fighters.md`.

## Source

- Melee Unlocked, `sourceport/game/akaneia/dedede/`, commit
  `6bd5b51516051761228e386d79a7589cb346fd0a`. Copyright (C) 2026 Hero88go and the Melee Unlocked
  contributors, GPL-3.0-or-later.
- Imported: `dedede.c` (descriptor, load, respawn, item and eye callbacks, state change, double
  jump), `ftDe.h`, `ftDe_MotionStates.c` (move_logic), `ftDe_SpecialN.c` (inhale),
  `ftDe_SpecialNCapture.c` (the inhaled fighter or item, the star spit), `ftDe_SpecialS.c` (Gordo
  Throw), `ftDe_SpecialHi.c` (Super Dedede Jump), `ftDe_SpecialLw.c` (Jet Hammer),
  `itDe_Articles.c` (spit star, Gordo, Up B landing star) and `dedede_kirby.c` (Kirby's copy
  ability, `PlKbCpDe.dat`). Their `NOTES.md` is kept as `NOTES.upstream.md` (unchanged; its "none
  of it has been run yet" predates this port).

## Adaptations

Each is a difference between Melee Unlocked's decomp and build and ours. No behavior changes,
except where a value would not survive a 64-bit host (marked).

| Change | Where | Why |
|---|---|---|
| SPDX line and Melee Unlocked credit at the top of each file | all | repository rule for ported files |
| `unifdef -DMU_AKANEIA_FIGHTERS -DMU_AK_HAVE_ITEM_CREATE -DMU_NATIVE` (no effect: these files have no such branches) | all | same treatment as the other fighters |
| `#include <mu_disc.h>` removed | `ftDe.h` | their disc pointer header; ours is `pc/disc.h`, force-included |
| `<MSL/math.h>` becomes `<math.h>` | `ftDe_SpecialS.c`, `ftDe_SpecialNCapture.c`, `itDe_Articles.c` | our decomp has no MSL headers on PC |
| `Vec3_BE` becomes `DiscVec3`; `BE_VEC3(x)` becomes `DISC_VEC3_GET(dst, x)` | `ftDe.h`, `ftDe_SpecialHi.c` | our disc-layout vector and copy helper |
| `DP(x)` with one argument becomes `DP(T, x)`; `DISC_GET(T, x)` becomes `DP(T, x)`; `DISC_NULL(x)` becomes `DP(T, x) == NULL`; the article list `ft_data->x48_items` is read as `DiscU32` and its entries as `DP(Article, items[i].v)` | `dedede.c`, `ftDe_SpecialLw.c`, `ftDe_SpecialHi.c`, `ftDe_SpecialS.c`, `ftDe_SpecialNCapture.c`, `itDe_Articles.c`, `dedede_kirby.c` | our `DP` takes the target type; same as the other fighters |
| `ftDe_OverlaySlot` is `DiscU32` (was `DISC_PTR(struct Fighter_804D653C_t)`), read as `.v` | `ftDe.h`, `dedede.c`, `ftDe_SpecialLw.c` | outside a `DISC_STRUCT` our `DISC_PTR` is a host-order `uint32_t`, so the color overlay list was read byte-swapped and `lb_800144C8` faulted on the first Jet Hammer hold (crash report, `ftDe_OnActionStateChange` dedede.c:178); MU's `DISC_PTR` is big-endian everywhere |
| `ecb_source.x10C_joint` becomes `ecb_source.x4.x0.x10C_joint` | `dedede.c` | our `ECBSource` union |
| `fp->throw_flags` becomes `fp->x2210.throw_flags` | `ftDe_SpecialN.c`, `ftDe_SpecialHi.c`, `dedede_kirby.c` | our `Fighter` keeps it in a named union |
| `x44_flag.b0`, `xDD0_flag.b1`, `xDCE_flag.b7` become `x44_flag.x0.b0`, `xDD0_flag.x0.b1`, `xDCE_flag.x0.b7`; `fp->x221B_b5`, `x221B_b7` become `fp->x221B.x221B_b5`, `x221B_b7`; `thrownkirby.x18_b0`, `x18_b1` become `thrownkirby.x18_u.x0.x18_b0`, `x18_b1` | `ftDe_SpecialHi.c`, `ftDe_SpecialS.c`, `ftDe_SpecialNCapture.c` | our `SpawnItem`, `Item`, `Fighter` and motion var bitfield names |
| `fp->x594_s32`, `fp->x597_bits`, `x3E4_fighterCmdScript.u` become `fp->x594.x594_s32`, `fp->x594.x0_1.x597_bits`, `x3E4_fighterCmdScript.x8.u` | `dedede_kirby.c` | our field names (as in `common/mu_ak_kirby.c`) |
| `thrownkirby.thrower_gobj` written and read directly (MU: `mu_addr32` and `MU_Z`) | `ftDe_SpecialNCapture.c` | our decomp keeps it as a native `Fighter_GObj*` |
| `itDe_GordoVars.dedede` is `HSD_GObj*` (MU: `u32` through `mu_addr32` and `MU_Z`) (64-bit) | `ftDe.h`, `ftDe_SpecialS.c`, `itDe_Articles.c` | MU's build keeps every address below 4 GB; here a host pointer would be truncated |
| clang-formatted to the repository's `.clang-format` | all | the style check covers `desktop-melee/` |

No shared file and no `src/` file changed for Dedede. `PlDe.dat` exports ftFunction slots 0 to 11,
13 to 18, 21 to 25 and 32 (read from the file's `ftFunction` table); all were already dispatched
(32 through `MU_AK_HOOK_DOUBLEJUMP`). His move_logic table matches the file's (55 entries: animation
ids, flags and move ids). Effect file 27 (`EfDeData.dat`), sound bank 72 (`dedede.ssm`); the Gordo
is item kind 280 and the Up B landing star 281.

Upstream's `OSReport` lines (`dedede_kirby.c` bring-up log) are kept.

## Checked (2026-12-12, Akaneia 1.0.1, macOS, windowed play tests with scripted input)

Screenshots and logs of each run are in the play harness's `out/dedede_*/` folder. A temporary
trace of every motion state change, the victim's hold timer and the Gordo's callbacks (removed)
told the states apart.

- Boot: `[ak] kind 39: PlDe.dat (ftDataDedede), PlDeAJ.dat with 342 animations, 7 costumes,
  effect file 27 (EfDeData.dat)` and `[ak] King Dedede (PlDe.dat): kind 39, ready`; `dedede.ssm`
  (bank 72) loads and his 5000 + n sounds play as 720000 + n; effects 5000 and 6000 to 6009
  resolve to effect file 27.
- Neutral B, inhale: ground and air start, loop and end; Mario pulled in, eaten (Mario in
  CaptureKirby, CaptureWaitKirby), Dedede carrying him: turn, walk (the three walk speeds), the
  full-mouth jump and its landing (`out/dedede_inhale/`); spit: Mario rides the star, takes 10%
  and lands (states 290 then 292) (`out/dedede_spit/`). Held past the 250 frame hold time Mario
  breaks out (CaptureCut, CatchCut), as the code says (`out/dedede_inhale/06_spit.png`).
- Side B, Gordo: pulled out and thrown forward, up (high arc) and down (low bounce), air version;
  each Gordo flies, bounces and goes away; it hit Mario 12% and 10% (`out/dedede_gordo/`). As a CPU
  Dedede threw 8 Gordos and they hit other fighters 5 times (`out/dedede_cpu2/`).
- Up B, Super Dedede Jump: start, rise, dive, landing with the two landing stars (item kind 281),
  ground and air (`out/dedede_smoke/06_hi_top.png`, `out/dedede_hilw/`).
- Down B, Jet Hammer: start, hold with the jet effect and smoke, uncharged swing; held 3.6 s it
  reaches full charge (HoldMax), the charged flame, the charged swing, and self-damage (3%); the air
  version (`out/dedede_smoke/`, `out/dedede_hilw/05_lw_quick.png`, `out/dedede_lw2/`).
- Jab and rapid jab, dash attack (both directions), forward, up and down smash, neutral, forward,
  back, up and down air, taunt (`out/dedede_moves/`, `out/dedede_moves2/`); four midair jumps
  (states 341 to 344; vanilla Kirby gets five with the same inputs) (`out/dedede_mj/`).
- Grab, pummel (3%), back (10%), down (10%), forward (10%) and up throw (8%)
  (`out/dedede_throws/`).
- Costumes `PlDe.dat:0` to `:6`: seven different colors on screen (red, blue, green, yellow, pink,
  gray, white), each with its stock icon; `:9` logs `costume 9, but character kind 39 has 7;
  costume 0` (`out/dedede_costumes/`).
- KO and respawn: off the edge and the respawn platform (`out/dedede_results_loss/`,
  `out/dedede_cpu/`).
- Kirby (`MELEE_DEBUG_VS_CKIND=4`, Dedede in port 2): Kirby inhales Dedede and wears his hat
  (`PlKbCpDe.dat`); his inhale grabs Dedede, eats him, spits him in the star (8% to 18%), and the
  air version runs (Kirby states 400 to 417) (`out/dedede_kirby/`, `out/dedede_kirby2/`).
- Dedede inhaling Kirby: eaten, spat in the star (10%), lands (`out/dedede_eats_kirby/`).
- Results (`MELEE_DEBUG_VS_STOCKS=1`): Dedede losing in port 1 shows DEDEDE with his portrait;
  Dedede winning in port 2 shows him in the win pose, the DEDEDE banner and the name call (sound
  510060); camera row from his results file (`y 0.1, x 9.1, zoom 3.2`)
  (`out/dedede_results_loss/`, `out/dedede_results_win/`).
- Dedede as a level 9 CPU in a four-CPU match (`MELEE_DEBUG_VS=cpu4`, `DESKTOP_MELEE_AK_P2`),
  twice: `reached frame 5400`, exit 0, no panic; he inhaled and ate, threw Gordos, used the Jet
  Hammer, was KO'd and respawned (`out/dedede_cpu/`, `out/dedede_cpu2/`).

## Known gaps

- Not reached with the scripted keyboard: walking, turning or jumping while charging the Jet
  Hammer (states 387 to 392). Each input line releases every key before the next, so B is let go
  and he swings; the keyboard cannot hold B while changing the stick.
- Not reached: the Up B turn (377, 378) and its ceiling bonk (381); the forward, up and down tilts
  (the keyboard's full stick gives smashes; up with A jumps first).
- Not seen: another fighter, or Dedede himself, hitting a Gordo back (`itDe_Gordo_OnTakeDamage`
  logged nothing in a 5400 frame four-CPU match and three scripted tries, `out/dedede_gordohit/`);
  Dedede inhaling an item (the Gordo or an item; items are off in these matches) and spitting it
  (SpitItem, item kind of article 1).
- Not checked: the Gordo reflected or hitting a shield, the second win pose variant, the victory
  theme.
- Behavior notes under "Deviations" and "Uncertain behaviour" in `NOTES.upstream.md` apply
  unchanged.
