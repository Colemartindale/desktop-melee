<!-- SPDX-License-Identifier: GPL-3.0-or-later -->
# Dr. Luigi (ACE)

ACE 2.0.1's Dr. Luigi (`PlDl.dat`, m-ex `ftDataDrLuigi`, internal 47, external 46, native kind
54), native C. The fifth ACE fighter ported and a clone of Luigi: he runs Luigi's retail code for
every move but the neutral special, which throws a pill of his own. Process:
`docs/desktop-melee/akaneia-fighters.md`.

## Source

- Melee Unlocked, `sourceport/game/ace/drluigi/`, commit
  `6bd5b51516051761228e386d79a7589cb346fd0a`. Copyright (C) 2026 Hero88go and the Melee Unlocked
  contributors, GPL-3.0-or-later.
- Imported: `drluigi.h` (Luigi's eighteen states, the article, the pill's attributes),
  `drluigi.c` (load, the m-ex MexCPU spoof, the state table and the descriptor),
  `drluigi_specialn.c` (the neutral special on the ground and in the air, its two collision
  callbacks and the pill throw) and `drluigi_items.c` (the pill: spawn and itFunction
  callbacks). MU has no notes file for him.
- His own code for the four slots `PlDl.dat` exports (0 onload, 3 move_logic, 4 specialn, 5
  specialairn); every other slot takes MxDt's defaults for internal 47, which are Luigi's (the
  same words as internal 17's).

## Adaptations

Each is a difference between Melee Unlocked's decomp and build and ours. No behavior changes.

| Change | Where | Why |
|---|---|---|
| SPDX line and Melee Unlocked credit at the top of each file | all | repository rule for ported files |
| `#include "mu_disc.h"` removed; `DP(x)` becomes `DP(T, x)`; the `DISC_PTR(void)` article list and `DISC_GET` become `DP(DiscU32, ...)` and `DP(Article, items[i].v)` | `drluigi.h`, `drluigi.c`, `drluigi_items.c` | our `DP` takes the type; Daisy's and Blastoise's treatment |
| `fp->throw_flags_b0` becomes `fp->x2210.x0.throw_flags_b0` | `drluigi_specialn.c` | our `Fighter` field names |
| `MU_FMADDS` defined in the file (MU's `include/mu_native.h` macro, unchanged) | `drluigi_items.c` | we have no `mu_native.h`; Blastoise's treatment |
| While his CPU step runs he poses as `mu_ak_kind_from_mex(0x11)` instead of `Ft_Kind_Luigi` (kind numbering) | `drluigi.c` | `PlDl.dat` stores `0x11` (`li r10, 0x11` at code+0x98) as the spoof kind: an m-ex internal id. For a retail id the native kind is the same (static assert), so the value is unchanged; written this way so the spoof does not depend on that (B. Falcon's and Blastoise's case) |
| Static asserts on the state ids, the row count and the attribute block size | `drluigi.h` | the values the disc's code passes (`0x155`, `0x156`, 18 rows, 0x98 bytes) |
| Comments give 2.0.1's item kind (329) next to MU's 2.0.0 one (328); the header says ACE 2.0.1 | `drluigi.h`, `drluigi_items.c` | read from the disc; the code never had the number (`mu_ak_article_kind`) |
| clang-formatted to the repository's `.clang-format` | all | the style check covers `desktop-melee/` |
| MU's descriptor comment said nothing had run and he was not marked ready, while its flags said `MU_AK_READY`; the comment now points at the play tests here | `drluigi.c` | the comment contradicted the code |

Kept from MU: the `[ak] Dr. Luigi pill: item kind N at ...` line (first eight pills) and MU's
two native guards, each with its `[ak]` line: no item kind for the article, and the item
creator's result tested. The mod's code has no debug `OSReport` of its own (no relocation of his
ftFunction or itFunction block names `OSReport`), so nothing of his prints unbounded.

Retail fighters: his load does what retail `ftLg_Init_OnLoad` does with his own file (the 0x98
byte attribute copy) but hands his article to m-ex's item lookup (`MEX_IndexFighterItem`,
`803D7058`), not to `it_8026B3F8` with Luigi's fireball kind, so unlike Chun-Li and Daisy he
registers nothing under a retail item kind (no relocation of his ftFunction block names
`it_8026B3F8`). His pill is item kind 329, its own: MxDt's item lookup gives Luigi (17) and Dr.
Mario (21) no entries, and nothing of his calls Dr. Mario's code or names Dr. Mario's pill kind.
Luigi and Dr. Mario were still checked next to him in both load orders (below).

Checked for the 64-bit class of bug: his attribute block is Luigi's `ftLuigiAttributes`, a
`DISC_STRUCT` copied by `PUSH_ATTRS`; the article list is read as `DiscU32`; the pill's
attributes are a `DISC_STRUCT` (`hit_sfx` reads 5026 from the big-endian word `0x13A2`); no host
pointer is stored in a disc slot (he has no fighter or item variables); the CPU spoof id is an
m-ex internal id mapped with `mu_ak_kind_from_mex`.

Read from the ACE 2.0.1 disc (MU's comments say 2.0.0):

- `PlDl.dat` is 217524 bytes. It exports ftFunction slots 0, 3, 4 and 5, the four MU names; no
  slot was added. Its move_logic has 18 entries (341 to 358) plus Luigi's two demo rows after
  them, compared word for word with retail `ftLg_Init_MotionStateTable` (main.dol `803D0628`,
  read from the 1.02 disc): every animation id, flag word, move id and callback is Luigi's
  except the collision callbacks of 341 and 342 (code+0x4D8 and +0x568, MU's two).
- MxDt's defaults for internal 47 equal internal 17's (Luigi's) in every slot: 0, 1, 3 to 11,
  13 to 18, 21, 22, 25, 30, 32 (`800CBBC0`), 38 to 40.
- **Item kind:** MxDt's item lookup for internal 47 has one entry, 329 (MU: 328), with no MxDt
  default logic (all 15 words zero). `x48_items` holds one article; `itFunction` holds one block
  with exports 0, 6, 9, 10, 12 and 13, the six MU names (one state at code+0xA4, 0xCC, 0xFC).
  The pill's attributes are MU's values: 0.9, 0, 50, 0.85, 1.2 and sound 5026.
- Effect file 18 (`EfLgData.dat`, Luigi's retail file); sound bank 86 (`[ak] sound: fighter kind
  54 id 5008 -> 860008 (bank 86 loaded)`). ACE's `luigi.ssm` is enlarged (612160 sample bytes
  against 372992, `PORT_NOTES.md`); Luigi's own bank, not his.
- **Kirby:** MxDt gives him no hat file and no Kirby functions (cap file `-`, effect 255,
  internal 47 empty in `kirby_function` tables 0 to 8), so there is no `drluigi_kirby.c`, as in
  MU.

## Checked (2026-12-12, ACE 2.0.1, macOS, windowed play tests with scripted input)

- Boot: `[ak] Dr. Luigi (PlDl.dat)`, ready.
- Neutral special (pill, item kind 329) ground and air: hitting, turned back off the floor,
  reflected by Fox and Mario, clanking, shield bounce against a CPU Dr. Mario. Luigi's green
  missile ground and air with the misfire, Super Jump Punch ground and air, cyclone ground and
  air.
- Jab, smashes, aerials, taunt, one midair jump, grab, pummel, 4 throws, KO and respawn.
- 6 costumes plus an out of range one.
- Kirby swallowing him: no copy ability (none on the disc), no crash.
- Results win and loss: name, portrait, banner.
- Level 9 CPU, cpu4, 5400 frames twice. Luigi and Dr. Mario next to him in both load orders,
  and on the 1.02 and Akaneia discs, play the same (he registers no retail item kind).
- Regressions on 2026-12-12: ACE vanilla cpu4, 1.02 vanilla 1v1 and cpu4 (0 `[ak]`/`[mex]`
  lines), Wolf, Dedede, Tails, B. Falcon, Blastoise, Chun-Li, Daisy: exit 0, no crash report.

## Known gaps

- Not reached by the keyboard scripts: dash attack, tilts, and a pill hitting a shield into
  its hit_shield callback.
