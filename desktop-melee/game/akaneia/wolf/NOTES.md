<!-- SPDX-License-Identifier: GPL-3.0-or-later -->
# Wolf (Akaneia)

Akaneia's Wolf (`PlWf.dat`), native C. Process: `docs/desktop-melee/akaneia-fighters.md`.

## Source

- Melee Unlocked, `sourceport/game/akaneia/wolf/`, commit
  `6bd5b51516051761228e386d79a7589cb346fd0a`. Copyright (C) 2026 Hero88go and the Melee Unlocked
  contributors, GPL-3.0-or-later.
- Imported: `wolf.c`, `wolf.h`, `wolf_items.c`, `wolf_kirby.c`, `wolf_specialhi.c`,
  `wolf_speciallw.c`, `wolf_specialn.c`, `wolf_specials.c`. Their `NOTES.md` is kept as
  `NOTES.upstream.md` (unchanged; it predates their own runtime testing in places).

## Adaptations

Each is a difference between Melee Unlocked's decomp and build and ours; no behavior changes
except the removed logging below.

| Change | Where | Why |
|---|---|---|
| SPDX line and Melee Unlocked credit at the top of each file | all | repository rule for ported files |
| `unifdef -DMU_AKANEIA_FIGHTERS -DMU_AK_HAVE_ITEM_CREATE -DMU_NATIVE` | all | Desktop Melee always builds those branches; the other branches were Melee Unlocked's other builds |
| `#include "mu_disc.h"` removed | `wolf.h` | their disc pointer header; ours is `pc/disc.h`, force-included |
| `DP(slot)` with one argument becomes `DP(Type, slot)`; the item list is read as `DiscU32` and its entries as `DP(Article, items[i].v)` | `wolf.c` | our `DP` takes the target type |
| `DISC_GET(Article, x)` becomes `DP(Article, x)` | `wolf_kirby.c` | our disc pointer macro |
| `ReflectDesc_BE` becomes `ReflectDesc`; `DISC_REFLECT(&...)` becomes `&ftWf_Attrs(fp)->xB0_REFLECTOR_REFLECTION` | `wolf.h`, `wolf_speciallw.c` | the attribute block is native (copied in onLoad), so no big-endian view is needed |
| `x44_flag.b0` becomes `x44_flag.x0.b0` | `wolf_specialn.c`, `wolf_kirby.c` | our `SpawnItem` bitfield name |
| The `[ak] Wolf laser` bring-up logging removed (the first 30 laser frames, the first 6 shots, and every "used up" line); `itWf_Laser_Destroyed` keeps its `return true` | `wolf_items.c`, `wolf_specialn.c` | about 30 log lines a shot; MU has no trace switch to put them behind |
| clang-formatted to the repository's `.clang-format` | all | the style check covers `desktop-melee/` |
| `mu_ak_wolf_ssbu` (ACE's `PlWfU.dat` under Wolf's code) added after its own step on ACE 2.0.1; MU's comment that it has its own costumes and sound bank is 2.0.0's (on 2.0.1 they are Wolf's) | `wolf.c` | see Wolf SSBU below |

`mu_ak_item_create` (which `MU_AK_HAVE_ITEM_CREATE` selects) is provided by the hook in
`src/melee/it/item.c`: it calls the retail `Item_8026862C` with Wolf's own `SpawnItem`, so his laser
and blaster are character items (hold kind 8), not stage items.

## Checked (2026-12-11, Akaneia 1.0.1, macOS, headless `MELEE_BOOT_SCENE=vs`)

Seen in the logs:

- Boot: `[ak] kind 34: PlWf.dat (ftDataWolf), PlWfAJ.dat with 327 animations, 6 costumes, effect
  file 22 (EfWfData.dat)` and `[ak] Wolf (PlWf.dat): kind 34, ready`.
- Wolf (port 1, no input) against a CPU, 3600 frames, exit 0: `PlWf.dat`, `PlWfNr.dat`,
  `PlWfAJ.dat` and `EfWfData.dat` loaded, `wolf.ssm` (bank 62) loaded, his sound ids 5000 + n
  remapped to 620000 + n.
- Wolf as a CPU in a four-CPU match with Kirby, 3600 frames, exit 0 (and once more without Kirby):
  blaster lasers created (item kinds 253 and 254, hold kind 8), flying and used up; model and
  particle effects of effect file 22 resolved (ids 5005, 5007, 6011 to 6013); his sounds started
  on voices.
- The CPU's level 9 in these runs is set by the `DESKTOP_MELEE_AK_P1` hook (inferred from the
  code; the level is not logged).

## Checked (2026-12-12, Akaneia 1.0.1, macOS, windowed play tests with scripted input)

Screenshots and logs of each run are in the play harness's `out/<name>/` folder.

- Results (`MELEE_DEBUG_VS_STOCKS=1`): Wolf in port 1 walking off loses to Mario; his column says
  WOLF with his portrait and stock icon (`[ak] results: character kind 34 camera row from its
  results file`). Wolf in port 2 winning: the win scene shows him, the banner says WOLF, the name
  call plays sound 510055 (`[ak] name call`). The victory theme was not checked (not logged).
- In-match HUD: his stock icon and emblem follow the costume.
- Costumes: `DESKTOP_MELEE_AK_P1=PlWf.dat:0` to `:5` load `PlWfNr`, `Rd`, `Bu`, `Br`, `Ye` and
  `Gr.dat`, each a different color on screen; `:9` logs that he has 6 and plays costume 0.
- Kirby (`MELEE_DEBUG_VS_CKIND=4`, Wolf in port 2): Kirby inhales and swallows Wolf, wears his
  hat (`PlKbCpWf.dat`), fires the blaster on the ground and in the air (states 400 and 401 from
  the hat file's ftcmd table) and the laser hits Wolf; his up taunt drops the ability and the next
  B inhales.
- Up taunt: the common taunt (`ftCo_800DEA28`, `ftCo_MS_AppealSR`/`L`) with his own animation.
- Side taunt, traced: states 370 to 375 are entered only by `ftFx_AppealS_Enter`, which only
  `ftFx_AppealS_CheckInput` calls (from `ftCo_Wait`'s interrupt), and that admits only
  `Ft_Kind_Fox` and `Ft_Kind_Falco` on Corneria or Venom. Wolf (kind 34) never reaches them, here as
  in MU's code; whether m-ex on the console adds a path was not checked (inferred: no hook of
  `ftFx_AppealS_CheckInput` is in MU's patch).

## Wolf Flash (checked 2026-12-14, ACE 2.0.1 and Akaneia 1.0.1, macOS)

Reported as a bug: from about 33 units in front of Mario on Final Destination, side+B on the
ground carries Wolf past Mario and off the edge, Mario takes no damage, and Wolf dies. No code
change: the port does what the console code and data say.

- The code is the console's. m-ex's 351 Phys is a bare `b ft_80085154`; the dash and slash entries
  pass the same arguments (frame 0, speed 1.0) and attribute offsets (x3C 2.0, x40 0.07, x44 5);
  352's Phys and Anim match. `PlWf.dat` code is the same on both discs, and the attribute block
  compiled into it equals `ftWf_Init_Attrs`.
- The distance is in the animation. `SpecialAirS` (dash) lasts 2 frames, and its TransN goes from
  (0, 0) to (forward 72, up 24). The game applies only the first frame's step (36 forward, 11.8 up):
  the animation ends and the slash starts before the second step's physics runs. The slash then
  slides 2.0 per frame, slowing by 0.07, about 28.6 more. That is about 65 in all, and Final
  Destination's edge is at 85.6.
- The dash (351, a goto into 348's script) has no hitbox. The slash (352) has three small ones
  (18%) at frame 0 on TopN, 5 to 10 units up and up to 5 units behind Wolf. After a neutral dash
  he is 11.8 up, so they pass over a standing Mario. With the stick down (the full 10 degrees) the
  dash rises 5.4, and Mario 3 to 5 units behind the end point takes 18% (seen on both discs, on
  `PlWf.dat` and `PlWfU.dat`).
- A slash that misses ends in special fall, so the slide off the edge is a KO. One that hits gives
  back the double jump.
- ACE's `codes.gct`: every injection address is in m-ex's own asm or in ACE's `codes.ini`, and
  none of them touches fighter physics, animation or hitboxes (judged by the code names).
  Akaneia's `codes.gct` was not checked.

## Known gaps

- Fire Wolf and the reflector hit at close range (2026-12-15, Akaneia 1.0.1, walking
  800 ms after GO, Wolf at x 55 and Mario at 62): the reflector's start puts out one
  hitbox for one frame (8%, radius 7.42, at his middle; temporary log) and Mario took
  8%. At 13 units (walking 700 ms) it misses, which is what the close-range script saw.
  Fire Wolf aimed right (`Up+Z` then Right held through the charge) hit Mario for 12%.
- Not checked: smashes, aerials, grabs and throws by name (the logs show which effects
  and sounds ran, not which states), respawn, reflected or shielded lasers.
- Victory theme on the results screen: not checked.

## Wolf SSBU (ACE 2.0.1, `PlWfU.dat`)

`mu_ak_wolf_ssbu` in `wolf.c`: Wolf's descriptor (`WF_DESCRIPTOR`) under ACE's `PlWfU.dat`, as in
Melee Unlocked. Wolf's own descriptor and code are unchanged.

### Read from the ACE 2.0.1 disc (MxDt.dat and the files, 2026-12-14)

| | Wolf (`PlWf.dat`) | Wolf SSBU (`PlWfU.dat`) |
|---|---|---|
| m-ex internal, external (native kind, computed) | 27, 26 (34) | 52, 51 (59) |
| Name, name call (announcer) | Wolf, 510055 | Wolf SSBU, 510054 |
| Select grid icon (sfx) | 16 (199) | 56 (205) |
| Costumes | `PlWfNr`, `Rd`, `Bu`, `Br`, `Ye`, `Gr.dat`; info 6, 1, 2, 5 | the same six files and info |
| Animation file | `PlWfAJ.dat`, 327 | `PlWfUAJ.dat`, 327 |
| Effect file, sound bank | 22 (`EfWfData.dat`), 62 (`wolf.ssm`) | the same |
| Item kinds | 254 to 257 | 338 to 341 |
| Kirby hat, hat effect file | `PlKbCpWf.dat` / `ftDataKirbyCopyWolf`, none (0xFF) | the same |
| Results file, victory theme, emblem, wall jump | `GmRstMWf.dat`, 16, 2, yes | the same |
| MxDt ftFunction defaults | none | none |

- Code: the `ftFunction` root of both files has the same code block (0x3F88 bytes), the same 738
  relocations and the same 21 exports; both `itFunction` blocks are the same too. So Wolf's C is
  Wolf SSBU's code.
- Data that differs (from the files' data sections): common attributes (slow walk 0.23 to 0.18,
  jab 3 window 0 to 30, rapid jab window 4 to 0, weight independent throws mask 0 to 0x0F), most
  action scripts (he has an `Attack13`, which the retail jab code serves) and the animations. The
  special attributes and the articles' attributes and state scripts are the same (the laser's
  hitbox commands compared word for word).
  The `cmd_vars` writes of every special's script (the blaster's shot frame and the others Wolf's
  code reads) are the same; their hitboxes differ.
- MxDt's ftFunction slot 30 (costume lookup data, not code) is 0x0E for Wolf and 0 for Wolf SSBU;
  the native layer does not read it (`mu_mex_parts_costume` reads the costume visibility instead).
- CPU: no MexCPU spoof (none in either file's code). His PlCo CPU rows are read at internal 52,
  past PlCo.dat's 32 rows, as on the console; `desktop_melee_ak_cpu_list` turns a row outside
  PlCo.dat into an empty list (as for Black Falcon without his spoof).

### Shared state

- Wolf's C keeps no static data: the move table, article tables and attribute block are `const`
  or never written, the attribute block is copied into each fighter, and the item kinds and the
  article data come from `fp->kind` (`mu_ak_item_kind`, `mu_ak_article_set`,
  `mu_ak_register_article`). Two Wolf SSBUs are two fighters of one kind, as two retail Foxes.
- Wolf and Wolf SSBU are both on ACE 2.0.1 and can be in one match: different item kinds
  (254/255 against 338/339, Kirby's 256/257 against 340/341), different Kirby hat slots
  (`mu_ak_kirby.c` keeps one per kind) and different fighter files. The costume files and the
  hat file are loaded once and read by both, as two retail fighters of one kind share theirs
  (inferred from the loader; not run).
- Fox and Falco: Wolf's code names Fox's callbacks only in move table rows Wolf never enters
  (`SpecialNLoop`, `SpecialNEnd`, Illusion, the side taunt, which `ftFx_AppealS_CheckInput`
  admits for Fox and Falco only). He runs no Fox onload and registers nothing in a retail item
  kind; his articles go through the added-article path only.

### Checked

- `ninja_locked.sh` (melee_game): `wolf.c` and `wolf_kirby.c` rebuilt, no warnings; the
  generated registry lists `MU_AK_FIGHTER(mu_ak_wolf_ssbu)`.
- Play tests (2026-12-14, scripted, ACE 2.0.1): boots as kind 59, ready. At close range the
  blaster hits Mario for 3%. Wolf Flash angled down hits Mario with both PlWfU.dat and
  PlWf.dat; a neutral side+B passes over a standing Mario and carries him off Final
  Destination, as the disc's code and animation do (see Wolf Flash above). Specials ground and
  air, four throws, KO and respawn, costumes 0 to 5 distinct and 15 falling back, results win
  and loss (name WOLF, portrait shown), Kirby swallowing him, a 4 CPU match with him and one
  with two of him, Fox (2) and Falco (20) next to him in both load orders and as CPU, Wolf
  SSBU with Wolf in one match in both orders, Mario and mod fighters next to him, the Players
  tab tile and an overlay match. Every run exited 0 with no panic or fatal.

### Known gaps

- Not heard: the name call 510054 (test runs are muted).
- Fire Wolf and the reflector hit at close range (2026-12-15, ACE 2.0.1): the reflector's
  one-frame start hitbox gave Mario 8% with Wolf at x 55 and Mario at 62 (the same 8%,
  radius 7.42 as Akaneia's Wolf); Fire Wolf aimed right hit Mario for 5% (12% for
  Akaneia's Wolf with the same input; the difference is the disc's data, inferred).
- His level 9 CPU reads other fighters' rows and the edge guard floats past PlCo.dat's 32 rows,
  as on the console; how well it plays was not seen.

### Play inputs (Wolf SSBU)

- B (Z), ground and air: the blaster appears and fires one laser (item 338, data 339 is the gun);
  his `SpecialNStart` script also has a hitbox (two `2C` commands), the laser hits at range.
- Side B (Right+Z), ground and air: Wolf Flash wind-up, dash, then the slash, which has the
  hitbox. One line is enough.
- Up B (Up+Z, or a direction plus Z on one line): Fire Wolf charges, then launches along the
  stick held from the start of the line (inferred from the code); several hitboxes during the
  launch in his script.
- Down B (Down+Z, held): the reflector; holding B keeps it, turning needs the stick while B is
  held, which the harness cannot do.
- Kirby (`MELEE_DEBUG_VS_CKIND=4`): inhale him, then B fires the blaster (Kirby's items 340 and
  341).
