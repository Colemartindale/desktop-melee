/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Ported from Melee Unlocked (sourceport/game/ace/knuckles/knuckles.c, commit
 * 6bd5b51516051761228e386d79a7589cb346fd0a), Copyright (C) 2026 Hero88go and the Melee Unlocked
 * contributors, GPL-3.0-or-later. Adaptations: NOTES.md (this folder). */
#include "knuckles.h"

#include <string.h>

#include <melee/ef/eflib.h>
#include <melee/ef/efsync.h>
#include <melee/ef/types.h>
#include <melee/ft/fighter.h>
#include <melee/ft/ft_0881.h>
#include <melee/ft/ftanim.h>
#include <melee/ft/ftcamera.h>
#include <melee/ft/ftdata.h>
#include <melee/ft/ftdrawcommon.h>
#include <melee/ft/ftparts.h>
#include <melee/ft/inlines.h>
#include <melee/ft/kinds/ftCommon/ftCo_JumpAerial.h>
#include <melee/ft/types.h>
#include <melee/gm/gmresultplayer.h>
#include <melee/gm/gmvs.h>
#include <melee/it/inlines.h>
#include <melee/it/it_26B1.h>
#include <melee/it/item.h>
#include <melee/it/types.h>
#include <melee/lb/lb_013B.h>
#include <melee/lb/types.h>
#include <melee/pl/player.h>
#include <sysdolphin/baselib/archive.h>
#include <sysdolphin/baselib/gobj.h>
#include <sysdolphin/baselib/gobjgxlink.h>
#include <sysdolphin/baselib/gobjproc.h>
#include "knuckles_kirby.h"

/* ---------------------------------------------------------------------------------------------
 * move_logic
 * ------------------------------------------------------------------------------------------- */

/* The x4 flags word of every Knuckles state is ftCo_MF_Special plus Ft_MF_SkipThrowException, with
 * the per-move bits below (console words 0x00340111..0x00340114). */
#define ftKx_MF_Special (ftCo_MF_Special | Ft_MF_SkipThrowException)
#define ftKx_MF_SpecialN (ftKx_MF_Special | Ft_MF_KeepFastFall)
#define ftKx_MF_SpecialS (ftKx_MF_Special | Ft_MF_KeepGfx)
#define ftKx_MF_SpecialHi (ftKx_MF_Special | Ft_MF_KeepFastFall | Ft_MF_KeepGfx)
#define ftKx_MF_SpecialLw (ftKx_MF_Special | Ft_MF_KeepColAnimHitStatus)

#define ftKx_STATE(anim, flags, move, name)                                                        \
    {                                                                                              \
        (anim),                                                                                    \
        (flags),                                                                                   \
        {(move) << 24},                                                                            \
        name##_Anim,                                                                               \
        name##_IASA,                                                                               \
        name##_Phys,                                                                               \
        name##_Coll,                                                                               \
        ftCamera_UpdateCameraBox,                                                                  \
    }

static const MotionState ftKx_MotionStateTable[ftKx_MS_SelfCount] = {
    /* 341 */ ftKx_STATE(295, ftKx_MF_SpecialN, FtMoveId_SpecialN, ftSn_SpecialNStart),
    /* 342 */ ftKx_STATE(296, ftKx_MF_SpecialN, FtMoveId_SpecialN, ftSn_SpecialNStart),
    /* 343 */ ftKx_STATE(297, ftKx_MF_SpecialN, FtMoveId_SpecialN, ftKx_SpecialNCharge),
    /* 344 */ ftKx_STATE(298, ftKx_MF_SpecialN, FtMoveId_SpecialN, ftKx_SpecialNAttackMiss),
    /* 345 */ ftKx_STATE(298, ftKx_MF_SpecialN, FtMoveId_SpecialN, ftKx_SpecialNAttack),
    /* 346 */ ftKx_STATE(299, ftKx_MF_SpecialN, FtMoveId_SpecialN, ftSn_SpecialNCancel),
    /* 347 */ ftKx_STATE(302, ftKx_MF_SpecialN, FtMoveId_SpecialN, ftSn_SpecialNLanding),
    /* 348 */ ftKx_STATE(301, ftKx_MF_SpecialN, FtMoveId_SpecialN, ftSn_SpecialNRebound),
    /* 349 */ ftKx_STATE(300, ftKx_MF_SpecialN, FtMoveId_SpecialN, ftSn_SpecialNRebound),
    /* 350 */ ftKx_STATE(303, ftKx_MF_SpecialHi, FtMoveId_SpecialHi, ftSn_SpecialHi),
    /* 351 */ ftKx_STATE(304, ftKx_MF_SpecialS, FtMoveId_SpecialS, ftKx_SpecialSStart),
    /* 352 */ ftKx_STATE(306, ftKx_MF_SpecialS, FtMoveId_SpecialS, ftKx_SpecialSEnd),
    /* 353 */ ftKx_STATE(307, ftKx_MF_SpecialS, FtMoveId_SpecialS, ftKx_SpecialAirSStart),
    /* 354 */ ftKx_STATE(309, ftKx_MF_SpecialS, FtMoveId_SpecialS, ftKx_SpecialAirSEnd),
    /* 355 */ ftKx_STATE(311, ftKx_MF_SpecialS, FtMoveId_SpecialS, ftKx_SpecialS),
    /* 356 */ ftKx_STATE(313, ftKx_MF_SpecialS, FtMoveId_SpecialS, ftKx_SpecialAirS),
    /* 357 */ ftKx_STATE(312, ftKx_MF_SpecialS, FtMoveId_SpecialS, ftKx_SpecialS),
    /* 358 */ ftKx_STATE(314, ftKx_MF_SpecialS, FtMoveId_SpecialS, ftKx_SpecialAirS),
    /* 359 */ ftKx_STATE(304, ftKx_MF_SpecialLw, FtMoveId_SpecialLw, ftKx_SpecialLwStart),
    /* 360 */ ftKx_STATE(306, ftKx_MF_SpecialLw, FtMoveId_SpecialLw, ftKx_SpecialLwEnd),
    /* 361 */ ftKx_STATE(307, ftKx_MF_SpecialLw, FtMoveId_SpecialLw, ftKx_SpecialAirLwStart),
    /* 362 */ ftKx_STATE(309, ftKx_MF_SpecialLw, FtMoveId_SpecialLw, ftKx_SpecialAirLwEnd),
    /* 363 */ ftKx_STATE(305, ftKx_MF_SpecialLw, FtMoveId_SpecialLw, ftKx_SpecialLwCharge),
    /* 364 */ ftKx_STATE(315, ftKx_MF_SpecialLw, FtMoveId_SpecialLw, ftKx_SpecialLwRun),
    /* 365 */ ftKx_STATE(316, ftKx_MF_SpecialLw, FtMoveId_SpecialLw, ftKx_SpecialLwRunTurn),
    /* 366 */ ftKx_STATE(317, ftKx_MF_SpecialLw, FtMoveId_SpecialLw, ftKx_SpecialLwRunJump),
    /* 367 */ ftKx_STATE(318, ftKx_MF_SpecialLw, FtMoveId_SpecialLw, ftKx_SpecialLwDive),
    /* 368 */ ftKx_STATE(14, ftKx_MF_SpecialLw, FtMoveId_SpecialLw, ftKx_SpecialLwRunBrake),
    /* 369 */ ftKx_STATE(319, ftKx_MF_SpecialLw, FtMoveId_SpecialLw, ftKx_SpecialLwStopWall),
    /* 370 */ ftKx_STATE(320, ftKx_MF_SpecialLw, FtMoveId_SpecialLw, ftKx_SpecialLwStopWall),
    /* 371 */ ftKx_STATE(321, ftKx_MF_SpecialS, FtMoveId_SpecialS, ftKx_SpecialAirSTurn),
};

/* ---------------------------------------------------------------------------------------------
 * Load, death, destroy
 * ------------------------------------------------------------------------------------------- */

static void ftKx_ProcessMouth(HSD_GObj* gobj);
static void ftKx_CheckWinAudio(HSD_GObj* gobj);

/* OnLoad */
void ftKx_Init_OnLoad(HSD_GObj* gobj) {
    Fighter* fp = GET_FIGHTER(gobj);
    ftSonic_FighterVars* fv;
    ftSn_DiscSlot* items = DP(ftSn_DiscSlot, fp->ft_data->x48_items);

    PUSH_ATTRS(fp, ftSonic_DatAttrs);

    /* Register the spring as this fighter's article 0. */
    if (mu_ak_sonic_hooks.index_fighter_item != NULL) {
        mu_ak_sonic_hooks.index_fighter_item(fp->kind, DP(void, items[0].v), 0);
    }

    /* Knuckles draws through his own GX link so the homing attack's debug circles can follow the
     * normal fighter draw. */
    HSD_GObjGXLink_8039084C(gobj);
    GObj_SetupGXLink(gobj, ftSn_GXLink, 5, 0);

    fv = ftSn_FV(fp);
    fv->spring_gobj = NULL;
    fv->color = NULL;
    fv->specials_charge = 0;
    fv->run_shoes_spawned = 0;
    ftKx_FV(fp)->air_side_used = 0;

    if (mu_ak_sonic_hooks.costume_archive != NULL) {
        HSD_Archive* archive = mu_ak_sonic_hooks.costume_archive(fp->kind, fp->costume_id);
        if (archive != NULL) {
            fv->color = (ftSonic_ColorData*)HSD_ArchiveGetPublicAddress(archive, "PlyKnuxColor");
        }
    }

    if (fp->x1C_actionStateList == ftData_803C52A0) {
        /* A result-screen/demo fighter: play the win line the pose's script asks for. */
        HSD_GObj_SetupProc(gobj, ftKx_CheckWinAudio, 9);
        fp->cmd_vars[0] = 0;
        fp->cmd_vars[1] = 0;
    } else {
        HSD_GObj_SetupProc(gobj, ftKx_ProcessMouth, 15);
    }
    ftKx_InitCpu(gobj);
}

/* OnDeath (m-ex debug name OnRespawn) */
void ftKx_Init_OnDeath(HSD_GObj* gobj) {
    Fighter* fp = GET_FIGHTER(gobj);

    ftSn_FV(fp)->specials_charge = 0;
    ftKx_FV(fp)->air_side_used = 0;
    ftParts_80074A4C(gobj, 0, 0);
    ftParts_80074A4C(gobj, 1, 0);
    ftParts_80074A4C(gobj, 2, 0);
    ftParts_80074A4C(gobj, 3, -1);
}

/* Knuckles' mouth is one of two model groups (2 and 3), shown on the side facing the camera.
 * Group 0 on model 1 hides both. The worn items in fp->x197C / fp->x1980 (bunny hood etc.) get
 * xDAA.xDAA_flag.x0.b7 = "group 0 is on model 0". Runs every frame at proc priority 15. */
static void ftKx_ProcessMouth(HSD_GObj* gobj) {
    Fighter* fp = GET_FIGHTER(gobj);

    if (fp->x197C != NULL) {
        Item* hat = GET_ITEM(fp->x197C);
        hat->xDAA.xDAA_flag.x0.b7 = fp->x5F4_arr[0].idx == 0;
    }
    if (fp->x1980 != NULL) {
        Item* hat = GET_ITEM(fp->x1980);
        hat->xDAA.xDAA_flag.x0.b7 = fp->x5F4_arr[0].idx == 0;
    }

    if (fp->x5F4_arr[0].idx == 1) {
        fp->x5F4_arr[2].idx = -1;
        fp->x5F4_arr[3].idx = -1;
        return;
    }

    if (fp->facing_dir == 1.0F) {
        /* facing right: move the mouth from group 2 to group 3 */
        if (fp->x5F4_arr[2].idx != -1) {
            fp->x5F4_arr[3].idx = fp->x5F4_arr[2].idx;
        } else if (fp->x5F4_arr[3].idx == -1) {
            fp->x5F4_arr[3].idx = fp->x5F4_arr[2].prev;
        }
        fp->x5F4_arr[2].idx = -1;
    } else {
        /* facing left: group 2 shows it */
        if (fp->x5F4_arr[2].idx == -1) {
            fp->x5F4_arr[2].idx = fp->x5F4_arr[2].prev;
        }
        fp->x5F4_arr[3].idx = -1;
    }
}

/* True when some other present player placed below `slot` and is the fighter named `name`.
 * The result screen's per-player byte at match_end.player_standings[i] + 5 is compared as a
 * rank (larger = placed lower). */
static bool ftKx_DidHeLose(int slot, const char* name) {
    u8 my_rank = lbl_8046E3AC.match_end.player_standings[slot].is_big_loser;
    int i;

    for (i = 0; i < 6; i++) {
        const char* other;

        if (i == slot) {
            continue;
        }
        if (Player_GetPlayerSlotType(i) == Gm_PKind_NA) {
            continue;
        }
        if (lbl_8046E3AC.match_end.player_standings[i].is_big_loser <= my_rank) {
            continue;
        }
        if (mu_ak_sonic_hooks.fighter_name == NULL) {
            continue;
        }
        other = mu_ak_sonic_hooks.fighter_name(Player_GetPlayerCharacter(i));
        if (other != NULL && strcmp(other, name) == 0) {
            return true;
        }
    }
    return false;
}

/* Result screen: the win poses (demo motions 0, 2 and 5) put a voice id in cmd_vars[0] and an
 * alternate in cmd_vars[1]; the alternate plays when Sonic placed below Knuckles. Proc priority 9.
 */
static void ftKx_CheckWinAudio(HSD_GObj* gobj) {
    Fighter* fp = GET_FIGHTER(gobj);
    int msid = fp->motion_id;

    if ((msid & ~2) != 0 && msid != 5) {
        return;
    }
    if (fp->cmd_vars[0] == 0) {
        return;
    }
    if (ftKx_DidHeLose(fp->player_idx, "Sonic")) {
        ft_800881D8(fp, fp->cmd_vars[1], 0x7F, 0x40);
    } else {
        ft_800881D8(fp, fp->cmd_vars[0], 0x7F, 0x40);
    }
    fp->cmd_vars[0] = 0;
}

/* The fighter */

const MuAkFighter mu_ak_knuckles = {
    .name = "Knuckles",
    .file = "PlKx.dat",

    .onload = ftKx_Init_OnLoad,
    .ondeath = ftKx_Init_OnDeath,
    .onunknown = ftSn_Init_OnDestroy,
    .specialn = ftSn_SpecialNStart_Enter,
    .specialairn = ftSn_SpecialNStart_Enter,
    .specials = ftKx_SpecialS_EnterAirOrGround,
    .specialairs = ftKx_SpecialS_EnterAirOrGround,
    .specialhi = ftKx_SpecialHi_Enter,
    .specialairhi = ftKx_SpecialHi_Enter,
    .speciallw = ftKx_SpecialLw_EnterAirOrGround,
    .specialairlw = ftKx_SpecialLw_EnterAirOrGround,
    .onabsorb = NULL,
    /* The item events take (gobj, bool) like the decomp's Fighter_ItemEvent tables. */
    .onitempickup = (MuAkEvent)ftSn_Init_OnItemPickup,
    .onmakeiteminvisible = ftSn_Init_OnItemInvisible,
    .onmakeitemvisible = ftSn_Init_OnItemVisible,
    .onitemdrop = (MuAkEvent)ftSn_Init_OnItemDrop,
    .onitemcatch = (MuAkEvent)ftSn_Init_OnItemCatch,
    .onunknownitemrelated = (MuAkEvent)ftSn_Init_OnUnknownItemRelated,
    .onhit = ftSn_Init_EyeTextureDamaged,
    .onunknowneyetexturerelated = ftSn_Init_EyeTextureNormal,
    .onframe = ftKx_Init_OnFrame,
    .onactionstatechange = ftKx_Init_OnActionStateChange,
    .onrespawn = ftSn_Init_ResetAttributes,
    .enterdoublejump = ftSn_Init_EnterDoubleJump,
    .onlanding = ftKx_Init_OnLanding,
    .onsmashhi = ftKx_Init_OnSmashHi,

    .move_logic = ftKx_MotionStateTable,
    .move_logic_count = ftKx_MS_SelfCount,

    .articles = &ftKx_Spring_LogicTable,
    .article_count = 1,

    /* The ability Kirby copies has no articles (PlKbCpKx.dat has no itFunction). */
    .kirby = &ftKbKx_Copy,
    .flags = MU_AK_READY,
};

/* OnLanding +09E4: another air side special is available after touching ground. */
void ftKx_Init_OnLanding(HSD_GObj* gobj) {
    ftKx_FV(GET_FIGHTER(gobj))->air_side_used = 0;
}
