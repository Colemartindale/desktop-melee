<!-- SPDX-License-Identifier: GPL-3.0-or-later -->
# Charizard (Akaneia)

Akaneia's Charizard (`PlLz.dat`, m-ex `ftDataLizardon`), native C. Process:
`docs/desktop-melee/akaneia-fighters.md`.

## Source

- Melee Unlocked, `sourceport/game/akaneia/charizard/`, commit
  `6bd5b51516051761228e386d79a7589cb346fd0a`. Copyright (C) 2026 Hero88go and the Melee Unlocked
  contributors, GPL-3.0-or-later.
- Imported: `charizard.c` (descriptor and move_logic), `ftlizardon.h`, `ftlz_init.c`,
  `ftlz_jumpaerial.c`, `ftlz_specialn.c`, `ftlz_specials.c`, `ftlz_specialhi.c`,
  `ftlz_speciallw.c`, `itlizardon.c` (the flame, rock and rock burst articles) and
  `charizard_kirby.c` (Kirby's copy ability, `PlKbCpLz.dat`). Their `NOTES.md` is kept as
  `NOTES.upstream.md` (unchanged; its "nothing built or run" and "written, not compiled, not run"
  lines predate this port).

## Adaptations

Each is a difference between Melee Unlocked's decomp and build and ours; no behavior changes.

| Change | Where | Why |
|---|---|---|
| SPDX line and Melee Unlocked credit at the top of each file | all | repository rule for ported files |
| `unifdef -DMU_AKANEIA_FIGHTERS -DMU_AK_HAVE_ITEM_CREATE -DMU_NATIVE` (no effect: these files have no such branches) | all | same treatment as Wolf and Diddy |
| `#include <mu_disc.h>` removed | `ftlizardon.h` | their disc pointer header; ours is `pc/disc.h`, force-included |
| The article list is read as `DiscU32` (`DP(DiscU32, fp->ft_data->x48_items)`) and its entries as `DP(Article, items[i].v)`; the `ftLz_ArticleSlot` typedef (`DISC_PTR(void)`) is dropped | `ftlz_init.c` | our `DP` takes the target type; same as Diddy |
| `DISC_GET(Article, x)` becomes `DP(Article, x)` | `charizard_kirby.c` | our disc pointer macro |
| `DISC_PTR(be_s32)` becomes `DISC_PTR(DiscS32)`, `be_s32*` becomes `DiscS32*`, `BEV(x)` becomes `x.v`; `DP(slot)` with one argument becomes `DP(void, slot)` or `DP(DiscS32, slot)` | `itlizardon.c` | our big-endian disc types and `DP` |
| `x44_flag.b0` becomes `x44_flag.x0.b0` | `itlizardon.c` | our `SpawnItem` bitfield name |
| `ftLib_80086990` becomes `ftLib_GetECBCenter` | `itlizardon.c` | our decomp's name for that function (address 0x80086990 in `ftlib.h`) |
| `fp->x594_b0` becomes `fp->x594.x0.x594_b0` | `ftlz_specials.c` | our `Fighter` keeps the bit in a named sub-struct |
| clang-formatted to the repository's `.clang-format` | all | the style check covers `desktop-melee/` |

No new shared infrastructure and no hook in `src/` was needed: the article registry, the
two-argument item events (cast back by the registry, as for Diddy), effect file 24
(`EfLzData.dat`), the sound bank (64, `lizardon.ssm`), the Kirby copy layer and the multi-jump
code (`fp->can_multijump`, `fp->x2D0`, generic in `ftCo_JumpAerial.c` and `ftCo_JumpAerialF1.c`;
`Fighter_x2D0_t` is already a `DISC_STRUCT`, so the parameters at the end of his big-endian
attribute block read correctly) all came with Phase 0, Wolf and Diddy.

The bring-up logging of `charizard_kirby.c` (capped at `FTKBLZ_LOG` lines) is kept as upstream wrote
it.

## Checked (2026-12-12, Akaneia 1.0.1, macOS, windowed play tests with scripted input)

Screenshots and logs of each run are in the play harness's `out/charizard_*/` folder.

- Boot: `[ak] kind 36: PlLz.dat (ftDataLizardon), PlLzAJ.dat with 316 animations, 6 costumes,
  effect file 24 (EfLzData.dat)` and `[ak] Charizard (PlLz.dat): kind 36, ready`; `lizardon.ssm`
  (bank 64) loads and his 5000 + n sound ids play as 640000 + n.
- Tail flame: on his tail in every screenshot (effect 6009, particle 24009 of effect file 24).
- Neutral B, Flamethrower: on the ground the flames (item kind 262) come out of his mouth and
  shrink as the reserve drains over a two second hold; a tap still breathes for the minimum frames
  and hits Mario; in the air the same, Mario hit (16%).
- Side B, Flame Wheel: on the ground the start, the rolling ball of fire and the end; it hits
  Mario hard enough to KO him from the ledge; in the air the start and roll.
- Down B, Rock Smash: the rock (item kind 263) appears in his hands and breaks into the burst
  (item kind 264, pieces flying and dust), on the ground and in the air.
- Up B, Fly: rises with the fire effect, turns once when the stick is pushed back, ends in special
  fall; also from the air after his jumps.
- Two midair jumps (states 341 and 342) after the first jump, then the air Up B.
- Jab, forward tilt, a down tilt or down smash, forward, up and down smash poses, dash attack,
  neutral, forward, back, up and down air, grab, pummel (3%), forward throw (KO'd Mario from the
  right edge), up throw (Mario launched upward, 7%), up taunt: each animates; which exact state each
  screenshot froze was judged by eye. The keyboard gives full stick deflection, so tilts and smashes
  are not told apart.
- Costumes `PlLz.dat:0` to `:5` load `PlLzNr`, `Re`, `Bu`, `La`, `Ye` and `Gr.dat`: orange, red,
  blue, purple, yellow and green on screen, each with a matching stock icon; `:9` logs that he has 6
  and plays costume 0.
- Size: the camera frames him and Mario on Final Destination; the CPU match shows him hanging on
  the ledge (`out/charizard_cpu/c14.png`, judged by eye).
- KO and respawn: walking off the left edge (`SCORE -1`), the respawn platform, and the white
  invincibility flash after it.
- Kirby (`MELEE_DEBUG_VS_CKIND=4`, Charizard in port 2): Kirby inhales and swallows Charizard,
  wears his hat (`PlKbCpLz.dat`), breathes fire on the ground and in the air (item kind 265,
  states 400 to 404 from the hat file's ftcmd table); the up taunt drops the ability.
- Results (`MELEE_DEBUG_VS_STOCKS=1`): Charizard losing in port 1 shows CHARIZARD with his portrait;
  Charizard winning in port 2 shows him in the win scene, the CHARIZARD banner and the name call
  (sound 510057). Camera row from his results file (`y -7, x 11.9, zoom 2.95`).
- Charizard as a level 9 CPU in a four-CPU match (`MELEE_DEBUG_VS=cpu4`, `DESKTOP_MELEE_AK_P2`): all
  5400 frames, `reached frame 5400`, exit 0, no panic; he was KO'd and respawned, recovered and hung
  on the ledge. He did not use Flamethrower or Rock Smash in that match (no flame or rock item was
  created).

## Known gaps

- Not checked: down and back throw by name (both runs missed), the flame reflected, absorbed or
  shielded (upstream note: the flame has no handlers for those), Rock Smash's rock destroyed by a
  hit during the move, the rock's look on another floor material than Final Destination's, the
  Flame Wheel's air version landing in its end state, the victory theme.
- The first scripted Flamethrower in `out/charizard_specials/` (pressed right after a dash into
  Mario) showed no flames for two seconds; every other Flamethrower, from standing, walking and the
  air, worked. Reproduced (`out/lz_repro1`: no flame item is created during that press) and the
  same inputs give the same result with vanilla Bowser on the 1.02 disc (`out/lz_bowser`): the
  base game's behavior for B held right after running into the opponent, not a port difference.
- Behavior notes in "Uncertain or odd behavior" of `NOTES.upstream.md` apply unchanged (the unused
  Blown states, the air roll that never lands by itself, the fire item's missing reaction handlers).
