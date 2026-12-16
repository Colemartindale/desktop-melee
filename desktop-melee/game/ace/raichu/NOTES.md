<!-- SPDX-License-Identifier: GPL-3.0-or-later -->
# Raichu (ACE)

All 11 files from Melee Unlocked, `sourceport/game/ace/raichu/`, pin
`6bd5b51516051761228e386d79a7589cb346fd0a`. Copyright (C) 2026 Hero88go and the
Melee Unlocked contributors, GPL-3.0-or-later. No upstream notes.

## Adaptations

- Kept MU's descriptor for the ACE build glob and generated registry. Used the native
  throw and spawn flag paths, ftLib_GetECBCenter, typed DP and DiscU32 for disc
  pointers, DISC_STRUCT for Jolt and DiscF32 for Kirby's speed, angle and lifetime.
  Guard failed spawns and check the owner before article 0 writes motion variables.
  Removed the Jolt position trace and Left, Right and Should be working reports.
- ACE 2.0.1 MxDt gives PlRc.dat, ftDataRaichu, internal 38, external 37, native 45,
  8 costumes, 322 animations in PlRcAJ.dat, sound bank 80 and effect file 40
  (EfRcData.dat, effRaichuDataTable). PlRc exports 0 at +0000, 3 at +00F4,
  4/5 at +0474/+04F4, 6/7 at +0574/+05D4 and 8/9 at +0644/+0688.
  The 28 rows end at +0474. All row headers and 91 retail callback addresses
  match. Pikachu supplies the death, item, model, knockback and down callbacks
  and the base for slot 25. Slot 32 is the common jump.
- CPU load +00D8 sets m-ex 12 in +0C9C. The custom table word +06CC starts
  zero. Use mu_ak_kind_from_mex(12), Ft_Kind_Pikachu (12), just for the priority
  2 CPU step, then restore the saved kind. No spoof during normal move callbacks.
- The load copies 0x100 bytes to this fighter's 0x424-byte buffer. The first
  0xF8 match the disc-ordered ftPikachuAttributes, followed by two zero words.
  Side uses fields from +24 through +58, up reads zip parameters and the +E0
  height box, down reads +B4 through +DC. Slot 25 retains Pikachu's height
  scaling. The neutral IASAs are empty. Up takes the non-Pichu branch (common
  effect 1012). Down uses common 1219 and Pikachu 1216. Load EfPkData.dat
  (7) through efAsync_LoadSync for 1216 even when neither mouse is present.
  That loader returns if already loaded. No edits to ftPk globals or retail tables.
- On arm64 the fighter variables are 0xCC bytes in a 0x190-byte union, with
  cancel and charge at +C0 and +C8. Pikachu uses separate per-fighter motion
  variables. Thunder's pointer is 8 bytes at host +8, its state word at +4.
  No native pointer is stored in a 32-bit slot.

### Thunder and Kirby

- Pikachu registers Thunder 81 and Jolts 89/90. Pichu uses 82 and 91/92.
  Kirby copies only neutral, with 147/148 and 149/150 respectively. Checked
  PlPk, PlPc and PlKb against the native enums. PlRc also says 89/90 and
  **xDC = 81**. Never run Pikachu's onload or MU's extra retail registration.
- Only internal 38 owns 304, 305 and 306. Keep the two itFunction tables
  (0 and 1) on 304 and 305. Neither the file's load nor its itFunction list
  uses index 2. Alias article 0 data there with the retail Thunder logic table.
  MU's single-state article 0 cannot handle the retail spawner's states 1 and 2.
  Set the private xDC to mu_ak_article_kind(gobj, 2) on load and after every
  attribute reload. Both down entries then use the same retail spawn code.
  It reads that copy for all four segments. The shared logic holds callbacks
  only. Neither load order can replace the other fighter's data via this path.
- PlKbCpRc.dat exports kbFunction 0/+0000, 1/+00C0, 2/+011C, 3/+019C and
  6/+021C. Two rows have callbacks +031C/null/+0368/+036C and
  +03F0/null/+043C/+04A8, both with the retail camera. Bone 43 at +02D4.
  Hat article 1 exports 0/+00, 6/+10, 9/+18, 10/+48, 12/+50, 13/+124.
  No copy item init. Shared Kirby support attaches the hat, loads EfKbPk.dat
  (36) and resolves 305 through the copied kind. Only the spawned Kirby item
  switches callback tables. No hat trail controller.
- Each Raichu owns a controller, active trail, history, model matrices and
  largetrailrc.dat archive. trJoint resolves through a disc pointer to a
  21-joint chain. All nine 0x60-byte rows at +06E4 match. Only the constant
  specs are shared. Use HSD_GObj_JObjKind, initialize the ancestor matrix,
  guard empty segment interpolation, and free both lists, active object and
  both heap-0 archive allocations on teardown. No static match pointers.

## Checked

Play tests (2026-12-14, scripted, ACE 2.0.1): at close range the shot hits Mario for 10%,
the side special 12%, the thunder 14%, forward smash 20% and jab 6%. Rechecked 2026-12-15:
the up special hits for 8% (its end hitbox) when the zip ends at Mario; the first script
zipped straight up, past him (spacing, not a fault). The winner portrait needed the results
camera aim (his results file carries Charizard's camera row; akaneia/common/mu_ak_results.c)
and shows his face in all three win poses (rechecked 2026-12-15 after the aim moved to the
head hurt capsule). Specials ground and air, four throws, KO and respawn, costumes 0 to 7
distinct and 15 falling back, results win and loss naming him, a 4 CPU match with him and
one with two of him, Mario and mod fighters (B. Falcon, Chun-Li, Fay, Luigi & Boo) next to
him, Kirby swallowing him wears his hat and fires his electric shot, Pikachu (13) and Pichu
(24) next to him in both load orders and as CPU, the Players tab tile and an overlay match.
Every run exited 0 with no panic or fatal.

The generated registry contains MU_AK_FIGHTER(mu_ak_raichu). All eight C objects
compiled without diagnostics and the melee_game static library linked. Swift
failed writing ModuleCache. Builds in the tracker covers native game code only.

## Known gaps

- Load order, visual effects, collision, CPU behavior and teardown are source
  checks only. Test both orders with Pikachu, Pichu, Kirby (each mouse copied)
  and another Raichu, plus Raichu alone. Pikachu and Kirby are the only retail
  fighter dependencies. Pichu shares code and effects. No other mod fighter
  supplies code, files, load, items or effects. Try resizing and respawning,
  then a new match. Check simultaneous Jolts and Thunder, reflection and shields.
- MU's strict trail start window excludes integral frames at speed 1. Check
  forward tilt (high, level, low), down tilt, forward/up/down aerials, face-up
  getup attack and down throw. Kept MU's air side startup landing helper and
  the discarded surface reflection calculations.
- Numbers retained from MU without independently validating each instruction
  include item state/flags 0/2, collision masks 0x3F, 0xFC0, 0x6000, 0x18000,
  Kirby's +1 horizontal offset, controller class/link/priority 0/0/0, proc 13,
  user data 4, pause test 1/2, distance 1, fade floor 0.01, curve coefficients
  -2, 0.5, 1, 2, 3, 6, and ordinary 0/1/-1 flags, indices, signs and frame
  arguments. Internal helper addresses in MU comments are provenance. No
  independent instruction-by-instruction or console comparison. Fighter, item,
  effect and CPU ids, export offsets, state counts and trail rows came from 2.0.1.

## Play inputs

Suggested harness lines, timing untested. Start on the ground, then repeat after
`C 100` and a short wait to clear jump squat. Z is B. No move requires changing
stick direction while holding B.

- Neutral, `Z 80`. Ground fires horizontally from bone 14. Air fires downward
  at about -0.4854 radians. Speed 1, lifetime 120. Air frame 32 gives 0.7
  backward and 1.8 upward, fall at 60 if still airborne. Kirby recoils at 40.
- Side, `Right+Z 80`, wait for hold, then a fresh `Z 80`. Try short and long
  waits. Ground accelerates, second press ends it, C jumps out, running off
  the edge launches. Air stops, charges while falling and launches on the
  second press. Charge caps at 4, so the strict greater-than-4 auto-release
  cannot fire normally. Check hit damage and recoil. Releasing Z alone is insufficient.
- Up, `Up+Z 80`, then optionally `Right 200` for aim during startup. Try both
  facings and hitting near the end. Ground and air use a five-frame zip.
  The second zip requires an angle over 360 degrees (+A8), so expect one.
  An aerial end hit before frame 13 can cancel to 367/368 and set jumps used
  to one. Test jumping or attacking afterward and the 28-frame landing path.
- Down, `Down+Z 80`. Stay under the descending Thunder, then try drifting away
  in air. Four segments activate 8 frames apart, from 150 units
  above at vertical speed -5. Check the self-hit burst and air lift (0.9).
