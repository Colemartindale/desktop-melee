<!-- SPDX-License-Identifier: GPL-3.0-or-later -->
# Meta Knight (ACE)

Melee Unlocked, `sourceport/game/ace/metaknight/`, commit
`6bd5b51516051761228e386d79a7589cb346fd0a`. Copyright (C) 2026 Hero88go and the Melee
Unlocked contributors, GPL-3.0-or-later. All seven files, no upstream notes.

## Adaptations

- Added attribution and SPDX, formatted the sources, dropped mu_disc.h, the allocation
  helper and the load trace. The ACE glob generates `MU_AK_FIGHTER(mu_ak_metaknight)`.
  The existing dispatch covers all 14 exports (0, 3, 4 to 11, 24, 32, 34, 35).
- Slot 0 copies all 341 native MotionState rows from ftData_MotionStateList on
  every gameplay load. Each VS player has a separate buffer. Only that buffer
  gets new animations for 27, 28, 53 and 60, new input for 53 and null input for
  60. The six stores at +006C through +0088 target four distinct rows. Retail
  loads before or after still reference the original. Loading a second Meta Knight
  leaves the first player's copy alone. A new match overwrites reused slots, and
  results keep both the 14 common demo rows and Mario's slot 40 table.
- MU aliases both attribute pointers to the disc and calls Sheik's 0x801100EC.
  That would replace the allocation freed on unload and register Sheik's needle
  throw, held needles, vanish and chain. Skip her load. Read wall jump from MxDt
  (0) and use PUSH_ATTRS with Mario's 0x84-byte layout for the engine's own
  backup. Slot 25 reloads from the same PlMk.dat block. No retail fighter file,
  retail onload or item registration. Slot 18 calls Mario's item drop. Slot 1
  resets part 0 and the first 32 bytes of this fighter's union through Mario's
  fields. Meta Knight starts at byte 200. GCC arm64 measured fighter vars 212
  of 400 bytes, motion vars 52 of 176, MotionState 56. No host pointers in disc
  words. The typed common attributes are disc ordered.
- Slot 35 clears the charge counter and four marks per entry. State 367 counts
  held frames. On return at frame 22, state 60 scales each active fp->x914
  capsule once by 1 + 0.006118333333333333 times held frames. ftColl_8007ABD0
  writes that capsule only. The 1.3671 multiplier is in this fighter's smash
  attributes. Fighter_ChangeMotionState resets smash state and clears active hits
  on ordinary transitions. Neither the script nor any state table stores damage.
- The CPU helper always writes m-ex 0x1C (+0104, +0114). Both instances would
  write the same value. Use a constant and mu_ak_kind_from_mex for each CPU
  step, restoring that fighter's kind afterward. Internal 28 is Diddy Kong
  (PlDd.dat), native 35. No Diddy load. Skip CPU setup for demo models.
- Use sound 5040 at both run sites (+0824 and +3AAC). Drop the 2.0.0 fallback.
  Correct MU's comments about jump consumption and the common rows.
- No PlKbCpMk.dat, no MxDt cap file or symbol, Kirby effect 255 and nine zero
  Kirby functions. Leave copy unset. The existing ftCo_ThrownKirby guard keeps
  Kirby's current ability. No writes to Kirby's copy data or fighter vars.

## Checked

- ACE 2.0.1 MxDt and PlMk.dat (330050 bytes, ftDataMeta), PlMkAJ.dat, internal
  42, external 41, native 49, seven costumes, 325 animations, effect 42
  (EfMkData.dat), bank 84 (metaknight.ssm), zero articles, no itFunction.
  ftFunction has 830 relocations. Both tables (+0120 and +0EC8) have 30 rows
  (341 to 370, animations 295 to 324). State 368 has only the camera callback.
- All six objects compiled without diagnostics and libmelee_game.a linked.
  Swift stopped at ModuleCache permissions. Isolation checks are by source.
- Play tests (2026-12-14, scripted, ACE 2.0.1): all four specials on the ground
  and in the air, hitting at close range (Mach Tornado 13%, Drill Rush 9%,
  Shuttle Loop 10%, Dimensional Cape follow-up 10%, repeated twice in a row),
  steering of the specials, forward tilt three-hit chain (15%), forward smash
  (15%), jab, throws in four directions, KO and respawn, seven costumes plus 7
  and 15 falling back, Kirby swallowing him (keeps his ability), results win
  and loss ("META KNIGHT"), the winner portrait in each win pose forced (2026-12-15:
  his results file has no camera row and he has no head bone, so the results camera aim
  takes his high hurt capsule, the round body, and shows his mask in poses 0 and 2),
  level 9 CPU twice, two Meta Knights as CPUs,
  retail Mario, Sheik/Zelda (her transform works), Fox, Falcon and Diddy next to
  him in both load orders (Mario's fireball, cape and tornado still work), the
  finished mod fighters, the Players tab and an overlay match. Every run exit
  0 with no panic.

## Inputs for testing

- Ground and air, Z spins for 45 loop frames. Steer sideways and up.
  Side + Z drills at 1.5, steer up/down. Up + Z turns on startup and steers
  during the rise with horizontal input. Check special fall and landing.
- Down + Z, aim by count 19 for an eight-way dash at 2.5. Holding Z centered
  selects neutral immediately (ground also accepts straight down). During the
  input window press X or Z with neutral, forward or back, or J/L for a side.
  Back reverses facing. Hold Z through the end to select by stick, release for
  the empty end, or try Q/E near count 19. Test both versions and land during
  the aerial release. The script can boost damage by 1.5 and spawn effect 1012.
- Walk forward + X, then two fresh X presses during the chain windows.
  Flick forward + X and compare tap, short hold, full hold and another tap.
  Jump with C, press again in air and hold through successive apexes. Reverse
  stick at jump entry to turn after frame 6. Try five air inputs and count.

- Air jumps and charged forward smash (2026-12-15, ACE 2.0.1, temporary log in
  the double jump and smash routines): PlMk.dat's max_jumps is 4 and takeoff
  uses one, so he has three air jumps (JumpAerialF, 365, then 366); a fourth
  press with all four used does nothing, and a press while still rising in an
  air jump is ignored until he falls (the routine's own test). MU's comment
  of five is wrong for 2.0.1. Forward smash held 46 frames next to Mario
  scaled each of its four hitboxes from 15 to 19 (15 times 1 + 0.0061183 * 46)
  and Mario took 19% (the tapped smash does 15%).

## Known gaps

- Win pose 1 ends with his back to the camera, so its winner portrait showed his cape. The
  results screen takes pose 0 for him instead (`mu_ak_results_variant`, a table of poses that
  face away; checked 2026-12-15 with pose 1 forced: pose 0 played and the mask is framed). Not
  compared with the console.
- Test Mario, Sheik, Kirby and a mirror in both player orders for the jumps.
- MU's state 364 landing reconstructs leftover console arguments from position.
  Items or flags x2219_b2 and x2223_b5 can change them. Floor Y of zero yields
  an infinite animation rate in ftCo_LandingFallSpecial_Enter. Console parity
  and gameplay impact are unverified.
- No console comparison of the jump heights or the charged smash.
- No unverified disc IDs used. MU's instruction annotations, register and field
  interpretations, branch logic, button masks, script windows and helper
  arguments were not independently reconstructed instruction by instruction.
