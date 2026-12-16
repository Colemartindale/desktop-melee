/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Ported from Melee Unlocked (sourceport/game/akaneia/lucas/lucas_it_pkfreeze.c, commit
 * 6bd5b51516051761228e386d79a7589cb346fd0a), Copyright (C) 2026 Hero88go and the Melee Unlocked
 * contributors, GPL-3.0-or-later. Adaptations: NOTES.md (this folder). */
/* PK Hypnosis needs identity checks in charge, steering and cleanup. A released
 * projectile can outlive the move, and Kirby can reuse x44 for a different hat. */
#include "ninten.h"
#include <string.h>

#include <melee/db/db.h>
#include <melee/ef/efsync.h>
#include <melee/ft/ftlib.h>
#include <melee/it/it_26B1.h>
#include <melee/it/it_2725.h>
#include <melee/it/kinds/itnesspkflash.h>
#include <sysdolphin/baselib/jobj.h>

/* The article's special attributes (disc data). */
typedef struct ftNt_PKFreezeAttrs {
    /* +00 */ float x0_LIFE;
    /* +04 */ float x4_MAX_CHARGE;
    /* +08 */ float x8_unused;
    /* +0C */ float xC_unused;
    /* +10 */ float x10_LAUNCH_ANGLE; /* degrees */
    /* +14 */ float x14_LAUNCH_SPEED;
    /* +18 */ float x18_STEER_ACCEL;
    /* +1C */ float x1C_GRAVITY;
    /* +20 */ float x20_MAX_SPEED_X;
    /* +24 */ float x24_TERMINAL_VEL;
    /* +28 */ float x28_BURST_LIFE;
} DISC_STRUCT ftNt_PKFreezeAttrs;

/* ip+0xDD4 */
typedef struct ftNt_PKFreezeVars {
    /* +DD4 */ int xDD4;
    /* +DD8 */ float charge;
    /* +DDC */ int released;    /* never set by the disc code */
    /* +DE0 */ HSD_GObj* owner; /* Ninten, while he holds the move */
    int burst_frames;
} ftNt_PKFreezeVars;

static inline ftNt_PKFreezeVars* ftNt_PKFreeze_Vars(Item* ip) {
    _Static_assert(sizeof(ftNt_PKFreezeVars) <= sizeof(ip->xDD4_itemVar), "PK Freeze vars");
    return (ftNt_PKFreezeVars*)&ip->xDD4_itemVar;
}

static inline ftNt_PKFreezeAttrs* ftNt_PKFreeze_Attrs(Item* ip) {
    return DP(void, ip->xC4_article_data->x4_specialAttributes);
}

static inline Item_GObj** ftNt_PKFreeze_HeldSlot(Fighter* fp) {
    return fp->kind == Ft_Kind_Kirby ? ftKbLc_PKFreeze(fp) : &ftNt_Vars(fp)->pkhypnosis_gobj;
}

/* Is the owner still Ninten (or Kirby) holding this freeze in his PK Freeze state? */
static Fighter* ftNt_PKFreeze_Holder(Item* ip) {
    ftNt_PKFreezeVars* vars = ftNt_PKFreeze_Vars(ip);
    Fighter* fp;
    if (vars->owner == NULL || vars->owner != ip->owner) {
        return NULL;
    }
    fp = GET_FIGHTER(vars->owner);
    if (fp == NULL || *ftNt_PKFreeze_HeldSlot(fp) != ip->entity) {
        return NULL;
    }
    return fp;
}

static void ftNt_PKFreeze_Burst(Item_GObj* gobj) {
    Item* ip = GET_ITEM(gobj);
    Item_80268E5C(gobj, 1, ITEM_ANIM_UPDATE);
    ftNt_PKFreeze_Vars(ip)->burst_frames = 0;
    ip->xD44_lifeTimer = 60.0f;
}

/* +0xC0 */
static bool ftNt_PKFreeze_State0_Anim(Item_GObj* gobj) {
    Item* ip = GET_ITEM(gobj);
    ftNt_PKFreezeVars* vars = ftNt_PKFreeze_Vars(ip);
    ftNt_PKFreezeAttrs* attrs = ftNt_PKFreeze_Attrs(ip);

    if (vars->released == 0) {
        float charge = vars->charge + 1.0f;
        vars->charge = charge > attrs->x4_MAX_CHARGE ? attrs->x4_MAX_CHARGE : charge;
        if (vars->owner != NULL && vars->owner == ip->owner && !ftNt_PKFreeze_Holder(ip)) {
            ftNt_PKFreeze_Burst(gobj);
            return false;
        }
    }
    if (it_80273130(gobj) == true) {
        ftNt_PKFreeze_Burst(gobj);
    }
    if (!it_80272C6C(gobj)) {
        Item_80268E5C(gobj, 0, ITEM_ANIM_UPDATE);
    }
    return false;
}

/* +0x214: steer with Ninten's stick while he holds it, then fall. */
static void ftNt_PKFreeze_State0_Phys(Item_GObj* gobj) {
    Item* ip = GET_ITEM(gobj);
    ftNt_PKFreezeVars* vars = ftNt_PKFreeze_Vars(ip);
    ftNt_PKFreezeAttrs* attrs = ftNt_PKFreeze_Attrs(ip);
    float vy;

    if (vars->released == 0) {
        Fighter* fp = ftNt_PKFreeze_Holder(ip);
        if (fp != NULL) {
            float stick = fp->input.lstick[0].x;
            float abs_stick = stick < 0.0f ? -stick : stick;
            if (abs_stick > 0.2) {
                float vx = attrs->x18_STEER_ACCEL * stick + ip->x40_vel.x;
                float max = attrs->x20_MAX_SPEED_X;
                ip->x40_vel.x = vx;
                if (vx < 0.0f) {
                    if (!(max >= -vx)) {
                        ip->x40_vel.x = -max;
                    }
                } else if (vx > max) {
                    ip->x40_vel.x = max;
                }
            }
        }
    }
    vy = ip->x40_vel.y - attrs->x1C_GRAVITY;
    if (vy < -attrs->x24_TERMINAL_VEL) {
        vy = -attrs->x24_TERMINAL_VEL;
    }
    if (attrs->x24_TERMINAL_VEL < vy) {
        vy = attrs->x24_TERMINAL_VEL;
    }
    ip->x40_vel.y = vy;
    ip->x40_vel.z = 0.0f;
}

/* +0x310: touching the stage bursts it (PK Flash's check, it_802AA810). */
static bool ftNt_PKFreeze_State0_Coll(Item_GObj* gobj) {
    Item* ip = GET_ITEM(gobj);
    if (it_802AA810(gobj, &ip->x378_itemColl)) {
        efSync_Spawn(10, ip->owner, &ip->pos);
        Item_80268E5C(gobj, 2, ITEM_ANIM_UPDATE);
        ip->xD44_lifeTimer = ftNt_PKFreeze_Attrs(ip)->x28_BURST_LIFE;
        Item_8026B074(ip);
        Item_8026AE84(ip, 0x86, 0x7F, 0x40);
    }
    return false;
}

static void ftNt_PKFreeze_SetScale(Item_GObj* gobj, float s) {
    HSD_JObj* jobj = GET_JOBJ(gobj);
    jobj->scale.x = s;
    jobj->scale.y = s;
    jobj->scale.z = s;
    HSD_JObjSetMtxDirtySub(jobj);
}


/* +0x3E8 */
static bool ftNt_PKFreeze_State1_Anim(Item_GObj* gobj) {
    ftNt_PKFreeze_Vars(GET_ITEM(gobj))->burst_frames++;
    ftNt_PKFreeze_SetScale(gobj, 2.0f);
    return it_80273130(gobj);
}

/* +0x440 (also state 2) */
static void ftNt_PKFreeze_State1_Phys(Item_GObj* gobj) {
    Item* ip = GET_ITEM(gobj);
    ip->x40_vel.x = 0.0f;
    ip->x40_vel.y = 0.0f;
    ip->x40_vel.z = 0.0f;
}

/* +0x45C (also state 2) */
static bool ftNt_PKFreeze_State1_Coll(Item_GObj* gobj) {
    return false;
}

/* +0x464 */
static bool ftNt_PKFreeze_State2_Anim(Item_GObj* gobj) {
    ftNt_PKFreeze_SetScale(gobj, 2.0f);
    return it_80273130(gobj);
}

static ItemStateTable ftNt_PKFreeze_States[3] = {
    {0, ftNt_PKFreeze_State0_Anim, ftNt_PKFreeze_State0_Phys, ftNt_PKFreeze_State0_Coll},
    {1, ftNt_PKFreeze_State1_Anim, ftNt_PKFreeze_State1_Phys, ftNt_PKFreeze_State1_Coll},
    {2, ftNt_PKFreeze_State2_Anim, ftNt_PKFreeze_State1_Phys, ftNt_PKFreeze_State1_Coll},
};

/* itFunction ondestroy, +0x30: tell Ninten it is gone. */
static void ftNt_PKFreeze_OnDestroy(Item_GObj* gobj) {
    Item* ip = GET_ITEM(gobj);
    ftNt_PKFreezeVars* vars = ftNt_PKFreeze_Vars(ip);

    it_802725D4(gobj);
    Fighter* fp = ftNt_PKFreeze_Holder(ip);
    if (fp != NULL) {
        *ftNt_PKFreeze_HeldSlot(fp) = NULL;
        fp->death2_cb = NULL;
        fp->take_dmg_cb = NULL;
    }
    vars->owner = NULL;
    ip->xDC8_word.flags.x13 = false;
}

ItemLogicTable itNt_Hypnosis_Logic = {
    .states = ftNt_PKFreeze_States,
    .destroyed = ftNt_PKFreeze_OnDestroy,
    .reflected = ftLc_PKFreeze_OnReflect,
};

/* ftFunction code+0x4AC0 "Init_PKFreeze": start charging and launch at the attribute angle. */
static void ftNt_PKFreeze_Init(Item_GObj* gobj) {
    Item* ip = GET_ITEM(gobj);
    ftNt_PKFreezeVars* vars = ftNt_PKFreeze_Vars(ip);
    ftNt_PKFreezeAttrs* attrs = ftNt_PKFreeze_Attrs(ip);
    float angle;

    it_8026B3A8(gobj);
    ip->xDC8_word.flags.x13 = false;
    it_80272940(gobj);
    Item_80268E5C(gobj, 0, ITEM_ANIM_UPDATE);
    it_80275158(gobj, attrs->x0_LIFE);
    vars->charge = 0.0f;
    vars->released = 0;
    angle = (float)(attrs->x10_LAUNCH_ANGLE * 0.0174533 * ip->facing_dir + 1.5707963267948966);
    ip->x40_vel.x = -attrs->x14_LAUNCH_SPEED * cosf(angle);
    ip->x40_vel.y = attrs->x14_LAUNCH_SPEED * sinf(angle);
    ip->x40_vel.z = 0.0f;
    db_80225DD8(gobj, ip->owner);
}

/* ftFunction code+0x45E8 "ItemSpawn_PKFreeze" */
Item_GObj* ftNt_PKFreeze_Spawn(HSD_GObj* owner, Vec3* pos, ItemKind kind, float facing) {
    SpawnItem spawn;
    Item_GObj* gobj;

    memset(&spawn, 0, sizeof(spawn));
    spawn.x0_parent_gobj = owner;
    spawn.x4_parent_gobj2 = owner;
    spawn.kind = kind;
    ftLib_GetECBCenter(owner, &spawn.pos);
    spawn.prev_pos.x = pos->x;
    spawn.prev_pos.y = pos->y;
    spawn.prev_pos.z = 0.0f;
    spawn.vel.x = spawn.vel.y = spawn.vel.z = 0.0f;
    spawn.facing_dir = facing;
    spawn.x3C_damage = 0;
    spawn.x44_flag.x0.b0 = true;
    spawn.x40 = 0;

    gobj = Item_80268B18(&spawn);
    if (gobj != NULL) {
        Item* ip = GET_ITEM(gobj);
        ftNt_PKFreezeVars* vars = ftNt_PKFreeze_Vars(ip);
        ip->xDAC_itcmd_var0 = 0;
        ip->xDB0_itcmd_var1 = 0;
        ip->xDB4_itcmd_var2 = 0;
        ip->xDB8_itcmd_var3 = 0;
        it_80275158(gobj, ftNt_PKFreeze_Attrs(ip)->x0_LIFE);
        vars->charge = 0.0f;
        vars->released = 0;
        vars->owner = owner;
        ftNt_PKFreeze_Init(gobj);
    }
    return gobj;
}
