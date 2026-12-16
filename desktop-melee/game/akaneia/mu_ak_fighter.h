/* SPDX-License-Identifier: GPL-3.0-or-later */
/* The fighters an m-ex disc adds, native (Akaneia 1.0.1 and ACE 2.0.0 share this layer).
 *
 * Ported from Melee Unlocked (sourceport/game/akaneia/mu_ak_fighter.h, commit
 * 6bd5b51516051761228e386d79a7589cb346fd0a), Copyright (C) 2026 Hero88go and the Melee Unlocked
 * contributors, GPL-3.0-or-later. Adaptations: PORT_NOTES.md (this folder).
 *
 * Akaneia (an m-ex build) ships each new fighter's behavior as PowerPC code inside its Pl<Xx>.dat,
 * exported as the m-ex "ftFunction" table (the names in m-ex MexTK/ftFunction.txt)
 * plus "move_logic", its table of special action states. The Source Port never runs that PowerPC:
 * each fighter's behavior is rewritten here as C against the decomp's own types, one file set per
 * fighter under desktop-melee/game/akaneia/<fighter>/, and described by one MuAkFighter.
 *
 * The per-kind dispatch (the decomp's ftData_* tables, ft/ftdata.h) is widened for Akaneia's extra
 * internal kinds by the integration layer (mu_ak_fighters.c); a NULL callback keeps the game's
 * default, exactly as an empty m-ex slot does. Data (models, animations, attributes, hitboxes)
 * still loads from the player's own Akaneia disc through the m-ex data layer (mu_mex.c). */
#ifndef MU_AK_FIGHTER_H
#define MU_AK_FIGHTER_H

#include <melee/ft/forward.h>
#include <melee/ft/types.h>
#include <melee/it/forward.h>
#include <melee/it/kinds/forward.h>
#include <melee/mp/forward.h>
#include <sysdolphin/baselib/forward.h>

#include "akaneia.h"
#include "mu_mex.h"

struct MuAkKirbyCopy; /* common/mu_ak_kirby.h */

typedef void (*MuAkEvent)(HSD_GObj* gobj);

typedef struct MuAkFighter {
    const char* name; /* "Wolf" */
    const char* file; /* the fighter file MxDt names, "PlWf.dat": the slot is found by it */

    /* The m-ex ftFunction exports, same order and meaning (MexTK/ftFunction.txt). NULL = default.
     * Several MexTK names do not say what the slot is, and some slots are not (HSD_GObj*) events:
     * Melee Unlocked's sourceport/game/akaneia/INTEGRATION.md maps each one to its decomp table,
     * call site and real signature. Store a function of the real signature, cast to MuAkEvent. */
    MuAkEvent onload;
    MuAkEvent ondeath;
    MuAkEvent onunknown;
    MuAkEvent specialn, specialairn;
    MuAkEvent specials, specialairs;
    MuAkEvent specialhi, specialairhi;
    MuAkEvent speciallw, specialairlw;
    MuAkEvent onabsorb;
    MuAkEvent onitempickup;
    MuAkEvent onmakeiteminvisible, onmakeitemvisible;
    MuAkEvent onitemdrop, onitemcatch;
    MuAkEvent onunknownitemrelated;
    MuAkEvent onunknowncharactermodelflags1, onunknowncharactermodelflags2;
    MuAkEvent onhit;
    MuAkEvent onunknowneyetexturerelated;
    MuAkEvent onframe;
    MuAkEvent onactionstatechange;
    MuAkEvent onrespawn;
    MuAkEvent onmodelrender, onshadowrender;
    MuAkEvent onunknownmultijump;
    MuAkEvent onactionstatechangewhileeyetextureischanged;
    MuAkEvent ontwoentrytable;
    MuAkEvent enterfloat, enterdoublejump, entertether;
    MuAkEvent onlanding;
    MuAkEvent onsmashf, onsmashhi, onsmashlw;

    /* move_logic: the fighter's own action states, numbered from ftCo_MS_Count (341) as in m-ex.
     * Each entry is a decomp MotionState (anim id, flags, move id, the four callbacks). */
    const MotionState* move_logic;
    int move_logic_count;

    /* ---- added by the integration layer (mu_ak_fighters.c); zero is always a valid value ---- */
    unsigned int flags; /* MU_AK_READY once the fighter is complete enough to be played */
    /* The fighter's articles (projectiles and items it creates), in the order of its m-ex item
     * lookup (MxDt MEXItemLookup): entry i is the m-ex itFunction table of article i, which has the
     * decomp's ItemLogicTable fields in the same order. The game's item kind for article i is
     * mu_ak_item_kind(fp->kind, i). */
    const ItemLogicTable* articles;
    int article_count;
    /* The same list as pointers, for a fighter that keeps one table per article and has
     * articles with no code (a NULL entry). Used instead of `articles` when set. */
    ItemLogicTable* const* article_tables;
    /* m-ex ftFunction slot 45, GetTrailData (ACE: Daisy, Zero, Lucina). Kept as
     * MU_AK_HOOK_TRAILDATA, read by the sword trail (ft/ftafterimage.c). */
    MuAkEvent gettraildata;
    /* m-ex ftFunction slots 41 to 44 (OnIntroL, OnIntroR, OnAppeal, OnCatch), which m-ex calls at
     * the end of the 1P mode splash poses (ft/ft_0BF0.c), the taunt (ftCo_AppealS.c ftCo_800DEBD0)
     * and the grab (ftCo_Catch.c ftCo_800D8C54). MU_AK_HOOK_INTRO_L to MU_AK_HOOK_CATCH. */
    MuAkEvent onintrol, onintror, onappeal, oncatch;
    /* The ability Kirby copies from this fighter (common/mu_ak_kirby.h): the m-ex kbFunction
     * exports of its hat file, rewritten. NULL until written: Kirby then keeps what he has. */
    const struct MuAkKirbyCopy* kirby;
} MuAkFighter;

#define MU_AK_READY 0x1u
/* The retail color reset would scale unrelated fields in this fighter's attributes. */
#define MU_AK_RELOAD_OWN_ATTRS 0x2u
/* The disc gives this fighter no Kirby hat file and no Kirby functions, so the console's Kirby
 * gets a bare inhale from him. Kirby copies the retail fighter he is built on instead
 * (mu_ak_base_kind; common/mu_ak_kirby.c mu_ak_kirby_stand_in). */
#define MU_AK_KIRBY_FROM_BASE 0x4u

/* One per fighter file: desktop-melee/game/akaneia/<fighter>/<fighter>.c for Akaneia's seven,
 * desktop-melee/game/ace/<fighter>/<fighter>.c for the ones ACE adds. A descriptor is written
 *
 *     const MuAkFighter mu_ak_<fighter> = {
 *
 * at the start of a line: the build lists every such line of akaneia and ace sources in the
 * registry (desktop-melee/desktop-melee.cmake, mu_ak_registry.inc), so a new fighter folder needs
 * no edit of a shared file. Two disc files with the same code get two descriptors with the same
 * callbacks (Wolf: PlWf.dat and ACE's PlWfU.dat, akaneia/wolf/wolf.c). A fighter MxDt names that
 * has no descriptor stays locked: never created, never pickable. */

/* ---- the integration layer's services to fighter code (mu_ak_fighters.c) ---- */
/* The registered fighter behind a native fighter kind (MU_AK_KIND(kind)), NULL for any other. */
const MuAkFighter* mu_ak_fighter(int kind);
/* The size of a native fighter kind's file on the player's disc, 0 when unknown. A fighter whose
 * code differs between two releases of the same disc (ACE 2.0.0 and 2.0.1) tells them apart by it.
 */
unsigned int mu_ak_file_size(int kind);
/* The m-ex internal id of a native fighter kind (retail kinds are their own ids), -1 when none. */
int mu_ak_mex_internal(int kind);
/* The playable retail kind an added fighter is built on, by its MxDt defaults; -1 when none. */
int mu_ak_base_kind(int kind);
/* The native kind of an m-ex internal id, -1 when out of range. */
int mu_ak_kind_from_mex(int mex_internal);
/* Native character kinds of the added fighters and the disc's external ids (creation layer). */
int mu_ak_ckind_from_mex(int ext);
int mu_ak_ckind_locked_from_mex(int ext);
int mu_ak_mex_external(int ckind);
int mu_ak_ckind_from_kind(int kind);
/* An added character kind the match may be started with: ready, with all its files found. */
int mu_ak_ckind_selectable(int ckind);
/* The selectable added character kind whose fighter file is `file`, -1 when none. */
int mu_ak_ckind_of_file(const char* file);
/* Item_80267978: the article data and logic table of an added fighter's item kind. */
int mu_ak_article(int item_kind, void** article, void** logic);
/* The event the console's inlined color reset in ftCo_800C0200 calls for a fighter kind. */
HSD_GObjEvent mu_ak_colanim_reset_inline_event(int kind);
/* The game's item kind for the fighter's article `local`, -1 when it has none. */
int mu_ak_item_kind(int kind, int local);
/* The article data (from the fighter's own file) for one of its item kinds. Done from the fighter's
 * onload, as retail fighters call it_8026B3F8, which also accepts these kinds. */
void mu_ak_article_set(int item_kind, Article* article);

/* The m-ex runtime services fighter code calls (common/mu_ak_services.c). */
/* The fighter's article `index` (m-ex MEX_GetItemArticle): kept for mu_ak_article_kind. */
void mu_ak_register_article(FighterKind kind, void* article, int index);
/* The game's item kind of the fighter's article `index` (m-ex MEX_GetItemKind). */
ItemKind mu_ak_article_kind(HSD_GObj* fighter_gobj, int index);
/* The loaded costume archive of an added fighter's costume, NULL when not loaded. */
HSD_Archive* mu_ak_costume_archive(FighterKind kind, int costume);
/* A symbol of the fighter's loaded costume archive, NULL when absent. */
void* mu_ak_costume_symbol(Fighter* fp, const char* symbol);
/* An added character's name from the disc's m-ex data, NULL when it has none. */
const char* mu_ak_fighter_name(int ckind);
/* Fills or clears the service tables some fighters keep (Sonic's mu_ak_sonic_hooks), at each view
 * change. */
void mu_ak_services_apply(int mod_view);

#endif
