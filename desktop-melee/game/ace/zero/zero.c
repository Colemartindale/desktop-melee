/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Ported from Melee Unlocked (sourceport/game/ace/zero/zero.c, commit
 * 6bd5b51516051761228e386d79a7589cb346fd0a), Copyright (C) 2026 Hero88go and the Melee Unlocked
 * contributors, GPL-3.0-or-later. Adaptations: NOTES.md (this folder). */
/* ACE's Zero: load, per-fighter events, the state table, the sword trail and the CPU helper
 * (m-ex "ftFunction" of PlZx.dat).
 *
 * Slots the file does not export are left empty here and take the m-ex default, Link's retail
 * function: specials (ftLk_SpecialS_Enter), specialhi and specialairhi, speciallw and
 * specialairlw, the six item events, the two knockback events and the common double jump.
 *
 * Link's accessory callbacks. Those retail entries install Link's callbacks for the thrown
 * boomerang (side special) and the pulled bomb (down special), which act only when the animation
 * script raises throw flag b0 (subaction 0x18). None of Zero's scripts for states 350 to 355 and
 * 358 to 360 has that command (read from PlZx.dat), so neither item is ever created for him, and
 * his load never hands Link's articles to the item code (no ftLk_Init_OnLoad, no it_8026B3F8).
 * The retail entries run as they are. */
#include "zero.h"

#include <melee/ft/fighter.h>
#include <melee/ft/ft_081B.h>
#include <melee/ft/ftattacks4combo.h>
#include <melee/ft/ftcamera.h>
#include <melee/ft/ftparts.h>
#include <melee/ft/inlines.h>
#include <melee/ft/kinds/ftCommon/ftCo_0A01.h>
#include <melee/ft/kinds/ftCommon/ftCo_AirCatch.h>
#include <melee/ft/kinds/ftLink/ftlinkspecialhi.h>
#include <melee/ft/kinds/ftLink/ftlinkspeciallw.h>
#include <melee/ft/kinds/ftLink/ftlinkspecialn.h>
#include <melee/ft/kinds/ftLink/ftlinkspecials.h>
#include <sysdolphin/baselib/gobj.h>
#include <sysdolphin/baselib/gobjproc.h>

/* The Link words his retail code touches sit before Zero's own two. */
_Static_assert(sizeof(struct ftLk_FighterVars) <= offsetof(ftZx_FighterVars, specialairs_used),
    "Link's fighter variables end before Zero's");

/* ---- CPU: m-ex's "MexCPU" helper, linked into every fighter file built with symbols ----------
 * +1E50 ".bss.mexcpu_data" is never written in PlZx.dat (all its relocations are reads), so
 * +2158 "MexCPU_ProcCustom" is never installed and the custom branch of +25F0 "MexCPU_Process"
 * is never taken: neither is carried over. +1E54 ".bss.mexcpu_spoof" only ever holds [OnLoad]'s
 * 0x14, an m-ex internal id (Young Link), resolved through the disc's mapping. */

/* +2318 "MexCPU_ProcSpoof" (proc, priority 2): Fighter_procCpu with fp->kind swapped for the
 * step, which is mu_ak_cpu_process with no custom code. */
static void ftZx_Cpu_ProcSpoof(HSD_GObj* gobj) {
    Fighter* fp = GET_FIGHTER(gobj);
    FighterKind kind;

    if (fp->is_sleeping || !ftCo_IsCpuControlled(fp)) {
        return;
    }
    kind = fp->kind;
    fp->kind = mu_ak_kind_from_mex(FTZX_CPU_SPOOF_MEX);
    mu_ak_cpu_process(gobj, NULL);
    fp->kind = kind;
}

/* +1E58 "MexCPU_InitProc" (proc, priority 2): swap Fighter_procCpu for the posing proc. It stays
 * installed and finds nothing on later frames, as on the console. */
static void ftZx_Cpu_InitProc(HSD_GObj* gobj) {
    HSD_GObjProc* proc;

    for (proc = gobj->proc; proc != NULL; proc = proc->child) {
        if (proc->on_invoke == Fighter_procCpu) {
            HSD_GObjProc_RemoveProc(proc);
            HSD_GObj_SetupProc(gobj, ftZx_Cpu_ProcSpoof, 2);
            return;
        }
    }
}

/* +05EC "MexCPU_InitSpoofData" */
static void ftZx_Cpu_InitSpoofData(HSD_GObj* gobj) {
    HSD_GObj_SetupProc(gobj, ftZx_Cpu_InitProc, 2);
}

/* ---- ftFunction ---- */

/* The three model part overrides cleared (+0068, +00F8, +05A0). */
static void ftZx_Init_ClearParts(HSD_GObj* gobj) {
    ftParts_80074A4C(gobj, 0, 0);
    ftParts_80074A4C(gobj, 1, 0);
    ftParts_80074A4C(gobj, 2, 0);
}

/* +0548 "ResetAttributes" (slot 25): his attribute block again, 0x10 bytes, into the fighter's
 * own copy (fp+2D8). Link's ftLk_Init_LoadSpecialAttrs copies a whole ftLk_DatAttrs. */
static void ftZx_Init_LoadSpecialAttrs(HSD_GObj* gobj) {
    Fighter* fp = GET_FIGHTER(gobj);
    ftZx_DatAttrs* src = DP(ftZx_DatAttrs, fp->ft_data->ext_attr);

    *(ftZx_DatAttrs*)fp->dat_attrs_backup = *src;
}

/* +0000 "OnLoad" (slot 0). Not Link's load: both articles handed to the item code by index
 * (m-ex MEX_IndexFighterItem at 0x803D7058), the attribute copy, his two words, the three part
 * overrides, and the CPU helper. None of Link's five articles is registered and fp->x2226_b1 is
 * not set. */
static void ftZx_Init_OnLoad(HSD_GObj* gobj) {
    Fighter* fp = GET_FIGHTER(gobj);
    ftZx_FighterVars* fv = ftZx_Vars(fp);
    DiscU32* items = DP(DiscU32, fp->ft_data->x48_items);

    mu_ak_register_article(fp->kind, DP(Article, items[ftZx_Article_Shot].v), ftZx_Article_Shot);
    mu_ak_register_article(
        fp->kind, DP(Article, items[ftZx_Article_ChargedShot].v), ftZx_Article_ChargedShot);

    ftZx_Init_LoadSpecialAttrs(gobj);
    fp->dat_attrs = fp->dat_attrs_backup;

    fv->specialairs_used = 0;
    fv->specialairs_count = 0;
    ftZx_Init_ClearParts(gobj);
    ftZx_Cpu_InitSpoofData(gobj);

    /* Not in the file: m-ex's own load gives the wall jump from MxDt (1 for internal 51), as the
     * Metal Mario, Fay and Sonic BM ports do. */
    fp->can_walljump = mu_mex_fighter_walljump(mu_ak_mex_internal(fp->kind)) > 0;
}

/* +00C0 "OnRespawn" (slot 1, the ondeath slot). Not Link's ftLk_Init_OnDeath: the first part
 * override (twice, as the file has it), his two words, the other two overrides and Link's second
 * word (console fp+2230, Link's x4). Link's first word ("used_boomerang") and his item pointers
 * are left alone. */
static void ftZx_Init_OnDeath(HSD_GObj* gobj) {
    Fighter* fp = GET_FIGHTER(gobj);
    ftZx_FighterVars* fv = ftZx_Vars(fp);

    ftParts_80074A4C(gobj, 0, 0);
    fv->specialairs_used = 0;
    fv->specialairs_count = 0;
    ftZx_Init_ClearParts(gobj);
    fv->lk.x4 = false;
}

/* +0528 "OnActionStateChange" (slot 24): catching a ledge gives the air dash back. */
static void ftZx_Init_OnActionStateChange(HSD_GObj* gobj) {
    Fighter* fp = GET_FIGHTER(gobj);
    ftZx_FighterVars* fv = ftZx_Vars(fp);

    if (fp->motion_id == ftCo_MS_CliffCatch) {
        fv->specialairs_used = 0;
        fv->specialairs_count = 0;
    }
}

/* +057C "OnLanding" (slot 34): entered a grounded state. */
static void ftZx_Init_OnLanding(HSD_GObj* gobj) {
    Fighter* fp = GET_FIGHTER(gobj);
    ftZx_FighterVars* fv = ftZx_Vars(fp);

    fv->specialairs_used = 0;
    fv->specialairs_count = 0;
    ftZx_Init_ClearParts(gobj);
}

/* +1E30 ".data.desc.0": the sword trail. Console byte order, read through the same type as
 * Marth's block (the layout Lucina's uses):
 *   widths 0.2 and 1.0, alpha 255 to 0, inner color 00 FF 00, outer color FF FF FF,
 *   bone 26, and 0.0 and 10.5 for fp+20F8 and fp+20FC. */
static const struct SwordAttrs ftZx_Init_TrailData = {
    0.2f,
    1.0f,
    0xFF,
    0x00,
    0x00,
    0xFF,
    0x00,
    0x00,
    0xFF,
    0xFF,
    0xFF,
    {0x00, 0x00, 0x00},
    26,
    0.0f,
    10.5f,
};

_Static_assert(sizeof(struct SwordAttrs) == 0x20, "the trail block is 32 bytes");

/* +05E0 "GetTrailData" (slot 45). Called by the afterimage code with the fighter GObj where the
 * retail code picks the trail block by fighter kind (Link's is inside his attributes, which
 * Zero does not have). */
static struct SwordAttrs* ftZx_Init_GetTrailData(HSD_GObj* gobj) {
    (void)gobj;
    return (struct SwordAttrs*)&ftZx_Init_TrailData;
}

/* +0148 "move_logic" (slot 3): 22 rows, every word the file's. Rows 341 to 361 against Link's
 * table (main.dol 0x803C7E18): animation ids, flags and move ids are Link's in every row but 360;
 * the callbacks marked with an offset are his own, the others are Link's by address. */
#define FTZX_ROW(anim, flags, move, a, i, p, c)                                                    \
    {(anim), (flags), {(move)}, (a), (i), (p), (c), ftCamera_UpdateCameraBox}

const MotionState ftZx_Init_MotionStateTable[ftZx_MS_SelfCount] = {
    /* 341 AttackS42: Link's row */
    FTZX_ROW(295, 0x00240009, 0x0A000000, ftCo_AttackS42_Anim, ftCo_AttackS42_IASA,
        ftCo_AttackS42_Phys, ftCo_AttackS42_Coll),
    /* 342 AppealSR, 343 AppealSL: Link's empty rows */
    {-1, 0, {0x01000000}, NULL, NULL, NULL, NULL, NULL},
    {-1, 0, {0x01000000}, NULL, NULL, NULL, NULL, NULL},
    /* 344 SpecialN */
    FTZX_ROW(296, 0x00340111, 0x12000000, ftZx_SpecialN_Anim /* +0630 */,
        ftZx_SpecialN_IASA /* +0670 */, ftZx_SpecialN_Phys /* +07EC */,
        ftZx_SpecialN_Coll /* +080C */),
    /* 345, 346: Link's rows; nothing of his enters them */
    FTZX_ROW(297, 0x003C0111, 0x12000000, ftLk_SpecialNLoop_Anim, ftLk_SpecialNLoop_IASA,
        ftLk_SpecialNLoop_Phys, ftLk_SpecialNLoop_Coll),
    FTZX_ROW(298, 0x00340111, 0x12000000, ftLk_SpecialNEnd_Anim, ftLk_SpecialNEnd_IASA,
        ftLk_SpecialNEnd_Phys, ftLk_SpecialNEnd_Coll),
    /* 347 SpecialAirN */
    FTZX_ROW(299, 0x00340511, 0x12000000, ftZx_SpecialAirN_Anim /* +084C */,
        ftZx_SpecialAirN_IASA /* +088C */, ftZx_SpecialAirN_Phys /* +0A08 */,
        ftZx_SpecialAirN_Coll /* +0A28 */),
    /* 348, 349: Link's rows; nothing of his enters them */
    FTZX_ROW(300, 0x003C0511, 0x12000000, ftLk_SpecialAirNLoop_Anim, ftLk_SpecialAirNLoop_IASA,
        ftLk_SpecialAirNLoop_Phys, ftLk_SpecialAirNLoop_Coll),
    FTZX_ROW(301, 0x00340511, 0x12000000, ftLk_SpecialAirNEnd_Anim, ftLk_SpecialAirNEnd_IASA,
        ftLk_SpecialAirNEnd_Phys, ftLk_SpecialAirNEnd_Coll),
    /* 350 SpecialS1, 351 SpecialS2, 352 SpecialS1Empty: Link's animation callback (800EC54C,
     * 800EC588, 800EC5F8), the rest his own */
    FTZX_ROW(302, 0x00340112, 0x13000000, ftLk_SpecialS1_Anim, ftZx_SpecialS_IASA /* +0B4C */,
        ftZx_SpecialS_Phys /* +0DA4 */, ftZx_SpecialS_Coll /* +0E30 */),
    FTZX_ROW(303, 0x00340112, 0x13000000, ftLk_SpecialS2_Anim, ftZx_SpecialS_IASA /* +0B4C */,
        ftZx_SpecialS_Phys /* +0DA4 */, ftZx_SpecialS_Coll /* +0E30 */),
    FTZX_ROW(304, 0x00340112, 0x13000000, ftLk_SpecialS1Empty_Anim, ftZx_SpecialS_IASA /* +0B4C */,
        ftZx_SpecialS_Phys /* +0DA4 */, ftZx_SpecialS_Coll /* +0E30 */),
    /* 353 SpecialAirS, and 354 and 355 with the same four callbacks */
    FTZX_ROW(305, 0x00340512, 0x13000000, ftZx_SpecialAirS_Anim /* +0EB0 */,
        ftZx_SpecialAirS_IASA /* +0F04 */, ftZx_SpecialAirS_Phys /* +1150 */,
        ftZx_SpecialAirS_Coll /* +11E8 */),
    FTZX_ROW(306, 0x00340512, 0x13000000, ftZx_SpecialAirS_Anim, ftZx_SpecialAirS_IASA,
        ftZx_SpecialAirS_Phys, ftZx_SpecialAirS_Coll),
    FTZX_ROW(307, 0x00340512, 0x13000000, ftZx_SpecialAirS_Anim, ftZx_SpecialAirS_IASA,
        ftZx_SpecialAirS_Phys, ftZx_SpecialAirS_Coll),
    /* 356 SpecialHi: Link's interrupt (800EBCAC) and collision (800EBDC0) callbacks */
    FTZX_ROW(308, 0x00340213, 0x14000000, ftZx_SpecialHi_Anim /* +1234 */, ftLk_SpecialHi_IASA,
        ftZx_SpecialHi_Phys /* +12B0 */, ftLk_SpecialHi_Coll),
    /* 357 SpecialAirHi: Link's animation (800EBC4C) and collision (800EBDFC) callbacks */
    FTZX_ROW(309, 0x00340213, 0x14000000, ftLk_SpecialAirHi_Anim,
        ftZx_SpecialAirHi_IASA /* +12DC */, ftZx_SpecialAirHi_Phys /* +1308 */,
        ftLk_SpecialAirHi_Coll),
    /* 358 SpecialLw: Link's animation callback (800EB8A4) */
    FTZX_ROW(310, 0x00340014, 0x15000000, ftLk_SpecialLw_Anim, NULL,
        ftZx_SpecialLw_Phys /* +17D0 */, ftZx_SpecialLw_Coll /* +189C */),
    /* 359 SpecialAirLw: Link's animation callback (800EB8E0) */
    FTZX_ROW(311, 0x00340414, 0x15000000, ftLk_SpecialAirLw_Anim, NULL,
        ftZx_SpecialAirLw_Phys /* +1914 */, ftZx_SpecialAirLw_Coll /* +19A4 */),
    /* 360: Link's hookshot state replaced. Same animation id (312); flags 00340414 and the down
     * special's move id in place of 00200000 and none. */
    FTZX_ROW(312, 0x00340414, 0x15000000, ftZx_SpecialAirLwFall_Anim /* +1AEC */,
        ftZx_SpecialAirLwFall_IASA /* +1AF0 */, ftZx_SpecialAirLwFall_Phys /* +1AF4 */,
        ftZx_SpecialAirLwFall_Coll /* +1BBC */),
    /* 361 AirCatchHit: Link's row; nothing of his enters it */
    FTZX_ROW(313, 0x00C00000, 0x01000000, ftCo_AirCatchHit_Anim, ftCo_AirCatchHit_IASA,
        ftCo_AirCatchHit_Phys, ftCo_AirCatchHit_Coll),
    /* 362 SpecialLwLand: a row Link does not have; one callback */
    FTZX_ROW(314, 0x00340414, 0x15000000, NULL, NULL, NULL, ftZx_SpecialLwLand_Coll /* +1CF0 */),
};

/* The ten slots PlZx.dat exports. Every other slot is left empty and takes the m-ex default,
 * which MxDt gives as Link's retail function. */
const MuAkFighter mu_ak_zero = {
    .name = "Zero",
    .file = "PlZx.dat",

    .onload = ftZx_Init_OnLoad,
    .ondeath = ftZx_Init_OnDeath,
    .specialn = ftZx_SpecialN_Enter,
    .specialairn = ftZx_SpecialAirN_Enter,
    .specialairs = ftZx_SpecialAirS_Enter,
    .onactionstatechange = ftZx_Init_OnActionStateChange,
    .onrespawn = ftZx_Init_LoadSpecialAttrs,
    .onlanding = ftZx_Init_OnLanding,

    .move_logic = ftZx_Init_MotionStateTable,
    .move_logic_count = ftZx_MS_SelfCount,

    .flags = MU_AK_READY,
    .articles = itZx_Articles,
    .article_count = ftZx_Article_Count,
    .gettraildata = (MuAkEvent)(void (*)(void))ftZx_Init_GetTrailData,
};
