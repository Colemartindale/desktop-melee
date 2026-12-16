/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Ported from Melee Unlocked (sourceport/game/ace/lucas2/lucas2_specialhi.h, commit
 * 6bd5b51516051761228e386d79a7589cb346fd0a), Copyright (C) 2026 Hero88go and the Melee Unlocked
 * contributors, GPL-3.0-or-later. Adaptations: NOTES.md (this folder). */
#ifndef MU_ACE_LC2_GALE01_116D04
#define MU_ACE_LC2_GALE01_116D04

#include <melee/ft/kinds/ftNess/ftnessspecialhi.h>

#include <sysdolphin/baselib/forward.h>

void ftLc2_SpecialHiStart_Enter(HSD_GObj* gobj);
void ftLc2_SpecialAirHiStart_Enter(HSD_GObj* gobj);

void ftLc2_SpecialHiStart_Anim(HSD_GObj* gobj);

void ftLc2_SpecialHi_Anim(HSD_GObj* gobj);
void ftLc2_SpecialAirHiStart_Anim(HSD_GObj* gobj);
void ftLc2_SpecialAirHiHold_Anim(HSD_GObj* gobj);
void ftLc2_SpecialAirHiEnd_Anim(HSD_GObj* gobj);
void ftLc2_SpecialAirHi_Anim(HSD_GObj* gobj);

void ftLc2_SpecialHi_Phys(HSD_GObj* gobj);

void ftLc2_SpecialAirHi_Coll(HSD_GObj* gobj);

#endif
