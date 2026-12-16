/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Ported from Melee Unlocked (sourceport/game/ace/liukang/liukang_kirby.c, commit
 * 6bd5b51516051761228e386d79a7589cb346fd0a), Copyright (C) 2026 Hero88go and the Melee Unlocked
 * contributors, GPL-3.0-or-later. Adaptations: NOTES.md (this folder). */
/* ACE 2.0.1's Liu Kang: the ability Kirby copies (m-ex "kbFunction" and "itFunction" of
 * PlKbCpKg.dat).
 *
 * The hat file's kbFunction block (0x5C0 bytes, exports 0 to 3 and 6) and its one article block
 * (article 1) are Chun-Li's hat file's byte for byte, relocations and exports included
 * (PlKbCpCn.dat, ace/chunli/chunli_kirby.c): the hat on and off, the neutral special on the
 * ground and in the air, two states, and a shot from the bone of Kirby's part 26 on the
 * script's flag. It exports no InitCopyItems.
 *
 * The shot asks m-ex for article 1 of the copied fighter (+02B0: li r4, 1). Chun-Li's item
 * list has four entries and her load registers them; Liu Kang's has one (MxDt item lookup:
 * 352 only) and his load registers article 0 only, so for this hat the request has no entry.
 * What the console's lookup returns past the end of a list is not in this file. Here the
 * lookup answers -1 and no shot is created: the ability plays its states and its script and
 * fires nothing. The article's table would be Chun-Li's hat's (ftKbCn_ShotLogic), were there
 * a kind to give it.
 *
 * Offsets in the comments (+0260) are offsets into the kbFunction block of PlKbCpKg.dat. */
#include "liukang.h"

#include "../../akaneia/common/mu_ak_kirby.h"

#include "../chunli/chunli.h"
#include <melee/ft/kinds/ftKirby/ftkirby.h>

const MuAkKirbyCopy ftKbKg_Copy = {
    .on_swallow = mu_ak_kirby_attach_hat, /* +0000 */
    .on_lose = ftKb_SpecialN_800EFAF0,    /* +00C0 */
    .special_n = ftKbCn_Ground,
    .special_air_n = ftKbCn_Air,
    .move_logic = ftKbCn_States,
    .move_logic_count = 2,
};
