<!-- SPDX-License-Identifier: GPL-3.0-or-later -->
# Akaneia fighters: port notes

The foundation (Phase 0 of [akaneia-fighters.md](../../../docs/desktop-melee/akaneia-fighters.md))
for running the fighters an Akaneia 1.0.1 or ACE 2.0.1 disc adds as native C, and the first
fighter, Wolf (`wolf/NOTES.md`).

Source: Melee Unlocked, commit `6bd5b51516051761228e386d79a7589cb346fd0a`, GPL-3.0-or-later,
Copyright (C) 2026 Hero88go and the Melee Unlocked contributors. Each ported file keeps that
notice.

## What came from where

| Here | Melee Unlocked | Notes |
|---|---|---|
| `mu_mex.c`, `mu_mex.h` | `sourceport/game/shim/mu_mex.c`, `mu_mex_data.h` | Fighter readers only |
| `mu_ak_fighters.c` | `sourceport/game/akaneia/mu_ak_fighters.c` | Registry and creation tables |
| `mu_ak_fighter.h` | `sourceport/game/akaneia/mu_ak_fighter.h` | Descriptor format |
| `akaneia.h` | `MU_AK_*` macros of `sourceport/game/include/mu_native.h` | Plus the hook declarations |
| `akaneia.c` | the `ft_800852B0` hunk of `sourceport/patches/melee-native.patch` | File reset for added kinds; plus Desktop Melee's own sound bank sizing and development ports |
| `common/mu_ak_effects.c`, `mu_ak_sound.c`, `mu_ak_hud.c`, `mu_ak_services.c` | `sourceport/game/akaneia/common/` | Runtime services (F5) |
| `common/mu_ak_kirby.c`, `mu_ak_kirby.h` | `sourceport/game/akaneia/common/` | Kirby's copy abilities of the added fighters |
| `common/mu_ak_results.c` | the `fn_8017A318` and `fn_8017A67C` hunks of `gm_1798.c` in `melee-native.patch` | Results camera row and scale of an added character |
| `wolf/` | `sourceport/game/akaneia/wolf/` | Wolf; its own `NOTES.md` |
| `diddy/` | `sourceport/game/akaneia/diddy/` | Diddy Kong; its own `NOTES.md` |
| `charizard/` | `sourceport/game/akaneia/charizard/` | Charizard; its own `NOTES.md` |
| `lucas/` | `sourceport/game/akaneia/lucas/` | Lucas; its own `NOTES.md` |
| `sonic/` | `sourceport/game/akaneia/sonic/` | Sonic; its own `NOTES.md` |
| `dedede/` | `sourceport/game/akaneia/dedede/` | King Dedede; its own `NOTES.md` |
| `tails/` | `sourceport/game/akaneia/tails/` | Tails; its own `NOTES.md` |
| `../ace/bfalcon/` | `sourceport/game/ace/bfalcon/` | ACE's Black Falcon, the first ACE fighter; its own `NOTES.md` |
| `../ace/blastoise/` | `sourceport/game/ace/blastoise/` | ACE's Blastoise, the first ACE fighter with articles; its own `NOTES.md` |
| `../ace/chunli/` | `sourceport/game/ace/chunli/` | ACE's Chun-Li, a Zelda clone with a Kirby copy ability; its own `NOTES.md` |
| `../ace/daisy/` | `sourceport/game/ace/daisy/` | ACE's Daisy, a Peach clone that hands two articles to Peach's retail item kinds, the first trail block (GetTrailData); its own `NOTES.md` |
| `../ace/fay/` | `sourceport/game/ace/fay/` | ACE's Fay, a Fox clone with seven articles and a HUD for her neutral special modes, with her own `NOTES.md` |
| `../ace/knuckles/` | `sourceport/game/ace/knuckles/` | ACE's Knuckles shares Sonic callbacks, has spring kind 335 and a Kirby hat. See `ace/knuckles/NOTES.md` |
| `../ace/lucina/` | `sourceport/game/ace/lucina/` | Lucina, kind 60. Marth's load and effect file 16, 12 aerial Dancing Blade overrides, slot 45 trail, Roy CPU spoof, no Kirby ability. See `ace/lucina/NOTES.md` |
| `../ace/luigiboo/` | `sourceport/game/ace/luigiboo/` | Luigi & Boo, kind 51. Luigi callbacks, Boo 325, private costume archives and Kirby’s Luigi copy. See `ace/luigiboo/NOTES.md` |
| `../ace/metaknight/` | `sourceport/game/ace/metaknight/` | Meta Knight, kind 49. Private common rows per player, Mario defaults, Diddy CPU spoof, no Kirby ability. See `ace/metaknight/NOTES.md` |
| `../ace/ninten/` | `sourceport/game/ace/ninten/` | Ninten, kind 55. Ness jump and CPU, Lucas callbacks, Hypnosis 330, pellet 331, bat 332 and Kirby shot 333. See `ace/ninten/NOTES.md` |
| `../ace/raichu/` | `sourceport/game/ace/raichu/` | Raichu, kind 45. Pikachu CPU and defaults, article 304, Jolt 305 with Kirby callbacks per item, private Thunder 306. See `ace/raichu/NOTES.md` |
| decomp hooks (below) | the matching hunks of `melee-native.patch` | Reduced to calls into this folder |
| registry generation in `desktop-melee/desktop-melee.cmake` | `sourceport/game/CMakeLists.txt` | Same `const MuAkFighter mu_ak_<name> = ` match |

## Adaptations, and why

- **MxDt.dat is not relocated.** MU relocates the archive in place. Here `archive.c` aborts on
  an archive outside MEM1, and a host `malloc` buffer is outside it. `mu_mex.c` keeps the file
  as read and resolves each pointer slot through the archive's relocation table (`mex_ptr`,
  the `MX(T, slot)` macro).
- **Own MxDt layout.** Our `DISC_PTR` is a plain `uint32_t` and `DP` takes two arguments (MU:
  a union and one argument). Taking the address of a big-endian scalar is a GCC error, so the
  pointer slots are `DiscU32` structs.
- **Inert without the mod disc.** `mu_mex_boot` reads nothing unless
  `desktop_melee_mod_disc()` (set from `DESKTOP_MELEE_MOD_DISC`, else the Match tab's Mod disc
  setting, after a strict SHA-1 check) is
  non-NULL. Every hook tests `MU_AK_KIND` or `MU_AK_CKIND`, which no retail kind matches.
- **Kind numbering.** Added kinds are `FT_KIND_AK_BASE` (`Ft_Kind_Max + 1`) plus 40 slots;
  added character kinds are `ChKind_Max + 1` plus 40. MU puts them at the same places.
- **PlCo.dat remap.** On an m-ex disc the special fighters sit behind the added ones (shift 8
  on Akaneia). `desktop_melee_ak_plco` gives `ftPartsTable` and `Fighter_804D6540` remapped
  copies at the end of `Fighter_LoadCommonData`, including the thrown skeleton entry.
- **No select screen.** Desktop Melee has no CSS (the app always runs the overlay, and the menu
  bar's Players tab picks fighters), so MU's `mncharsel` hooks, `MELEE_AK_CSS`,
  `MELEE_AK_RESULTS`, the CSS mode gate and the Slippi online check are dropped. An added fighter
  is selectable when its files were found and its descriptor carries `MU_AK_READY`.
- **The menu bar picker (F8).** `desktop_melee_assets.c` reads what MU's `mu_css_mex_setup` and
  `mu_css_mex_build` read from the mod disc's `MnSlChr.usd`: the public `mexSelectChr` (MU's
  `MexSelectChr`), its icon model (joint i + 1 is icon i) and its portrait animation (frame =
  external id + costume * stride), and MxDt's select icon table (`mu_mex_css_icon`, MU's
  `mu_mex_css_icons` reduced to the external id and announcer call). The roster gets each
  selectable added fighter after Melee's 25, in that table's order, with its name from MxDt;
  Melee's own fighters take their portraits from the same animation on a mod disc (the retail
  animation there holds emblems). `gmdesktopmelee.c` plays Fox for a character kind the open
  disc cannot play (a pick saved with another disc) and costume 0 for one past its count; the
  Players tab finds a saved added fighter again by name (`players.pN.added`).
- **Common services (F5).** `common/` is imported with the same treatment as a fighter: SPDX and
  credit header, `unifdef -DMU_AKANEIA_FIGHTERS -DMU_AK_HAVE_ITEM_CREATE -DMU_NATIVE`,
  `mu_disc.h` removed, `DP` given its type (`mu_ak_hud.c`, `mu_ak_effects.c`),
  `ftLib_80086960` renamed `ftLib_IsFighter`, clang-formatted. `mu_ak_services.c` lost its Sonic
  hooks until Sonic was ported; they are back as in MU (`mu_ak_services_apply`, called from
  `mu_ak_apply`). `mu_ak_effects.c` logs its first twelve resolved effects (bring-up
  evidence, as `mu_ak_sound.c` already does for sounds).
- **Kirby's copy abilities.** `mu_ak_kirby.c` and `mu_ak_kirby.h` get the same treatment as
  `common/` (SPDX and credit header, `unifdef`, `mu_disc.h` removed, `DP` given its type,
  clang-formatted); the struct attribute is written `typedef struct DISC_STRUCT MuAkKirbyCmd`
  (our `DISC_STRUCT` goes before the tag), `DISC_NULL(x)` becomes `DP(FigaTree, x) == NULL`, and
  the decomp's field names differ: `fp->x594.x594_s32`, `fp->x594.x0_1.x597_bits`,
  `fp->x3E4_fighterCmdScript.x8.u`. The declarations MU keeps in `include/mu_native.h` are in
  `akaneia.h`. The hook sites are MU's (`ftCo_800BD9E0`, `ftKb_Init_800EE528`,
  `ftKb_SpecialN_800EEC34`, `800EED50`, `800EEEC4`, `ftKb_SpecialN_Enter`,
  `ftKb_SpecialAirN_Enter`, `800F16D0`, `800F1A8C`, `ftKb_Init_UnkMotionStates3`, `800F1BAC`);
  the effect and sound services ask `mu_ak_kirby_copy_kind` as in MU.
- **Results screen.** MU's `gm_1798.c` hunk keeps the camera row in that file behind
  `RESULT_KIND`/`RESULT_SLOT_OFF` macros (written for MU's own reading of the retail tables by
  name). Our decomp already reads `gmResultCharacterScaleData` and `gmResultCharacterData` by
  name, so the row's load and lookup moved to `common/mu_ak_results.c` and the hook only swaps the
  two row pointers and the scale for an added character. MU's `mu_rui_note_results_scene`, Slippi
  rank call and the other non-Akaneia parts of these hunks are not ported. Not from MU: a disc's
  row can miss its fighter (ACE 2.0.1's Raichu has Charizard's row byte for byte; Skull Kid,
  Fay, Meta Knight and Sonic BM have none and take Mario's), so for those `mu_ak_results_aim`
  (called from `fn_80179990`) moves the winner's portrait camera onto the fighter's head when the
  portrait is taken, and backs it off until the head fits. The head is the first high hurt
  capsule (Meta Knight, with no head bone, has his round body there); the head bone, at the
  base of the head, is the fallback, and it framed a shoulder or the hands in Sonic BM's and
  Fay's pose 2, which tips the head.
  Also not from MU: a win pose whose row is all zero (ACE 2.0.1's Zero, pose 1, whose animation
  also shrinks him away before the copy) is swapped for the next pose the row frames
  (`mu_ak_results_variant`), and so is a pose listed there as ending with the fighter's back to
  the camera (ACE 2.0.1's Meta Knight, pose 1, which framed his cape).
- **Palette animations past 255.** `HSD_TObj.tlut_no` is 16 bits, as MU has it (`tobj.h`): ACE
  2.0.1's stock icon animation goes past 255 palettes, and the decomp's byte gave most added
  fighters' stock icons another icon's palette.
- **Sound banks.** The per-bank tables of `lbaudio_ax.c` hold 128 banks (`LB_SSM_CAP`) and the
  loader runs over `lb_ssm_n` (55 on the 1.02 disc). `mu_ak_sound_view`, `mu_ak_sound_request`
  and `mu_ak_sound_loaded` live in `lbaudio_ax.c` since they reach its static tables, as in MU.
  MU's stage, 20XX, voice and test parts of that file are not ported.
- **`Can't load SFX file; bank(id=1) buffer overflow` on the mod disc was ours.** Resident bank 1
  is sized from the retail sample sizes (`offsets_arr_803BC4E4`), and Akaneia's `nr_name.ssm`
  holds 471168 sample bytes against the retail 348160 (`end.ssm` and five others are 32 bytes
  larger too). m-ex sizes banks from its own table, which is only read later; here
  `desktop_melee_ak_ssm_sizes` reads each retail bank's header (word 1, the sample size) from
  `/audio/us/` and `/audio/` before the banks are allocated and only ever raises a size. The
  line is gone on the mod disc; on the 1.02 disc the function returns at once.
- **Animation owner.** m-ex extends the fighter (at 0x23EC) with the owner of the animation it
  plays; `struct Fighter` gets `mu_anim_owner` at its end (ASSERT_SIZE is off on PC), set in
  `Fighter_ChangeMotionState` and read for added kinds only in `ftanim.c`.
- **CPU tables.** The PlCo CPU rows (`Fighter_804D64FC` x4 to x20, `ftcpuattack.c` and
  `ftCo_0A01.c`) are read at `MU_AK_CPU_KIND(fp->kind)`: the m-ex internal id on an m-ex disc,
  the kind itself otherwise. `mu_ak_cpu_process` (m-ex MexCPU_Process, a fighter's own CPU
  code run inside the game's CPU step) came with Tails: MU's `ftCo_0A01.c` hunk, next to the
  file-private steps it calls. `mu_ak_mp_joint_list` (own ledge search, for Lucas's Rope Snake) came
  with Lucas: MU's `mplib.c` hunk, returning the file-private `jointListStart`.
- **File size.** `DVDFastOpen` is replaced by `lbFileGetSize`.
- **Development ports.** `DESKTOP_MELEE_AK_P1`/`_P2` take a costume after a colon
  (`PlWf.dat:3`), read in `desktop_melee.c` and checked against the fighter's m-ex costume count
  (`akaneia.c`), and apply to the debug VS match (`gmvsmode.c`) and the overlay's match
  (`gmdesktopmelee.c`); not in MU, which has a select screen.
- **Dropped:** `MELEE_TEST_AK_MOTION`, `MU_EXPORT` entry points (`mu_ak_native_build`,
  `mu_ak_native_fighters`), the `MU_AK_HAVE_*` fallback list (the generated list is the only
  list; with no fighter it is empty and the registry is `{ NULL }`), `mu_ak_cpu_list`, the
  `codes.gct` scan, stages, music, menus, retail-fighter costume widening, 20XX, netplay.
- **Mod disc check remembered.** The verified mod disc is remembered as path, size and
  modification time in `<pref path>/mod-disc.verified` (`desktop_melee.c`); any change in the
  three hashes it again. Measured on an APFS clone: 14 s hashed, 4 s remembered, 11 s after a
  `touch`. The Match tab's Mod disc control (`desktop-melee/ui/ModDisc.swift`) runs the same
  check on a background thread (`desktop_melee_mod_disc_check_start`, with progress) and
  writes the same record, so the launch after a choice does not hash again. The record holds
  one disc: switching between Akaneia and ACE hashes once per switch.
- **Stay heap.** Akaneia's `IfAll.usd` is 957212 bytes and overflowed the retail Stay heap
  (`lbMemory: no room for 957216 bytes`, then `PANIC lbmemory.c:147`). As MU does, the Stay
  heap is 2 MB larger, only when a mod disc is open.

## ACE 2.0.1

The same build serves the ACE 2.0.1 disc (`DESKTOP_MELEE_MOD_DISC`, verified by size and SHA-1
like Akaneia 1.0.1). Everything the layer sizes is read from the disc's MxDt, so ACE needed no
per-disc constant: 33 added slots (of 40), 57 effect files (of 64), 100 sound banks (of 128), 101
article kinds (of 192). What changed for it:

- **CPU rows.** PlCo.dat's CPU tables (`Fighter_804D64FC` x4 to x1C) have 32 rows on both mod
  discs, and an added fighter reads the row of its m-ex internal id (`MU_AK_CPU_KIND`). Past 31
  the read goes on into the next table, whose rows are lists too; on ACE the internal ids 39 and up
  read the edge guard table (x1C) on into the x20 floats, which are no pointers. MU reads such a
  row the console's way (`mu_ak_cpu_list`: a value that is no game address reads as 0 or RAM);
  host addresses have no such mark here, so `desktop_melee_ak_cpu_list` (`akaneia.c`) checks that
  the row points into PlCo.dat's data block, which `Fighter_LoadCommonData` now passes on, and
  gives an empty list otherwise. Every row of the 1.02 and Akaneia discs points into PlCo.dat
  (measured from both files), so their reads are unchanged.
- **First ACE fighter.** Black Falcon (`desktop-melee/game/ace/bfalcon/`, kind 52) proved the
  ACE creation path with no change to a shared file: `game/ace/<fighter>/` is picked up by the
  build's glob and its descriptor by the registry, his kind follows from his internal id 45, his
  effect file 43 and the enlarged retail `captain.ssm` load from MxDt, and the slots he leaves
  empty take Captain Falcon's retail functions as MxDt's defaults. A test build without his
  MexCPU spoof read his own CPU rows past PlCo.dat's 32 and logged `[ak] CPU table row 41B40000 is
  no list in PlCo.dat; read as an empty list` through a 5400-frame four-CPU match: the guard's first
  run (`ace/bfalcon/NOTES.md`). He has no articles.
- **First ACE item kinds.** Blastoise (`desktop-melee/game/ace/blastoise/`, kind 61) is the first
  ACE fighter with articles: MxDt's item lookup gives his Hydro Pump and Bubble item kinds 342 and
  343 on 2.0.1 (MU's 2.0.0 comments: 344 and 345), with no MxDt default logic for either; the
  registry served them from the disc with no change to a shared file (`[ak] item kind 342
  created`, spawned, hit, shielded, reflected; `ace/blastoise/NOTES.md`). His MexCPU spoof id 0x1F
  is an m-ex internal id (Sonic on ACE), mapped with `mu_ak_kind_from_mex` as for Tails.
- **A clone that runs a retail onload.** Chun-Li (`desktop-melee/game/ace/chunli/`, kind 62)
  calls Sheik's onload from her own, which on the console also hands her first four articles to
  Sheik's retail item kinds. A Sheik loaded before her then failed an assert in its needle code,
  so her load does the rest of Sheik's onload without those four calls (`ace/chunli/NOTES.md`);
  Sheik and a Zelda turning into Sheik next to her keep their own articles. Her item kinds are
  344 to 347 on 2.0.1 (MU's 2.0.0 comments: 346 to 350, five entries). She is the first ACE
  fighter with a Kirby hat (`PlKbCpCn.dat`).
- **A clone on retail item kinds.** Daisy (`desktop-melee/game/ace/daisy/`, kind 43) runs
  Peach's retail side and up specials, so her load hands her articles 0 and 2 to Peach's retail
  explosion and parasol kinds (98, 103), as MU and the console do: whichever of a Peach and a
  Daisy loads last gives both its two. Unlike Chun-Li's case this is kept, because her side and
  up specials need those kinds, and her two articles are Peach's word for word (a deep compare
  of `PlDa.dat` and `PlPe.dat` through their relocations). Peach next to her, in both load
  orders, and Peach on the 1.02 and Akaneia discs play the same (`ace/daisy/NOTES.md`). Her item
  kinds are 288 to 294 on 2.0.1 (MU's 2.0.0 comments: 287 to 293). She is the first fighter with
  a trail block (ftFunction slot 45, `MU_AK_HOOK_TRAILDATA`), already wired in the registry.
- **A clone with no retail item kind.** Dr. Luigi (`desktop-melee/game/ace/drluigi/`, kind 54)
  is Luigi's retail code but for the neutral special, and MxDt names Luigi's function for every
  slot he leaves empty. His load copies Luigi's attribute block from his own file and hands his
  one article to m-ex's item lookup only (no `it_8026B3F8` with a retail kind), so Luigi's
  fireball and Dr. Mario's pill keep their kinds; his pill is its own kind, 329 on 2.0.1 (MU's
  2.0.0 comments: 328). Luigi and Dr. Mario next to him in both load orders, and on the 1.02
  and Akaneia discs, play the same (`ace/drluigi/NOTES.md`).
- **Liu Kang** (`ace/liukang/`, internal 58, external 57, kind 65) shares Chun-Li's shot
  and CPU helper. His load keeps Sheik's wall jump, skips her retail article registrations
  and registers only kind 352. Captain Falcon supplies OnDeath. Kirby's `PlKbCpKg.dat`
  requests article 1, absent from his one-entry list, so the native copy skips the shot.
  C objects built, play tests pending (`ace/liukang/NOTES.md`).
- **Lucas TDX** (`ace/lucas2/`, internal 37, external 36, kind 44) uses Ness's callbacks
  with his own attributes and articles 295 to 303. His four PK Thunder trail scripts
  differ from Ness's. Keep them on 299 to 302 instead of replacing retail 70 to 73.
  The registry resolves trails and the flash burst from their parent article even after
  reflection or a hat change. C objects built, play tests pending (`ace/lucas2/NOTES.md`).
- **Metal Mario** (`ace/metalmario/`, internal 46, external 45, kind 53) uses Mario's
  defaults with six PlMM.dat exports and a held-B dive. Fireball 326 and cape 328
  use his own data. The cape shares Mario's logic and selects 328 at spawn so neither
  load order writes Metal Mario's data into retail slot 83. No Kirby hat. C objects
  built, play tests pending (`ace/metalmario/NOTES.md`).
- **Metal Sonic** (`ace/metalsonic/`, PlNm.dat, internal 49, external 48, kind 56)
  uses ten exports and Fox's defaults. He copies his own Fox-layout attributes
  and reads wall jump from MxDt without registering any retail items. His only
  article is shot 334. No Kirby hat. C objects built, play tests pending
  (`ace/metalsonic/NOTES.md`).
- **Shadow** (`ace/shadow/`, PlSh.dat, internal 56, external 55, kind 63)
  has 25 exports and a nine-state Kirby copy. Added kind 348 holds his charge
  overlay. There is no spring. The CPU poses as Diddy Kong. The color reset
  uses Shadow's reload to avoid scaling charge timers as Pikachu collision data.
  Library built, play tests pending (`ace/shadow/NOTES.md`).
- **Sonic BM** (`ace/sonicbm/`, PlSc.dat, internal 43, external 42, kind 50) uses 14
  exports and Mario's MxDt defaults without Mario's onload. Articles 321 to 323 are his
  own. He shares EfSnData.dat (effect file 26) with Akaneia Sonic and nothing else. The
  CPU poses as Diddy Kong (m-ex 28). No Kirby hat. Play tests: `ace/sonicbm/NOTES.md`.
- **Wario** (`ace/wario/`, PlWr.dat, internal 35, external 34, kind 42) runs his own
  code only: no articles (MxDt kind 287 unused), no CPU spoof, Falcon's attribute reload
  on the color reset path as on the console, Kirby hat PlKbCpWr.dat. Play tests:
  `ace/wario/NOTES.md`.
- **Toad** (`ace/toad/`, PlTd.dat, internal 57, external 56) runs Mario's MxDt
  defaults without Mario's onload. Shot 349 is his own; the meter HUD and its saved
  attributes are per fighter (the file shares one block). No CPU spoof (Ganondorf's
  neighbouring PlCo rows, as on the console), no Kirby ability. Play tests:
  `ace/toad/NOTES.md`.
- **S. Mewtwo** (`ace/smewtwo/`, PlSm.dat, internal 39, external 38, kind 46) runs
  Mewtwo's MxDt defaults without Mewtwo's onload and shares his effect file 13. Wave 308
  and flame 310 are his own kinds. The CPU poses as Dr. Mario (m-ex 21). HUD and three
  trail files per fighter, no Kirby ability. Play tests: `ace/smewtwo/NOTES.md`.
- **Skull Kid** (`ace/skullkid/`, PlSd.dat, internal 40, external 39, kind 47) runs
  Ness's MxDt defaults and effect file (EfNsData.dat) without Ness's onload. Articles
  311 to 313 are his own. The CPU poses as Diddy Kong (m-ex 28). No Kirby copy. Play
  tests: `ace/skullkid/NOTES.md`.
- **Zero** (`ace/zero/`, PlZx.dat, internal 51, external 50, kind 58) runs Link's retail
  side, up and down specials with his own 0x10-byte attributes, read as zeros past the
  block. His load registers only 336 and 337, and his scripts never raise the flag that
  makes Link's boomerang or bomb. The CPU poses as Young Link. No Kirby hat. Play tests:
  `ace/zero/NOTES.md`.
- **Sub-Zero** (`ace/subzero/`, PlSz.dat, internal 59, external 58) shares Chun-Li's
  shot, CPU helper and up special interrupt. His load runs no retail onload and registers
  only 353 and 354; wall jump comes from MxDt. Captain Falcon supplies OnDeath. Kirby's
  PlKbCpSz.dat would put the hat's 1.5-frame shot into 353 for the match, so Kirby's spawn
  swaps it in only while his shot is created. Play tests: `ace/subzero/NOTES.md`.
- **Wolf SSBU** (`akaneia/wolf/`, PlWfU.dat, internal 52, external 51, kind 59) runs Wolf's
  descriptor callbacks; his m-ex code is byte for byte PlWf.dat's. He shares Wolf's costumes,
  effect file 22, bank 62 and Kirby hat, and has his own animation file and item kinds 338 to
  341. No CPU spoof. Play tests: `akaneia/wolf/NOTES.md`.
- **Akaneia's seven on ACE.** ACE carries them as fighters 27 to 33 and they log `ready` there too
  (not yet play-tested on ACE). `PlDd.dat` (6 bytes), `PlLc.dat` (32 bytes) and `PlSn.dat` (1
  byte) differ from Akaneia's in their data, `EfWfData.dat`, `EfSnData.dat`, their `.ssm` banks
  and PlCo.dat differ, Charizard, Sonic and Dedede have more costumes (7, 8, 9), and their item
  kinds sit one higher (Wolf 254 to 257 against 253 to 256), all read from the disc.

What differs between ACE 2.0.0 (Melee Unlocked's comments) and 2.0.1 (read from the disc):

| | 2.0.0 | 2.0.1 |
|---|---|---|
| MxDt fighters | 65 (added kinds up to 0x41) | 66 (added kinds up to 0x42) |
| Internal 58 | Giga Bowser, `PlGkp.dat` | Liu Kang, `PlKg.dat`; Sub-Zero `PlSz.dat` is 59; `PlGkp.dat` is on the disc but not in MxDt |
| Article kinds | 104 | 101; ACE fighters' item kinds moved (Metal Mario 325 to 326, Dr. Luigi 328 to 329, Toad 354 to 349) |
| Stages (internal, external) | 155, 372 (MU says "ACE", no version) | 149, 366 |
| Music | 231 | 224 |
| `PlSd.dat` (Skull Kid) | | 445601 bytes, with the IASA callbacks MU's `skullkid_speciallw.c` names as 2.0.1's |

The MxDt layout (version 1.1, the fields `mu_mex.c` reads) and the internal ids of the ACE
fighters MU names (Wario 35 to Toad 57) are the same. ACE's header title is the same as Akaneia's
("Super Smash Bros. Melee: Akaneia"); only the hash tells them apart.

## Decomp files hooked

Each hook is tagged `desktop-melee` and listed in `licenses/LICENSE.md`.

| File | Hook |
|---|---|
| `src/melee/ft/forward.h` | `FT_KIND_AK_*`, `FT_KIND_TABLE_MAX`, `CK_KIND_TABLE_MAX` |
| `src/melee/ft/ftdata.c`, `ftdata.h`, `ftdemo.h`, `types.h`, `ftanim.c`, `fighter.c` | Per-kind tables sized `FT_KIND_TABLE_MAX` |
| `src/melee/ft/ftdata.c` | `ft_800852B0` resets the added kinds; `ft_8008549C` zeroes them |
| `src/melee/gm/gm_1A3F.c` | `desktop_melee_ak_boot()` after `lbDvd_80018F58` in `runGameMode` |
| `src/melee/ft/fighter.c` | PlCo remap in `Fighter_LoadCommonData`, and its archive for the CPU rows' bounds; m-ex onLanding |
| `src/melee/ft/ftparts.c` | m-ex costume to retail parts costume |
| `src/melee/ft/ftcolanim.c` | the console's inlined color reset event for added kinds |
| `src/melee/ft/kinds/ftPeach/ftpeachfloat.c` | m-ex onFloat (both checks) |
| `src/melee/ft/kinds/ftCommon/ftCo_JumpAerial.c` | m-ex onDoubleJump |
| `src/melee/ft/kinds/ftCommon/ftCo_AirCatch.c` | m-ex onZair (tether) |
| `src/melee/ft/kinds/ftCommon/ftCo_AttackS4.c`, `AttackHi4.c`, `AttackLw4.c` | m-ex smash hooks |
| `src/melee/pl/player.c` | `ftMapping_list` sized `CK_KIND_TABLE_MAX`; `Player_MuSetAkKind` |
| `src/melee/lb/lbheap.c` | Stay heap +2 MB on a mod disc |
| `src/pc/launcher_data.cpp`, `.hpp`, `src/pc/main.c` | mod disc hashing and opening (F1) |
| `src/melee/ef/types.h`, `efasync.c`, `efasync.h`, `eflib.c`, `efsync.c` | effect file table of 64; ids 5000 to 8999 through `mu_ak_effect_sync`; kept archives and deferred spawns |
| `src/sysdolphin/baselib/particle.c`, `generator.c` | particle ids of an added fighter's bank numbered from bank * 1000 |
| `src/sysdolphin/baselib/jobj.c` | m-ex segment scale compensation, on while added fighters are in use |
| `src/melee/ft/kinds/ftCommon/ftCo_09F7.c`, `src/melee/it/iteffect.c` | script and item effects 5000+ |
| `src/melee/lb/lbaudio_ax.c`, `src/melee/ft/ft_0877.c` | added sound banks; 5000+n sound ids; retail bank sizes from the disc |
| `src/melee/it/kinds/itnesspkthundertrail.c` | Added PK Thunder balls select their own four trail articles |
| `src/melee/it/item.c`, `it_26B1.c` | articles past `It_Kind_Kyasarin_Egg` from the registry; `mu_ak_item_create`; owner record; item sound ids |
| `src/melee/if/ifstatus.c`, `ifstock.c`, `src/melee/gm/gm_1601.c` | m-ex emblem and stock icons; names, themes, record and unlock guards |
| `src/melee/ft/ftafterimage.c` | m-ex GetTrailData |
| `src/melee/ft/ftanim.c`, `fighter.c`, `types.h` | animation owner; costume textures; zeroed attribute copy |
| `src/melee/ft/ftcpuattack.c`, `ftCo_0A01.c` | CPU rows at the m-ex internal id; a list row outside PlCo.dat reads as empty (`MU_AK_CPU_LIST`); `mu_ak_cpu_process` (Tails's CPU code) |
| `src/melee/mp/mplib.c` | `mu_ak_mp_joint_list`: the stage's collision joint list (Lucas's tether ledge search) |
| `src/melee/ft/ft_0BF0.c`, `kinds/ftCommon/ftCo_AppealS.c`, `ftCo_Catch.c` | m-ex OnIntroL/OnIntroR (1P mode splash poses), OnAppeal (taunt), OnCatch (grab and dash grab), at m-ex's injection points 800BF0EC, 800BF20C, 800DECDC, 800D8CB4 (each function's end) |
| `src/melee/ft/kinds/ftCommon/ftCo_ThrownKirby.c`, `ftKirby/ftkirby.c` | Kirby copies an added fighter (common/mu_ak_kirby.c) |
| `src/melee/gm/gmresult.c`, `gmresultplayer.c`, `gm_1798.c` | results screen: HUD file icons and emblems, name and portrait frames, camera row and scale |
| `src/melee/gm/gmvs.c`, `gm_1736.c`, `gm_17C0.c`, `gm_180A.c`, `gm_181A.c`, `gmclassic.c`, `gmhomerun.c`, `gmmultiman.c` | save and record writes skipped for added kinds |
| `src/melee/gm/gmvsmode.c` | development ports `DESKTOP_MELEE_AK_P1`/`_P2` |

## Open gaps

- **1P screens:** `gm_1A9B.c` (ending movie) is not ported. 1P modes refuse added kinds only at
  their record writes; the menu bar only starts VS matches and plain melee-pc's select screen
  does not offer added kinds, so mode admission is not guarded.
- **In-game select screen:** plain melee-pc (no `DESKTOP_MELEE_OVERLAY`) shows Melee's own 25 on
  a mod disc. MU's m-ex select screen (`mncharsel.c`: its icon table and count in place of the
  retail 25 at every use, the icon model, portraits, emblems, Random) is not ported.
- **Retail fighters on the mod disc:** m-ex costumes past the retail count are not widened.
- **Not checked:** the announcer's call for an added fighter in the menu bar (the icon's sound
  id, as m-ex's select screen plays it); the Windows and Linux settings window with added
  fighters (`settings_window.cpp` shows their disc names; only syntax-checked on macOS).
