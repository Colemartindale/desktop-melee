<!-- SPDX-License-Identifier: GPL-3.0-or-later -->
# Liu Kang (ACE)

ACE 2.0.1, `PlKg.dat`, `ftDataLiuKang`. MxDt internal 58, external 57, native kind 65 by
the registry mapping. The build glob picks up both C files and generates
`MU_AK_FIGHTER(mu_ak_liukang)`.

## Source

Melee Unlocked, `sourceport/game/ace/liukang/`, commit
`6bd5b51516051761228e386d79a7589cb346fd0a`. Copyright (C) 2026 Hero88go and the Melee
Unlocked contributors, GPL-3.0-or-later. Imported `liukang.h`, `liukang.c` and
`liukang_kirby.c`. No upstream notes. MU already describes this fighter as ACE 2.0.1.

## Adaptations

- Added SPDX and credit, removed MU's disc include and test motion hook, formatted for this
  repository. Attributes use DISC_STRUCT and typed DP. Article 0 comes through a DiscU32
  list and DP(Article, ...). His three fighter variables are integers. Callback pointers
  stay in native fields.
- MU calls Sheik's onload (801100EC). Keep the wall jump and Liu Kang's own 0x5C-byte
  attribute copy. Skip Sheik's larger 0x74-byte copy and all four retail article
  registrations. His list has one kind. Register article 0 only, through m-ex. No retail
  fighter file or retail onload. MxDt's Captain Falcon onload and move table are overridden,
  but his OnDeath (800E2888) and the common double jump (800CBBC0) remain defaults.
- Share Chun-Li's CPU setup and proc. The load writes internal 0x1C, Diddy Kong on ACE.
  Her proc maps it with mu_ak_kind_from_mex for the CPU step and restores the native kind.
- Share Chun-Li's shot entry, transitions, accessory, spawn and logic. Pass Liu Kang's
  part 54, article 0 and landing cutoff 11. Share her wait, fall and empty callbacks,
  side special start and end physics, up special interrupt and collision test. The interrupt
  reads the same offsets (+08, +0C, +10). Keep his own landing callback and up special
  physics because his lag and drift offsets differ.
- Share Chun-Li's Kirby state table and entry callbacks. Keep MU's missing-kind guard
  and one-time log in the shared spawn. Kirby uses the retail ability removal callback.

## Checked

- Read ACE 2.0.1 directly. PlKg.dat is 330064 bytes, PlKgAJ.dat has 308 animations,
  six costumes, effect 55, sound bank 98. All 14 ftFunction exports use existing dispatch:
  0, 3 to 11, 23 to 25 and 34 (landing). Checked the 13 state rows (341 to 353), callback
  relocations, attribute offsets, CPU id, shot part, frame thresholds and voice ids.
- MxDt assigns only item kind 352. Its shot attributes are 50 frames and speed 2.4.
  The shot code, relocations and exports match Chun-Li's article 2. MxDt names
  PlKbCpKg.dat (ftDataKirbyCopyLiuKang). Its kbFunction (exports 0 to 3 and 6) and
  article 1 match PlKbCpCn.dat. The hat requests article 1 at +02B0.
- Both C objects and the generated registry compiled without diagnostics. Swift failed
  opening ModuleCache in the sandbox. The Builds date records C compilation only.
- Play tests (2026-12-13, ACE 2.0.1): all four specials ground and air (fireball hits, flying
  kick, bicycle kick, up special), jab, dash attack, tilts, smashes (forward smash KOs),
  aerials, taunt, 4 throws, KO and respawn, costumes 0 to 5 (6, 7 and 15 fall back to 0),
  Kirby's copy (headband hat, CPU Kirby using his specials), results win and loss, level 9
  CPU 5400 frames twice, Players tab and an overlay match. Sheik, Zelda changing into Sheik,
  Captain Falcon, Kirby, Diddy Kong and Chun-Li next to him in both load orders. Chun-Li
  after the shared-helper refactor: her specials, her shot hitting him, Kirby's copy of her.
  All runs exit 0 with no panic.

## Known gaps

- Kirby has no item kind for article 1. The native lookup returns -1 and skips the shot,
  as in MU. Console behavior for the missing entry is unknown.
- Kirby's neutral special shot was never reached in the scripts: neither the article 1
  guard log nor a shot appeared, for Liu Kang's copy or Chun-Li's. No console comparison.
