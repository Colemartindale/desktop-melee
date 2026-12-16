/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Ported from Melee Unlocked (sourceport/game/ace/wario/wario_kirby.h, commit
 * 6bd5b51516051761228e386d79a7589cb346fd0a), Copyright (C) 2026 Hero88go and the Melee Unlocked
 * contributors, GPL-3.0-or-later. Adaptations: NOTES.md (this folder). */
/* ACE 2.0.1's Wario: the ability Kirby copies from him (wario_kirby.c, PlKbCpWr.dat). */
#ifndef MU_ACE_WARIO_KIRBY_H
#define MU_ACE_WARIO_KIRBY_H

#include "../../akaneia/common/mu_ak_kirby.h"

/* The kbFunction exports of PlKbCpWr.dat. Wario's MuAkFighter (ace/wario/wario.c) points at it:
 *     .kirby = &ftKbWr_Copy, */
extern const MuAkKirbyCopy ftKbWr_Copy;

#endif
