/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Ported from Melee Unlocked (sourceport/game/ace/lucas2/lucas2_speciallw.h, commit
 * 6bd5b51516051761228e386d79a7589cb346fd0a), Copyright (C) 2026 Hero88go and the Melee Unlocked
 * contributors, GPL-3.0-or-later. Adaptations: NOTES.md (this folder). */
#ifndef MU_ACE_LC2_GALE01_119E14
#define MU_ACE_LC2_GALE01_119E14

#include <melee/ft/kinds/ftNess/ftnessspeciallw.h>

#include <sysdolphin/baselib/forward.h>

void ftLc2_SpecialLwStart_Enter(HSD_GObj* gobj);
void ftLc2_SpecialAirLwStart_Enter(HSD_GObj* gobj);
void ftLc2_SpecialLwStart_Anim(HSD_GObj* gobj);
void ftLc2_SpecialAirLwStart_Anim(HSD_GObj* gobj);

void ftLc2_SpecialLwHold_Anim(HSD_GObj* gobj);
void ftLc2_SpecialAirLwHold_Anim(HSD_GObj* gobj);

void ftLc2_SpecialLwHit_Anim(HSD_GObj* gobj);
void ftLc2_SpecialAirLwHit_Anim(HSD_GObj* gobj);

void ftLc2_AbsorbThink_DecideAction(HSD_GObj* gobj);

#endif
