/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Ported from Melee Unlocked (sourceport/game/ace/knuckles/knuckles_effects.c, commit
 * 6bd5b51516051761228e386d79a7589cb346fd0a), Copyright (C) 2026 Hero88go and the Melee Unlocked
 * contributors, GPL-3.0-or-later. Adaptations: NOTES.md (this folder). */
#include "knuckles.h"
#include <melee/ft/fighter.h>
#include <melee/ft/ftanim.h>
#include <melee/ft/inlines.h>

/* PlKx exports two no-ops instead of Sonic's dash and charge effects. */
void ftKx_Init_OnFrame(HSD_GObj* gobj) {}
void ftKx_Init_OnActionStateChange(HSD_GObj* gobj) {}

/* His up smash starts at frame zero without Sonic's trail. */
void ftKx_Init_OnSmashHi(HSD_GObj* gobj) {
    Fighter* fp = GET_FIGHTER(gobj);
    fp->allow_interrupt = false;
    Fighter_ChangeMotionState(gobj, ftCo_MS_AttackHi4, Ft_MF_None, 0.0F, 1.0F, 0.0F, NULL);
    ftAnim_8006EBA4(gobj);
}
