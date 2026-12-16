/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Ported from Melee Unlocked (sourceport/game/ace/lucas2/lucas2_specialn.c, commit
 * 6bd5b51516051761228e386d79a7589cb346fd0a), Copyright (C) 2026 Hero88go and the Melee Unlocked
 * contributors, GPL-3.0-or-later. Adaptations: NOTES.md (this folder). */
/* PlLc2.dat ftFunction +05B4/+0658 and +0E70..+1AB0. */
#include "lucas2.h"
#include <melee/ft/fighter.h>
#include <melee/ft/ftanim.h>
#include <melee/ft/inlines.h>
#include <melee/it/kinds/itnesspkflash.h>
#include <melee/lb/lb_00B0.h>

/* +0E70/+13D4: the initial hold transition passes blend 1.0, then article 2. */
static void start_anim(HSD_GObj* gobj, bool air) {
    Fighter* fp = GET_FIGHTER(gobj);
    if (ftAnim_IsFramesRemaining(gobj))
        return;
    Fighter_ChangeMotionState(
        gobj, air ? ftNs_MS_SpecialAirNHold : ftNs_MS_SpecialNHold, 0, 0.0f, 1.0f, 1.0f, NULL);
    if (fp->u.ns.pkflash_gobj == NULL) {
        Vec3 pos;
        lb_8000B1CC(fp->parts[24].joint, NULL, &pos);
        pos.z = 0.0f;
        pos.y = __builtin_fmaf(fp->x34_scale.y, 3.0f, pos.y);
        fp->u.ns.pkflash_gobj =
            it_802AA8C0(gobj, &pos, mu_ak_article_kind(gobj, 2), fp->facing_dir);
        if (fp->u.ns.pkflash_gobj != NULL) {
            fp->death2_cb = fp->take_dmg_cb = ftNs_Init_OnDamage;
        }
    }
    fp->x1968_jumpsUsed = (u8)fp->co_attrs.max_jumps;
}

void ftLc2_SpecialNStart_Anim(HSD_GObj* gobj) {
    start_anim(gobj, false);
}
void ftLc2_SpecialAirNStart_Anim(HSD_GObj* gobj) {
    start_anim(gobj, true);
}
