<!-- SPDX-License-Identifier: GPL-3.0-or-later -->
# Ninten (ACE)

All ten files from Melee Unlocked, `sourceport/game/ace/ninten/`, commit
`6bd5b51516051761228e386d79a7589cb346fd0a`. Copyright (C) 2026 Hero88go and
the Melee Unlocked contributors, GPL-3.0-or-later. No upstream notes.

## Adaptations

- Added credit and SPDX, formatted the sources, used local headers and the existing
  CMake glob and generated descriptor registry. Removed the redundant hat index and
  repeated missing-kind log. Kept bounded spawn diagnostics.
- Use DiscU32 for the article list, typed DP for pointers, DISC_STRUCT for parameters,
  native ReflectDesc at +0xC0 and +0xE4, and the output argument of ftCollisionBox_FromDisc.
  Use x2210 for throw flags, x44_flag.x0 for spawn flags and Lucas's scale expression
  for Kirby. Copy 0x108 bytes from Ninten's own file on load and reset.
- No Ness or Lucas onload, yo-yo, PK Thunder, rope, or retail item registration.
  The disc load has three calls to 0x803D7058. Register indices 0 to 2 here and 3
  through the Kirby service. All spawns use mu_ak_article_kind, including Lucas's
  pellet spawn (index 1) and Kirby's lookup through the copied kind.
- Lucas supplies neutral entry, hold and release, side callbacks and bolt logic,
  bat pickup, smash physics and collision, selected recovery and reflector callbacks,
  motion variables and CPU logic. The shared air physics reads fall acceleration at
  +0x68 in both layouts. The other shared attribute reads use the matching prefix.
  No shared callback needs Lucas's Thunder or rope fields. The pellet reads row 0
  of Lucas's state table and expires on hit. It never installs a spark or writes the table.
- Ninten and his hat use a local adaptation of Akaneia Lucas's lucas_it_pkfreeze.c.
  Check original owner, current owner and exact held object before steering or clearing
  the pointer and damage/death callbacks. Detach a held shot on hat loss. Both Ninten
  indices share callback code only. Kirby uses ftKbLc_PKFreeze on his own x44.
  The bat also checks identity. The local wall axis is scratch space per call.
- Ness supplies ftNs_JumpAerial_Enter, its physics callback and PK Flash collision
  helper it_802AA810. The jump uses common inputs, attributes, SFX, motion variables
  and animation translation on the current Fighter. Keep the disc's truncated drift bits
  (+0xB28). No Ness-specific variable or attribute overlay. CPU uses fixed Ft_Kind_Ness
  (8 at +0x68), no mu_ak_kind_from_mex. Lucas's file-static spoof kind has just two
  callers, both writing 8. The proc restores the individual fighter's kind after AI.
- At +0x260C the disc calls 0x800D5CB0 with a Fighter pointer. Pass the proper GObj
  to ftCo_LandingFallSpecial_Enter with the +0x58 flag and +0x88 lag instead of
  MU's assertion. Up special has no steerable Thunder article. Down special reflects.

## Checked

Play tests (2026-12-14, scripted, ACE 2.0.1): slingshot 3% at close range,
forward smash (bat) 18% with a KO, jab 3%. PK Hypnosis (tap and held), the
up special flight and the reflector all play. Four throws, KO and respawn.
Six costumes; 15 falls back. Kirby swallowing him wears his hat and fires PK
Hypnosis. Results show "NINTEN" for win and loss. Level 9 CPU twice, two Ninten
CPUs, a 4 CPU ACE match and vanilla matches. Retail Ness (PK Fire 15%, PK
Flash, PSI Magnet, PK Thunder) and Lucas TDX (PK Fire, PK Freeze, PSI Magnet,
PK Thunder) work next to him in both load orders, as do Mario, Kirby and
Falcon, the mod fighters, the Players tab tile and an overlay match. Every run
exited 0 with no panic.

- ACE 2.0.1 MxDt internal 48, external 47, native 55. PlNt.dat (ftDataNinten),
  PlNtAJ.dat, six costumes Nr/Re/Gr/Aq/Pu/Bu. Effect 44 EfNtData.dat for fighter
  and hat, bank 87 ninten.ssm. No other fighter uses that effect index or bank.
- No fighter defaults. All 23 exports are wired (0 to 11, 13 to 18, 21, 22, 25,
  32, 35). Compared 28 rows from +0xD8 to +0x458 and six Kirby rows at +0x1E0
  for animation, flags, move and callback presence. Checked the fighter symbol map.
  PlNt common jump multiplier 0.8, max jumps 2, jump SFX word 540000.
- All four item defaults are empty. MU's 329 to 332 moved to 330 Hypnosis, 331
  pellet, 332 bat, 333 hat. Dr. Luigi has 329 and Metal Sonic has 334.
  PlKbCpNt.dat (ftDataKirbyCopyNinten) exports kbFunction 0 to 6 and itFunction
  index 3. Data root 0xF2C0, +0x0C points to 0xF2A8, +0x10 to 0xC720.
  First 0x44 parameter bytes match PlKbCpLc.dat. Kirby supplies the hat release.
- GCC arm64 sizes in bytes. Fighter variables 40 of 400, pointers at 24 and 32.
  Down motion 24 and shared motion 80 of 176. Hypnosis variables 32 of 504.
  Kirby's x44 fits an 8-byte pointer in 56 bytes.
- Generated MU_AK_FIGHTER(mu_ak_ninten). Nine C objects compiled without diagnostics.
  Swift failed on ModuleCache permissions before app link.

PK Hypnosis hitting (2026-12-15, temporary log of the article): it rises at 2.0
with gravity 0.05 a frame for its 100 frames, drifting 0.1 a frame forward, with
no hitbox in flight. Only the burst on release (article state 1) has one, from
its frame 10: 8%, radius about 15.6, Lucas's freeze element. The burst on stage
contact (state 2) has no hitbox in its script, so a hold that runs until it lands
never hits. Standing next to Mario and holding B for 1500 ms, it was let go at
about 19 units over Mario: Mario took 8% and was frozen (dark, held still). No
steering needed.

## Known gaps

- Not seen in play: reflecting a projectile, Akaneia Lucas
  in the same match (he is not on the ACE disc). No side by side comparison
  with the console.
- Akaneia Lucas's own Freeze still checks for any held shot and can clear a newer
  Kirby slot or callbacks. This is a source finding, untested in play. TDX uses
  its own identity check. Neither folder changed. Test all three and Kirby together,
  including losing a hat mid-charge and copying again while an old shot bursts.
- No unverified MU fighter, effect, CPU, article, hat data or state IDs. Checked
  item hold cases 1 to 4, hand slot 1, eye slots 0 and 1, results mode 14, bat
  spawn bit 0 and projectile bit 1. Numeric constants found in the disc code were
  checked for presence, without tracing every use. In particular the assignment
  of 0.7 ground versus 0.3 air, frame 4, lift 0.5 and 1, landing 30, collision
  box (12, 0, -2, 2, 2, 2), steering dead zone 0.2, burst 60 and scale 2,
  release delay 10, SFX repeat 40 and angle factors 0.0174533 and 0.017453292
  follows MU. No independent check of each 0/1 branch, command indices 0 to 3,
  four-word padding, log limit 4 or two decimal places. Console annotations,
  routine lengths, comparison counts (88 of 194 and 18 hat routines), listing
  base 0x81800000 and individual callback equivalences are upstream references.
- Verify the bound landing correction, aerial reflector startup on landing, reflection
  restarting grounded startup and lack of clamp on aerial End landing. Full build,
  ready log, picker, vanilla regression, play and results remain pending.

## Play inputs

Use DISC=ace and DESKTOP_MELEE_AK_P1=PlNt.dat. Z is B. Repeat each sequence
after C then a short wait for takeoff. These are suggested inputs from source.

- Neutral Z, then Right+Z or Left+Z, release Z. Try a tap and a long hold.
  PK Hypnosis appears above the head, steers and bursts on release, timeout or
  stage contact. Check the spent air jump. Repeat with Kirby after swallowing.
- Side Right+Z or Left+Z. A single horizontal slingshot pellet leaves the hand
  without recoil. Try hit, shield, reflection and clank. No lingering fire.
- Up Up+Z, then hold Left or Right through the lift. Ground hold transitions to
  air. Aerial startup zeros vertical velocity. Try reversing early and steering
  from frame 4, then watch the end lift and landing. Try near a wall and ledge.
- Down Down+Z, keep Z held against a projectile, then release. Try reversing on
  startup. The reflector has a 20-frame minimum. Air entry stops vertical motion
  and divides horizontal velocity by 1.1. Check reflection and landing.
- L or J for bat forward smash into a projectile. C twice with forward and back
  drift. Test both port orders with Ness, Kirby, Akaneia Lucas and Lucas TDX.
  Lucas TDX is a coexistence check only. Also test two Nintens and costumes 0 to 6
  (6 out of range).
