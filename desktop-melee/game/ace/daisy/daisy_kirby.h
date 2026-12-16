/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Ported from Melee Unlocked (sourceport/game/ace/daisy/daisy_kirby.h, commit
 * 6bd5b51516051761228e386d79a7589cb346fd0a), Copyright (C) 2026 Hero88go and the Melee Unlocked
 * contributors, GPL-3.0-or-later. Adaptations: NOTES.md (this folder). */
/* ACE's Daisy: the ability Kirby copies from her (daisy_kirby.c, PlKbCpDa.dat). */
#ifndef MU_ACE_DAISY_KIRBY_H
#define MU_ACE_DAISY_KIRBY_H

#include "../../akaneia/common/mu_ak_kirby.h"

/* The kbFunction exports of PlKbCpDa.dat. Daisy's MuAkFighter (ace/daisy/daisy.c) points at it:
 *     .kirby = &ftKbDa_Copy, */
extern const MuAkKirbyCopy ftKbDa_Copy;

#endif
