# Metal Sonic (ACE 2.0.1)

Melee Unlocked, sourceport/game/ace/metalsonic/, commit
`6bd5b51516051761228e386d79a7589cb346fd0a`. All seven files, GPL-3.0-or-later.

## Adaptations

- The existing CMake glob builds the six C files and generates the registry entry
  for `mu_ak_metalsonic`. PlNm.dat exports slots 0, 1, 3, 4, 5, 8, 9, 10, 11 and 25.
  All other MxDt function defaults match Fox. Slot 30 is costume data.
- Skip ftFx_Init_OnLoad entirely. PUSH_ATTRS copies his own ftFox_DatAttrs at load
  and reload. The wall jump flag comes from MxDt. This avoids even temporary writes
  to shared article slots. His own neutral replaces the gun. His dash animation
  callbacks replace both calls to ftFox_SpecialS_CreateGhostItem. Fox's side entries,
  dash collisions and end rows never spawn it. The up and down callbacks, appeals,
  pickup, visibility, drop and item throws need none of the three. Common back, up
  and down throws call ftFx_Throw_Anim, which gates the blaster on Fox or Falco.
  The CPU spoof ends before animation callbacks. The radio taunt also checks kind.
- Fox alone supplies retail fighter code. Falco shares Fox's effect file and uses
  separate articles. Fox registers laser 54, blaster 74 and illusion 56 from slots
  0, 1, 2. Falco registers 55, 75 and phantasm 57 from 0, 1, 3. Kirby has separate
  Fox and Falco laser and gun kinds. Test all three in both orders, including Kirby
  with each ability. Also test against added Sonic for the alternate result voice.
- MxDt assigns only local article 0. Read the list through DiscU32 and DP, register
  with mu_ak_register_article and spawn via mu_ak_article_kind. The shot attributes
  use DISC_STRUCT. Native fighter and item unions hold full pointers with size
  assertions. Fox motion variables stay per fighter. Only Metal Sonic instances
  share the native copy of 341 common rows with physics overrides at 64, 67 and 220.
- Use the local results headers, ftLib_GetECBCenter, x2210 throw flags and x44_flag.x0.
  Removed MU's load, shot and friction traces and the unbounded `release(:` print.
  Kept one-time spawn failures. As in MU, skip the invalid ground reflector friction
  call that treats the GObj as a Fighter. Preserve the previous gravity delay on up B.
- CPU priority 2 temporarily uses mu_ak_kind_from_mex(1), Ft_Kind_Fox (1).
  No Kirby descriptor. The shared swallow path keeps Kirby's current ability.

## Checked

Play tests (2026-12-14, scripted, ACE 2.0.1): every special hits Mario at
close range: short and long shot 4% each, side dash 14%, up special 6%,
reflector 3%; forward smash 15%, jab 4%. Specials ground and air, four throws,
KO and respawn. Costumes 0 to 5 are distinct; 15 falls back. Kirby swallowing
him keeps his ability. Results show "METALSONIC" for win and loss. Level 9 CPU
twice, two Metal Sonic CPUs, a 4 CPU ACE match and vanilla matches. Retail Fox
and Falco next to him in both load orders, with each using specials: Fox's
laser (3%), illusion with its ghosts, Fire Fox and reflector, and Falco's laser,
phantasm and Fire Bird all work. Mario, Kirby and Falcon next to him, mod
fighters, the Players tab tile and an overlay match. Every run exited 0 with
no panic.

- Read ACE 2.0.1 MxDt and PlNm.dat. Internal 49, external 48, native 56,
  ftDataMetalsonic, six costumes (Nr, Gr, Re, Gy, Ye, Bk), 327 animations,
  wall jump 1, effect 45 (EfNmData.dat), sound 88 (metal_sonic.ssm).
  No PlKbCpNm.dat, cap file or symbol, Kirby effect 255 and nine zero callbacks.
  No evidence of a Fox ability. Console behavior inferred from the tables.
- Compared all 35 motion rows (341 to 375), including flags, move words and
  relocated callbacks. Verified ten exports, CPU immediate 1 at +108 and store
  to +9E4, zero custom pointer at +944, both 0xD4 copy lengths, common row
  offsets, shot bone 22, move constants and results mask 0x25.
- Compared all 53 attribute words with PlFx.dat. Side uses +24 to +50, up +54
  to +94, down +98 through the 0x24-byte descriptor at +B0. Only +68 (20
  travel frames), +B0 (bone 4) and +BC (Y offset 0) differ. No writes to Fox
  globals or kind-indexed Fox audio lookup found in the retained callbacks.
- One itFunction with exports 0, 2, 6, 9, 10, 12 and 13, one state. Kind 334
  replaces MU's 333. No indices 1 to 3. Kinds 333, 335 and 336 belong to
  PlNt.dat, PlKx.dat and PlZx.dat respectively. Shot lifetime 35, short 8.
- Generated registry contains MU_AK_FIGHTER(mu_ak_metalsonic). All six C objects
  compiled without diagnostics. Swift ModuleCache permission denied before link.

## Play inputs

Use Z for B, arrows for stick, C to jump, Q/E for L/R and Tab for grab.
Try each on the ground and after jumping. Frame numbers are animation frames.

- Neutral Z enters 344 even on the ground. Release by frames 10 to 14 for speed
  5, or on frames 15 to 141 for speed 7. Holding at 15 restarts the windup,
  so aim for the first flash boundary. Reaching the loop costs 8% at frame 1.
- Left or right plus Z, keep holding Z and release from frame 15. Speed rises
  from 2 to 9 in 15-frame steps, freezing charge at 120. Q/E/Tab cancels
  charge. Press Z/Q/E/Tab from dash frame 2 to end early.
- Up plus Z starts an automatic charge. Aim before the hold animation ends.
  Try straight, diagonal and centered (upward in air). No B release required.
- Down plus Z, hold Z against a projectile then release. Release lag starts
  at 18. No Fox turn or jump interrupt. Also try landing while reflecting.

## Known gaps

- Fox's fixed effects 1160 to 1164 use EfFxData.dat (file 3). Entry and animation
  hooks suppress several, but launch and transitions can still request them.
  The shared missing-file guard skips unloaded models. Compare alone and with
  Fox or Falco present. Bound effect 1030 is common.
- Reflection seen (2026-12-15): with temporary debug code making Mario throw a
  fireball when the reflector starts (Metal Sonic about 27 units away), the
  reflector reflected it (state 362), the fireball hit Mario for 9%, and Metal
  Sonic took nothing. A level 9 CPU Fox rushed in and did not shoot.
- Not seen in play: the exact charge windows, sounds,
  and whether Fox's effects show when no Fox or Falco is loaded (alone with
  Mario nothing crashed). No side by side comparison with the console.
  MU's control flow and callback
  semantics were retained without a full instruction-by-instruction comparison.
  No unverified MU disc IDs were substituted. Console addresses in comments
  are upstream references. The diagnostic limit of one is local.
