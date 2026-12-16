/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Ported from Melee Unlocked (sourceport/game/ace/luigiboo/luigiboo_kirby.c, commit
 * 6bd5b51516051761228e386d79a7589cb346fd0a), Copyright (C) 2026 Hero88go and the Melee Unlocked
 * contributors, GPL-3.0-or-later. Adaptations: NOTES.md (this folder). */
/* ACE 2.0.1 names Luigi's hat but leaves the callbacks empty. Keep MU's
 * retail Luigi ability with the added kind's own hat slot. */
#include "luigiboo_kirby.h"

#include <melee/ft/inlines.h>
#include <melee/ft/kinds/ftKirby/ftkirby.h>
#include <melee/ft/types.h>
#include <melee/it/it_26B1.h>
#include <melee/it/types.h>

static void ftLb_KirbyGain(HSD_GObj* gobj) {
    Fighter* fp = GET_FIGHTER(gobj);
    if (fp->u.kb.hat.jobj == NULL) {
        mu_ak_kirby_attach_hat(gobj);
        fp->x2225_b2 = true;
    }
}

/* The retail special requires the same article as a copy of Luigi.
 * Both hats resolve to PlKbCpLg.dat. */
static void ftLb_KirbyInitItems(FighterKind kind, KirbyHatStruct* hat) {
    (void)kind;
    it_8026B3F8(DP(Article, hat->hat_dynamics[0]), It_Kind_Kirby_LuigiFire);
}

const MuAkKirbyCopy ftLb_KirbyCopy = {
    .on_swallow = ftLb_KirbyGain,
    .on_lose = ftKb_SpecialN_800F07C0,
    .special_n = ftKb_SpecialNLg_800F9614,
    .special_air_n = ftKb_SpecialNLg_800F9684,
    .init_items = ftLb_KirbyInitItems,
    .flags = MU_AK_KIRBY_RETAIL_STATES,
};
