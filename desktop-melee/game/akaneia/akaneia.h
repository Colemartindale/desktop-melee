/* SPDX-License-Identifier: GPL-3.0-or-later */
/* The fighters an Akaneia disc adds, as native C (docs/desktop-melee/akaneia-fighters.md).
 *
 * Ported from Melee Unlocked (hero88go/melee-unlocked, sourceport/game/include/mu_native.h and
 * sourceport/game/akaneia/, commit 6bd5b51516051761228e386d79a7589cb346fd0a),
 * Copyright (C) 2026 Hero88go and the Melee Unlocked contributors, GPL-3.0-or-later.
 * What changed in the port is in PORT_NOTES.md (this folder).
 *
 * This is the header the decomp's hooks include (`#include "akaneia/akaneia.h"`). Every hook is
 * inert on the 1.02 disc: no kind at or past MU_AK_KIND_BASE exists there, and the m-ex tables
 * are only read from a verified mod disc (desktop_melee_mod_disc). */
#ifndef DESKTOP_MELEE_AKANEIA_H
#define DESKTOP_MELEE_AKANEIA_H

#include <melee/ef/forward.h>
#include <melee/ft/forward.h>
#include <melee/it/forward.h>
#include <melee/mp/forward.h>
#include <sysdolphin/baselib/forward.h>

#include <stdarg.h>

#include "akaneia/mu_mex.h"

/* Added fighter kinds start right after Ft_Kind_None; the per-kind tables have FT_KIND_AK_SLOTS
 * slots past it (FT_KIND_TABLE_MAX, ft/forward.h). Akaneia 1.0.1 has 8 added slots, ACE 2.0.0
 * has 32: 40 covers both, as in Melee Unlocked's experimental build. */
#define MU_AK_KIND_BASE FT_KIND_AK_BASE
#define MU_AK_KIND_SLOTS FT_KIND_AK_SLOTS
#define MU_FT_KIND_CAP FT_KIND_TABLE_MAX
#define MU_AK_KIND(kind) ((unsigned)((int)(kind) - MU_AK_KIND_BASE) < (unsigned)MU_AK_KIND_SLOTS)

/* Native character kinds of the added fighters: the same offsets past ChKind_None. */
#define MU_AK_CKIND_BASE (ChKind_Max + 1)
#define MU_AK_CKIND_SLOTS MU_AK_KIND_SLOTS
#define MU_CK_KIND_CAP (MU_AK_CKIND_BASE + MU_AK_CKIND_SLOTS)
#define MU_AK_CKIND(kind) ((unsigned)((int)(kind) - MU_AK_CKIND_BASE) < (unsigned)MU_AK_CKIND_SLOTS)

/* The m-ex fighter hooks with no retail per-kind table (m-ex ftFunction indexes). */
enum {
    MU_AK_HOOK_FLOAT = 31,      /* bool (*)(HSD_GObj*, int): enter float; returns entered */
    MU_AK_HOOK_DOUBLEJUMP = 32, /* void (*)(HSD_GObj*): enter the double jump */
    MU_AK_HOOK_ZAIR = 33,       /* void (*)(HSD_GObj*): enter the tether (Z-air) */
    MU_AK_HOOK_LANDING = 34,    /* void (*)(HSD_GObj*): entered a grounded state */
    MU_AK_HOOK_FSMASH = 35,     /* void (*)(HSD_GObj*): enter the forward smash */
    MU_AK_HOOK_USMASH = 36,     /* void (*)(HSD_GObj*): enter the up smash */
    MU_AK_HOOK_DSMASH = 37,     /* void (*)(HSD_GObj*): enter the down smash */
    /* void (*)(HSD_GObj*), each after the game's own entry (state change and props) is done: */
    MU_AK_HOOK_INTRO_L = 41, /* the 1P mode splash pose, left (ftCo_800BF034) */
    MU_AK_HOOK_INTRO_R = 42, /* the same, right (ftCo_800BF108) */
    MU_AK_HOOK_APPEAL = 43,  /* the taunt (ftCo_800DEBD0) */
    MU_AK_HOOK_CATCH = 44,   /* the grab and dash grab (ftCo_800D8C54) */
    /* GetTrailData (ACE). Kept by the registry; no site reads it yet. */
    MU_AK_HOOK_TRAILDATA = 45,
};

/* ---- hooks called from the decomp ---- */

/* gm/gm_1A3F.c runGameMode, at each major mode load: on a verified mod disc, read MxDt.dat once
 * and fill the added fighters' slots. Nothing on the 1.02 disc. */
void desktop_melee_ak_boot(void);
/* ft/ftdata.c ft_800852B0: the per-kind file reset, for the added kinds. */
void desktop_melee_ak_reset_files(void);
/* lb/lbaudio_ax.c, before the sound banks are sized: on a mod disc, each retail bank's size is
 * the sample size in its file's header when that is larger than the retail table's. */
void desktop_melee_ak_ssm_sizes(const char* const* files, u32 (*sizes)[2], int count);
/* ft/fighter.c Fighter_LoadCommonData: an m-ex PlCo.dat keeps its added fighters right after
 * Roy and the special fighters behind them. Points the two per-kind tables at remapped copies.
 * Untouched without m-ex tables. */
void desktop_melee_ak_plco(DiscU32** parts_table, DiscU32** table_804D6540);
/* pl/player.c: maps an added character kind (MU_AK_CKIND) or ChKind_None to a fighter kind, or
 * clears it with -1. */
void Player_MuSetAkKind(int ckind, int kind);
/* ft/ftparts.c: the retail costume whose parts tables an m-ex costume reuses. */
int mu_mex_parts_costume(int kind, int costume);

/* The m-ex hook `hook` of an added fighter kind, NULL when it has none (or kind is retail). */
void* mu_ak_hook(int kind, int hook);
/* Calls a (HSD_GObj*) hook; 1 when there was one. */
int mu_ak_call(int kind, int hook, HSD_GObj* gobj);
/* ft/ftcolanim.c ftCo_800C0200: the event the console's inlined color reset calls. */
HSD_GObjEvent mu_ak_colanim_reset_inline_event(int kind);
/* 1 while a verified mod disc's MxDt.dat is read (mu_mex.c). */
int mu_mex_active(void);

/* The index of a fighter kind into PlCo.dat's CPU tables (Fighter_804D64FC, ft/ftcpuattack.c
 * and ftCo_0A01.c), which keep the disc's own fighter order: an added fighter reads the row of
 * its m-ex internal id, a special fighter its shifted row. The kind itself on the 1.02 disc. */
int desktop_melee_ak_cpu_kind(int kind);
#define MU_AK_CPU_KIND(kind) desktop_melee_ak_cpu_kind(kind)
/* A CPU list of those tables (x4 to x1C) at MU_AK_CPU_KIND. Each table has 32 rows on both mod
 * discs; a row past them reads on into the next table, whose rows are lists too, except that on
 * ACE 2.0.1 the internal ids 39 and up read x1C on into the x20 floats. A row that does not point
 * into PlCo.dat (desktop_melee_ak_plco_archive) is no list: it reads as an empty one, the answer
 * the console gives for the rows Melee Unlocked saw (Toad, Wolf SSBU). Every row of the 1.02 disc
 * and of Akaneia 1.0.1 points into PlCo.dat and reads as before. */
void* desktop_melee_ak_cpu_list(u32 row);
void desktop_melee_ak_plco_archive(HSD_Archive* archive); /* ft/fighter.c */
#define MU_AK_CPU_LIST(table, kind)                                                                \
    desktop_melee_ak_cpu_list(DP(DiscU32, table)[MU_AK_CPU_KIND(kind)].v)

/* ---- runtime services (common/) ---- */

/* Effects (common/mu_ak_effects.c): ids 5000 + n and 6000 + n of an added fighter are entry n
 * of its own effect file. */
void* mu_ak_effect_sync(int gfx_id, HSD_GObj* gobj, va_list args);  /* ef/efsync.c */
void mu_ak_effect_file_loaded(int index, HSD_Archive* archive);     /* ef/efasync.c */
int mu_ak_effect_file_missing(int id, HSD_GObj* parent_gobj);       /* ef/eflib.c */
int mu_ak_effect_deferred(HSD_GObj* gobj, EF_QueuedEffect* queued); /* ef/efasync.c */
int mu_ak_effect_script(HSD_GObj* gobj, int gfx_id, HSD_JObj* joint, Vec3* offset);
int mu_ak_effect_item_script(HSD_GObj* item_gobj, int gfx_id, HSD_JObj* joint, Vec3* offset);
int mu_ak_effect_bank(int bank); /* particle banks numbered from bank * 1000 */
void mu_ak_item_owner_set(HSD_GObj* item, HSD_GObj* owner);
void mu_ak_item_owner_forget(HSD_GObj* owner);
extern int mu_ak_effect_asked;

/* Sounds (common/mu_ak_sound.c, lb/lbaudio_ax.c): 5000 + n is sound n of the fighter's bank. */
int mu_ak_sound_bank(int ckind);
int mu_ak_sound_id(Fighter* fp, int id);
int mu_ak_sound_item_id(Item* ip, int id);
int mu_ak_sound_request(int bank);
int mu_ak_sound_loaded(int bank);
void mu_ak_sound_view(int mod_view);

/* HUD (common/mu_ak_hud.c). */
void mu_ak_hud_stock_icons(HSD_JObj* root, int player);
int mu_ak_hud_list_icon(HSD_JObj* icon, int ckind, int costume, float* frame);
int mu_ak_hud_emblem(HSD_JObj* mark, int ckind, float* frame);
/* The results screen (gm/gmresult.c, gm/gmresultplayer.c): panels built from the HUD file's
 * animations, and their frames. The frame functions return 0 when the retail one applies. */
void mu_ak_hud_results_build(HSD_JObj* root);
int mu_ak_hud_results_stock(int ftkind, int costume, float* frame);
int mu_ak_hud_results_emblem(int ckind, float* frame);
/* Results camera row and scale (common/mu_ak_results.c, gm/gm_1798.c). */
void mu_ak_results_cam_load(int ckind, HSD_Archive* archive);
const float* mu_ak_results_kind(int ckind);     /* x_off[4], y_off[4], z_scale[4] */
const float* mu_ak_results_slot_off(int ckind); /* [2 or 3][4]: x, y offsets by slot */
float mu_ak_results_scale(int ckind);
int mu_ak_results_variant(int ckind, int variant);
/* The winner's portrait (gm_1798.c fn_80179990): aimed at the head when the row is not the
 * fighter's own. */
void mu_ak_results_aim(HSD_CObj* cobj, int slot, int big_loser);

/* Kirby's copy abilities of the added fighters (common/mu_ak_kirby.c). An added kind is copied
 * only when its fighter has a native ability and its hat file is loaded. */
int mu_ak_kirby_has_copy(int kind);                    /* native ability and hat loaded */
int mu_ak_kirby_stand_in(int kind); /* retail kind Kirby copies in its place, -1 for none */
void mu_ak_kirby_reset(void);                          /* ftKb_Init_800EE528, view change */
void mu_ak_kirby_preload(int kind);                    /* ftKb_SpecialN_800EEC34 */
void mu_ak_kirby_load(int kind);                       /* ftKb_SpecialN_800EED50 */
void mu_ak_kirby_gain(HSD_GObj* gobj, int kind);       /* ftKb_SpecialN_800F1BAC */
void mu_ak_kirby_lose(HSD_GObj* gobj, int kind);       /* ftKb_SpecialN_800EEEC4 */
int mu_ak_kirby_special_n(HSD_GObj* gobj, int air);    /* 1 when the ability's special ran */
void mu_ak_kirby_init_items(HSD_GObj* gobj, int kind); /* ftKb_SpecialN_800F16D0 */
void mu_ak_kirby_hurt(HSD_GObj* gobj, int kind);       /* ftKb_SpecialN_800F1A8C */
void mu_ak_kirby_frame(HSD_GObj* gobj, int kind);      /* ftKb_Init_UnkMotionStates3 */
/* The added kind whose effect file and sound bank serve Kirby `fp`; Ft_Kind_None when he holds
 * none. */
int mu_ak_kirby_copy_kind(Fighter* fp);

/* Items: an added fighter's articles have item kinds past It_Kind_Kyasarin_Egg; their data and
 * logic come from the registry (mu_ak_fighters.c). */
int mu_ak_sibling_article(ItemKind item, int local);
int mu_ak_article(int item_kind, void** article, void** logic); /* 1 when item_kind is one */
void mu_ak_article_store(int item_kind, void* article);         /* it/it_26B1.c it_8026B3F8 */
Item_GObj* mu_ak_item_create(SpawnItem* spawn);                 /* it/item.c */
/* The stage's collision joint list, for a fighter's own ledge search (mp/mplib.c). */
CollJoint* mu_ak_mp_joint_list(void);
/* m-ex MexCPU_Process: the game's CPU step with a fighter's own decision code run after its floor
 * checks (ft/kinds/ftCommon/ftCo_0A01.c). */
void mu_ak_cpu_process(Fighter_GObj* gobj, void (*custom)(Fighter* fp));

/* Set on a mod disc: m-ex's segment scale compensation (sysdolphin/baselib/jobj.c). */
extern int mu_mex_jobj_scale_compensate;

/* Character kinds (gm/gm_1601.c): the disc's external id of an added character kind, and
 * whether it may start a match (mu_ak_fighters.c); its stock icon frame (common/mu_ak_hud.c). */
int mu_ak_mex_external(int ckind);
int mu_ak_ckind_selectable(int ckind);
/* gm/gmvsmode.c, development only: the added character kind a port's DESKTOP_MELEE_AK_P<n>
 * names (desktop_melee.c), -1 when unset or not selectable (logged). */
int desktop_melee_ak_dev_ckind(int port);
/* The costume DESKTOP_MELEE_AK_P<n>=<file>:<costume> names for that character kind, -1 when none
 * is given (0, logged, when it has no such costume). */
int desktop_melee_ak_dev_color(int port, int ckind);
float mu_ak_hud_stock_frame(int ckind, int costume);
int mu_ak_hud_player_stock_frame(int player, float* frame);

#endif
