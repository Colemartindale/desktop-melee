<!-- SPDX-License-Identifier: GPL-3.0-or-later -->
# Blastoise (ACE)

ACE 2.0.1's Blastoise (`PlBl.dat`, m-ex `ftDataBlastoise`, internal 54, external 53), native C.
The second ACE fighter ported and the first with articles: his two are the first ACE item kinds
exercised. Process: `docs/desktop-melee/akaneia-fighters.md`.

## Source

- Melee Unlocked, `sourceport/game/ace/blastoise/`, commit
  `6bd5b51516051761228e386d79a7589cb346fd0a`. Copyright (C) 2026 Hero88go and the Melee Unlocked
  contributors, GPL-3.0-or-later.
- Imported: `blastoise.h` (his nine states, attributes, fighter variables, articles),
  `blastoise.c` (descriptor, load, respawn, item events, the state table, the m-ex MexCPU
  spoof), `blastoise_specials.c` (the four specials) and `blastoise_items.c` (Hydro Pump and
  Bubble, spawn and itFunction callbacks). MU has no notes file for him.
- His own code for every slot `PlBl.dat` exports; MxDt names Bowser's retail functions as the
  defaults, and the one non-empty slot he leaves to them is 23 (onframe), which the registry
  fills with Bowser's `ftKp_Init_UnkMotionStates3` (MxDt `80132A64`). State 344's physics, 346's
  interrupt and all of 349 are Bowser's retail callbacks, named by address in his move_logic.
- MxDt gives him no Kirby hat file and no Kirby functions (cap file `-`, effect 255, internal 54
  empty in `kirby_function` tables 0 to 8), so there is no `blastoise_kirby.c`, as in MU. His
  descriptor sets `MU_AK_KIRBY_FROM_BASE`: Kirby copies Bowser, the retail fighter his MxDt
  defaults name (`mu_ak_base_kind`), not an m-ex behavior (see Known gaps).

## Adaptations

Each is a difference between Melee Unlocked's decomp and build and ours. No behavior changes,
except where a value would not survive our kind numbering (marked).

| Change | Where | Why |
|---|---|---|
| SPDX line and Melee Unlocked credit at the top of each file | all | repository rule for ported files |
| `#include "mu_disc.h"` removed; `DP(x)` becomes `DP(T, x)`; `DISC_GET` and the `DISC_PTR(void)` article slot become `DP(DiscU32, ...)` and `DP(Article, items[i].v)` | `blastoise.h`, `blastoise.c`, `blastoise_items.c` | our `DP` takes the type; the same treatment as Tails's article list |
| `MU_FMADDS` defined in the file (MU's `include/mu_native.h` macro, unchanged) | `blastoise_items.c` | we have no `mu_native.h` |
| `fp->throw_flags` and `fp->throw_flags_b0` become `fp->x2210.throw_flags` and `fp->x2210.x0.throw_flags_b0` | `blastoise_specials.c` | our `Fighter` field names |
| `ftLib_80086990` becomes `ftLib_GetECBCenter`; `x44_flag.b0` becomes `x44_flag.x0.b0` | `blastoise_items.c` | our decomp's names (as for Charizard, Lucas, Diddy) |
| While his CPU step runs he poses as `mu_ak_kind_from_mex(0x1F)` instead of `Ft_Kind_GKoops` (kind numbering) | `blastoise.h`, `blastoise.c` | `PlBl.dat` passes `0x1F` to `MexCPU_InitSpoofData` and the console writes it to `fp->kind` as is: an m-ex internal id, which on ACE 2.0.1 is Sonic (`PlSn.dat`), and the console reads PlCo.dat's CPU rows at 0x1F. Our native `Ft_Kind_GKoops` is internal 64 on ACE, whose rows `MU_AK_CPU_KIND` reads past PlCo.dat's 32 (an empty list). The kind behind internal 0x1F reads row 0x1F, as on the console (Tails's and B. Falcon's case) |
| Comments give 2.0.1's item kinds (342, 343) next to MU's 2.0.0 ones (344, 345) | `blastoise.h`, `blastoise_items.c` | read from the disc; the code never had them (`mu_ak_article_kind`) |
| Static size asserts for his fighter and item variables | `blastoise.h`, `blastoise_items.c` | 64-bit host: the item's owner pointer sits at +8, not console ip+DD8 (nothing reads it) |
| clang-formatted to the repository's `.clang-format` | all | the style check covers `desktop-melee/` |

Checked for the 64-bit class of bug: his attribute block and both article attribute blocks are
`DISC_STRUCT` (big-endian, read through `DP`); the article list is read as `DiscU32`; the only
host pointer he stores (the item's owner) is in host `Item` memory, not a disc slot; his fighter
variables are three 4-byte words inside `fp->u`.

Read from the ACE 2.0.1 disc (MU's comments say 2.0.0):

- `PlBl.dat` (227626 bytes) exports ftFunction slots 0 to 11, 13 to 18, 21, 22, 25 and 32, the 22
  MU names; all are dispatched by the registry (32 through `MU_AK_HOOK_DOUBLEJUMP`); no slot was
  added. Its move_logic has 9 entries (states 341 to 349, animations 295 to 303, flags and move
  ids as in `blastoise.c`), and its relocations put his own code at every offset MU names and the
  retail callbacks at `80134244`, `80135D7C`, `801349C4`, `80134A00`, `80134A20`, camera
  `800761C8`.
- Attributes (`ftDataBlastoise` +4, 0x58 bytes) equal MU's comment values word for word; article
  0 special attributes 28, 20, 1.9, 2.9, 1.6, 1.6 and article 1's 120, 20, 1.9, 2.9, 1.6, 1.6.
- `itFunction` holds two blocks: article 0 exports 0, 2, 6, 9, 10, 12, 13 (state table,
  destroyed, dmg_dealt, reflected, clanked, shield_bounced, hit_shield) with its state callbacks
  at it0+B0 and it0+B4; article 1 the same exports with it1+A0, A4, D4, and the Bubble fall
  constants 0.5 and 0.005 at it1+10C and +110.
- **Item kinds:** MxDt's item lookup for internal 54 is 342 and 343 (MU: 344 and 345 on 2.0.0), and
  MxDt has no default logic table for either (all 15 words zero), so each article's table is the
  file's seven exports, as in MU. The game reads them at run time (`[ak] item kind 342 created`,
  `item kind 343 created`).
- Effect file 52 (`EfBlData.dat`); sound bank 92 (`blastoise.ssm`, 260128 bytes).

## Checked (2026-12-12, ACE 2.0.1, macOS, windowed play tests with scripted input)

Screenshots and logs are in the play harness's `out/bl_*/` folders. A temporary trace of every
motion state change and of each article callback (removed) told the states apart.

- Boot on ACE: `[ak] kind 61: PlBl.dat (ftDataBlastoise), PlBlAJ.dat with 316 animations, 6
  costumes, effect file 52 (EfBlData.dat)` and `[ak] Blastoise (PlBl.dat): kind 61, ready`
  (`out/bl_smoke/`).
- Neutral B, Hydro Pump (341 ground, 342 air): the shot (item kind 342) flies at speed 3 and he is
  pushed back; it hit Mario (12%) (`out/bl_specials/`); the air one lands into the special
  landing.
- Side B (343 ground, 344 air): the ground dash hit Mario (9%) (`out/bl_sp4/`); the air dash lands
  into the special landing (`out/bl_specials/`).
- Up B (345 ground, 346 air): the ground spin steered right hit Mario to 17% and KO'd him off the
  edge (`out/bl_sp4/`); the air spin rises, steers left across the stage (x 47 to 5), drops into
  the special fall at frame 50 and lands (`out/bl_sp4/`, `out/bl_specials/`).
- Down B, Bubble (347 ground, 348 air): one bubble per press (item kind 343, speed 0.2, sinking);
  with B held, 7 bubbles from one press (the repeat from frame 28); bubbles hit Mario (4%, 6%)
  (`out/bl_sp3/`); the air one landing into the ground state (`out/bl_specials/`).
- Articles against a defender (`out/bl_refl/`, Fox in port 1 shielding and shining, CPU
  Blastoise in port 2): Hydro Pump hit the shield 10 times (`hit_shield`), was reflected 5 times
  (`reflected`) and 3 of the reflected shots hit Blastoise himself (8% to 21%, 33%, 50%),
  `dmg_dealt` 13 times, `destroyed` (effect 1057) on every end.
- Jab, forward, up and down smash (stick and C-stick), the five aerials with their landings,
  taunt (264), one midair jump (later presses do nothing) (`out/bl_moves/`).
- Grab, pummel (3%), forward (219, 14%), back (220, 13%), up (221, 10%) and down throw (222, 9%)
  (`out/bl_throw_Right/`, `_Left/`, `_Up/`, `_Down/`).
- KO and respawn: walked off the edge, the respawn platform, back on stage (`out/bl_ko/`); Mario
  KO'd by his up B (`out/bl_sp4/`).
- Costumes `PlBl.dat:0` to `:5`: six different colors with their stock icons; `:6` and `:9` log
  `costume N, but character kind 61 has 6; costume 0` (`out/bl_costume0/` to `5`, `6`, `9`, sheet
  `out/bl_costumes.png`).
- Kirby (`MELEE_DEBUG_VS_CKIND=4`, Blastoise in port 2, 2026-12-15): Kirby inhales and swallows
  him (8%) and gets Bowser's hat and fire breath, which hits him (8% to 20% to 28%): `[ak] Kirby:
  added fighter kind 61 has no Kirby entry; he copies retail kind 5` (`out/kby_bl/`,
  `out/kby_bl2/`); the air fire breath hits too (8% to 20%, `out/kby_bl6/`, a temporary trace
  showed ground and air entries with copied kind 5). From further away the first inhale missed him and a later one
  caught him (`out/bl_kirby/`, `out/bl_kirby2/`, Kirby's ordinary range).
- Results (`MELEE_DEBUG_VS_STOCKS=1`): winning in port 2, his win pose, the BLASTOISE banner, name
  and portrait, camera row from his results file (`y 0, x -2, zoom 1.5, clap 1.1`), `name call:
  character kind 61, sound 510054` (the disc's value: MxDt gives 510054 to externals 43, 44 and 52 to 54 alike)
  (`out/bl_results_win/`); losing in port 1, BLASTOISE with his portrait under Mario's win
  (`out/bl_results_loss/`).
- Blastoise as a level 9 CPU: in the reflect run he used neutral B 28 times and down B 3 times
  through the MexCPU spoof. In four-CPU matches (`MELEE_DEBUG_VS=cpu4`, port 2), costume 0 and
  costume 3: `reached frame 5400`, exit 0, both shots created, no `CPU table row` line
  (`out/bl_cpu1/`, `out/bl_cpu2/`).

## Known gaps

- Not reached with the scripted keyboard: the dash attack (the run braked before the press),
  the tilts (the keyboard's full stick gives smashes), the ground up B's slow-window turn and the
  stick-in-dead-zone path, Bubble reflected or shielded (the CPU fired only three), the article
  clank (`clanked`) and shield bounce (`shield_bounced`).
- Not seen: voice and sound effects were not checked by ear (`blastoise.ssm` ids 5053, 5059,
  5077 resolve and start).
- Not compared with the console: what the CPU code does with `fp->kind` set to the native kind
  behind internal 0x1F (Sonic's) where it compares kinds by name (inferred from MU's and m-ex's
  code, as for Tails and B. Falcon).
- Kirby's copy of him differs from the console on purpose. On the console Kirby stores his
  internal id as the ability: with every `kirby_function` slot empty and cap file `-`, he gets no
  hat and his neutral special stays the inhale (inferred from m-ex's Kirby patches and the retail
  code they hook, not run on Dolphin). Here he gets Bowser's copy instead. Bowser's sound bank is
  not loaded in a match without Bowser; the fire breath's sound was not checked by ear.
- MU has no notes for him; MU's own comment calls him ready after "the 0.9 scripted matches".
