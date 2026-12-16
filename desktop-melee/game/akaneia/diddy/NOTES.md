<!-- SPDX-License-Identifier: GPL-3.0-or-later -->
# Diddy Kong (Akaneia)

Akaneia's Diddy Kong (`PlDd.dat`), native C. Process: `docs/desktop-melee/akaneia-fighters.md`.

## Source

- Melee Unlocked, `sourceport/game/akaneia/diddy/`, commit
  `6bd5b51516051761228e386d79a7589cb346fd0a`. Copyright (C) 2026 Hero88go and the Melee Unlocked
  contributors, GPL-3.0-or-later.
- Imported: `ftdiddy.c`, `ftdiddy.h`, `ftdiddyspecialn.c`, `ftdiddyspecials.c`,
  `ftdiddyspecialhi.c`, `ftdiddyspeciallw.c`, `itdiddy.c` (the popgun, peanut and banana articles)
  and `diddy_kirby.c` (Kirby's copy ability, `PlKbCpDd.dat`). Their `NOTES.md` is kept as
  `NOTES.upstream.md` (unchanged; its "Kirby copy 0%" and "nothing linked or run" lines predate
  `diddy_kirby.c` and their own runtime testing).

## Adaptations

Each is a difference between Melee Unlocked's decomp and build and ours; no behavior changes.

| Change | Where | Why |
|---|---|---|
| SPDX line and Melee Unlocked credit at the top of each file | all | repository rule for ported files |
| `unifdef -DMU_AKANEIA_FIGHTERS -DMU_AK_HAVE_ITEM_CREATE -DMU_NATIVE` (no effect: these files have no such branches) | all | same treatment as Wolf |
| `#include <mu_disc.h>` removed | `ftdiddy.h` | their disc pointer header; ours is `pc/disc.h`, force-included |
| `Vec2_BE`, `Vec3_BE`, `be_u16` become `DiscVec2`, `DiscVec3`, `DiscU16`; `BEV(x)` becomes `x.v`; `BE_VEC3(v)` becomes a `Vec3` built from the three fields | `ftdiddy.h`, `itdiddy.c`, `ftdiddyspecialhi.c` | our big-endian disc types |
| `DP(slot)` with one argument becomes `DP(Type, slot)`; the article list is read as `DiscU32` and its entries as `DP(Article, articles[i].v)`; `DISC_GET(Article, x)` becomes `DP(Article, x)` | `ftdiddy.c`, `itdiddy.c`, `ftdiddyspecials.c`, `diddy_kirby.c` | our `DP` takes the target type |
| `fp->x221B_bN` becomes `fp->x221B.x221B_bN`; `fp->throw_flags_bN` becomes `fp->x2210.x0.throw_flags_bN` | `ftdiddyspecials.c` | our `Fighter` keeps these bits in named sub-structs |
| `x44_flag.b0` becomes `x44_flag.x0.b0`; `xDCD_flag.bN` becomes `xDCD_flag.x0.bN`; `xDAA_flag.bN` becomes `xDAA.xDAA_flag.x0.bN` | `ftdiddy.c`, `itdiddy.c` | our `SpawnItem` and `Item` bitfield names |
| clang-formatted to the repository's `.clang-format` | all | the style check covers `desktop-melee/` |

No new shared infrastructure and no hook in `src/` was needed: the article registry
(`mu_ak_register_article`, `mu_ak_article_kind`, `mu_ak_item_create`), the two-argument item
events (the decomp's tables already call them as `void (*)(HSD_GObj*, bool)`), effect file 23 and
its `bank * 1000` generator numbering, the sound bank and the Kirby copy layer all came with Phase 0
and Wolf. The banana (article 2, hold kind 7) is a normal item to the game: anyone can pick it up
and throw it.

The bring-up logging of `diddy_kirby.c` (capped at `FTKBDD_LOG` lines per message) is kept as
upstream wrote it.

## Checked (2026-12-12, Akaneia 1.0.1, macOS, windowed play tests with scripted input)

Screenshots and logs of each run are in the play harness's `out/diddy_*/` folder.

- Boot: `[ak] kind 35: PlDd.dat (ftDataDiddy), PlDdAJ.dat with 331 animations, 6 costumes, effect
  file 23 (EfDdData.dat)` and `[ak] Diddy Kong (PlDd.dat): kind 35, ready`; `diddy.ssm` (bank 63)
  loads and his 5000 + n sound ids play as 630000 + n.
- Neutral B: the popgun is drawn, charges and fires; the peanut hits Mario (item kinds 257 popgun
  and 258 peanut, hold kind 8; effect 6002 resolved to particle 23002 of effect file 23). Quick
  tap and full charge both fire.
- Side B: Monkey Flip on the ground and in the air; on the ground it latches onto Mario's head
  and A while latched attacks (damage taken); in the air the flip kick comes out. Flipping off
  the edge self-destructs, then he respawns.
- Up B: Rocketbarrel charges with the barrels on his back and launches him upward; he lands
  and is actionable.
- Down B: the peel (item kind 259, hold kind 7) is pulled and tossed behind him, on the ground
  and in the air. Diddy picks a grounded peel up with A, carries it and throws it at Mario (hits,
  damage, the peel bounces up and lands again). A level 9 CPU Mario walking onto a peel trips
  (on his back, peel flying up).
- Jab, a forward tilt, down tilt, forward, up and down smash, grab, forward and down throw,
  dash attack, neutral, forward, back, up and down air, up taunt: each animates and the smashes
  and throws do damage. Which exact state each screenshot froze was judged by eye.
- Costumes `PlDd.dat:0` to `:5` load `PlDdNr`, `Bu`, `Ye`, `Wh`, `Pi` and `Gr.dat`, each a
  different color on screen with a matching stock icon; `:9` logs that he has 6 and plays
  costume 0.
- Kirby (`MELEE_DEBUG_VS_CKIND=4`, Diddy in port 2): Kirby inhales Diddy, wears his cap
  (`PlKbCpDd.dat`), charges and fires the popgun on the ground and in the air (items 260 and 261,
  states 400 to 409 from the hat file's ftcmd table); the peanut hits Diddy.
- Results (`MELEE_DEBUG_VS_STOCKS=1`): Diddy losing in port 1 shows DIDDY with his portrait in his
  column; Diddy winning in port 2 shows him in the win scene, the DIDDY banner and the name call
  (sound 510056). Camera row from his results file.
- Diddy as a level 9 CPU in a four-CPU match (`MELEE_DEBUG_VS=cpu4`, `DESKTOP_MELEE_AK_P2`): all
  5400 frames, exit 0, no panic; he used the popgun and peels, was KO'd and respawned.

## Known gaps

- Victory pose guns (`fp->x21EC` accessory on the results screen): not seen in the screenshot
  taken; not checked.
- Not checked: the peanut reflected or shielded, the popgun blowing up from overcharge
  (Danger/Blow states), Rocketbarrel hitting a wall or ceiling (Damage states), Monkey Flip's jump
  off a victim by direction, back and up throw by name, up tilt, another fighter picking up a
  peel, the victory theme.
- Behavior notes 1 to 10 of `NOTES.upstream.md` apply unchanged (for example the grab mask calls
  that do nothing, as on the console).
