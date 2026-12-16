/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Ported from Melee Unlocked (sourceport/game/ace/ninten/ninten_kirby.h, commit
 * 6bd5b51516051761228e386d79a7589cb346fd0a), Copyright (C) 2026 Hero88go and the Melee Unlocked
 * contributors, GPL-3.0-or-later. Adaptations: NOTES.md (this folder). */
/* ACE 2.0.1's Ninten: the ability Kirby copies from him (ninten_kirby.c, PlKbCpNt.dat). */
#ifndef MU_ACE_NINTEN_KIRBY_H
#define MU_ACE_NINTEN_KIRBY_H

#include "../../akaneia/common/mu_ak_kirby.h"

/* The kbFunction exports of PlKbCpNt.dat. Ninten's MuAkFighter (ace/ninten/ninten.c) points at
 * it:  .kirby = &ftKbNt_Copy, */
extern const MuAkKirbyCopy ftKbNt_Copy;

#endif
