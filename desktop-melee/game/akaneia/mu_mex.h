/* SPDX-License-Identifier: GPL-3.0-or-later */
/* m-ex content (MxDt.dat), read natively from a verified mod disc.
 *
 * Ported from Melee Unlocked (sourceport/game/shim/mu_mex.c and the m-ex part of
 * sourceport/game/include/mu_native.h, commit 6bd5b51516051761228e386d79a7589cb346fd0a),
 * Copyright (C) 2026 Hero88go and the Melee Unlocked contributors, GPL-3.0-or-later.
 * Only the fighter tables are ported (PORT_NOTES.md). Every reader answers "none" on the 1.02
 * disc. Ids: "internal" is the m-ex fighter kind (the disc's order), "external" the m-ex
 * character select id. */
#ifndef DESKTOP_MELEE_MU_MEX_H
#define DESKTOP_MELEE_MU_MEX_H

/* Once, at the first major mode load on a verified mod disc (desktop_melee_ak_boot). */
void mu_mex_boot(void);
int mu_mex_active(void);
/* How many fighters m-ex inserts before the special fighters (Akaneia 1.0.1: 8), 0 without m-ex. */
int mu_mex_special_kind_shift(void);

int mu_mex_fighter_internal_count(void);
int mu_mex_fighter_external_count(void);
const char* mu_mex_fighter_file(int mex_internal);      /* "PlWf.dat"; NULL when none */
const char* mu_mex_fighter_symbol(int mex_internal);    /* "ftDataWolf" */
const char* mu_mex_fighter_anim_file(int mex_internal); /* "PlWfAJ.dat" */
int mu_mex_fighter_anim_count(int mex_internal);
unsigned int mu_mex_fighter_function(int table, int mex_internal); /* console address, 0 empty */
int mu_mex_fighter_item(int mex_internal, int local); /* item kind of article, -1 none */
int mu_mex_fighter_effect_file(int mex_internal);     /* index into mexData.effect.files */
int mu_mex_effect_file(int index, const char** file, const char** symbol); /* 1 when usable */
const char* mu_mex_fighter_demo(
    int mex_internal, int which); /* 0 result, 1 intro, 2 ending, 3 wait */
int mu_mex_fighter_ssm(int ext);  /* sound bank id, by EXTERNAL id */
int mu_mex_ssm_count(void);
int mu_mex_ssm_bank(int id, const char** file, unsigned int* size, signed char row[4]);
int mu_mex_fighter_walljump(int mex_internal);
const char* mu_mex_fighter_name(int ext);
const char* mu_mex_fighter_result_file(int ext);
float mu_mex_fighter_result_scale(int ext);
int mu_mex_fighter_victory_theme(int ext);
int mu_mex_fighter_announcer(int ext);
int mu_mex_insignia(int ext);
/* Icon `icon` of m-ex's character select table (its order is the select grid's): the external
 * id it picks and its announcer call. 0 past the table or without one. */
int mu_mex_css_icon(int icon, int* ext, int* sfx);
int mu_mex_external_of_internal(int mex_internal);
int mu_mex_internal_of_external(int ext);
/* The costumes of an added fighter (native kind `kind`): fills its costume tables, returns the
 * usable count, 0 when it has none (it must then stay locked). */
int mu_mex_ak_costumes(int kind, int mex_internal);
/* Costume count and team colors of a native character kind whose costumes m-ex set; -1 when the
 * retail table applies. which: 0 count, 1 red, 2 blue, 3 green. */
int mu_mex_costume_info(int ckind, int which);
int mu_mex_kirby_cap(int mex_internal, const char** file, const char** symbol);
int mu_mex_kirby_effect_file(int mex_internal);

/* The registry (mu_ak_fighters.c), at each change of the m-ex tables. */
void mu_ak_apply(void);

#endif
