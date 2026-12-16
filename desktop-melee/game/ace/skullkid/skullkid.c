/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Ported from Melee Unlocked (sourceport/game/ace/skullkid/skullkid.c, commit
 * 6bd5b51516051761228e386d79a7589cb346fd0a), Copyright (C) 2026 Hero88go and the Melee Unlocked
 * contributors, GPL-3.0-or-later. Adaptations: NOTES.md (this folder). */
/* PlSd.dat exports, native kind 47, m-ex internal 40, external 39. */
#include "skullkid.h"
#include <math.h>
#include <melee/ft/ftdata.h>
#include <melee/ft/ft_081B.h>
#include <melee/ft/ft_084E.h>
#include <melee/ft/ft_0892.h>
#include <melee/ft/ftanim.h>
#include <melee/ft/ftcamera.h>
#include <melee/ft/ftcolanim.h>
#include <melee/ft/ftcommon.h>
#include <melee/ft/ftparts.h>
#include <melee/ft/inlines.h>
#include <melee/ft/kinds/ftCommon/ftCo_0A01.h>
#include <melee/ft/kinds/ftCommon/ftCo_AttackHi4.h>
#include <melee/ft/kinds/ftCommon/ftCo_Fall.h>
#include <melee/ft/kinds/ftCommon/ftCo_Wait.h>
#include <melee/ft/kinds/ftNess/ftnessattacks4.h>
#include <melee/ft/kinds/ftNess/ftnessattackhi4.h>
#include <melee/ft/kinds/ftNess/ftnessspecialhi.h>
#include <melee/it/inlines.h>
#include <melee/it/item.h>
#include <melee/it/it_2725.h>
#include <melee/it/it_3F14.h>
#include <melee/it/kinds/types.h>
#include <sysdolphin/baselib/gobj.h>
#include <sysdolphin/baselib/gobjproc.h>

/* ACE 2.0.1 +3124 and +3240: the anim callbacks of common rows 60 and 63 in his copy of the
 * 341-state table. */
static void ftSd_SmashAnim(HSD_GObj* gobj, int state) {
    Fighter* fp = GET_FIGHTER(gobj);
    ftSd_FighterVars* v = ftSd_Vars(fp);
    if (fp->cmd_vars[2] && v->model1 == NULL && v->model2 == NULL) {
        Vec3 pos = fp->cur_pos;
        fp->cmd_vars[2] = 0;
        ItemKind first = mu_ak_article_kind(gobj, 1);
        ItemKind second = mu_ak_article_kind(gobj, 2);
        v->model1 = itSd_Model_Spawn(gobj, &pos, second, state, 31, fp->facing_dir);
        v->model2 = itSd_Model_Spawn(gobj, &pos, first, state, 9, fp->facing_dir);
    }
    if (!ftAnim_IsFramesRemaining(gobj)) {
        if (v->model2)
            Item_8026A8EC(v->model2);
        if (v->model1)
            Item_8026A8EC(v->model1);
        ft_8008A2BC(gobj);
    }
}
static void ftSd_SmashS4Anim(HSD_GObj* gobj) {
    ftSd_SmashAnim(gobj, 1);
}
static void ftSd_SmashHi4Anim(HSD_GObj* gobj) {
    ftSd_SmashAnim(gobj, 2);
}

/* ACE 2.0.1 +335C. Both IASA calls run before the second availability test. */
static void ftSd_FloatIASA(HSD_GObj* gobj) {
    Fighter* fp = GET_FIGHTER(gobj);
    if ((fp->input.pressed_buttons & 0x800) && fp->input.lstick[0].y < -0.5f) {
        ftCo_Wait_IASA(gobj);
        ftCo_Fall_IASA_Inner(gobj);
        if (ftSd_Vars(fp)->float_used == 0) {
            ftSd_Change(gobj, 361, 0x5000, 0, 1, 1);
            ftSd_Vars(fp)->float_used = 1;
            fp->cmd_vars[2] = 0;
            fp->cmd_vars[3] = fp->self_vel.y < -0.5f ? 2 : fp->self_vel.y < 0.5f;
            fp->cmd_vars[1] = 60;
        }
    } else if (fp->input.pressed_buttons != 0)
        ftCo_Fall_IASA_Inner(gobj);
}

static void ftSd_CpuProc(HSD_GObj* gobj) {
    Fighter* fp = GET_FIGHTER(gobj);
    if (fp->is_sleeping || !ftCo_IsCpuControlled(fp))
        return;
    FighterKind saved = fp->kind;
    /* +0184 stores Diddy Kong's m-ex kind at +1608. */
    fp->kind = mu_ak_kind_from_mex(0x1C);
    mu_ak_cpu_process(gobj, NULL);
    fp->kind = saved;
}
static void ftSd_CpuInit(HSD_GObj* gobj) {
    for (HSD_GObjProc* p = gobj->proc; p != NULL; p = p->child) {
        if (p->on_invoke == Fighter_procCpu) {
            HSD_GObjProc_RemoveProc(p);
            HSD_GObj_SetupProc(gobj, ftSd_CpuProc, 2);
            return;
        }
    }
}

/* Only function pointers and motion metadata are shared, as in Metal Sonic. */
static MotionState ftSd_CommonStates[ftCo_MS_Count];
_Static_assert(sizeof(ftNessAttributes) == 0xDC, "PlSd Ness attribute prefix");
/* The console's onload helper (+0F18) patches rows 60, 63 and 244 of its copy. */
_Static_assert(ftCo_MS_AttackS4S == 60 && ftCo_MS_AttackHi4 == 63 && ftCo_MS_Pass == 244,
    "PlSd patched common rows");

static void ftSd_OnLoad(HSD_GObj* gobj) {
    Fighter* fp = GET_FIGHTER(gobj);
    ftSd_FighterVars* v = ftSd_Vars(fp);
    __builtin_memcpy(ftSd_CommonStates, fp->x1C_actionStateList, sizeof(ftSd_CommonStates));
    /* +078C and +07EC are level forward smash and up smash. */
    ftSd_CommonStates[ftCo_MS_AttackS4S].anim_cb = ftSd_SmashS4Anim;
    ftSd_CommonStates[ftCo_MS_AttackS4S].input_cb = ftCo_AttackHi4_IASA;
    ftSd_CommonStates[ftCo_MS_AttackHi4].anim_cb = ftSd_SmashHi4Anim;
    ftSd_CommonStates[ftCo_MS_Pass].input_cb = ftSd_FloatIASA;
    fp->x1C_actionStateList = ftSd_CommonStates;
    PUSH_ATTRS(fp, ftNessAttributes);
    DiscU32* articles = DP(DiscU32, fp->ft_data->x48_items);
    for (int i = 0; i < 3; i++)
        mu_ak_register_article(fp->kind, DP(Article, articles[i].v), i);
    ftParts_80074A4C(gobj, 0, 0);
    /* +0098 stores the word 9 in the Ness yoyo slots, which Ness's ondeath (MxDt slot 1) clears
     * when the fighter spawns. No Ness yoyo exists: never make it an item pointer. */
    __builtin_memset(v, 0, sizeof(*v));
    v->ready = 1;
    HSD_GObj_SetupProc(gobj, ftSd_CpuInit, 2);
    ftSd_Trails_OnLoad(gobj);
}

void ftSd_OnFrame(HSD_GObj* gobj) {
    Fighter* fp = GET_FIGHTER(gobj);
    ftSd_FighterVars* v = ftSd_Vars(fp);
    if (v->spell != NULL) {
        if ((fp->input.pressed_buttons & 0x200) && fabsf(fp->input.lstick[0].x) < 0.4f &&
            fabsf(fp->input.lstick[0].y) < 0.4f &&
            ((u32)(fp->motion_id - 94) <= 21 || (u32)(fp->motion_id - 42) <= 32) &&
            (u32)(GET_ITEM(v->spell)->msid - 2) <= 3)
        {
            Item_GObj* spell = v->spell;
            if (fp->ground_or_air != GA_Ground) {
                ftCo_Fall_IASA_Inner(gobj);
                fp->self_vel.y *= 0.7f;
                ftSd_Change(gobj, 353, 0, 0, 1, 0);
            } else {
                ftCo_Wait_IASA(gobj);
                ftSd_Change(gobj, 349, 0, 0, 1, 0);
            }
            ftAnim_8006EBA4(gobj);
            fp->accessory4_cb = ftSd_SpecialN_Spawn;
            Item_80268E5C(spell, 6, 2);
            it_80275158(spell, 5);
        }
    } else if (v->ready <= 0) {
        if (v->recharge > 299) {
            v->recharge = 0;
            v->ready = 1;
            ftCo_800BFFD0(fp, (FtColAnim)42, false);
        } else
            v->recharge++;
    }
    if (fp->cur_anim_frame < 2 && (u32)(fp->motion_id - 252) <= 11)
        v->d0 = 0;
}
void ftSd_OnStateChange(HSD_GObj* gobj) {
    Fighter* fp = GET_FIGHTER(gobj);
    ftSd_FighterVars* v = ftSd_Vars(fp);
    fp->cmd_vars[2] = 0;
    if ((u32)(fp->motion_id - 223) <= 7)
        v->e4 = 0;
    if (v->model1 != NULL)
        Item_8026A8EC(v->model1);
    if (v->model2 != NULL)
        Item_8026A8EC(v->model2);
}
/* +0E24 (m-ex onFloat). With the float used it returns at once with the GObj still in r3, which
 * the m-ex caller reports as entered (the same caller ACE's Daisy port reads), so both paths are
 * true. */
static bool ftSd_EnterFloat(HSD_GObj* gobj, int arg) {
    Fighter* fp = GET_FIGHTER(gobj);
    if (ftSd_Vars(fp)->float_used != 0)
        return true;
    ftSd_Change(gobj, 361, 0x5000, 0, 1, 1);
    ftAnim_8006EBA4(gobj);
    fp->cmd_vars[2] = 0;
    ftSd_Vars(fp)->float_used = 1;
    fp->cmd_vars[3] = fp->self_vel.y < -0.5f ? 2 : fp->self_vel.y < 0.5f;
    fp->cmd_vars[1] = 60;
    return true;
}
void ftSd_OnLanding(HSD_GObj* gobj) {
    ftSd_FighterVars* v = ftSd_Vars(GET_FIGHTER(gobj));
    v->landing_timer = 20;
    v->float_used = v->d0 = v->f0 = 0;
}

static const MotionState ftSd_States[] = {
#include "skullkid_states.inc"
};
extern const ItemLogicTable itSd_Articles[3];
const MuAkFighter mu_ak_skullkid = {
    .name = "Skull Kid",
    .file = "PlSd.dat",
    .onload = ftSd_OnLoad,
    .specialn = ftSd_SpecialN_Enter,
    .specialairn = ftSd_SpecialAirN_Enter,
    .specials = ftSd_SpecialS_Enter,
    .specialairs = ftSd_SpecialAirS_Enter,
    .specialhi = ftSd_SpecialHi_Enter,
    .specialairhi = ftSd_SpecialAirHi_Enter,
    .speciallw = ftSd_SpecialLw_Enter,
    .specialairlw = ftSd_SpecialAirLw_Enter,
    .onframe = ftSd_OnFrame,
    .onactionstatechange = ftSd_OnStateChange,
    .enterfloat = (MuAkEvent)(void (*)(void))ftSd_EnterFloat,
    .onlanding = ftSd_OnLanding,
    .move_logic = ftSd_States,
    .move_logic_count = 36,
    .articles = itSd_Articles,
    .article_count = 3,
    .flags = MU_AK_READY,
};
