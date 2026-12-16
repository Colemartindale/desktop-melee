/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Ported from Melee Unlocked (sourceport/game/ace/knuckles/knuckles_specialhi.c, commit
 * 6bd5b51516051761228e386d79a7589cb346fd0a), Copyright (C) 2026 Hero88go and the Melee Unlocked
 * contributors, GPL-3.0-or-later. Adaptations: NOTES.md (this folder). */
#include "knuckles.h"

#include <melee/ft/fighter.h>
#include <melee/ft/ftcommon.h>
#include <melee/ft/inlines.h>
#include <melee/ft/types.h>

/* Sonic's spawner resolves article zero against the current fighter. */
void ftKx_SpecialHi_Enter(HSD_GObj* gobj) {
    Fighter* fp = GET_FIGHTER(gobj);
    ftSonic_DatAttrs* da = ftSn_DA(fp);

    ftSn_SpawnSpring(gobj);
    if (fp->ground_or_air == GA_Ground) {
        if (ftSn_FV(fp)->spring_gobj != NULL) {
            /* start on top of the spring */
            fp->cur_pos.y = (float)(fp->cur_pos.y + 3.3);
        }
        fp->self_vel.y = da->specialhi_ground_vel_y;
    }
    ftCommon_8007D5D4(fp);
    Fighter_ChangeMotionState(gobj, ftKx_MS_SpecialHi, Ft_MF_None, 0.0F, 1.0F, 0.0F, NULL);
    fp->x1968_jumpsUsed = fp->co_attrs.max_jumps;
    fp->self_vel.x = 0.0F;
    fp->self_vel.y = da->specialhi_vel_y;
    fp->cmd_vars[0] = 0;
    fp->cmd_vars[1] = 0;
}
