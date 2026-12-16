/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Ported from Melee Unlocked (sourceport/game/ace/lucas2/lucas2_specials.c, commit
 * 6bd5b51516051761228e386d79a7589cb346fd0a), Copyright (C) 2026 Hero88go and the Melee Unlocked
 * contributors, GPL-3.0-or-later. Adaptations: NOTES.md (this folder). */
/* PlLc2.dat native C. Ness layouts, local callbacks. */
#include "lucas2_specials.h"

#include <Runtime/platform.h>

#include <melee/ft/forward.h>

#include <melee/ft/kinds/ftNess/types.h>
#include <dolphin/mtx.h>
#include <melee/ft/fighter.h>
#include <melee/ft/ftparts.h>
#include "lucas2.h"
#include <melee/ft/types.h>
#include <melee/lb/lb_00B0.h>

/* +40F0: article zero, bone remap 0x17, fixed-speed fire shot. */
void ftLc2_SpecialS_ItemPKFireSpawn(HSD_GObj* gobj) {
    Fighter* fp = GET_FIGHTER(gobj);
    Vec3 pos;
    if (!fp->x2210.x0.throw_flags_b0)
        return;
    fp->x2210.x0.throw_flags_b0 = false;
    lb_8000B1CC(fp->parts[ftParts_GetBoneIndex(fp, 0x17)].joint, NULL, &pos);
    ftLc2_Fire_Spawn(gobj, &pos, mu_ak_article_kind(gobj, 0), fp->facing_dir);
}

void ftLc2_SpecialS_Enter(HSD_GObj* gobj) {
    ftNs_SpecialS_Enter(gobj);
    GET_FIGHTER(gobj)->accessory4_cb = ftLc2_SpecialS_ItemPKFireSpawn;
}

void ftLc2_SpecialAirS_Enter(HSD_GObj* gobj) {
    ftNs_SpecialAirS_Enter(gobj);
    GET_FIGHTER(gobj)->accessory4_cb = ftLc2_SpecialS_ItemPKFireSpawn;
}
