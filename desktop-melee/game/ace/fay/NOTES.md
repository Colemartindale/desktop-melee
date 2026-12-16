<!-- SPDX-License-Identifier: GPL-3.0-or-later -->
# Fay (ACE)

ACE 2.0.1's Fay (`PlFy.dat`, m-ex `ftDataFay`, internal 41, external 40, native kind 48), native C.
She shares Fox's callbacks and has seven articles and a HUD indicator for her two neutral special
modes. Process: `docs/desktop-melee/akaneia-fighters.md`.

## Source

- Melee Unlocked, `sourceport/game/ace/fay/`, commit
  `6bd5b51516051761228e386d79a7589cb346fd0a`. Copyright (C) 2026 Hero88go and the Melee Unlocked
  contributors, GPL-3.0-or-later. MU has no notes file for her.
- Imported `fay.h` (states, fighter and item variables, articles), `fay.c` (load, HUD, MexCPU
  spoof, events, state table and descriptor), `fay_specialn.c` (shots and mode swap),
  `fay_specials.c` (slash and steerable wave), `fay_specialhi.c` (charge and launch),
  `fay_speciallw.c` (reflector) and `fay_items.c` (spawns and itFunction callbacks).
- Fay supplies the 13 slots exported by `PlFy.dat`. The registry fills the remaining slots from
  MxDt's Fox defaults. Her 29 states (341 to 369) also use retail Fox callbacks.

## Adaptations

| Change | Where | Why |
|---|---|---|
| Added SPDX and Melee Unlocked credit, applied the repository's clang-format style | all | repository conventions |
| Removed `#include "mu_disc.h"` and the two `DISC_PTR` slot typedefs. Replaced `DISC_GET` and untyped `DP` calls with typed reads | `fay.h`, `fay.c` | `ext_attr` uses `DP(void, ...)`. Both `x48_items` and the HUD's `WpInd_scene_models` contain 32-bit disc pointers. Read them as `DiscU32` and resolve `DP(Article, items[i].v)` and `DP(DynamicModelDesc, models[0].v)` |
| Defined `MU_FMADDS` locally with `__builtin_fma` | `fay.h` | preserve MU's fused multiply-add and float rounding without its `mu_native.h` |
| `fp->throw_flags_b0` becomes `fp->x2210.x0.throw_flags_b0` | `fay_specialn.c`, `fay_specials.c` | our Fighter layout |
| `ftLib_80086990` becomes `ftLib_GetECBCenter` and `spawn.x44_flag.b0` becomes `spawn.x44_flag.x0.b0` | `fay_items.c` | our names for the collision box center and spawn flag |
| `ip->x524_cmd.u` becomes `ip->x524_cmd.x8.u` and `ip->xDBC_itcmd_var4_word` becomes `ip->xDBC.xDBC_itcmd_var4_word` | `fay_items.c` | our Item layout for the blade's script pointer and the wave's command variable |
| Added `<dolphin/os.h>` and a shared one-time log, `[ak] Fay: item kind %d was not created`. All five spawn routines return on `NULL` (**behavior change**) | `fay_items.c` | avoid using a missing item if `Item_80268B18` fails. Only the first failure across all seven articles logs |
| Changed `FTFY_CPU_SPOOF_KIND` from `Ft_Kind_Fox` to 1 and reversed the static assertion to check it against `Ft_Kind_Fox`. The CPU step uses `mu_ak_kind_from_mex(1)` through that constant | `fay.h`, `fay.c` | treat the word at +0D88 as an m-ex internal id. Both readings give Fox |
| Updated the version and article comments from MU's ACE 2.0.0 item kinds 313 to 319 to the ACE 2.0.1 disc's 314 to 320 | `fay.h` | article indices stay 0 to 6. The code looks up kinds through `mu_ak_article_kind` and `mu_ak_item_kind` |
| Removed MU's scripted match claim from the descriptor comment, kept `MU_AK_READY` | `fay.c` | MU's results apply to its build |

Kept MU's one-time load and missing HUD messages. If `PlFyHUD.dat` or its first model is
unavailable, Fay has no mode display.

## Checked (2026-12-13, ACE 2.0.1, macOS, windowed play tests with scripted input)

- Boot: `[ak] Fay (PlFy.dat): kind 48, ready`, articles 314 to 320, HUD made. No
  `was not created` line in any run.
- Neutral special ground and air in both modes: the swap (A in the move), mode 0 and mode 1
  shots hitting. Side special tap (slash, held article, explosion) and held (the second move,
  its article steered up with the stick). Up special charge, aim and launch, ground and air.
  Down special reflector ground and air (Fox's shape, shown once the start animation ends).
- Jab, dash attack, tilts, forward and up smash, back, up and down air (the held article and
  the onframe rewrite), taunt, 4 throws, KO and respawn.
- Costumes 0 to 3 distinct; 4 and 9 fall back to 0.
- Kirby swallowing her: no copy ability (none on the disc), no crash.
- Results win and loss: name, portrait, banner. Winner portrait, each win pose forced
  (2026-12-15): her face in all three. Her results file has no camera row; pose 2 showed her
  hands and collar under the head bone until the results camera aim took her head hurt
  capsule and backed off to fit it.
- Level 9 CPU, cpu4, 5400 frames twice; Fox next to her in both load orders (Fox CPU fights,
  no crash); ACE vanilla cpu4; 1.02 vanilla 1v1 and cpu4 with 0 `[ak]`/`[mex]` lines;
  regressions Wolf, Dedede, Tails, B. Falcon, Blastoise, Chun-Li, Daisy, Dr. Luigi.
- Players tab on ACE: icon, portrait, 4 costumes; an overlay match with her starts.
- Not reached: a projectile reflected by her reflector, an article hitting a shield, a wall
  jump.

## Known gaps

- ACE 2.0.1 has no Kirby hat file for Fay, so there is no Fay copy ability to port.
- In the overlay, her neutral special's mode icon (the HUD object) stays at the bottom left,
  away from the damage counter the overlay moves to the top.
- As in MU, no move enters up special state 350 and nothing sets the side special lock at
  `fp+22EC`. The custom MexCPU path is omitted because the data pointer at +0C78 stays zero.
