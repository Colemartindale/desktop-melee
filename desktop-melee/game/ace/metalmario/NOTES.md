<!-- SPDX-License-Identifier: GPL-3.0-or-later -->
# Metal Mario (ACE)

All five files from Melee Unlocked, `sourceport/game/ace/metalmario/`, commit
`6bd5b51516051761228e386d79a7589cb346fd0a`. Copyright (C) 2026 Hero88go and the
Melee Unlocked contributors, GPL-3.0-or-later. No upstream notes.

## Adaptations

- Added attribution, formatted the sources, removed mu_disc.h and the load and spawn
  traces. Use the native x2210.x0 throw flags, DiscU32 and typed DP for the article
  list, disc-ordered itMarioFireballAttributes and fmaf for the bounce speed.
  The ACE glob generates MU_AK_FIGHTER(mu_ak_metalmario).
- ACE 2.0.1 has PlMM.dat, ftDataMetalMario, internal 46, external 45, kind 53.
  All 46 MxDt defaults match Mario. The file replaces slots 0 (load), 3 (moves),
  4/5 (neutral) and 8/9 (up). All 11 state headers match the native rows, including
  state 351, animation 303 of 304 in PlMMAJ.dat. Wall jump reads MxDt (1).
  CPU priority 2 temporarily maps m-ex 0 through mu_ak_kind_from_mex to
  Ft_Kind_Mario (0), then restores the saved kind. The spoof word at +4AC and
  custom data word at +40C start at zero. Effects 5000 and 6014 use Mario's
  EfMrData.dat (file 1). Sound bank 18 supplies bounce sound 180025.
- MxDt gives 326, 327 (null), 328, one higher than MU. No default item logic.
  Fireball 326 uses the one itFunction block, slots 0, 6, 9, 10, 12 and 13.
  Speed 3.5, angle 1.3, lifetime 45 and minimum speed 0.9 come from PlMM.dat.
- The console indexes articles 0 and 2. MU additionally registers 2 under
  retail kind 83. it_8026B3F8 uses DP_SET to replace it_804D6D38[kind - 43].v
  for retail character items. Mario registers articles 0 and 2 as 48 and 83.
  Dr. Mario registers 1 and 3 as 49 and 84. Kirby's Mario and doctor hats
  register 130 and 131. Neither hat registers a cape.
- Keep both articles in the added registry. Cape 328 uses Mario's existing
  it_803F3100 logic row with PlMM's data. Wrappers for slots 6/7 and the two
  collision callbacks preserve Mario's entry and transitions while replacing
  the accessory callback they install. Set cape_kind in the fighter's own
  attribute copy just before retail cape creation. Even a reload between entry
  and spawn cannot select 83. No retail onload, retail article write, change
  to PlMr.dat or mutation of a shared logic table. Checking for an empty slot
  would still make one fighter use the other's data.
- The disc load requests 0x8C bytes. The first 0x84 match PlMr.dat byte for
  byte. PUSH_ATTRS and Mario's slot 25 copy exactly that layout (side at 0,
  up at 0x18, down at 0x38, reflector at 0x60). No special reads the trailing
  0x28000000 and 0x03F50000. Cape and tornado use fp->u.mr and fp->mv.mr,
  reset by Mario's death and move code. GCC arm64 measured 256 of 400 and
  16 of 176 bytes respectively. The cape pointer is native, 8 bytes.
  The side and down paths have no Mario kind test or shared fighter state.
  Neutral bypasses Mario's fireball and vitamin selection even across landings.
- The shared color reset can call Samus's attribute reload (46 - 33 = 13).
  It reads this fighter's data and can scale fields at non-unit size. It runs
  no Samus onload and registers no items. Test both orders with Mario and
  Samus, plus Dr. Mario and Kirby with Mario's hat as isolation checks.
- No PlKbCpMM.dat, null MxDt hat file and symbol, effect 0xFF and all nine
  Kirby functions zero. No Mario copy mapping found. Shared swallow handling
  keeps Kirby's current ability.

## Checked

Play tests (2026-12-14, scripted, ACE 2.0.1): all four specials hit Mario at
close range: fireball 15%, cape 8%, tornado three hits for 12%, up special 9%
then 20% more (launches Mario off the stage). Holding B through the up special
rises and then dives straight down. Forward smash 17%, jab 3%, four throws, KO
and respawn. Costumes 0 to 8 are distinct; 15 falls back. Kirby swallowing him
keeps his ability (no hat). Results show "M.MARIO" for win and loss. Level 9 CPU
twice, two Metal Mario CPUs, and a 4 CPU vanilla match ran. Retail Mario,
Dr. Mario and Samus next to him in both load orders, Fox and Falcon in one: Mario's
fireball, cape and tornado work with him loaded first, and Mario's cape hits him
for 10%. Mod fighters next to him, the Players tab tile and an overlay match.
Every run exited 0 with no panic.

## Known gaps

- Kirby wearing Mario's hat in the same match as him is not tested (the
  harness cannot make Kirby copy Mario and then meet Metal Mario).
- The air tornado's lift (2026-12-15, temporary log of Mario's air tornado
  physics under his row): each B press in the script's window adds 0.95 to
  his vertical speed (for example -2.05 to -1.10), with the charge flag clear,
  but he falls 0.25 a frame faster each frame and the harness gets one press
  through every 7 or 8 frames, so he still sinks; no net rise was seen. Lift
  works as Mario's code reads his attributes. After the first air tornado the
  flag stays set (the common landing clears it only for Mario and Dr. Mario
  kinds, inferred to be the same on the console), so later air tornados get no
  lift until a ground tornado landing or death clears it.
- No side by side comparison with the console.
- Ground and air inputs for the harness (Z is B, C jumps). Tap Z for the
  bouncing fireball. Try a reflect, shield and clank. Left or Right with Z
  swings the cape and reflects shots. Down with Z starts tornado, then tap Z
  repeatedly for lift. Up with Z starts the rising punch. Release Z before
  animation end for special fall or hold through the end for the straight
  dive (zero horizontal speed, 4 units down per frame). Try steering and
  reversing during startup.
