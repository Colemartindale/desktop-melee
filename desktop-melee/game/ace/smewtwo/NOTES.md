<!-- SPDX-License-Identifier: GPL-3.0-or-later -->
# S. Mewtwo (ACE)

All 11 files from Melee Unlocked, `sourceport/game/ace/smewtwo/`, pin
`6bd5b51516051761228e386d79a7589cb346fd0a`. Copyright (C) 2026 Hero88go and the
Melee Unlocked contributors, GPL-3.0-or-later. No upstream notes.

## Adaptations

- Added credit and SPDX, formatted the sources, kept MU's descriptor for the ACE
  build glob and generated registry. Typed DP and DiscU32 for the article list,
  HUD models and trJoint, native throw and spawn flag paths, ftLib_GetECBCenter,
  HSD_GObj_JObjKind. Guard failed spawns. Removed the 2.0.0-only `[sm]` sound
  report: the 2.0.1 PlSm.dat (288181 bytes) has no such call (+20A0..+2154).
- ACE 2.0.1 MxDt: PlSm.dat (ftDataShadowMewtwo), internal 39, external 38,
  native 46, 7 costumes, effect file 13 (Mewtwo's EfMtData.dat, which carries an
  effBehaviorTable on ACE), sound bank 81 (smewtwo.ssm), no wall jump. Articles
  307 to 310; the load registers only 1 (308, travelling wave) and 3 (310,
  flame). Exports 0, 3 to 11, 23, 24, 25, 32 and 34, all wired. All 20 state rows
  at +012C match MU (animation, flags, move word, own offsets and all 51 retail
  callback addresses). The onload's row patches at +0B9C and its 16 camera rows match.
- MxDt defaults come from Mewtwo (internal 16): ondeath ftMt_Init_OnDeath, the
  six item callbacks (no-ops) and knockback enter/exit. His export replaces
  Mewtwo's onload, so Mewtwo's it_8026B3F8 registration of Disable and Shadow
  Ball never runs for him. No retail item kind is touched.
- Retail code he runs: ftMt_SpecialNStart_Phys and ftMt_SpecialLw_Phys (both
  ft_80084F3C), common AttackAirHi/AppealS/AttackAir callbacks and the camera.
  Rows 342 to 345, 347, 348, 350 (Shadow Ball) and 357 (AirHiLost) point at
  Mewtwo code but nothing enters them: his own callbacks only change to 341,
  346, 349, 351 to 356, 358 and 359. dat_attrs is his ext_attr read as
  ftMewtwoAttributes, which only those unreachable rows would read.
- CPU: +0070 tests the custom table word +0C78, never written, so +0D6C always
  replaces Fighter_procCpu with +2DF4, which writes +0E08 (21) into fp->kind for
  the CPU step. mu_ak_kind_from_mex(21) gives Ft_Kind_DrMario.
- Onload: the console also sets dat_attrs_backup (+2D8) to the disc attributes,
  leaking the fighter's buffer and handing disc data to HSD_ObjFree at teardown.
  Only dat_attrs is set here. The 341-row common copy is one static block per
  player slot (the console allocates one per load). A demo fighter (14-row table)
  keeps its table and gets no HUD; it still registers, resets, loads trails and
  sets its model parts. All of the fighter variables are cleared on load.
- Native pointers: the side grab's victim stores the captor's player slot in
  its 32-bit cmd_vars[1] (console: a Fighter pointer), so two S. Mewtwos and
  Kirby share no static. Targets, the item owner and the HUD are 8-byte fields in
  native structs. The HUD archive and data are freed with the HUD object.
- Damage callback: native void signature (the return was ignored). Hit list
  entries also hold items, whose +1994 the console reads out of range: only
  entries that are live fighters count. Target checks also require the slot's
  current fighter to be the one saved at transform.
- Effect 39 at +2128 is passed the joint, but ids below 0x250 read a Vec3*: the
  console gets about zero from the JObj header, so the origin is passed. The
  eight 5002 effects go through the shared m-ex effect path on file 13.
- Article silencing writes the shared disc attributes, as on the console
  (articles 2 and 3 share them; nothing spawns 2). The flame's NULL last
  position stays MU's zero vector.
- Trails: three controllers (PlSmTr1/3/5.dat) per fighter. The 8 rows at
  +4F80..+5438 match, including fade 10 for motion 56 and colors only on row 66.
  Identity ancestor matrix, guarded empty segment, and both matrix lists freed.

## Checked

Play tests (2026-12-14, scripted, ACE 2.0.1): at close range the neutral special hits Mario
for 8%, the side grab 11%, forward smash 11% and jab 6%. Rechecked 2026-12-15: the up
special hits for 1% when his flight passes through Mario (its hitbox, frames 5 to 13, sits
ahead of him on a path at least 36 degrees up, so it misses a Mario behind or below him;
seen in a debug trace). The down special transforms him and a second press turns him back,
with the meter filled by debug code for that test (dealing damage fills it; a natural fill
had reached only 34% dealt when a KO reset it). Specials ground and air, four throws, KO and
respawn, costumes 0 to 6 distinct and 15 falling back, results win and loss naming him, a 4
CPU match with him and one with two of him, Mario next to him, mod fighters (B. Falcon,
Chun-Li, Fay, Luigi & Boo) next to him, the Players tab tile and an overlay match. Kirby
swallowing him (no copy ability on this disc). Mewtwo (10) and Dr. Mario (22) next to him,
in both load orders and as CPU. Every run exited 0 with no panic or fatal.

All seven C files compile in melee_game with no diagnostics; the generated
registry contains MU_AK_FIGHTER(mu_ak_smewtwo). Style PASS on the folder.

## Known gaps

- Test against Mewtwo (effect file 13 shared, his defaults) in both orders, with
  Kirby holding Mewtwo's copy, and two S. Mewtwos. Check Shadow Ball, Confusion,
  Teleport and Disable on Mewtwo and Kirby next to him. Dr. Mario only supplies
  CPU logic. No mod fighter supplies code or data.
- Kirby: no PlKbCpSm.dat, no cap entry, Kirby effect 255, nine zero kbFunction
  entries for internal 39. No Kirby descriptor; Kirby keeps his ability.
- Numbers kept from MU without checking each instruction: transform speeds and
  landing lags, scale 1.06, hitbox upgrade +20/+5/+5/+15, power costs and caps,
  motion masks 0x03F93AC3 and 0x93, energy 60 and color 94, cooldown 100, jump
  timer 18, rise 0.28333, up special angles and speed 2.98697, reflector 50,
  (0,8,8), 10, grab box 40, hold 45 frames, article lifetimes 35/40, speed 2.5,
  floor probes, HUD meter scale, effect bones {3,7,13,28,31,42,44,53}.
- Not checked against a console: the HUD, trails, the side grab pull and the
  victims' release.

## Play inputs

Timing untested. Repeat each after `C 100`. No special needs the stick moved
while B stays held.

- Neutral, `Z 600` on the ground (air neutral does nothing). Two 8% body hits
  at frames 32 to 34 and a ground wave (308) that keeps travelling while B is
  held, then stops and drops a flame (310). 100-frame cooldown.
- Side, `Right+Z 80` next to the opponent. 0% boxes at 12 to 16 (grab window), a reflector,
  then an 11% hit at 40. A caught fighter is pulled in front of him for up to
  45 frames. Air the same.
- Up, `Up+Z 80`, then `Right 300` to steer. Ground and air: startup, then a
  flight with a 5% hit and 1% and 3% hits, then helpless fall.
- Down transforms (10% hits at frames 3 to 5) only when the meter is full:
  deal about 60% first, then `Down+Z 80`. Again to revert.
