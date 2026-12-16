<!-- SPDX-License-Identifier: GPL-3.0-or-later -->
# Luigi & Boo (ACE)

Imported all six C files and five headers from Melee Unlocked,
`sourceport/game/ace/luigiboo/` at `6bd5b51516051761228e386d79a7589cb346fd0a`.
Copyright (C) 2026 Hero88go and the Melee Unlocked contributors, GPL-3.0-or-later.
There was no upstream notes file.

## Adaptations

- Added provenance, formatted the sources, replaced MU's disc macros with typed DP reads and
  DiscU32 lists, supplied MU_FMADDS locally and used the native throw and camera flag unions.
  Removed the repeated misfire reports, including the invalid float argument. Kept MU's guards
  against the invalid fighter store through Boo and the ground friction call through a GObj.
- The build glob and generated registry pick up `mu_ak_luigiboo`. The 14 ftFunction exports
  are load (0), motion table (3), ground and air neutral (4, 5), side (6, 7), air up (9),
  down (10, 11), frame (23), attribute reapplication (25) and smashes (35, 36, 37).
  Slot 2 adds native unload cleanup. Ground up and the other defaults use MxDt.
- In src/melee/it/item.c, Item_80268E5C resolves the DAT state list as ItemStateDesc
  elements directly. The retail wrapper declares eight entries and Boo uses 27. The
  pointer slot, element stride and retail indexing are unchanged.
- The console calls Luigi's onload at 80142324. Here PUSH_ATTRS copies the Luigi attributes
  from PlLb.dat and only article 1 is registered. Calling ftLg_Init_OnLoad would also replace
  Luigi's fireball (105) with article 0. Neutral B is a Boo command. The motion table uses the
  decomp's ftLg callbacks, including Green Missile rows, without copying their implementations.
- The console state pointer at fp+22F8 becomes inline state after the entire native Luigi
  fighter block. The fp+2340 float multiplied by 1.6 on a misfire overlays only this fighter's
  motion union, which Luigi also uses for charge frames. The owner, Boo and removal function
  are full pointers. The unused 0x50 scratch area lives in the item pool. Compute the reversed
  state mask directly so no shared writable mask, companion or archive crosses players.
- Costume 0 uses the article model. Costumes 1 to 4 load PlLgBooWh.dat, PlLgBooAq.dat,
  PlLgBooPi.dat and PlLgBooSt.dat respectively. Each fighter owns a private heap 0 buffer and
  inline HSD_Archive. This avoids MU's repeated loads and borrowing from earlier players.
  Allocation failure falls back to the base model. Only the encoded CostumeDesc[0] word is
  exchanged with the model root during synchronous creation, then the old word is restored.
- Fighter_Spawn clears death3_cb and runs slot 25 before Luigi's OnDeath. Slot 25 replaces
  the companion, installs a KO callback and reloads Luigi's attributes. The KO callback
  removes Boo and suppresses respawning during KO attribute changes such as losing metal.
  The costume stays for the next stock. Slot 2 removes any remaining Boo, clears the effect
  owner and frees the costume buffer before the fighter returns to its pool. A new fighter
  starts with cleared state. If Boo goes first, its GObj destructor clears the matching
  fighter link and calls the original item pool destructor. Reuse an existing camera box
  and guard a missing one.
- SHARED_REQUESTS.md is absent at the pin. The request inferred from MU's Kirby header and
  implemented in both common layers is to allow a loaded hat with retail states and no ftcmd.
  Use MU_AK_KIRBY_RETAIL_STATES, the added kind's own hat slot, Kirby's retail Luigi gain
  behavior, loss and specials. Register hat_dynamics[0] as Kirby's Luigi fireball (132),
  the same file and article used when copying Luigi. No retail onload runs for this port.

## Checked

Play tests (2026-12-14, ACE 2.0.1, scripted): Boo spawns, follows, takes commands and
comes back after a KO. Neutral special (Boo state 10, two 7% hitboxes on the tongue
bones 13 and 11, frames 15 to 20) hits 7% when Mario stands about 9 to 15 units ahead
of Boo; at point blank and at long range it whiffs, as the hitbox positions logged
during a debug run showed (the logging was removed). Side special 9%, down special
13%, up special, forward smash with Boo 17%, jab 3%, tilts, aerials, throws, KO and
respawn. Costumes 0 to 4 distinct, each with its own Boo (PlLgBoo*.dat); 5, 6, 7
and 15 fall back to 0. Kirby copies him with Luigi's hat and fireball. Results read
LUIGI. Level 9 CPU games, retail Luigi and Dr. Luigi in both orders, Players tab
(tile L&B) and an overlay match. No panic or assertion in any run.

Read from ACE 2.0.1, 2026-12-14:

- PlLb.dat (314361 bytes), ftDataLuigiBoo, PlLbAJ.dat, internal 44, external 43, native
  kind 51. Five costumes use Luigi's PlLgNr, Wh, Aq and Pi files plus PlLbSt.dat. Luigi
  also supplies the result and victory wait symbols, effect 18 (EfLgData.dat) and bank 17.
  No MexCPU spoof in the load code. No hardcoded m-ex kind comparison.
- Compared 26 motion rows against the disc including flags, move IDs and callback targets
  (343's collision thunk at +E74 branches to 80084104). MxDt article kinds 324 and 325.
  Article 0 has no itFunction. Boo exports 0, 1, 2, 13. All 27 animation indices and
  81 callback offsets match. The costume index table and four CostumeDesc roots were read.
- Kirby's PlKbCpLg.dat has ftDataKirbyCopyLuigi and no ftcmd. Hat effect 37 is EfKbLg.dat.
  Contrary to MU's comment, all nine internal 44 Kirby callback words are zero here.
  Enabling the MU copy is a deliberate compatibility choice. Missing hat data follows the
  shared no-copy path. Dr. Luigi (47, kind 54) has no hat, pill 329, effect 18 and bank 86.
  The registry reuses the existing effect entry. No Dr. Luigi code or data is changed.
- GCC arm64 size probe, bytes used/available: fighter 368/400, motion 92/176, item 136/504.
  All six objects and registry compiled. Swift stopped at ModuleCache permission denial.
  Fighter style passed. Disc check with real home passed 16, with fakehome passed 12.

## Script targets (inferred from source)

Wait for Boo to approach after spawn or return, then release and press B again for each
command. In idle states 0 and 6 the ready bit is required. State 9 after forward smash also
accepts follow-ups. Test each input grounded and after jumping.

- Z with a centered stick sends Boo forward (10). No Luigi fireball.
- Left or Right plus Z sends Boo forward with the wider camera range (11). Ground Luigi
  enters cancelable state 343. In air he updates facing. Horizontal input takes precedence.
- Down plus Z with no horizontal input reverses Boo for the attack (12).
- Up plus Z uses Luigi's Super Jump Punch. In air with Boo idle (0 or 6), Boo returns
  along a curve and carries Luigi. Hold a direction during the catch to aim the release.
  Try again with Boo busy for the retail fallback.
- C-stick forward, up and down request Boo states 26, 20 and 19 when ready. Take a hit
  during a smash, KO during recovery, respawn, then reload with two different Boo costumes.
  Test both port orders with Luigi, Kirby and Dr. Luigi, including Kirby switching copies.

## Known gaps

- Not tested: Kirby copying retail Luigi in the same match (the harness sets one
  retail fighter only). The results screen name is LUIGI, from the disc. No console
  comparison.

No runtime, picker, results, match teardown, load order or full link verification.
The global style script reports existing formatting in desktop-melee/src/desktop_melee.c.
Explicit full-file style on the decomp's item.c flags existing formatting from line 56.
The changed lookup passed clang-format 18.1.8 in isolation.

No unverified disc IDs, kinds, CPU spoof, effect, costume or hat file numbers were substituted.
The following MU numeric literals outside the compared tables were not independently checked
at every use. Magnitudes are grouped without signs, casts, trailing zeros or type suffixes.
Console offsets in comments are upstream annotations, not native pointer arithmetic.

- Integers and masks: 0 through 17, 19, 20, 26, 40, 60, 63, 64, 101, 128, 144, 189,
  292, 343, 362 through 365, 367, 0x14, 0x20, 0x24, 0x27, 0x28, 0x2C, 0x33, 0x34,
  0x35, 0x37, 0x38, 0x39, 0x3C, 0x3F, 0x40, 0x50, 0x58, 0x60, 0xFC, 0x100,
  0x157, 0x200, 0xC00, 0x6000.
- Physics, input, camera and path constants: 0, 0.07, 0.1, 0.15, 0.2, 0.2875, 0.3,
  0.34906598925590515, 0.4, 0.5, 0.7, 0.75, 0.7853984832763672, 0.8, 0.9, 0.93,
  0.95, 1, 1.5, 1.57079632679489661923, 1.6, 1.7999999523162842, 2, 3,
  3.14159265358979323846, 3.2, 4, 5, 6, 7, 10, 15, 20, 30, 40, 60,
  0x1.65718ep-2, 0x1.1df4722d4405fp-6, 0x1.921fb54442d18p-1, 0x1.921fb54442d18p+0,
  0x1.921fb54442d18p+1, 0x1.921fb6p+0, 0x1.921fb6p+1, 0x1.921fcp-1.
