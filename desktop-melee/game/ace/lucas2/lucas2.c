/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Ported from Melee Unlocked (sourceport/game/ace/lucas2/lucas2.c, commit
 * 6bd5b51516051761228e386d79a7589cb346fd0a), Copyright (C) 2026 Hero88go and the Melee Unlocked
 * contributors, GPL-3.0-or-later. Adaptations: NOTES.md (this folder). */
/* ACE PlLc2.dat ftFunction. */
#include "lucas2.h"
#include <math.h>

#include <melee/ft/fighter.h>
#include <melee/ft/ftanim.h>
#include <melee/ft/ftcamera.h>
#include <melee/ft/ftcoll.h>
#include <melee/ft/ftcolanim.h>
#include <melee/ft/ftparts.h>
#include <melee/ft/inlines.h>
#include <melee/ft/kinds/ftCommon/ftCo_AttackHi4.h>
#include <melee/ft/kinds/ftCommon/ftCo_AttackLw4.h>
#include <melee/ft/kinds/ftCommon/ftCo_AttackS4.h>
#include <melee/ft/kinds/ftNess/ftness.h>
#include <melee/ft/kinds/ftNess/ftnessattackhi4.h>
#include <melee/ft/kinds/ftNess/ftnessattacklw4.h>
#include <melee/ft/kinds/ftNess/ftnessattacks4.h>
#include <melee/ft/kinds/ftNess/ftnessspecialn.h>
#include <melee/ft/kinds/ftNess/ftnessspecialhi.h>
#include <melee/it/it_26B1.h>
#include <sysdolphin/baselib/gobj.h>

/* +0000: keep the four different trail scripts off Ness's retail kinds. */
static void ftLc2_OnLoad(HSD_GObj* gobj) {
    Fighter* fp = GET_FIGHTER(gobj);
    DiscU32* articles = DP(DiscU32, fp->ft_data->x48_items);
    _Static_assert(sizeof(ftNessAttributes) == 0xDC, "PlLc2 attribute copy");
    PUSH_ATTRS(fp, ftNessAttributes);
    for (int i = 0; i < 9; i++) {
        mu_ak_register_article(fp->kind, DP(Article, articles[i].v), i);
    }
}

/* +00DC. The hitbox position and +223C words are deliberately untouched. */
static void ftLc2_OnDeath(HSD_GObj* gobj) {
    Fighter* fp = GET_FIGHTER(gobj);
    ftNs_Init_OnDeath(gobj);
    ftLc2_Vars(fp)->energy = 0.0f;
}

/* +4384: +134 of each HitCapsule is reused as the value 200, once per hitbox. */
static void ftLc2_DamageScale(HSD_GObj* gobj) {
    Fighter* fp = GET_FIGHTER(gobj);
    const HSD_GObj* marker = (HSD_GObj*)(uintptr_t)200;
    for (int i = 0; i < 4; i++) {
        HitCapsule* hit = &fp->x914[i];
        if (hit->state == HitCapsule_Disabled) {
            hit->x134.owner = NULL;
        } else if (hit->x134.owner != marker) {
            double base = (double)(s32)hit->unk_count;
            double ratio = (double)ftLc2_Vars(fp)->energy / 100.0;
            s32 damage = (s32)__builtin_fma(ratio * base, 0.3, base);
            ftColl_8007ABD0(hit, (u32)damage, gobj);
            hit->x134.owner = (HSD_GObj*)marker;
        }
    }
}

/* +0E00 sets fp+21D0, the hitlag callback, to +4384. */
static void ftLc2_OnFrame(HSD_GObj* gobj) {
    GET_FIGHTER(gobj)->hitlag_cb = ftLc2_DamageScale;
}

/* +4464: the two thresholds select color animations; lower energy removes both. */
static void ftLc2_ColorScale(HSD_GObj* gobj) {
    Fighter* fp = GET_FIGHTER(gobj);
    float energy = ftLc2_Vars(fp)->energy;
    if (energy >= 100.0f) {
        ftCo_800BFFD0(fp, 45, false);
    } else if (energy >= 50.0f) {
        ftCo_800BFFD0(fp, 51, false);
    } else {
        ftCo_800C0200(fp, 45);
        ftCo_800C0200(fp, 51);
    }
}

static const MotionState ftLc2_States[36] = {
#include "lucas2_states.inc"
};

extern const struct MuAkKirbyCopy ftKbLc2_Copy;

const MuAkFighter mu_ak_lucas2 = {
    .name = "Lucas TDX",
    .file = "PlLc2.dat",
    .onload = ftLc2_OnLoad,
    .ondeath = ftLc2_OnDeath,
    .specialn = ftNs_SpecialNStart_Enter,
    .specialairn = ftNs_SpecialAirNStart_Enter,
    .specials = ftLc2_SpecialS_Enter,
    .specialairs = ftLc2_SpecialAirS_Enter,
    .specialhi = ftLc2_SpecialHiStart_Enter,
    .specialairhi = ftLc2_SpecialAirHiStart_Enter,
    .speciallw = ftLc2_SpecialLwStart_Enter,
    .specialairlw = ftLc2_SpecialAirLwStart_Enter,
    .onabsorb = ftLc2_AbsorbThink_DecideAction,
    .onitempickup = (MuAkEvent)ftNs_Init_OnItemPickup,
    .onitemcatch = (MuAkEvent)ftNs_Init_OnItemPickup,
    .onitemdrop = (MuAkEvent)ftNs_Init_OnItemDrop,
    .onunknownitemrelated = (MuAkEvent)ftNs_Init_OnItemDrop,
    .onhit = ftNs_Init_OnKnockbackEnter,
    .onunknowneyetexturerelated = ftNs_Init_OnKnockbackExit,
    .onframe = ftLc2_OnFrame,
    .onactionstatechange = ftLc2_ColorScale,
    .onrespawn = ftNs_Init_LoadSpecialAttrs,
    .move_logic = ftLc2_States,
    .move_logic_count = 36,
    .articles = ftLc2_ArticleLogic,
    .article_count = 9,
    .kirby = &ftKbLc2_Copy,
    .flags = MU_AK_READY,
};
