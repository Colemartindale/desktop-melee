/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Ported from Melee Unlocked (sourceport/game/ace/lucas2/lucas2_states.inc, commit
 * 6bd5b51516051761228e386d79a7589cb346fd0a), Copyright (C) 2026 Hero88go and the Melee Unlocked
 * contributors, GPL-3.0-or-later. Adaptations: NOTES.md (this folder). */
{ 62, 0x00240A09, 0x0A800000, ftCo_AttackS4_Anim, ftCo_AttackS4_IASA, ftCo_AttackS4_Phys, ftCo_AttackS4_Coll, ftCamera_UpdateCameraBox }, /* 341 */
    { 66, 0x00240A0A, 0x0B800000, ftNs_AttackHi4_Anim, ftNs_AttackHi4_IASA, ftNs_AttackHi4_Phys, ftNs_AttackHi4_Coll, ftCamera_UpdateCameraBox }, /* 342 */
    { 295, 0x0024080A, 0x0B000000, ftNs_AttackHi4Charge_Anim, ftNs_AttackHi4Charge_IASA, ftNs_AttackHi4Charge_Phys, ftNs_AttackHi4Charge_Coll, ftCamera_UpdateCameraBox }, /* 343 */
    { 296, 0x0024080A, 0x0B000000, ftNs_AttackHi4Release_Anim, ftNs_AttackHi4Release_IASA, ftNs_AttackHi4Release_Phys, ftNs_AttackHi4Release_Coll, ftCamera_UpdateCameraBox }, /* 344 */
    { 67, 0x00240A0B, 0x0C800000, ftNs_AttackLw4_Anim, ftNs_AttackLw4_IASA, ftNs_AttackLw4_Phys, ftNs_AttackLw4_Coll, ftCamera_UpdateCameraBox }, /* 345 */
    { 297, 0x0024080B, 0x0C000000, ftNs_AttackLw4Charge_Anim, ftNs_AttackLw4Charge_IASA, ftNs_AttackLw4Charge_Phys, ftNs_AttackLw4Charge_Coll, ftCamera_UpdateCameraBox }, /* 346 */
    { 298, 0x0024080B, 0x0C000000, ftNs_AttackLw4Release_Anim, ftNs_AttackLw4Release_IASA, ftNs_AttackLw4Release_Phys, ftNs_AttackLw4Release_Coll, ftCamera_UpdateCameraBox }, /* 347 */
    { 299, 0x00340111, 0x12000000, ftLc2_SpecialNStart_Anim, ftNs_SpecialNStart_IASA, ftNs_SpecialNStart_Phys, ftNs_SpecialNStart_Coll, ftCamera_UpdateCameraBox }, /* 348 */
    { 300, 0x00340111, 0x12000000, ftNs_SpecialNRelease_Anim, ftNs_SpecialNRelease_IASA, ftNs_SpecialNRelease_Phys, ftNs_SpecialNRelease_Coll, ftCamera_UpdateCameraBox }, /* 349 */
    { 301, 0x00340111, 0x12000000, ftNs_SpecialNRelease_Anim, ftNs_SpecialNRelease_IASA, ftNs_SpecialNRelease_Phys, ftNs_SpecialNRelease_Coll, ftCamera_UpdateCameraBox }, /* 350 */
    { 302, 0x00340111, 0x12000000, ftNs_SpecialNEnd_Anim, ftNs_SpecialNEnd_IASA, ftNs_SpecialNEnd_Phys, ftNs_SpecialNEnd_Coll, ftCamera_UpdateCameraBox }, /* 351 */
    { 303, 0x00340511, 0x12000000, ftLc2_SpecialAirNStart_Anim, ftNs_SpecialAirNStart_IASA, ftNs_SpecialAirNStart_Phys, ftNs_SpecialAirNStart_Coll, ftCamera_UpdateCameraBox }, /* 352 */
    { 304, 0x00340511, 0x12000000, ftNs_SpecialAirNRelease_Anim, ftNs_SpecialAirNRelease_IASA, ftNs_SpecialAirNRelease_Phys, ftNs_SpecialAirNRelease_Coll, ftCamera_UpdateCameraBox }, /* 353 */
    { 305, 0x00340511, 0x12000000, ftNs_SpecialAirNRelease_Anim, ftNs_SpecialAirNRelease_IASA, ftNs_SpecialAirNRelease_Phys, ftNs_SpecialAirNRelease_Coll, ftCamera_UpdateCameraBox }, /* 354 */
    { 306, 0x00340511, 0x12000000, ftNs_SpecialAirNEnd_Anim, ftNs_SpecialAirNEnd_IASA, ftNs_SpecialAirNEnd_Phys, ftNs_SpecialAirNEnd_Coll, ftCamera_UpdateCameraBox }, /* 355 */
    { 307, 0x00340112, 0x13000000, ftNs_SpecialS_Anim, NULL, ftNs_SpecialS_Phys, ftNs_SpecialS_Coll, ftCamera_UpdateCameraBox }, /* 356 */
    { 308, 0x00340512, 0x13000000, ftNs_SpecialAirS_Anim, NULL, ftNs_SpecialAirS_Phys, ftNs_SpecialAirS_Coll, ftCamera_UpdateCameraBox }, /* 357 */
    { 309, 0x00340113, 0x14000000, ftLc2_SpecialHiStart_Anim, ftNs_SpecialHiStart_IASA, ftNs_SpecialHiStart_Phys, ftNs_SpecialHiStart_Coll, ftCamera_UpdateCameraBox }, /* 358 */
    { 310, 0x00340113, 0x14000000, ftNs_SpecialHiHold_Anim, ftNs_SpecialHiHold_IASA, ftNs_SpecialHiHold_Phys, ftNs_SpecialHiHold_Coll, ftCamera_UpdateCameraBox }, /* 359 */
    { 311, 0x00340113, 0x14000000, ftNs_SpecialHiEnd_Anim, ftNs_SpecialHiEnd_IASA, ftNs_SpecialHiEnd_Phys, ftNs_SpecialHiEnd_Coll, ftCamera_UpdateCameraBox }, /* 360 */
    { 312, 0x00340113, 0x14000000, ftLc2_SpecialHi_Anim, ftNs_SpecialHi_IASA, ftLc2_SpecialHi_Phys, ftNs_SpecialHi_Coll, ftCamera_UpdateCameraBox }, /* 361 */
    { 313, 0x00340513, 0x14000000, ftLc2_SpecialAirHiStart_Anim, ftNs_SpecialAirHiStart_IASA, ftNs_SpecialAirHiStart_Phys, ftNs_SpecialAirHiStart_Coll, ftCamera_UpdateCameraBox }, /* 362 */
    { 314, 0x00340513, 0x14000000, ftLc2_SpecialAirHiHold_Anim, ftNs_SpecialAirHiHold_IASA, ftNs_SpecialAirHiHold_Phys, ftNs_SpecialAirHiHold_Coll, ftCamera_UpdateCameraBox }, /* 363 */
    { 315, 0x00340513, 0x14000000, ftLc2_SpecialAirHiEnd_Anim, ftNs_SpecialAirHiEnd_IASA, ftNs_SpecialAirHiEnd_Phys, ftNs_SpecialAirHiEnd_Coll, ftCamera_UpdateCameraBox }, /* 364 */
    { 316, 0x00340513, 0x14000000, ftLc2_SpecialAirHi_Anim, ftNs_SpecialAirHi_IASA, ftNs_SpecialAirHi_Phys, ftLc2_SpecialAirHi_Coll, ftCamera_UpdateCameraBox }, /* 365 */
    { 317, 0x00340113, 0x14000000, ftNs_SpecialAirHiRebound_Anim, ftNs_SpecialAirHiRebound_IASA, ftNs_SpecialAirHiRebound_Phys, ftNs_SpecialAirHiRebound_Coll, ftCamera_UpdateCameraBox }, /* 366 */
    { 318, 0x00340014, 0x15000000, ftLc2_SpecialLwStart_Anim, ftNs_SpecialLwStart_IASA, ftNs_SpecialLwStart_Phys, ftNs_SpecialLwStart_Coll, ftCamera_UpdateCameraBox }, /* 367 */
    { 319, 0x003C0014, 0x15000000, ftLc2_SpecialLwHold_Anim, ftNs_SpecialLwHold_IASA, ftNs_SpecialLwHold_Phys, ftNs_SpecialLwHold_Coll, ftCamera_UpdateCameraBox }, /* 368 */
    { 320, 0x00340014, 0x15000000, ftLc2_SpecialLwHit_Anim, ftNs_SpecialLwHit_IASA, ftNs_SpecialLwHit_Phys, ftNs_SpecialLwHit_Coll, ftCamera_UpdateCameraBox }, /* 369 */
    { 321, 0x00340014, 0x15000000, ftNs_SpecialLwEnd_Anim, ftNs_SpecialLwEnd_IASA, ftNs_SpecialLwEnd_Phys, ftNs_SpecialLwEnd_Coll, ftCamera_UpdateCameraBox }, /* 370 */
    { 319, 0x00340014, 0x15000000, ftNs_SpecialLwTurn_Anim, ftNs_SpecialLwTurn_IASA, ftNs_SpecialLwTurn_Phys, ftNs_SpecialLwTurn_Coll, ftCamera_UpdateCameraBox }, /* 371 */
    { 322, 0x00340414, 0x15000000, ftLc2_SpecialAirLwStart_Anim, ftNs_SpecialAirLwStart_IASA, ftNs_SpecialAirLwStart_Phys, ftNs_SpecialAirLwStart_Coll, ftCamera_UpdateCameraBox }, /* 372 */
    { 323, 0x003C0414, 0x15000000, ftLc2_SpecialAirLwHold_Anim, ftNs_SpecialAirLwHold_IASA, ftNs_SpecialAirLwHold_Phys, ftNs_SpecialAirLwHold_Coll, ftCamera_UpdateCameraBox }, /* 373 */
    { 324, 0x00340414, 0x15000000, ftLc2_SpecialAirLwHit_Anim, ftNs_SpecialAirLwHit_IASA, ftNs_SpecialAirLwHit_Phys, ftNs_SpecialAirLwHit_Coll, ftCamera_UpdateCameraBox }, /* 374 */
    { 325, 0x00340414, 0x15000000, ftNs_SpecialAirLwEnd_Anim, ftNs_SpecialAirLwEnd_IASA, ftNs_SpecialAirLwEnd_Phys, ftNs_SpecialAirLwEnd_Coll, ftCamera_UpdateCameraBox }, /* 375 */
    { 323, 0x00340414, 0x15000000, ftNs_SpecialAirLwTurn_Anim, ftNs_SpecialAirLwTurn_IASA, ftNs_SpecialAirLwTurn_Phys, ftNs_SpecialAirLwTurn_Coll, ftCamera_UpdateCameraBox }, /* 376 */
