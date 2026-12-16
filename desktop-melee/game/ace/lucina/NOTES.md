<!-- SPDX-License-Identifier: GPL-3.0-or-later -->
# Lucina (ACE)

Melee Unlocked, `sourceport/game/ace/lucina/`, commit
`6bd5b51516051761228e386d79a7589cb346fd0a`. Copyright (C) 2026 Hero88go and the Melee
Unlocked contributors, GPL-3.0-or-later. All three files, no upstream notes.

## Adaptations

- Added attribution and SPDX, formatted the files, removed unused includes and made
  the landing helper private. The ACE glob generates `MU_AK_FIGHTER(mu_ak_lucina)`.
- Slot 0 calls Marth's `ftMs_Init_OnLoad`. It only copies MarsAttributes from Lucina's
  own file. No PlMs.dat, PlFe.dat, retail item registrations or writes to other fighters.
  Slot 25 stays an explicit no-op to suppress the default attribute reload.
- Slot 3 uses a private copy of Marth's native 32 rows initialized on load. The two disc
  tables at +00EC and +0510 match. Replace physics for 358 to 360 and collision for
  358 to 366. Keep host callback pointers in MotionState. The other specials, item
  and knockback events and common double jump come from MxDt defaults.
- ACE 2.0.1 loads the double at +0BA0 through the relocation at +09EA. Repeated
  aerial first swings scale gravity and terminal velocity by 1.2 (MU uses 1.9).
  Marth's shared side special uses Lucina's own fp+222C. Her resets at load, death
  (slot 1), landing (34) and swing touchdown clear only +22F4 and +22FC in her vars.
- Map the CPU spoof argument 0x1A with `mu_ak_kind_from_mex`. Only Lucina's kind
  changes during the CPU step, then it is restored. No Roy load or shared spoof global.
- Slot 45 uses the existing Daisy path through `MU_AK_HOOK_TRAILDATA` in
  `ftCo_800C2600` and `ftCo_800C2FD8`. The decomp's SwordAttrs is already disc ordered.
- Leave the Kirby descriptor empty. PlKbCpLu.dat exists with symbol ftDataKirbyCopyLu,
  but MxDt has null cap pointers, effect 255 and nine zero Kirby functions for 53.
  The existing swallow guard keeps Kirby's ability. No fallback to Marth's copy.

## Checked

- ACE 2.0.1 MxDt and PlLu.dat, ftDataLucina, PlLuAJ.dat, internal 53, external 52,
  native kind 60, seven costumes, bank 91 (lucina.ssm), zero articles. Only Marth
  and Lucina use effect 16 (EfMsData.dat). Roy uses 49. No other ported ACE or
  Akaneia fighter uses Marth's or Roy's state table or load. Separate kinds and
  Kirby slots, private state table and trail, no shared mutable fighter state.
- Checked the six exports, twelve callback relocations, CPU argument, physics
  constants and compiled trail bytes against the disc. Both C objects compiled
  without warnings. Swift stopped at ModuleCache permissions before the app linked.
- Play tests (2026-12-14, ACE 2.0.1, scripted): Shield Breaker tap 9% and charged 14%,
  Dancing Blade four swings grounded (18%) and aerial (15%) with landing and repeated air
  use, Dolphin Slash 12%, Counter, forward smash 14%, jab, tilts, aerials, throws, KO and
  respawn; costumes 0 to 6 distinct, 7 and 15 fall back to 0; Kirby swallows her and keeps
  his ability; results LUCINA; level 9 CPU games; retail Marth and Roy in both orders;
  Players tab grid tile; an overlay match. Shield Breaker and Counter effects show.
  No panic or assertion in any run.

## Known gaps

- Not tested: Kirby copying Marth in the same match (the harness sets one retail
  fighter only). The 1.2 air fall factor was read from the disc by the port, not
  compared against a console. No console comparison of the trail colors.
