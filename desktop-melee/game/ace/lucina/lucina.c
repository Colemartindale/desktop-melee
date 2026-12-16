/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Ported from Melee Unlocked (sourceport/game/ace/lucina/lucina.c, commit
 * 6bd5b51516051761228e386d79a7589cb346fd0a), Copyright (C) 2026 Hero88go and the Melee Unlocked
 * contributors, GPL-3.0-or-later. Adaptations: NOTES.md (this folder). */
/* ACE's Lucina: load, per-fighter events, the state table, the sword trail and the CPU helper
 * (m-ex "ftFunction" of PlLu.dat). */
#include "lucina.h"

#include <string.h>

#include <melee/ft/fighter.h>
#include <melee/ft/ftparts.h>
#include <melee/ft/inlines.h>
#include <melee/ft/kinds/ftCommon/ftCo_0A01.h>
#include <melee/ft/kinds/ftMars/ftmars.h>
#include <sysdolphin/baselib/gobj.h>
#include <sysdolphin/baselib/gobjproc.h>

/* ---- CPU: m-ex's "MexCPU" helper, linked into every fighter file built with symbols ---- */

/* OnLoad passes 0x1A: while the CPU logic runs, Lucina is presented as Roy (the CPU tables are
 * indexed by fighter kind and have no row for her). m-ex keeps the kind in ".bss.mexcpu_spoof"
 * (+0AEC); it is only ever this value. */
#define ftLu_CpuSpoofKind 0x1A
_Static_assert(ftLu_CpuSpoofKind == Ft_Kind_Emblem, "PlLu.dat spoofs Roy");

/* +0DCC "MexCPU_ProcSpoof": Fighter_procCpu with fp->kind swapped for the step. The step is
 * +0E54 "MexCPU_Process" with no custom table (".bss.mexcpu_data", +0AE8, is never written in
 * PlLu.dat, so +0C0C "MexCPU_ProcCustom" is never installed): ftCo_800B33B0, ftCo_800B2AFC,
 * ftCo_800B2790, ftCo_800B3E04 and the counter, which is mu_ak_cpu_process with no custom code. */
static void ftLu_Cpu_ProcSpoof(HSD_GObj* gobj) {
    Fighter* fp = GET_FIGHTER(gobj);
    FighterKind kind;

    if (fp->is_sleeping || !ftCo_IsCpuControlled(fp)) {
        return;
    }
    kind = fp->kind;
    fp->kind = mu_ak_kind_from_mex(ftLu_CpuSpoofKind);
    mu_ak_cpu_process(gobj, NULL);
    fp->kind = kind;
}

/* +0AF0 "MexCPU_InitProc": runs every frame; when it finds the game's CPU proc on the fighter it
 * removes it and puts the spoofing proc at the same priority. It stays installed and finds
 * nothing on later frames, as on the console. */
static void ftLu_Cpu_InitProc(HSD_GObj* gobj) {
    HSD_GObjProc* proc;

    for (proc = gobj->proc; proc != NULL; proc = proc->child) {
        if (proc->on_invoke == Fighter_procCpu) {
            HSD_GObjProc_RemoveProc(proc);
            HSD_GObj_SetupProc(gobj, ftLu_Cpu_ProcSpoof, 2);
            return;
        }
    }
}

/* +0910 "MexCPU_InitSpoofData" */
static void ftLu_Cpu_Init(HSD_GObj* gobj) {
    HSD_GObj_SetupProc(gobj, ftLu_Cpu_InitProc, 2);
}

/* ---- ftFunction ---- */

/* +00EC and +0510 are identical. Keep the twelve aerial overrides off Marth's table. */
static MotionState ftLu_Init_MotionStateTable[ftMs_MS_SelfCount];

static void ftLu_Init_States(void) {
    MotionState* states = ftLu_Init_MotionStateTable;
    memcpy(states, ftMs_Init_MotionStateTable, sizeof(ftLu_Init_MotionStateTable));
    for (int id = ftMs_MS_SpecialAirS1; id <= ftMs_MS_SpecialAirS4Lw; ++id) {
        states[id - ftCo_MS_Count].coll_cb = ftLu_SpecialAirS_Coll;
    }
    states[ftMs_MS_SpecialAirS1 - ftCo_MS_Count].phys_cb = ftLu_SpecialAirS1_Phys;
    states[ftMs_MS_SpecialAirS2Hi - ftCo_MS_Count].phys_cb = ftLu_SpecialAirS2_Phys;
    states[ftMs_MS_SpecialAirS2Lw - ftCo_MS_Count].phys_cb = ftLu_SpecialAirS2_Phys;
}

/* +0000 "OnLoad" (slot 0). Marth's load (the attribute block of her own file, a MarsAttributes),
 * then her state table, both model part overrides cleared, her two words, and the CPU helper.
 * The table is the one Fighter_Create already took from the registry; the mod sets it again. */
static void ftLu_Init_OnLoad(HSD_GObj* gobj) {
    Fighter* fp = GET_FIGHTER(gobj);
    ftLu_FighterVars* fv = ftLu_Vars(fp);

    ftMs_Init_OnLoad(gobj);
    ftLu_Init_States();
    fp->x20_actionStateList = ftLu_Init_MotionStateTable;
    ftParts_80074A4C(gobj, 0, 0);
    ftParts_80074A4C(gobj, 1, 0);
    fv->specialairs_lifted = 0;
    fv->specialairs_count = 0;
    ftLu_Cpu_Init(gobj);
}

/* +0088 "OnRespawn" (slot 1, the ondeath slot). Not Marth's ftMs_Init_OnDeath: his clears both
 * part overrides and his own word (fp+222C). Hers clears the first override and her two words,
 * leaves fp+222C alone, and then calls ftParts_80074A74 (a getter) for parts 0 and 1 and drops
 * the results; the two calls are kept as they are in the file. */
static void ftLu_Init_OnDeath(HSD_GObj* gobj) {
    Fighter* fp = GET_FIGHTER(gobj);
    ftLu_FighterVars* fv = ftLu_Vars(fp);

    ftParts_80074A4C(gobj, 0, 0);
    fv->specialairs_lifted = 0;
    fv->specialairs_count = 0;
    (void)ftParts_80074A74(gobj, 0);
    (void)ftParts_80074A74(gobj, 1);
}

/* +04EC "ResetAttributes" (slot 25): empty. It must stay an explicit function: an empty field
 * would take the m-ex default, Marth's ftMs_Init_LoadSpecialAttrs, which copies the attribute
 * block again. */
static void ftLu_Init_LoadSpecialAttrs(HSD_GObj* gobj) {
    (void)gobj;
}

/* +04F0 "OnLanding" (slot 34): entered a grounded state. */
static void ftLu_Init_OnLanding(HSD_GObj* gobj) {
    Fighter* fp = GET_FIGHTER(gobj);
    ftLu_FighterVars* fv = ftLu_Vars(fp);

    fv->specialairs_lifted = 0;
    fv->specialairs_count = 0;
}

/* +0AC8 ".data.desc.0": the sword trail, in place of the block at +78 of her attributes (which
 * holds Marth's values unchanged). Console byte order, like every attribute block:
 * the afterimage code reads it through the same type as Marth's.
 *   widths 0.4 and 1.0, alpha 255 to 0, inner color C8 F4 FF, outer color 68 F4 FC,
 *   bone 75, and 1.0 and 10.0 for fp+20F8 and fp+20FC. */
static const struct SwordAttrs ftLu_Init_TrailData = {
    0.4f,
    1.0f,
    0xFF,
    0x00,
    0xC8,
    0xF4,
    0xFF,
    0x00,
    0x68,
    0xF4,
    0xFC,
    {0x00, 0xFF, 0xFF},
    75,
    1.0f,
    10.0f,
};

/* +0504 "GetTrailData" (slot 45). The m-ex code at ftCo_800C2600 and ftCo_800C2FD8 calls
 * it with the fighter GObj and uses the result where the retail code picks the trail block by
 * fighter kind. */
static struct SwordAttrs* ftLu_Init_GetTrailData(HSD_GObj* gobj) {
    (void)gobj;
    return (struct SwordAttrs*)&ftLu_Init_TrailData;
}

_Static_assert(sizeof(struct SwordAttrs) == 0x20, "the trail block is 32 bytes");

/* The six slots PlLu.dat exports. Every other slot is left empty and takes the m-ex default,
 * which MxDt gives as Marth's retail function: the eight specials, the item events, the two
 * knockback events and the common double jump. */
const MuAkFighter mu_ak_lucina = {
    .name = "Lucina",
    .file = "PlLu.dat",
    .onload = ftLu_Init_OnLoad,
    .ondeath = ftLu_Init_OnDeath,
    .onrespawn = ftLu_Init_LoadSpecialAttrs,
    .onlanding = ftLu_Init_OnLanding,
    .move_logic = ftLu_Init_MotionStateTable,
    .move_logic_count = ftMs_MS_SelfCount,
    .flags = MU_AK_READY,
    .gettraildata = (MuAkEvent)(void (*)(void))ftLu_Init_GetTrailData,
};
