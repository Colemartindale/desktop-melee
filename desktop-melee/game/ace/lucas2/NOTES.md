<!-- SPDX-License-Identifier: GPL-3.0-or-later -->
# Lucas TDX (ACE)

Melee Unlocked, `sourceport/game/ace/lucas2/`, commit
`6bd5b51516051761228e386d79a7589cb346fd0a`. Copyright (C) 2026 Hero88go and the Melee
Unlocked contributors, GPL-3.0-or-later. All 13 upstream files, no upstream notes.

## Adaptations

- Added credit and SPDX, removed WIP comments, unused declarations and matching padding,
  formatted the C and headers. A local ignore exception keeps the state include visible
  to Git. The existing CMake glob generates `MU_AK_FIGHTER(mu_ak_lucas2)`.
- Use the decomp's Ness attributes, motion variables and fighter fields. PUSH_ATTRS and
  the Ness reload copy 0xDC bytes from TDX's own file. DiscU32 and typed DP resolve
  article lists and attributes. The decomp's absorb descriptor is already disc ordered.
  Use x134.owner for the hitbox marker, x2210 for throw flags, x44_flag.x0 for spawns,
  ftLib_GetECBCenter and ftLib_GetLStick for MU's address names.
- Reuse Ness's death reset before clearing energy, damage cleanup, item and knockback
  events, double jump, up and down smash rows, and matching special callbacks. Neutral
  changes the hold transition and spawn. Side replaces the accessory after Ness's entry.
  Up applies the integer bit patterns after Ness's entry, then uses its own ball spawn,
  effects, air hold, launch physics and collisions where they differ. Keep private wall
  math needed by the modified collision callback. Down retains TDX's gravity bit read,
  effects, sound and energy gain. Keep the 200 hitbox marker and charge scaling.
- No retail onload or retail fighter file. The disc and MU register articles 4 to 7 over
  Ness's kinds 70 to 73. The four command scripts differ from PlNs.dat, including the
  first command word (0x2C000003 versus 0x2C000001). Register all nine through MxDt.
  Ness's ball and trail state tables run directly. Only added balls ask the registry for
  their own trail articles. This also works without a fighter parent after reflection.
  No retail item registration or edits to another Ness's variables.
- PK Fire uses a local wall normal. MU copies its bits into the item's header, which
  would overwrite native pointers. Keep the two-frame wall state. Initialize rebound
  rotation vectors and check flash owner layout and item union capacity at compile time.
- Kirby's TDX hat registers articles 2 and 8 on the same kinds as TDX. Their code,
  relocation and export tables match. The hat uses Kirby's own damage, death and hat
  release functions. Its neutral entries clear Kirby's retail Ness-copy pointer at
  console fp+22A8. The held shot uses fp+2270 (x44). Check shot identity before
  steering or clearing that slot. Resolve the burst from the shot's original list.
- No new code shared with Akaneia Lucas. He has his own PK Freeze, Thunder, tether,
  attributes and jump adjustment. On ACE he is internal 30, external 29, native 37,
  items 267 to 277, effect 25 (EfLcData.dat), hat PlKbCpLc.dat. The two descriptors,
  globals, article ranges, effect files and hat tables are distinct. Both hats use
  x44 on their own Kirby. Only one hat is active per Kirby.

## Checked

- ACE 2.0.1 MxDt gives PlLc2.dat (365931 bytes, ftDataLucas2), internal 37, external
  36, native 44 by mapping, EfLc2Data.dat (35), PlKbCpLc2.dat (ftDataKirbyCopyLucas2,
  effect 35). Items 295 fire, 296 unused, 297 flash, 298 ball, 299 to 302 trails,
  303 burst. No MexCPU spoof in the load or MU. Slot 30 is costume data, slot 32
  is Ness's double jump (800CBD18). No m-ex kind literal used as a native kind.
- All 21 ftFunction exports use existing dispatch (0, 1, 3 to 13, 16 to 18, 21 to 25).
  Hat exports 0 to 3 and 5 to 7. Compared animation IDs and both flag words for all
  36 fighter and eight hat rows. Checked the hat's 30/25/10/30 timers, part 5, article
  indices, slot writes and 0x0C4C5080 transitions. Checked fighter part 24, side bone
  0x17, effect IDs 5000 to 5002 and 1030, sound 5081, marker 200 and colors 45/51.
- Arm64 DWARF gives 0x38 bytes for both layouts in the 0x190-byte fighter union.
  Yo-yo, flash, thunder and bat pointers at 0, 0x18, 0x20 and 0x28, GFX at 0x30,
  energy at 0x34. Kirby's x44 spans 0x38 bytes at 0x78, ns_flash_gobj is at 0xD8.
- All seven C objects, registry, trail hook and libmelee_game.a built. The Builds
  date records native compilation only. Swift could not write ModuleCache.
- Play tests (2026-12-13, ACE 2.0.1): all four specials ground and air; at close range the
  held neutral freezes (10%), side special PK Fire hits (9%), down special hits (6%), PK
  Thunder steers and leaves its trail, PK Thunder 2 launches him. Jab, dash attack, tilts,
  smashes (forward smash 16%), aerials, 4 throws, KO and respawn, costumes 0 to 6 (7 and 15
  fall back), Kirby's copy (hat, freeze), results win and loss, level 9 CPU 5400 frames
  twice, Players tab and an overlay match. Retail Ness and Akaneia Lucas next to him in both
  load orders, both Lucases as CPUs, Kirby copying Akaneia Lucas. All runs exit 0 with no
  panic.

## Known gaps

- The Players tab grid labels his icon LUCAS (the disc's stock name), the same as Akaneia
  Lucas; only the portrait tells them apart.
- Not tested: Kirby copying Ness in the same match (the harness cannot pick two retail
  fighters with an added one), a tap neutral special hitting, PK Thunder hitting someone.

- Test Ness, Kirby and Akaneia Lucas in both orders. Check reflected trails and
  Kirby changing copies with a projectile out. Akaneia Lucas's Freeze cleanup now
  clears x44 and the callbacks only when x44 still holds that freeze (2026-12-15,
  akaneia/lucas/NOTES.md), matching this flash's check; a Kirby switching between the
  two copies with a shot out was still not tested. Check the shared TDX and hat article
  data in both orders.
- MU's animation 315 blend (-13993/8192, part 46, frame 30) and animation 316
  fallback to attribute 0x6C are unverified. The latter approximates an unspecified
  console register. The numerical constants found in the disc blocks do not prove
  every branch or callback translation. No console comparison, picker or runtime check.
