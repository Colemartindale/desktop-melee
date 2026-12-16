<!-- SPDX-License-Identifier: GPL-3.0-or-later -->
# Knuckles (ACE)

ACE 2.0.1, `PlKx.dat`, `ftDataKx`. MxDt internal 50, external 49, native kind 57 by the
registry mapping. The existing CMake glob includes all nine C files and generates
`MU_AK_FIGHTER(mu_ak_knuckles)`.

## Source

Melee Unlocked, `sourceport/game/ace/knuckles/`, commit
`6bd5b51516051761228e386d79a7589cb346fd0a`. Copyright (C) 2026 Hero88go and the Melee
Unlocked contributors, GPL-3.0-or-later. Imported all 11 files. MU has no notes file here.

## Adaptations

- Added SPDX and upstream credit, updated Sonic template comments and formatted for this repo.
- `knuckles.h` uses Sonic's disc attributes, collision conversion, motion variables and native
  spring variables. Knuckles extends the fighter variables with his aerial side special lock.
  Static assertions check storage and the shared state range. No host pointer goes into a
  32-bit disc slot.
- `knuckles.c` uses `gmresultplayer.h`, the nested item flag and typed `DP` reads through
  Sonic's DiscU32 slot. His own load registers only article 0 through the shared services.
  No retail fighter file, onload or item registration. The result voice checks for Sonic.
- Reused Sonic's destroy, attribute reset, item, eye, jump, GX draw and effect callbacks.
  `knuckles_effects.c` keeps PlKx's empty frame and state-change exports and up smash without
  Sonic's trail. Both item visibility events hide the item, as in MU.
- `knuckles_specialn.c` uses Sonic's entry, search, start, cancel, landing and rebound states.
  Kept Knuckles' velocity comparisons. `knuckles_specialhi.c` uses Sonic's spring spawner
  and state callbacks. `knuckles_spring.c` reads big-endian attributes with typed DP and uses
  the nested item flag. Knuckles keeps his own spring sound and bounce clamp.
- `knuckles_specials.c` and `knuckles_speciallw.c` use the shared variables and effects but
  keep Knuckles' state numbers. Side special skips Sonic's hold and adds the aerial turn.
- `knuckles_cpu.c` uses the registry declaration of `mu_ak_kind_from_mex`. Internal 28 is
  Diddy Kong. The per-fighter proc restores the kind after `mu_ak_cpu_process`. Unlike
  Tails, Knuckles supplies no custom steering or CPU table.
- `knuckles_kirby.c` and its header keep the separate hat descriptor. Used typed DP, x0
  dynamics fields, BoneDynamicsTemplate and the output-parameter collision conversion.
  Retained Sonic's shared callbacks and Knuckles' distinct trail arithmetic with builtin
  fused multiply-add and the game build's contraction setting. Bounded each log site to
  one report. Losing the ability uses retail Kirby's `ftKb_SpecialN_800EFAF0`.

## Checked (2026-12-13, ACE 2.0.1, macOS, windowed play tests with scripted input)

- Boot: `[ak] Knuckles (PlKx.dat): kind 57, ready`. No `was not created` line in any run.
- Neutral special ground and air: the charge with Sonic's ring trail, then the dive. His
  search range is 0.0 on the disc (Sonic's is 65.0, both read from `ftDataKx`/`ftDataSonic`
  +0x30), so he never homes: the dive goes straight ahead and hits at close range (14% on
  Mario, `out/kx_nclose/`). Side special (spin dash), up special (the spring, ground and air),
  down special (the spin ball).
- Jab, dash attack, tilts, forward, up and down smash, aerials, 4 throws, KO and respawn.
- Costumes 0 to 10 distinct; 11 and 15 fall back to 0.
- Kirby copying him: the hat (`PlKbCpKx.dat`, 6 dynamic bones) and the copied neutral special,
  ground and air; Kirby next to him in both load orders.
- Results win and loss: name, portrait, banner.
- Level 9 CPU, cpu4, 5400 frames twice. Sonic next to him in both load orders (Sonic's own
  spring and homing attack still work), Diddy Kong (his CPU spoof) in both orders, ACE vanilla
  cpu4, 1.02 vanilla 1v1 and cpu4 with 0 `[ak]`/`[mex]` lines, regressions Wolf, Dedede, Tails,
  Sonic (Akaneia), B. Falcon, Blastoise, Chun-Li, Daisy, Dr. Luigi, Fay.
- Players tab on ACE: icon, portrait, 11 costumes; an overlay match with him starts.
- Not reached: the spin dash connecting, the spring hit by an attack, a ledge or wall rebound.

- Read ACE 2.0.1 directly. MxDt lists 11 costumes, effect file 50, sound bank 89 and one
  spring, kind 335. PlKx exports 26 ftFunction slots (0 to 11, 13 to 18, 21 to 25, 32,
  34 and 36). Existing dispatch covers them, including double jump, landing and up smash.
  Read all 31 motion rows, CPU immediate 28 at +EC, effects 5000, 5001 and 6004, sound
  ids 5001 and 5007 and spring sound 5013. Neutral charge bounds are both 20, range zero.
- MxDt names `PlKbCpKx.dat`, `ftDataKirbyCopyKx`. Six dynamic bones, kbFunction slots
  0 to 4 and 6, nine motion rows, effects 5002 and 5001, no itFunction. Charge bounds
  both 30, range and offset zero, dive speed 2.5 and timer 40.
- All nine objects compiled without diagnostics. Swift could not write ModuleCache.
  The tracker Builds date covers C compilation only. clang-format 18.1.8 style passed
  for all 11 files.

## Known gaps

- No link, boot, picker or match verification. Test Kirby copying and losing the ability,
  Sonic and Knuckles placing springs together, CPU Diddy spoof and both player orders.
- No unverified disc ids copied from MU. The following literals were not independently
  verified at every use. This includes indices, flags, priorities, sentinels and arithmetic.
  Nontrivial float values were found in the disc code pools, without tracing every load.
  Source offsets in MU comments are upstream annotations, not runtime addresses.
  0, 0.0F, 0.45F, 0.5F, 0.85, 0x00, 0x40, 0x7F, 0xFF, 1, 1.0F, 1.2, 1.6, 10.0F, 14, 15, 2,
  2.0F, 20.0F, 24, 25.0F, 3, 3.3, 4, 400.0f, 5, 6, 6.283185307179586, 7, 9. Signed uses
  include -1, -1.0F, -0.45F, -0.5F and -0.85.
