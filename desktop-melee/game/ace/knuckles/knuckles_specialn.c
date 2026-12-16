/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Ported from Melee Unlocked (sourceport/game/ace/knuckles/knuckles_specialn.c, commit
 * 6bd5b51516051761228e386d79a7589cb346fd0a), Copyright (C) 2026 Hero88go and the Melee Unlocked
 * contributors, GPL-3.0-or-later. Adaptations: NOTES.md (this folder). */
/* ACE's Knuckles: neutral special, the homing attack.
 *
 * PlKx charges for 20 frames. Its zero search range gives the miss dive. */
#include "knuckles.h"

#include <math.h>

#include <melee/ft/fighter.h>
#include <melee/ft/ft_081B.h>
#include <melee/ft/ft_0892.h>
#include <melee/ft/ftanim.h>
#include <melee/ft/ftcliffcommon.h>
#include <melee/ft/ftcommon.h>
#include <melee/ft/inlines.h>
#include <melee/ft/types.h>
#include <melee/mp/forward.h>
#include <sysdolphin/baselib/gobj.h>

static void ftKx_SpecialN_SearchTarget_EnterAttack(HSD_GObj* gobj);
static void ftKx_SpecialNAttackMiss_Enter(HSD_GObj* gobj);
static void ftKx_SpecialNAttack_Enter(HSD_GObj* gobj, float target_x, float target_y);
static void ftKx_SpecialNCancel_Enter(HSD_GObj* gobj);
static void ftKx_SpecialNRebound_Enter(HSD_GObj* gobj, u32 env_flags);
static void ftKx_SpecialNRebound_OnEnter(HSD_GObj* gobj);
static void ftKx_SpecialNHit_Enter(HSD_GObj* gobj);

void ftKx_SpecialNCharge_Anim(HSD_GObj* gobj) {
    Fighter* fp = GET_FIGHTER(gobj);
    ftSonic_DatAttrs* da = ftSn_DA(fp);
    ftSonic_SpecialNVars* mv = &ftSn_MV(fp)->specialn;

    if (mv->charge_frames >= da->specialn_max_charge_frames ||
        (mv->charge_frames >= da->specialn_min_charge_frames &&
            (fp->input.pressed_buttons & HSD_PAD_B)))
    {
        ftKx_SpecialN_SearchTarget_EnterAttack(gobj);
        return;
    }
    mv->charge_frames++;
}

void ftKx_SpecialNCharge_IASA(HSD_GObj* gobj) {}

void ftKx_SpecialNCharge_Phys(HSD_GObj* gobj) {}

void ftKx_SpecialNCharge_Coll(HSD_GObj* gobj) {
    Fighter* fp = GET_FIGHTER(gobj);
    ftCollisionBox box = ftSn_CollBox(fp);

    ft_800824A0(gobj, &box);
    if (fp->coll_data.env_flags & Collide_CeilingMask) {
        fp->self_vel.y = 0.0F;
    }
}

/* SpecialN_SearchTarget_EnterAttack: dash at what the search found, or dive when it found
 * nothing. The control stick nudges the aim point. */
static void ftKx_SpecialN_SearchTarget_EnterAttack(HSD_GObj* gobj) {
    Fighter* fp = GET_FIGHTER(gobj);
    ftSonic_DatAttrs* da = ftSn_DA(fp);
    float target_x;
    float target_y;

    if (!ftSn_SpecialN_SearchTarget(gobj, da, &target_x, &target_y)) {
        ftKx_SpecialNAttackMiss_Enter(gobj);
        return;
    }

    ftKx_SpecialNAttack_Enter(gobj, da->specialn_aim_stick_x * fp->input.lstick[0].x + target_x,
        da->specialn_aim_stick_y * fp->input.lstick[0].y + target_y);
}

/* ---- AttackMiss ----------------------------------------------------------------------------- */

static void ftKx_SpecialNAttackMiss_Enter(HSD_GObj* gobj) {
    Fighter* fp = GET_FIGHTER(gobj);
    ftSonic_DatAttrs* da = ftSn_DA(fp);

    Fighter_ChangeMotionState(gobj, ftKx_MS_SpecialNAttackMiss, Ft_MF_None, 0.0F,
        da->specialn_attack_anim_rate, 0.0F, NULL);
    fp->self_vel.x = da->specialn_miss_speed * fp->facing_dir;
    fp->self_vel.y = -da->specialn_miss_speed;
    ftSn_MV(fp)->specialn.timer = da->specialn_attack_frames;
    fp->accessory4_cb = ftSn_GFXSpinAndTrail;
    fp->deal_dmg_cb = ftKx_SpecialNRebound_OnEnter;
}

void ftKx_SpecialNAttackMiss_Anim(HSD_GObj* gobj) {
    Fighter* fp = GET_FIGHTER(gobj);
    ftSonic_SpecialNVars* mv = &ftSn_MV(fp)->specialn;

    if (mv->timer > 0) {
        mv->timer--;
        return;
    }
    ftKx_SpecialNCancel_Enter(gobj);
}

void ftKx_SpecialNAttackMiss_IASA(HSD_GObj* gobj) {}

void ftKx_SpecialNAttackMiss_Phys(HSD_GObj* gobj) {}

/* Shared by AttackMiss and Attack: touching a wall, ceiling or floor rebounds; otherwise grab
 * a ledge if one is in reach. */
static void ftKx_SpecialNDash_Coll(HSD_GObj* gobj) {
    Fighter* fp = GET_FIGHTER(gobj);
    ftCollisionBox box = ftSn_CollBox(fp);
    u32 env;

    ft_800824A0(gobj, &box);
    env = fp->coll_data.env_flags;
    if (env & (Collide_WallMask | Collide_CeilingMask | Collide_FloorMask)) {
        ftKx_SpecialNRebound_Enter(gobj, env);
        return;
    }
    if (ftCliffCommon_80081298(gobj)) {
        ftCliffCommon_80081370(gobj);
    }
}

void ftKx_SpecialNAttackMiss_Coll(HSD_GObj* gobj) {
    ftKx_SpecialNDash_Coll(gobj);
}

/* ---- Attack --------------------------------------------------------------------------------- */

static void ftKx_SpecialNAttack_Enter(HSD_GObj* gobj, float target_x, float target_y) {
    Fighter* fp = GET_FIGHTER(gobj);
    ftSonic_DatAttrs* da = ftSn_DA(fp);
    ftSonic_SpecialNVars* mv = &ftSn_MV(fp)->specialn;
    float angle;

    mv->target.x = target_x;
    mv->target.y = target_y;
    mv->timer = da->specialn_attack_frames;
    angle = atan2f(target_y - fp->cur_pos.y, target_x - fp->cur_pos.x);
    mv->angle = angle;
    fp->self_vel.x = da->specialn_attack_speed * cosf(angle);
    fp->self_vel.y = da->specialn_attack_speed * sinf(mv->angle);

    Fighter_ChangeMotionState(
        gobj, ftKx_MS_SpecialNAttack, Ft_MF_None, 0.0F, da->specialn_attack_anim_rate, 0.0F, NULL);
    fp->accessory4_cb = ftSn_GFXSpinAndTrailVelocityDirection;
    fp->deal_dmg_cb = ftKx_SpecialNHit_Enter;
}

/* Keep the dash at full speed along its angle; stop when the time runs out or the target
 * point is within one frame's travel. (After the time runs out the distance test still runs
 * and can enter Cancel a second time, as shipped.) */
void ftKx_SpecialNAttack_Anim(HSD_GObj* gobj) {
    Fighter* fp = GET_FIGHTER(gobj);
    ftSonic_DatAttrs* da = ftSn_DA(fp);
    ftSonic_SpecialNVars* mv = &ftSn_MV(fp)->specialn;
    float dist2;

    fp->self_vel.x = da->specialn_attack_speed * cosf(mv->angle);
    fp->self_vel.y = da->specialn_attack_speed * sinf(mv->angle);

    if (mv->timer > 0) {
        mv->timer--;
    } else {
        ftKx_SpecialNCancel_Enter(gobj);
    }

    dist2 = ftSn_Vec3_DistSquared(&fp->cur_pos, &mv->target);
    if (!(dist2 <= da->specialn_attack_speed * da->specialn_attack_speed)) {
        return;
    }
    ftKx_SpecialNCancel_Enter(gobj);
}

void ftKx_SpecialNAttack_IASA(HSD_GObj* gobj) {}

void ftKx_SpecialNAttack_Phys(HSD_GObj* gobj) {}

void ftKx_SpecialNAttack_Coll(HSD_GObj* gobj) {
    ftKx_SpecialNDash_Coll(gobj);
}

/* ---- Cancel --------------------------------------------------------------------------------- */

static void ftKx_SpecialNCancel_Enter(HSD_GObj* gobj) {
    Fighter* fp = GET_FIGHTER(gobj);

    Fighter_ChangeMotionState(gobj, ftKx_MS_SpecialNCancel, Ft_MF_None, 0.0F, 1.0F, 0.0F, NULL);
    fp->self_vel.y = 0.0F;
    fp->cmd_vars[0] = 0;
}

/* ---- Rebound / Hit -------------------------------------------------------------------------- */

/* Keep PlKx's negated comparisons for unordered velocities. */
static void ftKx_SpecialN_ClampReboundVel(Fighter* fp, ftSonic_DatAttrs* da, float vel_y) {
    if (!(fp->self_vel.x <= da->specialn_rebound_max_vel_x)) {
        fp->self_vel.x = da->specialn_rebound_max_vel_x;
    }
    if (!(fp->self_vel.x >= -da->specialn_rebound_max_vel_x)) {
        fp->self_vel.x = -da->specialn_rebound_max_vel_x;
    }
    fp->self_vel.y =
        vel_y <= da->specialn_rebound_max_vel_y ? vel_y : da->specialn_rebound_max_vel_y;
    fp->cmd_vars[0] = 0;
}

/* SpecialNRebound_Enter: bounce back off whatever was touched. A wall or ceiling reverses and
 * damps x, a floor only damps it; y always flips. */
static void ftKx_SpecialNRebound_Enter(HSD_GObj* gobj, u32 env_flags) {
    Fighter* fp = GET_FIGHTER(gobj);
    ftSonic_DatAttrs* da = ftSn_DA(fp);

    Fighter_ChangeMotionState(gobj, ftKx_MS_SpecialNRebound, Ft_MF_None, 0.0F, 1.0F, 0.0F, NULL);
    if (env_flags & (Collide_WallMask | Collide_CeilingMask)) {
        fp->self_vel.x = fp->self_vel.x * -da->specialn_rebound_mul_x;
    } else if (env_flags & Collide_FloorMask) {
        fp->self_vel.x = fp->self_vel.x * da->specialn_rebound_mul_x;
    }
    ftKx_SpecialN_ClampReboundVel(fp, da, -fp->self_vel.y);
}

/* SpecialNRebound_OnEnter: the miss dive's deal_dmg_cb (it hit a shield or an opponent). */
static void ftKx_SpecialNRebound_OnEnter(HSD_GObj* gobj) {
    ftKx_SpecialNRebound_Enter(gobj, 0);
}

/* SpecialNHit_Enter: the homing dash's deal_dmg_cb. Pops up at least 2 units/frame. */
static void ftKx_SpecialNHit_Enter(HSD_GObj* gobj) {
    Fighter* fp = GET_FIGHTER(gobj);
    float vel_y;

    Fighter_ChangeMotionState(gobj, ftKx_MS_SpecialNHit, Ft_MF_None, 0.0F, 1.0F, 0.0F, NULL);
    vel_y = fp->self_vel.y;
    if (vel_y < 0.0F) {
        vel_y = -vel_y;
    }
    if (vel_y < 2.0F) {
        vel_y = 2.0F;
    }
    fp->self_vel.y = vel_y;
    ftKx_SpecialN_ClampReboundVel(fp, ftSn_DA(fp), vel_y);
}
