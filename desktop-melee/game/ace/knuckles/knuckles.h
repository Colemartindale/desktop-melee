/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Ported from Melee Unlocked (sourceport/game/ace/knuckles/knuckles.h, commit
 * 6bd5b51516051761228e386d79a7589cb346fd0a), Copyright (C) 2026 Hero88go and the Melee Unlocked
 * contributors, GPL-3.0-or-later. Adaptations: NOTES.md (this folder). */
#ifndef MU_ACE_KNUCKLES_H
#define MU_ACE_KNUCKLES_H
#include "../../akaneia/sonic/sonic.h"

typedef enum ftKnuckles_MotionState {
    ftKx_MS_SpecialNStart = ftCo_MS_Count, /* 341 */
    ftKx_MS_SpecialAirNStart,              /* 342 */
    ftKx_MS_SpecialNCharge,                /* 343 */
    ftKx_MS_SpecialNAttackMiss,            /* 344 */
    ftKx_MS_SpecialNAttack,                /* 345 */
    ftKx_MS_SpecialNCancel,                /* 346 */
    ftKx_MS_SpecialNLanding,               /* 347 */
    ftKx_MS_SpecialNRebound,               /* 348 */
    ftKx_MS_SpecialNHit,                   /* 349 */
    ftKx_MS_SpecialHi,                     /* 350 */
    ftKx_MS_SpecialSStart,                 /* 351 */
    ftKx_MS_SpecialSEnd,                   /* 352 */
    ftKx_MS_SpecialAirSStart,              /* 353 */
    ftKx_MS_SpecialAirSEnd,                /* 354 */
    ftKx_MS_SpecialS,                      /* 355 */
    ftKx_MS_SpecialAirS,                   /* 356 */
    ftKx_MS_SpecialSMax,                   /* 357 */
    ftKx_MS_SpecialAirSMax,                /* 358 */
    ftKx_MS_SpecialLwStart,                /* 359 */
    ftKx_MS_SpecialLwEnd,                  /* 360 */
    ftKx_MS_SpecialAirLwStart,             /* 361 */
    ftKx_MS_SpecialAirLwEnd,               /* 362 */
    ftKx_MS_SpecialLwCharge,               /* 363 */
    ftKx_MS_SpecialLwRun,                  /* 364 */
    ftKx_MS_SpecialLwRunTurn,              /* 365 */
    ftKx_MS_SpecialLwRunJump,              /* 366 */
    ftKx_MS_SpecialLwDive,                 /* 367 */
    ftKx_MS_SpecialLwRunBrake,             /* 368 */
    ftKx_MS_SpecialLwStopWallL,            /* 369 */
    ftKx_MS_SpecialLwStopWallR,            /* 370 */
    ftKx_MS_SpecialAirSTurn,               /* 371 */
    ftKx_MS_SelfCount_End
} ftKnuckles_MotionState;

#define ftKx_MS_SelfCount (ftKx_MS_SelfCount_End - ftCo_MS_Count)

enum { ftKx_Sfx_Spring = 5013 };

_Static_assert((int)ftKx_MS_SpecialNStart == (int)ftSn_MS_SpecialNStart &&
                   (int)ftKx_MS_SpecialHi == (int)ftSn_MS_SpecialHi,
    "Shared Sonic states must stay aligned");

/* The shared callbacks use Sonic's prefix. The air lock belongs to Knuckles alone. */
typedef struct ftKnuckles_FighterVars {
    ftSonic_FighterVars sonic;
    int air_side_used;
} ftKnuckles_FighterVars;

_Static_assert(sizeof(ftKnuckles_FighterVars) <= sizeof(((Fighter*)0)->u),
    "Knuckles fighter variables must fit");

static inline ftKnuckles_FighterVars* ftKx_FV(Fighter* fp) {
    return (ftKnuckles_FighterVars*)&fp->u;
}

/* The spring article's item callbacks (itFunction in PlKx.dat). */
extern ItemStateTable ftKx_Spring_StateTable[3];
extern const ItemLogicTable ftKx_Spring_LogicTable;

/* ---- knuckles.c ---- */
void ftKx_Init_OnLoad(HSD_GObj* gobj);
void ftKx_Init_OnDeath(HSD_GObj* gobj);
void ftKx_Init_OnFrame(HSD_GObj* gobj);
void ftKx_Init_OnActionStateChange(HSD_GObj* gobj);
void ftKx_Init_OnSmashHi(HSD_GObj* gobj);
void ftKx_Init_OnLanding(HSD_GObj* gobj);
void ftKx_InitCpu(HSD_GObj* gobj);

/* Sonic supplies the start, cancel, landing and rebound states. */

void ftKx_SpecialNCharge_Anim(HSD_GObj* gobj);
void ftKx_SpecialNCharge_IASA(HSD_GObj* gobj);
void ftKx_SpecialNCharge_Phys(HSD_GObj* gobj);
void ftKx_SpecialNCharge_Coll(HSD_GObj* gobj);
void ftKx_SpecialNAttackMiss_Anim(HSD_GObj* gobj);
void ftKx_SpecialNAttackMiss_IASA(HSD_GObj* gobj);
void ftKx_SpecialNAttackMiss_Phys(HSD_GObj* gobj);
void ftKx_SpecialNAttackMiss_Coll(HSD_GObj* gobj);
void ftKx_SpecialNAttack_Anim(HSD_GObj* gobj);
void ftKx_SpecialNAttack_IASA(HSD_GObj* gobj);
void ftKx_SpecialNAttack_Phys(HSD_GObj* gobj);
void ftKx_SpecialNAttack_Coll(HSD_GObj* gobj);
/* ---- knuckles_specials.c (spin dash) ---- */
void ftKx_SpecialS_EnterAirOrGround(HSD_GObj* gobj);
void ftKx_SpecialSStart_Anim(HSD_GObj* gobj);
void ftKx_SpecialSStart_IASA(HSD_GObj* gobj);
void ftKx_SpecialSStart_Phys(HSD_GObj* gobj);
void ftKx_SpecialSStart_Coll(HSD_GObj* gobj);
void ftKx_SpecialSEnd_Anim(HSD_GObj* gobj);
void ftKx_SpecialSEnd_IASA(HSD_GObj* gobj);
void ftKx_SpecialSEnd_Phys(HSD_GObj* gobj);
void ftKx_SpecialSEnd_Coll(HSD_GObj* gobj);
void ftKx_SpecialAirSStart_Anim(HSD_GObj* gobj);
void ftKx_SpecialAirSStart_IASA(HSD_GObj* gobj);
void ftKx_SpecialAirSStart_Phys(HSD_GObj* gobj);
void ftKx_SpecialAirSStart_Coll(HSD_GObj* gobj);
void ftKx_SpecialAirSEnd_Anim(HSD_GObj* gobj);
void ftKx_SpecialAirSEnd_IASA(HSD_GObj* gobj);
void ftKx_SpecialAirSEnd_Phys(HSD_GObj* gobj);
void ftKx_SpecialAirSEnd_Coll(HSD_GObj* gobj);
void ftKx_SpecialS_Anim(HSD_GObj* gobj);
void ftKx_SpecialS_IASA(HSD_GObj* gobj);
void ftKx_SpecialS_Phys(HSD_GObj* gobj);
void ftKx_SpecialS_Coll(HSD_GObj* gobj);
void ftKx_SpecialAirS_Anim(HSD_GObj* gobj);
void ftKx_SpecialAirS_IASA(HSD_GObj* gobj);
void ftKx_SpecialAirS_Phys(HSD_GObj* gobj);
void ftKx_SpecialAirS_Coll(HSD_GObj* gobj);
void ftKx_SpecialAirSTurn_Anim(HSD_GObj* gobj);
void ftKx_SpecialAirSTurn_IASA(HSD_GObj* gobj);
void ftKx_SpecialAirSTurn_Phys(HSD_GObj* gobj);
void ftKx_SpecialAirSTurn_Coll(HSD_GObj* gobj);

/* ---- knuckles_specialhi.c (spring jump) ---- */
void ftKx_SpecialHi_Enter(HSD_GObj* gobj);

/* ---- knuckles_speciallw.c (spin charge) ---- */
void ftKx_SpecialLw_EnterAirOrGround(HSD_GObj* gobj);
void ftKx_SpecialLwStart_Anim(HSD_GObj* gobj);
void ftKx_SpecialLwStart_IASA(HSD_GObj* gobj);
void ftKx_SpecialLwStart_Phys(HSD_GObj* gobj);
void ftKx_SpecialLwStart_Coll(HSD_GObj* gobj);
void ftKx_SpecialLwEnd_Anim(HSD_GObj* gobj);
void ftKx_SpecialLwEnd_IASA(HSD_GObj* gobj);
void ftKx_SpecialLwEnd_Phys(HSD_GObj* gobj);
void ftKx_SpecialLwEnd_Coll(HSD_GObj* gobj);
void ftKx_SpecialAirLwStart_Anim(HSD_GObj* gobj);
void ftKx_SpecialAirLwStart_IASA(HSD_GObj* gobj);
void ftKx_SpecialAirLwStart_Phys(HSD_GObj* gobj);
void ftKx_SpecialAirLwStart_Coll(HSD_GObj* gobj);
void ftKx_SpecialAirLwEnd_Anim(HSD_GObj* gobj);
void ftKx_SpecialAirLwEnd_IASA(HSD_GObj* gobj);
void ftKx_SpecialAirLwEnd_Phys(HSD_GObj* gobj);
void ftKx_SpecialAirLwEnd_Coll(HSD_GObj* gobj);
void ftKx_SpecialLwCharge_Anim(HSD_GObj* gobj);
void ftKx_SpecialLwCharge_IASA(HSD_GObj* gobj);
void ftKx_SpecialLwCharge_Phys(HSD_GObj* gobj);
void ftKx_SpecialLwCharge_Coll(HSD_GObj* gobj);
void ftKx_SpecialLwRun_Anim(HSD_GObj* gobj);
void ftKx_SpecialLwRun_IASA(HSD_GObj* gobj);
void ftKx_SpecialLwRun_Phys(HSD_GObj* gobj);
void ftKx_SpecialLwRun_Coll(HSD_GObj* gobj);
void ftKx_SpecialLwRunTurn_Anim(HSD_GObj* gobj);
void ftKx_SpecialLwRunTurn_IASA(HSD_GObj* gobj);
void ftKx_SpecialLwRunTurn_Phys(HSD_GObj* gobj);
void ftKx_SpecialLwRunTurn_Coll(HSD_GObj* gobj);
void ftKx_SpecialLwRunJump_Anim(HSD_GObj* gobj);
void ftKx_SpecialLwRunJump_IASA(HSD_GObj* gobj);
void ftKx_SpecialLwRunJump_Phys(HSD_GObj* gobj);
void ftKx_SpecialLwRunJump_Coll(HSD_GObj* gobj);
void ftKx_SpecialLwDive_Anim(HSD_GObj* gobj);
void ftKx_SpecialLwDive_IASA(HSD_GObj* gobj);
void ftKx_SpecialLwDive_Phys(HSD_GObj* gobj);
void ftKx_SpecialLwDive_Coll(HSD_GObj* gobj);
void ftKx_SpecialLwRunBrake_Anim(HSD_GObj* gobj);
void ftKx_SpecialLwRunBrake_IASA(HSD_GObj* gobj);
void ftKx_SpecialLwRunBrake_Phys(HSD_GObj* gobj);
void ftKx_SpecialLwRunBrake_Coll(HSD_GObj* gobj);
void ftKx_SpecialLwStopWall_Anim(HSD_GObj* gobj);
void ftKx_SpecialLwStopWall_IASA(HSD_GObj* gobj);
void ftKx_SpecialLwStopWall_Phys(HSD_GObj* gobj);
void ftKx_SpecialLwStopWall_Coll(HSD_GObj* gobj);

#endif
