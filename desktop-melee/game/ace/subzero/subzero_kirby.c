/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Ported from Melee Unlocked (sourceport/game/ace/subzero/subzero_kirby.c, commit
 * 6bd5b51516051761228e386d79a7589cb346fd0a), Copyright (C) 2026 Hero88go and the Melee Unlocked
 * contributors, GPL-3.0-or-later. Adaptations: NOTES.md (this folder). */
/* ACE 2.0.1's Sub-Zero: the ability Kirby copies (m-ex "kbFunction" and "itFunction" of
 * PlKbCpSz.dat).
 *
 * The hat file exports six kbFunction slots: 0 and 1 (the hat on and off, the same instructions
 * as Chun-Li's hat, ace/chunli/chunli_kirby.c), 2 and 3 (the neutral special on the ground and
 * in the air), 5 (InitCopyItems) and 6 (the two states). Its one article is Chun-Li's neutral
 * shot byte for byte (her table, itCn_Shot_Logic) and its spawn (+0488) is her fighter's
 * (PlCn.dat +3258: the creator is Item_80268B18, where her hat's own is Item_8026862C).
 *
 * The ability is Sub-Zero's neutral special: on the script's flag, the shot from the bone of
 * Kirby's part 31, under Sub-Zero's item kind for article 0, with the hat's own article data
 * (hat +0C: 1.5 frames at -0.1745, where his is 50 frames at 2.65).
 *
 * InitCopyItems (+020C) hands the hat's article to the item code under Sub-Zero's article 0
 * kind, in the place of the one his load gave it, for the rest of the match: on the console a
 * Sub-Zero whose Kirby has copied him fires the hat's shot from then on. Here the hat's data
 * stands in that kind only while Kirby's shot is created (ftKbSz_SpawnShot), so Kirby fires the
 * hat's shot and Sub-Zero always his own, in either order (NOTES.md, Adaptations).
 *
 * Offsets in the comments (+0260) are offsets into the kbFunction block of PlKbCpSz.dat. */
#include "subzero.h"

#include "../../akaneia/common/mu_ak_kirby.h"
#include "../chunli/chunli.h"

#include <melee/ft/ft_081B.h>
#include <melee/ft/ft_084E.h>
#include <melee/ft/ft_0892.h>
#include <melee/ft/ftanim.h>
#include <melee/ft/ftcamera.h>
#include <melee/ft/ftcommon.h>
#include <melee/ft/inlines.h>
#include <melee/ft/kinds/ftCommon/ftCo_Fall.h>
#include <melee/ft/kinds/ftKirby/ftkirby.h>
#include <melee/ft/types.h>
#include <melee/lb/lb_00B0.h>

/* The part of Kirby whose bone the shot starts from (+02A4: lwz r3, 0x1F0(r10), fp->parts +
 * 31 * 0x10 on the console) and the article asked for (+02B0: li r4, 0). */
#define FTKBSZ_SHOT_PART 31
#define FTKBSZ_ARTICLE 0

/* The shot under `kind` with the hat's article (+020C: hat +0C) as its data. The item takes its
 * article pointer when it is created (Item_80267978), so Sub-Zero's data goes back into the kind
 * right after. With no hat data or no data in the kind, the shot is made with what the kind
 * holds. */
static void ftKbSz_SpawnShot(HSD_GObj* gobj, Vec3* pos, ItemKind kind, float facing_dir) {
    Fighter* fp = GET_FIGHTER(gobj);
    KirbyHatStruct* hat = mu_ak_kirby_hat(fp->u.kb.hat.kind);
    Article* hat_article = hat != NULL ? DP(Article, hat->hat_dynamics[0]) : NULL;
    void* own_article;
    void* logic;

    if (hat_article == NULL || !mu_ak_article((int)kind, &own_article, &logic)) {
        itCn_Shot_Spawn(gobj, pos, kind, facing_dir);
        return;
    }
    mu_ak_article_set((int)kind, hat_article);
    itCn_Shot_Spawn(gobj, pos, kind, facing_dir);
    mu_ak_article_set((int)kind, (Article*)own_article);
}

/* +0260, the accessory callback of the two states: once the script raises the first throw flag,
 * clear it and fire the shot from the bone of part 31, facing Kirby's way. With no item kind
 * (no Sub-Zero data), nothing is fired. */
static void ftKbSz_OnAccessory4(HSD_GObj* gobj) {
    Fighter* fp = GET_FIGHTER(gobj);
    ItemKind kind;
    Vec3 pos;

    if (!fp->x2210.x0.throw_flags_b0) {
        return;
    }
    fp->x2210.x0.throw_flags_b0 = false;
    lb_8000B1CC(fp->parts[FTKBSZ_SHOT_PART].joint, NULL, &pos);
    kind = mu_ak_article_kind(gobj, FTKBSZ_ARTICLE);
    if ((int)kind < 0) {
        return;
    }
    ftKbSz_SpawnShot(gobj, &pos, kind, fp->facing_dir);
}

/* +011C, [SpecialN]: the flag cleared, state 0 from frame 0, its script, the callback. */
static void ftKbSz_SpecialN_Enter(HSD_GObj* gobj) {
    Fighter* fp = GET_FIGHTER(gobj);

    fp->x2210.x0.throw_flags_b0 = false;
    mu_ak_kirby_state_change(gobj, 0, 0, 0.0f, 1.0f, 0.0f);
    ftAnim_8006EBA4(gobj);
    fp->accessory4_cb = ftKbSz_OnAccessory4;
}

/* +0194, [SpecialAirN]: the same with state 1. */
static void ftKbSz_SpecialAirN_Enter(HSD_GObj* gobj) {
    Fighter* fp = GET_FIGHTER(gobj);

    fp->x2210.x0.throw_flags_b0 = false;
    mu_ak_kirby_state_change(gobj, 1, 0, 0.0f, 1.0f, 0.0f);
    ftAnim_8006EBA4(gobj);
    fp->accessory4_cb = ftKbSz_OnAccessory4;
}

/* +0338, the collision callback of state 0: off the ground, airborne and state 1 from the same
 * frame. The accessory callback is not set again. */
static void ftKbSz_SpecialN_Coll(HSD_GObj* gobj) {
    Fighter* fp;

    if (ft_80082708(gobj)) {
        return;
    }
    fp = GET_FIGHTER(gobj);
    ftCommon_8007D5D4(fp);
    mu_ak_kirby_state_change(gobj, 1, 0, fp->cur_anim_frame, 1.0f, 0.0f);
}

/* +0408, the collision callback of state 1: landed, grounded and state 0 from the same frame.
 * The accessory callback is not set again (Chun-Li's hat sets hers before frame 15). */
static void ftKbSz_SpecialAirN_Coll(HSD_GObj* gobj) {
    Fighter* fp;

    if (!ft_80081D0C(gobj)) {
        return;
    }
    fp = GET_FIGHTER(gobj);
    ftCommon_8007D7FC(fp);
    mu_ak_kirby_state_change(gobj, 0, 0, fp->cur_anim_frame, 1.0f, 0.0f);
}

/* +0218, [move_logic]: two rows, every word the file's. The interrupt words are zero; the
 * animation callbacks +02E8 and +03B8 are Chun-Li's +17F4 and +18C4 (wait or fall at the end);
 * the physics callbacks +0334 and +0404 are jumps to the retail ft_80084F3C and ft_80084DB0. */
static const MotionState ftKbSz_States[] = {
    {0, 0x00340211, 0x12000000, ftCn_SpecialN_Anim, NULL, ft_80084F3C, ftKbSz_SpecialN_Coll,
        ftCamera_UpdateCameraBox},
    {1, 0x00340611, 0x12000000, ftCn_SpecialAirN_Anim, NULL, ft_80084DB0, ftKbSz_SpecialAirN_Coll,
        ftCamera_UpdateCameraBox},
};

/* No init_items: InitCopyItems' registration is ftKbSz_SpawnShot's swap (see the top). */
const MuAkKirbyCopy ftKbSz_Copy = {
    .on_swallow = mu_ak_kirby_attach_hat, /* +0000 */
    .on_lose = ftKb_SpecialN_800EFAF0,    /* +00C0 */
    .special_n = ftKbSz_SpecialN_Enter,
    .special_air_n = ftKbSz_SpecialAirN_Enter,
    .move_logic = ftKbSz_States,
    .move_logic_count = 2,
};
