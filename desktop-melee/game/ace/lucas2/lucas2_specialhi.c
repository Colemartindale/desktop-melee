/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Ported from Melee Unlocked (sourceport/game/ace/lucas2/lucas2_specialhi.c, commit
 * 6bd5b51516051761228e386d79a7589cb346fd0a), Copyright (C) 2026 Hero88go and the Melee Unlocked
 * contributors, GPL-3.0-or-later. Adaptations: NOTES.md (this folder). */
/* PlLc2.dat native C. Ness layouts, local callbacks. */
#include "lucas2_specialhi.h"

#include <Runtime/platform.h>

#include <melee/ft/forward.h>
#include <melee/mp/forward.h>

#include <math.h>
#include <placeholder.h>

#include "lucas2.h"
#include <melee/ft/kinds/ftNess/ftnessspecialhi.h>
#include <melee/ft/kinds/ftNess/types.h>
#include <dolphin/mtx.h>
#include <melee/ef/eflib.h>
#include <melee/ef/efsync.h>
#include <melee/ft/fighter.h>
#include <melee/ft/ft_081B.h>
#include <melee/ft/ft_084E.h>
#include <melee/ft/ft_0892.h>
#include <melee/ft/ftanim.h>
#include <melee/ft/ftcliffcommon.h>
#include <melee/ft/ftcommon.h>
#include <melee/ft/ftparts.h>
#include <melee/ft/inlines.h>
#include <melee/ft/kinds/ftCommon/ftCo_DownBound.h>
#include <melee/ft/kinds/ftCommon/ftCo_Fall.h>
#include <melee/ft/kinds/ftCommon/ftCo_FallSpecial.h>
#include <melee/ft/kinds/ftCommon/inlines.h>
#include <melee/ft/types.h>
#include <melee/it/kinds/itnesspkthunderball.h>
#include <melee/lb/lb_00B0.h>
#include <melee/lb/lbvector.h>

#define FTNESS_JIBAKU_COLL_FLAG                                                                    \
    Ft_MF_KeepGfx | Ft_MF_SkipHit | Ft_MF_SkipMatAnim | Ft_MF_SkipColAnim | Ft_MF_UpdateCmd |      \
        Ft_MF_SkipItemVis | Ft_MF_Unk19 | Ft_MF_SkipModelPartVis | Ft_MF_SkipModelFlags |          \
        Ft_MF_Unk27

static inline void startGFX(HSD_GObj* gobj, int id) {
    Fighter* fp = gobj->user_data;
    ftNs_SpecialHiStopGFX(gobj);
    efSync_Spawn(id, gobj, fp->parts[FtPart_HipN].joint);
    fp->u.ns.pkthunder_gfx = true;
}

static void ftLc2_SpecialAirHi_CollisionModVel(HSD_GObj* gobj, CollData* coll_data) {
    Vec3 sp14;
    Fighter* fp;
    float phi_f1;
    float phi_f3;

    fp = GET_FIGHTER(gobj);
    while (fp->mv.ns.specialhi.aerialVel < 0.0f) {
        fp->mv.ns.specialhi.aerialVel += M_TAU;
    }
    while (fp->mv.ns.specialhi.aerialVel > M_TAU) {
        fp->mv.ns.specialhi.aerialVel -= M_TAU;
    }
    if (coll_data->env_flags & Collide_LeftWallMask) {
        phi_f1 = atan2f(coll_data->left_facing_wall.normal.y, coll_data->left_facing_wall.normal.x);
        while (phi_f1 < 0.0f) {
            phi_f1 += M_TAU;
        }

        while (phi_f1 > M_TAU) {
            phi_f1 -= M_TAU;
        }
        phi_f3 = M_PI + fp->mv.ns.specialhi.aerialVel;

        while (phi_f3 < 0.0f) {
            phi_f3 += M_TAU;
        }

        while (phi_f3 > M_TAU) {
            phi_f3 -= M_TAU;
        }
        if ((phi_f3 - phi_f1) < 0.0f) {
            phi_f1 += M_PI / 2;
        } else {
            phi_f1 -= M_PI / 2;
        }
    }
    if (coll_data->env_flags & Collide_RightWallMask) {
        phi_f1 =
            atan2f(coll_data->right_facing_wall.normal.y, coll_data->right_facing_wall.normal.x);
        phi_f3 = M_PI + phi_f1;

        while (phi_f3 < 0.0f) {
            phi_f3 += M_TAU;
        }

        while (phi_f3 > M_TAU) {
            phi_f3 -= M_TAU;
        }
        if ((fp->mv.ns.specialhi.aerialVel - phi_f3) < 0.0f) {
            phi_f1 += M_PI / 2;
        } else {
            phi_f1 -= M_PI / 2;
        }
    }
    sp14.y = 0.0f;
    sp14.x = 0.0f;
    sp14.z = 1.0f;
    lbVector_RotateAboutUnitAxis(&fp->self_vel, &sp14, phi_f1 - fp->mv.ns.specialhi.aerialVel);
    fp->mv.ns.specialhi.aerialVel = atan2f(fp->self_vel.y, fp->self_vel.x);
}

/* TDX stores integer bits in these two float fields. */
static void thunder_start(Fighter* fp) {
    fp->mv.ns.specialhi.aerialVel = ftLc2_FloatBits(fp->facing_dir == 1.0f ? 0 : 3);
    fp->mv.ns.specialhi.facingDir = ftLc2_FloatBits(1);
}

void ftLc2_SpecialHiStart_Enter(HSD_GObj* gobj) {
    ftNs_SpecialHiStart_Enter(gobj);
    thunder_start(GET_FIGHTER(gobj));
}

void ftLc2_SpecialAirHiStart_Enter(HSD_GObj* gobj) {
    ftNs_SpecialAirHiStart_Enter(gobj);
    thunder_start(GET_FIGHTER(gobj));
}

static void thunder_hold(HSD_GObj* gobj, FtMotionId state) {
    Fighter* fp = GET_FIGHTER(gobj);
    if (ftAnim_IsFramesRemaining(gobj))
        return;
    Fighter_ChangeMotionState(gobj, state, 0, 0.0f, 1.0f, 0.0f, NULL);
    if (fp->u.ns.pkthunder_gobj == NULL) {
        Vec3 pos;
        lb_8000B1CC(fp->parts[FtPart_L2ndNa].joint, NULL, &pos);
        pos.z = 0.0f;
        fp->u.ns.pkthunder_gobj = ftLc2_Thunder_Spawn(gobj, &pos, fp->facing_dir);
        if (fp->u.ns.pkthunder_gobj != NULL)
            Fighter_SetDamageCallback(gobj, ftNs_Init_OnDamage);
    }
    fp->x1968_jumpsUsed = fp->co_attrs.max_jumps;
    startGFX(gobj, 5000);
}

void ftLc2_SpecialHiStart_Anim(HSD_GObj* gobj) {
    thunder_hold(gobj, ftNs_MS_SpecialHiHold);
}

void ftLc2_SpecialAirHiStart_Anim(HSD_GObj* gobj) {
    thunder_hold(gobj, ftNs_MS_SpecialAirHiHold);
}

void ftLc2_SpecialHi_Anim(HSD_GObj* gobj) {
    Fighter* fp = GET_FIGHTER(gobj);

    fp->mv.ns.specialhi.jibakuGFX += 1;
    if (fp->mv.ns.specialhi.jibakuGFX == 1) {
        startGFX(gobj, 5001);
    }
    if (!ftAnim_IsFramesRemaining(gobj)) {
        Fighter_ChangeMotionState(gobj, ftNs_MS_SpecialHiEnd, 0, 0.0f, 1.0f, 0.0f, NULL);
        ftNs_SpecialHiStopGFX(gobj);
    }
}

void ftLc2_SpecialAirHiHold_Anim(HSD_GObj* gobj) {
    Fighter* fp = GET_FIGHTER(gobj);
    int timer;

    timer = fp->mv.ns.specialhi.thunderTimerLoop1;
    if (timer > 0) {
        fp->mv.ns.specialhi.thunderTimerLoop1 = timer - 1;
    }
    if (fp->u.ns.pkthunder_gobj == NULL) {
        timer = fp->mv.ns.specialhi.thunderTimerLoop2;
        if (timer > 0) {
            fp->mv.ns.specialhi.thunderTimerLoop2 = timer - 1;
        }
    }

    if (fp->u.ns.pkthunder_gobj == NULL) {
        if (fp->mv.ns.specialhi.thunderTimerLoop1 <= 0 &&
            fp->mv.ns.specialhi.thunderTimerLoop2 <= 0)
        {
            Fighter_ChangeMotionState(gobj, ftNs_MS_SpecialAirHiEnd, 0, 0.0f, 1.0f, 0.0f, NULL);
            ftNs_SpecialHiStopGFX(gobj);
        }
    } else if (it_802AB568(fp->u.ns.pkthunder_gobj) == gobj) {
        if (ftNs_SpecialHi_ItemPKThunder_CheckNessCollide(gobj) == true) {
            ftNs_SpecialAirHi_Enter(gobj);
        }
    } else {
        fp->u.ns.pkthunder_gobj = NULL;
        Fighter_ChangeMotionState(gobj, ftNs_MS_SpecialAirHiEnd, 0, 0.0f, 1.0f, 0.0f, NULL);
        ftNs_SpecialHiStopGFX(gobj);
    }
}

void ftLc2_SpecialAirHiEnd_Anim(HSD_GObj* gobj) {
    Fighter* fp = gobj->user_data;
    ftNessAttributes* ness_attr = fp->dat_attrs;

    if (!ftAnim_IsFramesRemaining(gobj)) {
        fp->x1968_jumpsUsed = fp->co_attrs.max_jumps;
        ftCommon_8007D60C(fp);

        if (ness_attr->x70_PK_THUNDER_2_LANDING_LAG == 0) {
            ftCo_Fall_Enter(gobj);
            return;
        }

        /* +288C: the file loads no f3 (the blend), so the console passes what the frame's
         * animation update last loaded there: FObjUpdateAnim's spline p0 (8036AFD0) of part 46's
         * translation Z track, still open when this 30 frame animation (315) ends, -13993/8192.
         * The same for every entry frame. A negative blend applies the fall pose at once. */
        ftCo_800969D8(gobj, 1, 0, 1, 1, ness_attr->x70_PK_THUNDER_2_LANDING_LAG, -1.7081298828125f);
    }
}

void ftLc2_SpecialAirHi_Anim(HSD_GObj* gobj) {
    Fighter* fp1 = gobj->user_data;
    ftNessAttributes* ness_attr = fp1->dat_attrs;

    fp1->mv.ns.specialhi.jibakuGFX = fp1->mv.ns.specialhi.jibakuGFX + 1;
    if (fp1->mv.ns.specialhi.jibakuGFX == 1) {
        startGFX(gobj, 5001);
    }

    if (!ftAnim_IsFramesRemaining(gobj)) {
        s32 fall_bits;
        memcpy(&fall_bits, &fp1->mv.ns.specialhi.fallAccel, sizeof fall_bits);
        float temp_f1 = (float)fall_bits; /* +29F0: lwz, not lfs */
        float phi_f1 = temp_f1;

        if (temp_f1 < 0) {
            phi_f1 = -temp_f1;
        }

        fp1->self_vel.y = (-phi_f1);
        ftCommon_8007D60C(fp1);

        if (ness_attr->x70_PK_THUNDER_2_LANDING_LAG == 0) {
            ftCo_Fall_Enter(gobj);
            return;
        }

        /* +2A80: the file loads no f3 (the blend). Every track of animation 316 is on its last,
         * zero-wait key here, so nothing in this fighter's own frame writes f3: the console
         * passes what an earlier object's update left there, which no local value reproduces.
         * Ness's attribute, the value the retail code passes, stands in. */
        ftCo_800969D8(gobj, 1, 0, 1, 1, ness_attr->x70_PK_THUNDER_2_LANDING_LAG,
            ness_attr->x6C_PK_THUNDER_2_FREEFALL_ANIM_BLEND);
    }
}

/* +222C: preserve the mod's integer write to the saved velocity word. */
void ftLc2_SpecialHi_Phys(HSD_GObj* gobj) {
    Fighter* fp = GET_FIGHTER(gobj);
    ftNessAttributes* attr = fp->dat_attrs;
    float candidate =
        __builtin_fmaf(attr->x5C_PK_THUNDER_2_DECELERATION_RATE, fp->facing_dir, -fp->gr_vel);
    s32 saved_x;
    if ((fp->facing_dir == 1.0f && !(candidate >= -0.0001f)) ||
        (fp->facing_dir != 1.0f && !(candidate <= 0.0001f)))
    {
        fp->gr_vel = -candidate;
    }
    saved_x = (s32)fp->self_vel.x;
    memcpy(&fp->mv.ns.specialhi.unkVector1.x, &saved_x, sizeof saved_x);
    ftCommon_SetSelfMovementFromGroundedMovement(gobj);
    ftPartSetRotX(fp, 0,
        __builtin_fmaf(
            fp->facing_dir, atan2f(fp->self_vel.x, fp->self_vel.y), -1.5707963705062866f));
}

static inline void scaleXY(Vec3* v, float s) {
    v->x *= s;
    v->y *= s;
}

static inline Fighter* rebound(HSD_GObj* gobj, Vec3* normal) {
    Fighter* fp = gobj->user_data;
    float x;
    float y;
    float yy;
    float dir;
    float max;

    lbVector_Mirror(&fp->self_vel, normal);
    scaleXY(&fp->self_vel, 0.5f);
    x = fp->self_vel.x;
    y = fp->self_vel.y;
    yy = y * y;
    lbVector_sqrtf_accurate(__builtin_fmaf(x, x, yy));
    max = fp->co_attrs.air_drift_max;
    ftCommon_ClampSelfVelX(fp, max);
    if (fp->self_vel.x >= 0.0f) {
        dir = 1.0f;
    } else {
        dir = -1.0f;
    }
    fp->facing_dir = dir;
    ftNs_SpecialHiStopGFX(gobj);
    Fighter_ChangeMotionState(
        gobj, ftNs_MS_SpecialAirHiRebound, Ft_MF_KeepGfx, 0.0f, 1.0f, 0.0f, NULL);
    ftAnim_8006EBA4(gobj);
    return fp;
}

void ftLc2_SpecialAirHi_Coll(HSD_GObj* gobj) {
    Fighter* fp = gobj->user_data;
    ftNessAttributes* ness_attr = fp->dat_attrs;

    s32 ledge_dir;
    s32 env_flags;

    if (1.0f == fp->facing_dir) {
        ledge_dir = 1;
    } else {
        ledge_dir = -1;
    }
    if (ft_CheckGroundAndLedge(gobj, ledge_dir) != false) {
        if (lbVector_Angle(&fp->coll_data.floor.normal, &fp->self_vel) >
            (0.01745329238474369f * (90.0f + ness_attr->x64_PK_THUNDER_2_WALLHUG_ANGLE)))
        {
            fp->self_vel.z = 0.0f;
            fp->self_vel.y = 0.0f;
            fp->self_vel.x = 0.0f;
            ftNs_SpecialHiStopGFX(gobj);
            ftPartSetRotX(fp, 0, 0);
            ftCo_80097D40(gobj);
            return;
        }

        ftCommon_AirToGroundStateChange(gobj, fp, ftNs_MS_SpecialHi, FTNESS_JIBAKU_COLL_FLAG);
        return;
    }

    if (ftCliffCommon_80081298(gobj)) {
        ftCliffCommon_80081370(gobj);
        return;
    }

    env_flags = fp->coll_data.env_flags;
    if (env_flags & Collide_CeilingMask) {
        if (lbVector_Angle(&fp->coll_data.ceiling.normal, &fp->self_vel) >
            (0.01745329238474369f * (90.0f + ness_attr->x64_PK_THUNDER_2_WALLHUG_ANGLE)))
        {
            Vec3 rot = {0};
            Fighter* fp1 = rebound(gobj, &fp->coll_data.ceiling.normal);
            rot.x = atan2f(-fp->coll_data.ceiling.normal.x, fp->coll_data.ceiling.normal.y);
            efSync_Spawn(1030, gobj, &fp1->cur_pos, &rot);
        }
    } else {
        if (env_flags & Collide_LeftWallMask) {
            if (lbVector_Angle(&fp->coll_data.left_facing_wall.normal, &fp->self_vel) >
                (0.01745329238474369f * (90.0f + ness_attr->x64_PK_THUNDER_2_WALLHUG_ANGLE)))
            {
                Vec3 rot = {0};
                Fighter* fp1 = rebound(gobj, &fp->coll_data.left_facing_wall.normal);
                rot.x = atan2f(-fp->coll_data.left_facing_wall.normal.x,
                    fp->coll_data.left_facing_wall.normal.y);
                efSync_Spawn(1030, gobj, &fp1->cur_pos, &rot);
                return;
            }
            ftLc2_SpecialAirHi_CollisionModVel(gobj, &fp->coll_data);
            return;
        }
        if (env_flags & Collide_RightWallMask) {
            if (lbVector_Angle(&fp->coll_data.right_facing_wall.normal, &fp->self_vel) >
                (0.01745329238474369f * (90.0f + ness_attr->x64_PK_THUNDER_2_WALLHUG_ANGLE)))
            {
                Vec3 rot = {0};
                Fighter* fp1 = rebound(gobj, &fp->coll_data.right_facing_wall.normal);
                rot.x = atan2f(-fp->coll_data.right_facing_wall.normal.x,
                    fp->coll_data.right_facing_wall.normal.y);
                efSync_Spawn(1030, gobj, &fp1->cur_pos, &rot);
                return;
            }
            ftLc2_SpecialAirHi_CollisionModVel(gobj, &fp->coll_data);
        }
    }
}
