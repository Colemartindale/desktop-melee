<!-- SPDX-License-Identifier: GPL-3.0-or-later -->
# Lucas (Akaneia)

Akaneia's Lucas (`PlLc.dat`, m-ex `ftDataLucas`), native C. Process:
`docs/desktop-melee/akaneia-fighters.md`. Not ACE's "Lucas TDX" (`PlLc2.dat`), a separate
fighter not ported yet: its port needs its own folder and prefixes (for example `lucas2/`,
`mu_ak_lucas2`, `ftLc2_`) so it does not collide with the names here (`lucas/`, `mu_ak_lucas`,
`ftLc_`, `ftKbLc_`).

## Source

- Melee Unlocked, `sourceport/game/akaneia/lucas/`, commit
  `6bd5b51516051761228e386d79a7589cb346fd0a`. Copyright (C) 2026 Hero88go and the Melee Unlocked
  contributors, GPL-3.0-or-later.
- Imported: `lucas.c` (descriptor, move_logic, load and item hooks), `lucas.h`, `lucas_cpu.c`,
  `lucas_attacks4.c`, `lucas_specialn.c`, `lucas_specials.c`, `lucas_specialhi.c`,
  `lucas_speciallw.c`, `lucas_aircatch.c` (Rope Snake tether), `lucas_it_pkfreeze.c`,
  `lucas_it_pkfire.c`, `lucas_it_pkthunder.c`, `lucas_it_misc.c` (stick and snake articles) and
  `lucas_kirby.c` (Kirby's copy ability, `PlKbCpLc.dat`). Their `NOTES.md` is kept as
  `NOTES.upstream.md` (unchanged; its "Nothing here has been built into the DLL or run" and
  "Written, not compiled, not run" lines predate this port).

## Adaptations

Each is a difference between Melee Unlocked's decomp and build and ours; no behavior changes.

| Change | Where | Why |
|---|---|---|
| SPDX line and Melee Unlocked credit at the top of each file | all | repository rule for ported files |
| `unifdef -DMU_AKANEIA_FIGHTERS -DMU_AK_HAVE_ITEM_CREATE -DMU_NATIVE` (no effect: these files have no such branches) | all | same treatment as the other fighters |
| `#include <mu_disc.h>` removed | `lucas.h` | their disc pointer header; ours is `pc/disc.h`, force-included |
| `ftCollisionBox_BE`, `AbsorbDesc_BE`, `ReflectDesc_BE` become `ftCollisionBoxDisc`, `AbsorbDesc`, `ReflectDesc` | `lucas.h` | our decomp's disc-layout types (`AbsorbDesc` and `ReflectDesc` are already `DISC_STRUCT`) |
| `DISC_REFLECT(&x)` and `DISC_ABSORB(&x)` become `&x` | `lucas_attacks4.c`, `lucas_speciallw.c` | the attribute block is a big-endian copy and the decomp's reflect and absorb calls read those types as disc data |
| `box = ftCollisionBox_FromDisc(&x)` becomes `ftCollisionBox_FromDisc(&box, &x)` | `lucas_specialn.c`, `lucas_kirby.c` | our helper's signature |
| `DP(slot)` with one argument becomes `DP(void, slot)`; the article list is read as `DiscU32` and its entries as `DP(Article, items[i].v)`; `DISC_GET(T, x)` becomes `DP(T, x)` | `lucas.c`, `lucas_it_*.c`, `lucas_kirby.c` | our `DP` takes the target type; same as Diddy and Charizard |
| `line->x0` becomes `line->inner` (`CollLine`) | `lucas_aircatch.c` | our decomp's field name |
| `xDAA_flag.b7` becomes `xDAA.xDAA_flag.x0.b7`; `x44_flag.b0` becomes `x44_flag.x0.b0`; `xDCD_flag.b01` becomes `xDCD_flag.x0.b01`; `x21FC_flag.b6` becomes `x21FC_flag.x0.b6` | `lucas_aircatch.c`, `lucas_it_*.c`, `lucas.c` | our `Item`, `SpawnItem` and `Fighter` bitfield names |
| `fp->throw_flags_b0` becomes `fp->x2210.x0.throw_flags_b0`; `fp->throw_flags` becomes `fp->x2210.throw_flags` | `lucas_specials.c` | our `Fighter` keeps these in a named union |
| `ftLib_80086990` becomes `ftLib_GetECBCenter` | `lucas_it_pkfire.c`, `lucas_it_pkfreeze.c`, `lucas_it_pkthunder.c` | our decomp's name for that function |
| clang-formatted to the repository's `.clang-format` | all | the style check covers `desktop-melee/` |

Two pieces of shared infrastructure came with him:

- `mu_ak_mp_joint_list` (the stage's collision joint list, for the Rope Snake's own ledge search),
  MU's `mplib.c` hunk, added at the end of `src/melee/mp/mplib.c` behind a `desktop-melee` comment
  and declared in `akaneia.h`.
- m-ex ftFunction slots 41 to 44 (OnIntroL, OnIntroR, OnAppeal, OnCatch), which MU never wired:
  `MuAkFighter` fields `onintrol`, `onintror`, `onappeal`, `oncatch`, hooks
  `MU_AK_HOOK_INTRO_L` to `MU_AK_HOOK_CATCH`, called where m-ex injects them (m-ex
  `asm/m-ex/Fighter OnIntro/OnIntroL.asm` @800BF0EC and `OnIntroR.asm` @800BF20C, the ends of
  `ftCo_800BF034` and `ftCo_800BF108` in `ft/ft_0BF0.c`; `Fighter OnTaunt/OnTaunt.asm` @800DECDC,
  the end of `ftCo_800DEBD0` in `ftCo_AppealS.c`; `Fighter OnCatch/OnCatch.asm` @800D8CB4, the end
  of `ftCo_800D8C54` in `ftCo_Catch.c`, which enters both Catch and CatchDash). Lucas's
  descriptor fills 41, 43 and 44 (his file exports no 42); no other Akaneia 1.0.1 fighter file
  exports any of the four (read from each file's `ftFunction` table). Everything else
(article registry, two-argument item events, effect file 25 `EfLcData.dat`, sound bank 65
`lucas.ssm`, the Kirby copy layer, m-ex onZair for the tether, onSmashF for the stick forward smash,
onAbsorb) came with Phase 0, Wolf, Diddy and Charizard. The CPU spoof (`lucas_cpu.c`: Ness's CPU
with `fp->kind` set to Ness) uses only exported decomp functions.

Upstream's `OSReport` lines (`lucas_kirby.c` bring-up log, `lucas_aircatch.c` rope overflow) are kept.

One change from the disc code (2026-12-15): PK Freeze's ondestroy (`ftLc_PKFreeze_OnDestroy`)
clears the holder's word (Lucas's `pkfreeze_gobj`, Kirby's `fp->u.kb.x44`) and the damage and
death callbacks only while the word still points at that freeze. The disc code (and MU) clears
them whatever the word holds, and letting go keeps the freeze's owner, so a released freeze that
outlived the move would clear a newer shot, PK Thunder's callbacks, or (for a Kirby that changed
copies) another ability's word, such as Lucas TDX's flash at the same `x44`. Lucas TDX's flash
already checks identity the same way. The disc code also skipped the clear once the freeze changed
owner, so one reflected while held would leave the holder pointing at a freed item; the holder is
now found among the live fighters instead (found in review, not reproduced in a match).

## Checked (2026-12-12, Akaneia 1.0.1, macOS, windowed play tests with scripted input)

Screenshots and logs of each run are in the play harness's `out/lucas_*/` folder.

- Boot: `[ak] kind 37: PlLc.dat (ftDataLucas), PlLcAJ.dat with 326 animations, 7 costumes, effect
  file 25 (EfLcData.dat)` and `[ak] Lucas (PlLc.dat): kind 37, ready`; `lucas.ssm` (bank 65) loads
  and his 5000 + n sound ids play as 650000 + n; effects 6010 and 6011 resolve to particles 25010
  and 25011 of effect file 25.
- Neutral B, PK Freeze (item kind 266): the freeze charges above him with its ice effect and
  bursts when B is let go (`out/lucas_freeze/`, `out/lucas_specials2/`).
- Side B, PK Fire (item kind 267): the bolt on the ground and in the air
  (`out/lucas_specials2/02_s_b.png`, `out/lucas_specials/03_airs.png`); the CPU's PK Fire hits
  and leaves the pillar (`out/lucas_magnet_lc/`).
- Up B, PK Thunder (head 269, tails 270 to 273): the ball and tail steer with the stick
  (`out/lucas_specials/12_hi_steer.png` to `15_pkt2_aim.png`). Steered in a full loop from the
  air (`out/lucas_pkt2self/`), the ball hits him: the PK Thunder 2 burst, the launch with the
  trail, the tumble and the fall (`01.png` to `06.png`). A trace of the ball's position and
  heading (temporary, removed) gave speed 1.7 and 7 degrees a frame, which is why a loop from the
  ground hits the floor first; the same ground inputs with vanilla Ness send his ball the same way
  (`out/lucas_pkt2_ness/`).
- Down B, PSI Magnet: grounded and aerial, held (`out/lucas_specials/08_lw_hold.png`); against a
  level 9 Ness CPU it absorbed an energy projectile twice and healed 81% to 80% and 26% to 25%
  (`out/lucas_magnet_ns/absorb.png`, percent strip `pct.png`).
- Jab, a forward tilt (17%, KO'd Mario), dash attack, up and down smash, neutral, forward, back,
  up and down air (`out/lucas_moves/`); forward smash is the stick (item kind 274) with Mario hit
  to 18% and KO'd (`out/lucas_grab/18_fsmash_a.png` to `21_fsmash_d.png`).
- Grab, pummel (3%), forward throw (10%, KO off the right edge, `out/lucas_throw/`), down throw
  (stomp, 6% then 13%, `out/lucas_throws/01_d.png` to `04_d.png`), up and back throw (10% each,
  `out/lucas_throw_Up/`, `out/lucas_throw_Left/`). An earlier down throw pressed right after the
  pummel did nothing (script timing); pressed 400 ms into the hold, each throw worked.
- Z in the air near the ledge: the Rope Snake (item kind 275) shoots out, latches on the ledge, he
  hangs on the drawn rope, reels up and climbs (`out/lucas_tether2/03_zair_a.png` to
  `11_climb2.png`).
- Taunt: the snake coils around him and goes away (`out/lucas_snake2/taunt_crop.png`).
- Grab from range: the snake shoots out, reaches Mario and the grab connects
  (`out/lucas_snake2/grab_crop.png`); dash grab the same (`out/lucas_dgrab/dgrab_crop.png`). A
  temporary trace (removed) showed OnCatch in Catch (212) and CatchDash (214) and OnAppeal in the
  taunt.
- 1P mode splash (Classic, with a temporary pick of Lucas, removed): OnIntroL runs and spawns the
  snake, but Lucas's model is missing from the left panel with or without the hook (a rebuild with
  `onintrol` left out shows the same), so the snake was not seen there
  (`out/lucas_classic/`, `out/lucas_classic_nohook/`; Mario: `out/lucas_classic_mario/`).
- Costumes `PlLc.dat:0` to `:6`: seven different colors on screen (default, orange hair, red,
  green, blue, pink, black and white stripes), each with its stock icon; `:9` logs
  `costume 9, but character kind 37 has 7; costume 0` (`out/lucas_costumes.png`).
- KO and respawn: off the left edge (`SCORE -1`), the respawn platform
  (`out/lucas_tether/08_zair_f.png`, `09_after.png`).
- Kirby (`MELEE_DEBUG_VS_CKIND=4`, Lucas in port 2): Kirby inhales Lucas, wears his hair
  (`PlKbCpLc.dat`), charges PK Freeze (item kind 276) on the ground and in the air (states 400 to
  405), and the freeze freezes Lucas in ice (8% to 18%) (`out/lucas_kirby/`).
- Results (`MELEE_DEBUG_VS_STOCKS=1`): Lucas losing in port 1 shows LUCAS with his portrait in
  his column; Lucas winning in port 2 shows him in the win scene with a PSI effect, the LUCAS
  banner and the name call (sound 510058); camera row from his results file (`y -0.4, x 7.1, zoom
  2.9`) (`out/lucas_results_loss/`, `out/lucas_results_win/`).
- The ondestroy identity check (2026-12-15), Lucas in port 1 and Kirby copying him: freeze tapped,
  held and re-pressed ground and air, freeze followed by mashed PK Thunder. A temporary log in
  ondestroy showed every freeze destroyed with the holder's word and both callbacks already
  clear (Lucas still in `SpecialNEnd` or idle), so in these runs the check changed nothing and
  the overlap it guards against was not reached. No crash, exit 0 (`out/lcf_rapid/`,
  `out/lcf_thunder2/`, `out/lcf_air/`, `out/lcf_kirby/`).
- Lucas as a level 9 CPU in a four-CPU match (`MELEE_DEBUG_VS=cpu4`, `DESKTOP_MELEE_AK_P2`):
  `reached frame 5400`, exit 0, no panic; he used PK Fire, PK Thunder and the stick forward smash
  (items 267, 269 to 274), took damage and was KO'd (`out/lucas_cpu/`).

## Known gaps

- An added fighter's model is missing from the 1P mode splash (left panel), independent of
  Lucas; Classic is only reachable with an added fighter through a temporary pick until F8.
- Not checked: the grab's wall rebound (`ftLc_Catch_Accessory`, set by OnCatch). No stage set up
  with a wall within reach of a standing grab (Onett's street has cars, not walls).
- Not seen: Lucas's own PK Freeze hitting an opponent. With the scripted stick the freeze did not
  drift onto Mario and burst next to Lucas; vanilla Ness's PK Flash with the same inputs also
  missed (`out/lucas_freeze_ness/`). The burst's hit was seen through Kirby's copy, which runs the
  same article code.
- Not checked: PK Fire or PK Thunder reflected or absorbed, the stick reflecting a projectile,
  PK Thunder hitting a wall (`SpecialHiBound`), Rope Snake missing the ledge
  (`AirCatch` without a hit), the stick in the second win pose variant (`fp->x21EC`), the victory
  theme.
- Behavior notes in "Behavior kept exactly as shipped" and "Uncertain behavior" of
  `NOTES.upstream.md` apply unchanged.
