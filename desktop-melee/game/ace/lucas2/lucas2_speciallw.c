/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Ported from Melee Unlocked (sourceport/game/ace/lucas2/lucas2_speciallw.c, commit
 * 6bd5b51516051761228e386d79a7589cb346fd0a), Copyright (C) 2026 Hero88go and the Melee Unlocked
 * contributors, GPL-3.0-or-later. Adaptations: NOTES.md (this folder). */
/* PlLc2.dat native C. Ness layouts, local callbacks. */
#include "lucas2_speciallw.h"

#include <Runtime/platform.h>

#include <melee/ft/forward.h>

#include "lucas2.h"
#include <melee/ft/kinds/ftNess/types.h>
#include <dolphin/mtx.h>
#include <melee/ef/efasync.h>
#include <melee/ft/fighter.h>
#include <melee/ft/ft_081B.h>
#include <melee/ft/ft_084E.h>
#include <melee/ft/ft_0881.h>
#include <melee/ft/ftanim.h>
#include <melee/ft/ftcoll.h>
#include <melee/ft/ftcommon.h>
#include <melee/ft/ftparts.h>
#include <melee/ft/kinds/ftCommon/inlines.h>
#include <melee/ft/types.h>
#include <melee/pl/player.h>
#include <melee/pl/plbonuslib.h>

void ftLc2_SpecialLwStart_Enter(HSD_GObj* gobj) {
    ftNessAttributes* ness_attr;
    Fighter* temp_fp;

    temp_fp = GET_FIGHTER(gobj);
    ness_attr = temp_fp->dat_attrs;
    temp_fp->mv.ns.speciallw.releaseLag = (s32)ness_attr->x74_PSI_MAGNET_RELEASE_LAG;
    temp_fp->mv.ns.speciallw.isRelease = 0;
    temp_fp->mv.ns.speciallw.gravityDelay =
        (s32)ftLc2_FloatBits(ness_attr->x84_PSI_MAGNET_FRAMES_BEFORE_GRAVITY);
    temp_fp->mv.ns.speciallw.x10 = 0;
    Fighter_ChangeMotionState(gobj, ftNs_MS_SpecialLwStart, 0, 0, 1, 0, NULL);
    ftAnim_8006EBA4(gobj);
}

void ftLc2_SpecialAirLwStart_Enter(HSD_GObj* gobj) {
    Fighter* temp_fp;
    ftNessAttributes* ness_attr;

    temp_fp = GET_FIGHTER(gobj);
    ness_attr = temp_fp->dat_attrs;
    temp_fp->mv.ns.speciallw.releaseLag = (s32)ness_attr->x74_PSI_MAGNET_RELEASE_LAG;
    temp_fp->mv.ns.speciallw.isRelease = 0;
    temp_fp->mv.ns.speciallw.gravityDelay =
        (s32)ftLc2_FloatBits(ness_attr->x84_PSI_MAGNET_FRAMES_BEFORE_GRAVITY);
    temp_fp->mv.ns.speciallw.x10 = 0;
    temp_fp->self_vel.y = 0.0f;
    temp_fp->self_vel.x /= ness_attr->x88_PSI_MAGNET_MOMENTUM_PRESERVATION;
    Fighter_ChangeMotionState(gobj, ftNs_MS_SpecialAirLwStart, 0, 0.0f, 1.0f, 0.0f, NULL);
    ftAnim_8006EBA4(gobj);
}

void ftLc2_SpecialLwStart_Anim(HSD_GObj* gobj) {
    Fighter* fp;
    Fighter* fighter_data2;

    fighter_data2 = GET_FIGHTER(gobj);

    if (!(fighter_data2->input.held_buttons[0] & HSD_PAD_B)) {
        fighter_data2->mv.ns.speciallw.isRelease = 1;
    }

    if (!ftAnim_IsFramesRemaining(gobj)) {
        fp = GET_FIGHTER(gobj);

        if (!fp->x2219_b0) {
            efAsync_Spawn(gobj, &fp->x60C, 0U, 5002, fp->parts[0x17].joint);
            fp->x2219_b0 = true;
        }
        Fighter_SetEffectHitlagCallbacks(fp);
        fighter_data2->mv.ns.speciallw.x10 = 0;
        if ((s32)fighter_data2->ground_or_air == GA_Ground) {
            ftNs_SpecialLwHold_Enter(gobj);
            return;
        }
        ftNs_SpecialAirLwHold_Enter(gobj);
    }
}

void ftLc2_SpecialAirLwStart_Anim(HSD_GObj* gobj) {
    Fighter* fighter_data2;
    Fighter* fp;

    fighter_data2 = fp = GET_FIGHTER(gobj);

    if ((fighter_data2->input.held_buttons[0] & HSD_PAD_B) == false) {
        fighter_data2->mv.ns.speciallw.isRelease = 1;
    }

    if (!ftAnim_IsFramesRemaining(gobj)) {
        fp = GET_FIGHTER(gobj);

        if (!fp->x2219_b0) {
            efAsync_Spawn(gobj, &fp->x60C, 0U, 5002, fp->parts[0x17].joint);
            fp->x2219_b0 = true;
        }
        Fighter_SetEffectHitlagCallbacks(fp);
        fighter_data2->mv.ns.speciallw.x10 = 0;
        if ((s32)fighter_data2->ground_or_air == GA_Ground) {
            ftNs_SpecialLwHold_Enter(gobj);
            return;
        }
        ftNs_SpecialAirLwHold_Enter(gobj);
    }
}

void ftLc2_SpecialLwHold_Anim(HSD_GObj* gobj) {
    Fighter* temp_r31;
    Fighter* fp;

    fp = GET_FIGHTER(gobj);
    if ((fp->input.held_buttons[0] & HSD_PAD_B) == false) {
        fp->mv.ns.speciallw.isRelease = 1;
    }

    if (fp->mv.ns.speciallw.releaseLag > 0) {
        fp->mv.ns.speciallw.releaseLag--;
    }
    if ((fp->mv.ns.speciallw.releaseLag <= 0) && ((s32)fp->mv.ns.speciallw.isRelease != 0)) {
        if ((s32)fp->ground_or_air == GA_Ground) {
            ftNs_SpecialLwEnd_Enter(gobj);
        } else {
            ftNs_SpecialAirLwEnd_Enter(gobj);
        }
    }
    temp_r31 = GET_FIGHTER(gobj);

    temp_r31->mv.ns.speciallw.x10--;

    if (temp_r31->mv.ns.speciallw.x10 <= 0) {
        ft_80088478(temp_r31, 0x13D9, 127, 64);
        temp_r31->mv.ns.speciallw.x10 = 40;
    }
}

void ftLc2_SpecialAirLwHold_Anim(HSD_GObj* gobj) {
    Fighter* temp_r31;
    Fighter* fp;

    fp = GET_FIGHTER(gobj);
    if ((fp->input.held_buttons[0] & HSD_PAD_B) == false) {
        fp->mv.ns.speciallw.isRelease = 1;
    }

    if (fp->mv.ns.speciallw.releaseLag > 0) {
        fp->mv.ns.speciallw.releaseLag = (s32)(fp->mv.ns.speciallw.releaseLag - 1);
    }
    if ((fp->mv.ns.speciallw.releaseLag <= 0) && ((s32)fp->mv.ns.speciallw.isRelease != 0)) {
        if ((s32)fp->ground_or_air == GA_Ground) {
            ftNs_SpecialLwEnd_Enter(gobj);
        } else {
            ftNs_SpecialAirLwEnd_Enter(gobj);
        }
    }
    temp_r31 = GET_FIGHTER(gobj);

    temp_r31->mv.ns.speciallw.x10 = (s32)(temp_r31->mv.ns.speciallw.x10 - 1);

    if (temp_r31->mv.ns.speciallw.x10 <= 0) {
        ft_80088478(temp_r31, 0x13D9, 127, 64);
        temp_r31->mv.ns.speciallw.x10 = 40;
    }
}

static inline void MagnetStateVarCalc(HSD_GObj* gobj) {
    Fighter* fp = GET_FIGHTER(gobj);
    fp->mv.ns.speciallw.x10 = fp->mv.ns.speciallw.x10 - 1;
    if (fp->mv.ns.speciallw.x10 <= 0) {
        ft_80088478(fp, 0x13D9, 127, 64);
        fp->mv.ns.speciallw.x10 = 40;
    }
}

void ftLc2_SpecialLwHit_Anim(HSD_GObj* arg0) {
    Fighter* temp_r30;
    Fighter* temp_r3_2;
    Fighter* temp_r4;

    s32 phi_r0;

    Fighter* temp_e1;
    Fighter* temp_e2;
    ftNessAttributes* da;

    temp_r4 = arg0->user_data;
    if (!(temp_r4->input.held_buttons[0] & HSD_PAD_B)) {
        temp_r4->mv.ns.speciallw.isRelease = 1;
    }

    if (temp_r4->mv.ns.speciallw.releaseLag > 0) {
        temp_r4->mv.ns.speciallw.releaseLag = (s32)(temp_r4->mv.ns.speciallw.releaseLag - 1);
    }
    if (!ftAnim_IsFramesRemaining(arg0)) {
        temp_r3_2 = arg0->user_data;
        if ((temp_r3_2->mv.ns.speciallw.releaseLag <= 0) &&
            ((s32)temp_r3_2->mv.ns.speciallw.isRelease != 0))
        {
            if ((s32)temp_r3_2->ground_or_air == GA_Ground) {
                ftNs_SpecialLwEnd_Enter(arg0);
            } else {
                ftNs_SpecialAirLwEnd_Enter(arg0);
            }
            phi_r0 = 0;
        } else {
            if ((s32)temp_r3_2->ground_or_air == GA_Ground) {
                Fighter_ChangeMotionState(
                    arg0, ftNs_MS_SpecialLwHold, Ft_MF_KeepGfx, 0.0f, 1.0f, 0.0f, NULL);

                temp_e1 = arg0->user_data;
                da = temp_e1->dat_attrs;
                ftColl_CreateAbsorbHit(arg0, &da->x98_PSI_MAGNET_ABSORPTION);
            } else {
                Fighter_ChangeMotionState(
                    arg0, ftNs_MS_SpecialAirLwHold, Ft_MF_KeepGfx, 0.0f, 1.0f, 0.0f, NULL);
                temp_e2 = arg0->user_data;
                da = temp_e2->dat_attrs;
                ftColl_CreateAbsorbHit(arg0, &da->x98_PSI_MAGNET_ABSORPTION);
            }
            phi_r0 = 1;
        }
        if (phi_r0 != 0) {
            ftCommon_8007DB24(arg0);
            temp_r30 = arg0->user_data;
            if (!temp_r30->x2219_b0) {
                efAsync_Spawn(arg0, &temp_r30->x60C, 0U, 5002, temp_r30->parts[0x17].joint);
                temp_r30->x2219_b0 = true;
            }
            Fighter_SetEffectHitlagCallbacks(temp_r30);
        }
    }

    MagnetStateVarCalc(arg0);
}

void ftLc2_SpecialAirLwHit_Anim(HSD_GObj* arg0) {
    Fighter* fp = GET_FIGHTER(arg0);

    if (!(fp->input.held_buttons[0] & HSD_PAD_B)) {
        fp->mv.ns.speciallw.isRelease = true;
    }

    if (fp->mv.ns.speciallw.releaseLag > 0) {
        fp->mv.ns.speciallw.releaseLag = fp->mv.ns.speciallw.releaseLag - 1;
    }

    if (!ftAnim_IsFramesRemaining(arg0) && ftNs_SpecialLwHold_GroundOrAir(arg0)) {
        ftCommon_8007DB24(arg0);
        {
            Fighter* fp = GET_FIGHTER(arg0);
            if (!fp->x2219_b0) {
                efAsync_Spawn(arg0, &fp->x60C, 0U, 5002, fp->parts[0x17].joint);
                fp->x2219_b0 = true;
            }
            Fighter_SetEffectHitlagCallbacks(fp);
        }
    }

    {
        Fighter* fp = GET_FIGHTER(arg0);
        fp->mv.ns.speciallw.x10 = fp->mv.ns.speciallw.x10 - 1;
        if ((signed)fp->mv.ns.speciallw.x10 <= 0) {
            ft_80088478(fp, 0x13D9, 127, 64);
            fp->mv.ns.speciallw.x10 = 40;
        }
    }
}

void ftLc2_AbsorbThink_DecideAction(HSD_GObj* gobj) {
    enum_t msid;
    Fighter* fp = GET_FIGHTER(gobj);
    ftNessAttributes* sa = fp->dat_attrs;

    /* +41E8: stored absorption adds energy. It does not subtract percent. */
    {
        float amount = (float)(s32)((float)fp->AbsorbAttr.x1A44_damageTaken * 4.0f);
        if (fp->dmg.x1830_percent < 0.0f) {
            amount += fp->dmg.x1830_percent;
            fp->dmg.x1830_percent = 0.0f;
        }
        ftLc2_Vars(fp)->energy += amount;
        if (ftLc2_Vars(fp)->energy > 100.0f)
            ftLc2_Vars(fp)->energy = 100.0f;
        pl_80040B8C(fp->player_idx, fp->is_sub_fighter, (s32)amount);
    }

    fp->facing_dir = fp->AbsorbAttr.x1A40_absorbHitDirection;
    msid = fp->motion_id;

    if ((msid != ftNs_MS_SpecialLwHit && msid != ftNs_MS_SpecialAirLwHit) ||
        !(fp->cur_anim_frame <= sa->x7C_PSI_MAGNET_UNK2))
    {
        enum_t msid;
        if (fp->ground_or_air == GA_Ground) {
            msid = ftNs_MS_SpecialLwHit;
        } else {
            msid = ftNs_MS_SpecialAirLwHit;
        }

        Fighter_ChangeMotionState(gobj, msid, 2, 0, 1, 0, NULL);
        ftColl_CreateAbsorbHit(gobj, &sa->x98_PSI_MAGNET_ABSORPTION);
    }
}
