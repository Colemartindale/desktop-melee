/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Ported from Melee Unlocked (sourceport/game/ace/raichu/raichu.c, commit
 * 6bd5b51516051761228e386d79a7589cb346fd0a), Copyright (C) 2026 Hero88go and the Melee Unlocked
 * contributors, GPL-3.0-or-later. Adaptations: NOTES.md (this folder). */
/* ACE 2.0.1 Raichu, native kind 45, external 37, internal 38. */
#include "raichu.h"
#include "raichu_trail.h"
#include "../../akaneia/common/mu_ak_kirby.h"
#include <melee/ef/efasync.h>
#include <melee/ft/ftdata.h>
#include <melee/ft/fighter.h>
#include <melee/ft/ftcamera.h>
#include <melee/ft/inlines.h>
#include <melee/ft/kinds/ftCommon/ftCo_0A01.h>
#include <melee/ft/kinds/ftPikachu/ftpikachuspecialn.h>
#include <melee/ft/kinds/ftPikachu/ftpikachuspecials.h>
#include <melee/ft/kinds/ftPikachu/ftpikachuspecialhi.h>
#include <melee/ft/kinds/ftPikachu/ftpikachuspeciallw.h>
#include <melee/it/kinds/types.h>
#include <melee/it/it_3F2F.h>
#include <melee/ft/kinds/ftPikachu/ftpikachu.h>
#include <sysdolphin/baselib/gobj.h>
#include <sysdolphin/baselib/gobjproc.h>

/* +1EDC, +2B1C. +06CC is never written, so the custom CPU-table branch is
 * unreachable. +0C9C is set to Pikachu's kind (12) on every load. */
static void ftRc_CpuProc(HSD_GObj* gobj) {
    Fighter* fp = GET_FIGHTER(gobj);
    if (fp->is_sleeping || !ftCo_IsCpuControlled(fp))
        return;
    FighterKind kind = fp->kind;
    fp->kind = mu_ak_kind_from_mex(12);
    mu_ak_cpu_process(gobj, NULL);
    fp->kind = kind;
}

/* +0C00: retained on the object after replacing its retail CPU proc. */
static void ftRc_CpuInit(HSD_GObj* gobj) {
    for (HSD_GObjProc* proc = gobj->proc; proc != NULL; proc = proc->child) {
        if (proc->on_invoke == Fighter_procCpu) {
            HSD_GObjProc_RemoveProc(proc);
            HSD_GObj_SetupProc(gobj, ftRc_CpuProc, 2);
            return;
        }
    }
}

_Static_assert(sizeof(ftPikachuAttributes) == 0xF8 && offsetof(ftPikachuAttributes, xDC) == 0xDC,
    "PlRc shares the Pikachu attribute prefix");

/* +0000. Exactly 0x100 bytes, including the two words after Pikachu's attrs.
 * Only articles 0 and 1 are registered by the disc's onload. */
static void ftRc_OnLoad(HSD_GObj* gobj) {
    Fighter* fp = GET_FIGHTER(gobj);
    DiscU32* articles = DP(DiscU32, fp->ft_data->x48_items);
    __builtin_memcpy(fp->dat_attrs_backup, DP(void, fp->ft_data->ext_attr), 0x100);
    fp->dat_attrs = fp->dat_attrs_backup;
    mu_ak_register_article(fp->kind, DP(Article, articles[0].v), 0);
    mu_ak_register_article(fp->kind, DP(Article, articles[1].v), 1);
    /* The retail spawner needs three states. Keep the two mod tables intact
     * and bind our thunder data to the unused third MxDt kind. */
    mu_ak_register_article(fp->kind, DP(Article, articles[0].v), 2);
    ftRc_Attrs(fp)->xDC = mu_ak_article_kind(gobj, 2);
    HSD_GObj_SetupProc(gobj, ftRc_CpuInit, 2);
    /* Thunder effect 1216 uses bank 7 even without a Pikachu in the match. */
    efAsync_LoadSync(ftData_UnkBytePerCharacter[Ft_Kind_Pikachu]);
    ftRc_Trail_OnLoad(gobj);
}

static const MotionState ftRc_States[28] = {
#include "raichu_states.inc"
};
/* Slot 25 restores xDC from disc even during a match (size changes). */
static void ftRc_Reload(HSD_GObj* gobj) {
    ftPk_Init_LoadSpecialAttrs(gobj);
    ftRc_Attrs(GET_FIGHTER(gobj))->xDC = mu_ak_article_kind(gobj, 2);
}

extern ItemLogicTable itRc_Articles[2];
static ItemLogicTable* const ftRc_Tables[] = {
    &itRc_Articles[0],
    &itRc_Articles[1],
    &it_803F3100[It_Kind_Pikachu_Thunder - It_Kind_Kuriboh],
};
extern const MuAkKirbyCopy ftKbRc_Copy;

const MuAkFighter mu_ak_raichu = {
    .name = "Raichu",
    .file = "PlRc.dat",
    .onload = ftRc_OnLoad,
    .specialn = ftRc_SpecialN_Enter,
    .specialairn = ftRc_SpecialAirN_Enter,
    .specials = ftRc_SpecialS_Enter,
    .specialairs = ftRc_SpecialAirS_Enter,
    .specialhi = ftRc_SpecialHi_Enter,
    .specialairhi = ftRc_SpecialAirHi_Enter,
    .move_logic = ftRc_States,
    .move_logic_count = 28,
    .onrespawn = ftRc_Reload,
    .article_tables = ftRc_Tables,
    .article_count = 3,
    .kirby = &ftKbRc_Copy,
    .flags = MU_AK_READY,
};
