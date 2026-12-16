<!-- SPDX-License-Identifier: GPL-3.0-or-later -->
# Shadow (ACE 2.0.1)

Melee Unlocked, sourceport/game/ace/shadow/, commit
`6bd5b51516051761228e386d79a7589cb346fd0a`. Copyright (C) 2026 Hero88go and the
Melee Unlocked contributors, GPL-3.0-or-later. Imported all seven C files and both headers.

## Adaptations

- Use the 2.0.1 path throughout. The build glob emits `MU_AK_FIGHTER(mu_ak_shadow)`.
  Slot 2 returns immediately. Match fighters get the mouth and worn-item proc at 15,
  demo fighters get win audio at 9. Both get CPU setup at 2. The alternate win voice
  checks for a lower-placed "Sonic" (results mask 0x25). No Sonic helper or globals.
- The load at +004C registers ftData+0x48 entry 0 through mu_ak_register_article,
  which uses the added registry's lookup. MxDt has only 348. It points to the full
  charge overlay (+0CBC), with no itFunction or spawn. Leave the compiled 2.0.0
  shadow_items.c spring table disconnected so the registry cannot interpret color
  data as a spring. Initialize its unused owner pointer. No retail load or item
  registration, no saved retail slots, no Kirby articles. The target scan only
  reads It_Kind_Mato. No other fighter can supply or receive Shadow's article.
- The color reset in ftCo_800C0200 can index past the 33 retail events into
  ftKindCalcIndiviParamTable[56 - 33]. That would call ftPc_Init_LoadSpecialAttrs
  and ftPk_Init_LoadSpecialAttrs. The 0xF8 copy fits but the collision box at
  +0xE0 overlaps four integer charge settings and two floats. A size change
  could scale them as six floats. MU_AK_RELOAD_OWN_ATTRS selects Shadow's own
  0x154-byte reload for that path only. It does not re-enter slot 24. Other
  fighters retain their previous dispatch. Check resizing and respawn.
- CPU load +0154 sets 0x1C, stored at +015C via the +015E relocation to +1064.
  Custom data at +0F1C is zero. mu_ak_kind_from_mex(28) gives native 35, Diddy
  Kong (PlDd.dat), for mu_ak_cpu_process only. Restore Shadow immediately.
  This selects PlCo row 28 without calling Diddy's specials, load or articles.
- Use the forced disc header, DiscU32 for the overlay list, typed DP and DISC_STRUCT
  for attributes, ftCollisionBoxDisc and the output-argument conversion. Use local
  item and fighter flag paths, gmresultplayer.h, mu_ak_costume_symbol, and native
  dynamics templates. Preserve MU_FMADDS with the double builtin and float rounding.
  The library already uses -ffp-contract=off. Drop MU's trace counters. Keep the
  dynamics limit diagnostic. Added source notices and applied repository formatting.
- No mutable per-match static in Shadow. Charge, trail, costume and shoe state are
  per fighter and initialized at load. Death drops charge. Host pointers stay in
  native storage. DWARF sizes in bytes are 48 for fighter variables, 40 for motion
  variables and 16 for Kirby's trail in his 56-byte x44. Static assertions check
  all three and the legacy item union. Kirby's x44 texture callbacks require a
  parts hat with no joint. This hat has a joint. Loss frees and clears the hat.
  Rebind the spin effect's own TObj image descriptors instead of overwriting an
  archive's shared image pointers. HSD_TlutLoadDesc and MObjLoad allocate
  per-instance palette and material objects. The trail tint constant is read-only.

## Checked

Play tests (2026-12-14, scripted, ACE 2.0.1): at close range the homing attack hits Mario
for 11% (from mid range too), forward smash 14% and jab 3%. Rechecked 2026-12-15: the side
special hits for 9% fully charged from his spawn, and the down special's roll 3% (Down+B
held, then Down released with B still held). The first script missed on spacing, and its
charge ended because the play harness releases every key for 100 ms between script lines,
which drops the held Down the charge needs. Specials ground and air, four throws, KO and
respawn, costumes 0 to 6 distinct and 15 falling back, results win and loss naming him, a 4
CPU match with him and one with two of him, Mario next to him, mod fighters (B. Falcon,
Chun-Li, Fay, Luigi & Boo) next to him, the Players tab tile and an overlay match. Kirby
swallowing him wears his hat and his homing attack hits Shadow. Pikachu (13) and Pichu (24)
next to him, in both load orders and as CPU. Every run exited 0 with no panic or fatal.

- Read ACE 2.0.1 directly. PlSh.dat (347184 bytes), ftDataShadow, internal 56,
  external 55, native 63. PlShAJ.dat has 324 animation entries. Wall jump 1.
  All seven costumes (Nr, Bl, Yl, Gn, Mg, Mp, Tr) export PlySonicColor themselves.
  Effect file 53 EfShData.dat and bank 94 shadow.ssm. The model placement types
  for 5000, 5001, 5002, 5003 and 5006 are 6, 1, 6, 1 and 6. Particles 6004 to
  6006 use type 0. Checked SFX immediates 5001, 5007, 5049 and 5097.
- All 25 ftFunction slots dispatch through existing tables and hooks. Offsets
  below are hexadecimal, in slot order. Slot 3 replaces the sole MxDt default
  0x803D3998 (Sandbag). No Sandbag function runs. Checked all 36 animation,
  flag and move ID triples from +01E0 to +0660 against the C table, both swap
  masks, the 0x154 attribute block including warp multiplier 2.03, and the
  constant pools at +3C74 and +4D80.

      0 to 11   0000 0170 01DC 01E0 0660 0664 0668 066C 0670 06F4 0790 0834
      13 to 18  08D8 09DC 0A34 0A8C 0AF4 0AF8
      21 to 26  0B60 0BA8 0BF0 0CBC 0CF0 0D08
      32        0D90

- Kirby's MxDt cap is PlKbCpSh.dat, ftDataKirbyCopyShadow. All nine default
  function entries are empty. The file exports kbFunction slots 0, 1, 2, 3,
  4 and 6 at +0000, +00CC, +0138, +013C, +0140 and +0144. Checked the nine
  row triples and eight ftcmd animation pointers. Hat +0C matches the first
  0x68 bytes of Shadow's attributes exactly. +10 gives six dynamic bones.
  Trail color FFAB03FF at +18B4 and +18BC. The shared service preloads
  Sonic's EfSnData.dat (26) per MxDt. Relative 5001 and 5002 resolve through
  the copied kind to Shadow's 53. Swallow attaches the hat, Z uses its own
  homing attack and loss detaches it and unloads dynamics.
- The only fighter-specific retail calls are ftKb_SpecialN_800F1F1C on wall
  stop (checks Ft_Kind_Kirby, thus no effect 0x49E on Shadow) and
  ftKb_SpecialN_800EFAF0 on the actual Kirby during hat loss. Neither reads
  Shadow attributes. The standard jump reads co_attrs and this fighter's
  SFX. Ground and air physics use common data or explicit scalar arguments,
  and the collision routines get a converted host box. No retail special
  receives the Shadow layout. No other mod's special is called.
- Direct external calls and callback references from the live objects (nm -u,
  excluding data and port services), including common engine and SDK routines.
  Fighter_procCpu is compared and replaced. The shared CPU step calls
  ftCo_800B33B0, ftCo_800B2AFC, ftCo_800B2790 and ftCo_800B3E04. The inlines
  Fighter_OnItemPickup, Fighter_OnItemDrop and Fighter_OnItemInvisible use
  common held-item state. Slot 15 also hides the item, as in MU.

Fighter_ChangeMotionState, Fighter_procCpu, GObj_SetupGXLink, GXBegin, GXClearVtxDesc,
GXColor4u8, GXLoadPosMtxImm, GXPosition3f32, GXSetAlphaCompare, GXSetAlphaUpdate,
GXSetBlendMode, GXSetColorUpdate, GXSetCullMode, GXSetCurrentMtx, GXSetNumChans,
GXSetNumTevStages, GXSetNumTexGens, GXSetTevOp, GXSetTevOrder, GXSetVtxAttrFmt, GXSetVtxDesc,
GXSetZCompLoc, GXSetZMode, HSD_AObjReqAnim, HSD_AObjSetRate, HSD_CObjGetCurrent,
HSD_ClearVtxDesc, HSD_ForeachAnim, HSD_GObjGXLink_8039084C, HSD_GObjProc_RemoveProc,
HSD_GObj_SetupProc, HSD_JObjAnimAll, HSD_JObjSetMtxDirtySub, HSD_Randf, HSD_StateInitTev,
HSD_StateInvalidate, OSReport, Player_GetEntity, Player_GetPlayerCharacter,
Player_GetPlayerSlotType, Player_GetTeam, atan2f, efLib_DestroyAll, efLib_PauseAll,
efLib_ResumeAll, efSync_Spawn, ftAnim_8006EBA4, ftAnim_800704F0, ftAnim_80070C48,
ftAnim_80070CC4, ftAnim_80070FB4, ftAnim_IsFramesRemaining, ftAnim_SetAnimRate,
ftCamera_UpdateCameraBox, ftCliffCommon_80081298, ftCliffCommon_80081370, ftCo_80096900,
ftCo_8009A134, ftCo_AttackAir_CheckItemThrowInput, ftCo_FallAerial_Enter, ftCo_Fall_Enter,
ftCo_Fall_IASA_Inner, ftCo_IsCpuControlled, ftCo_JumpAerial_Enter_Basic, ftCo_Jump_CheckInput,
ftCo_Jump_GetInput, ftCo_LandingFallSpecial_Enter, ftCo_UnloadDynamicBones, ftCo_Wait_IASA,
ftColl_8007B62C, ftCommon_8007D5D4, ftCommon_8007D60C, ftCommon_8007D6A4, ftCommon_8007D7FC,
ftCommon_8007DA24, ftCommon_8007E2FC, ftCommon_CalcGroundAccel_DashRun,
ftCommon_CalcGroundAccel_Deaccel, ftCommon_CalcSelfAccel_Deaccel,
ftCommon_CalcSelfAccel_DeaccelAir, ftCommon_CheckFallFast, ftCommon_ClampSelfVelX,
ftCommon_Fall, ftCommon_FallBasic, ftCommon_SetSelfMovementFromGroundedMovement,
ftCommon_UpdateFacing, ftDrawCommon_80080E18, ftKb_SpecialN_800EFAF0, ftKb_SpecialN_800F1F1C,
ftParts_80074A4C, ft_80081D0C, ft_800824A0, ft_80082708, ft_800827A0, ft_80082B1C,
ft_800843FC, ft_80084DB0, ft_80084EEC, ft_80084F3C, ft_800881D8, ft_80088478, ft_8008A2BC,
ft_CheckGroundAndLedge, gm_8016B168, itGetHoldKind, itIsHeavy, lbVector_AngleXY,
lbVector_sqrtf_accurate, lb_8000B1CC, lb_8000FD48, lb_80011710, lb_80011E24, lb_800144C8,
memcpy, mpColl_8004B108, strcmp

Additional references confined to the disconnected spring object (never invoked on 2.0.1):

Item_80268E5C, itColl_BounceOffShield, itColl_BounceOffVictim, it_8026D8A4, it_8026E15C,
it_80272860, it_80272CC0, it_80273030, it_80273130, it_80275158, it_802762B0

- macOS melee_game static library only. All seven objects compiled without
  diagnostics. Style passed for 11 files. Fake-home disc checks reported
  12 passed, 0 failed, skipping the three real images.

## Known gaps

- No runtime checks. Test both orders with Kirby (4), Sonic (PlSn.dat, ACE
  external 30, hat preload and results), Diddy Kong (PlDd.dat, external 27,
  CPU identity only), and another Shadow. Pichu (24) and Pikachu (13) are
  isolation checks for the avoided reset. Try two Kirbys in different colors.
- No unverified fighter, CPU, article, effect file, bank, state ID or hat offsets
  used for dispatch. MU's unqualified listing offsets and legacy spring code
  refer to 2.0.0. No 2.0.0 disc comparison. Did not independently disassemble
  each callback. Remaining MU literals not verified at every use include
  0, 1 and -1 flags, indices, resets and unit rates, parts 0 to 3, eye frame 3,
  six player slots, debug pass 2, 9 and 33 vertices, radius 5 and colors FF/B4,
  audio levels 0x7F and 0xFF and pan 0x40, hit status 2, wall masks 0xFFF,
  0x6000, 0x3F, 0xFC0, 0x800 and 0x20, stick bits 0x20000, 0x40000 and
  0x80000 (checked against pad.h), level cap 2 and Kirby's seven next links.
  Legacy-only spring states 0 to 2, animations 1 to 3, flags 2 and sound 5019
  have no spring on this disc. Hit timing, damage and visual fidelity need play.

## Play inputs

Use PlSh.dat:0 through :6 and try :15 for fallback. Timings are inferred.
Start each air test with C, then enter the move while airborne. None needs
steering while holding B. Each example below uses separate harness lines.

- Neutral, ground or air. Z starts a rise and curl. Press Z again after 20
  charge frames or wait for 40. Within 58 units he aims above the closest
  enemy, otherwise he dives forward and down. Both use the hitbox in animation
  298. Expect a bounce on hit or terrain. Aim with an arrow at launch after
  releasing Z. Kirby uses the same test with hat animation 3.
- Side, ground or air. Right+Z starts a stationary charge with dust. After
  10 hold frames press Z again to dash, or Q, E or Tab to cancel. Wait 75
  charge frames to store full power, then use Right+Z again. Charging has
  no hitbox. Normal and full dashes hit (311 and 312, air 313 and 314 call
  those scripts). Air dash falls into special fall if it ends airborne.
- Up, ground or air. Up+Z starts Chaos Control. Release and send Right during
  startup to warp sideways, or leave neutral to go up. Early turns are possible
  before frame 6. Air startup halves velocity. Expect eight invisible,
  intangible warp frames, then 30 percent retained speed and special fall
  if airborne. No hitbox in 303 or 321 to 323. No spring.
- Down, ground or air. Try Down+Z for about 300 ms then release Down. Allow
  10 charge frames but fewer than 20 without a fresh B press. Earlier release
  cancels. Ground roll hits (315), opposite arrow turns (316, no hitbox),
  C during the roll jumps with a hitbox (317). C directly from charge
  disables the first hitbox. Air release dives forward (318, no hitbox)
  then rolls on landing. For levels 1 and 2 keep Down continuously held
  while re-pressing Z at least 10 frames apart. The harness release between
  lines can break that input. Holding B alone does not mash.
