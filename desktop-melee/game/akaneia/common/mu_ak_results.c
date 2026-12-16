/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Ported from Melee Unlocked (the fn_8017A318 and fn_8017A67C hunks of src/melee/gm/gm_1798.c in
 * sourceport/patches/melee-native.patch, commit 6bd5b51516051761228e386d79a7589cb346fd0a),
 * Copyright (C) 2026 Hero88go and the Melee Unlocked contributors, GPL-3.0-or-later.
 * Adaptations: ../PORT_NOTES.md. */
/* The results screen's camera row of an added character.
 *
 * The retail tables (gmResultCharacterScaleData, gmResultCharacterData) have no row for an added
 * character. Its results file carries its own row ("camera_param": the twelve camera values, then
 * the twelve slot offsets, big-endian floats), read when the file is loaded (fn_8017A67C).
 * Without one it frames like Mario.
 *
 * Not every row on a disc frames its fighter. On ACE 2.0.1 Raichu's (GmRstMRc.dat) is
 * Charizard's (GmRstMLz.dat) byte for byte, tuned for Charizard's win poses, and Skull Kid's
 * results file has none, so Mario's applies. The winner's portrait is one copy of the screen
 * taken when the win animation ends, and those framings left it empty or showing an ear or a
 * foot. For such a fighter mu_ak_results_aim moves that camera onto its head (its high hurt
 * capsule) at the copy, far enough back to hold all of it. */
#include <dolphin/os.h>
#include <melee/ft/fighter.h>
#include <melee/ft/ftlib.h>
#include <melee/ft/ftparts.h>
#include <melee/ft/inlines.h>
#include <melee/ft/types.h>
#include <melee/gm/gmresultplayer.h>
#include <melee/lb/lb_00B0.h>
#include <melee/pl/player.h>
#include <sysdolphin/baselib/archive.h>
#include <sysdolphin/baselib/cobj.h>

#include <math.h>
#include <string.h>

#include "../akaneia.h"

static struct {
    int have;
    int aim;       /* the row is not the fighter's own: mu_ak_results_aim */
    float row[24]; /* x_off[4], y_off[4], z_scale[4], then slot_off[3][4] */
} mu_result_cam[MU_AK_CKIND_SLOTS];

/* Charizard's row (GmRstMLz.dat), which ACE 2.0.1 also ships as Raichu's. */
static const float charizard_row[24] = {-7.0f, 5.1f, -2.1f, 0.0f, 11.9f, 9.1f, 11.4f, 0.4f, 2.95f,
    2.25f, 3.0f, 1.25f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f};

void mu_ak_results_cam_load(int ckind, HSD_Archive* archive) {
    const u8* src = archive != NULL ? HSD_ArchiveGetPublicAddress(archive, "camera_param") : NULL;
    const char* file;
    float* dst;
    int i;
    if (!MU_AK_CKIND(ckind)) {
        return;
    }
    mu_result_cam[ckind - MU_AK_CKIND_BASE].have = 0;
    mu_result_cam[ckind - MU_AK_CKIND_BASE].aim = 0;
    if (src == NULL) {
        mu_result_cam[ckind - MU_AK_CKIND_BASE].aim = 1;
        OSReport("[ak] results: character kind %d has no camera_param; Mario's framing, aimed at "
                 "its head\n",
            ckind);
        return;
    }
    dst = mu_result_cam[ckind - MU_AK_CKIND_BASE].row;
    for (i = 0; i < 24; i++) {
        const u32 bits = (u32)src[4 * i] << 24 | (u32)src[4 * i + 1] << 16 |
                         (u32)src[4 * i + 2] << 8 | src[4 * i + 3];
        memcpy(&dst[i], &bits, 4);
    }
    file = mu_mex_fighter_result_file(mu_ak_mex_external(ckind));
    if (memcmp(dst, charizard_row, sizeof charizard_row) == 0 &&
        (file == NULL || strcmp(file, "GmRstMLz.dat") != 0))
    {
        mu_result_cam[ckind - MU_AK_CKIND_BASE].aim = 1;
        OSReport("[ak] results: character kind %d has Charizard's camera row; aimed at its head\n",
            ckind);
    }
    mu_result_cam[ckind - MU_AK_CKIND_BASE].have = 1;
    OSReport("[ak] results: character kind %d camera row from its results file (x %g, y %g, "
             "zoom %g, clap %g)\n",
        ckind, (double)dst[0], (double)dst[4], (double)dst[8], (double)dst[11]);
}

static int ak_have(int ckind) {
    return MU_AK_CKIND(ckind) && mu_result_cam[ckind - MU_AK_CKIND_BASE].have;
}

/* NULL for a retail character: the retail row applies. */
const float* mu_ak_results_kind(int ckind) {
    if (!MU_AK_CKIND(ckind)) {
        return NULL;
    }
    return ak_have(ckind) ? mu_result_cam[ckind - MU_AK_CKIND_BASE].row :
                            gmResultCharacterScaleData[CKind_Mario].x0;
}

const float* mu_ak_results_slot_off(int ckind) {
    if (!MU_AK_CKIND(ckind)) {
        return NULL;
    }
    return ak_have(ckind) ? &mu_result_cam[ckind - MU_AK_CKIND_BASE].row[12] :
                            &gmResultCharacterData.slot_off[CKind_Mario][0][0];
}

/* An added character's results scale, from MxDt. */
float mu_ak_results_scale(int ckind) {
    return mu_mex_fighter_result_scale(mu_ak_mex_external(ckind));
}

/* gm_1798.c, a winner's pose (0 to 2) once picked. A pose whose camera row is all zero (no
 * offset, no zoom) was not set up by the mod: ACE 2.0.1's Zero has none for pose 1, whose
 * animation also shrinks him to nothing before the portrait is copied, so the portrait came out
 * blank. Take the next pose the row does frame instead. */
int mu_ak_results_variant(int ckind, int variant) {
    /* Win poses that end with the fighter's back to the camera, so the portrait shows no face:
     * ACE 2.0.1's Meta Knight in pose 1 (his cape). No data says so; it is seen. */
    static const struct {
        const char* file;
        int pose, instead;
    } facing_away[] = {{"PlMk.dat", 1, 0}};
    const float* row;
    int i;
    if (MU_AK_CKIND(ckind)) {
        const char* file =
            mu_mex_fighter_file(mu_mex_internal_of_external(mu_ak_mex_external(ckind)));
        for (i = 0; file != NULL && i < (int)(sizeof facing_away / sizeof facing_away[0]); i++) {
            if (variant == facing_away[i].pose && strcmp(file, facing_away[i].file) == 0) {
                OSReport("[ak] results: %s faces away in win pose %d; pose %d\n", file, variant,
                    facing_away[i].instead);
                return facing_away[i].instead;
            }
        }
    }
    if (!ak_have(ckind) || variant < 0 || variant > 2) {
        return variant;
    }
    row = mu_result_cam[ckind - MU_AK_CKIND_BASE].row;
    for (i = 0; i < 3; i++) {
        const int v = (variant + i) % 3;
        if (row[v] != 0.0f || row[4 + v] != 0.0f || row[8 + v] != 0.0f) {
            if (v != variant) {
                OSReport("[ak] results: character kind %d has no camera row for win pose %d; "
                         "pose %d\n",
                    ckind, variant, v);
            }
            return v;
        }
    }
    return variant;
}

/* The middle of a fighter's head and its height (0 if unknown): its first high hurt capsule,
 * which is the head (or, for Meta Knight, who has no head bone, his round body with the mask on
 * it). The head bone is only the fallback: it sits at the base of the head, so a pose that tips
 * the head (Sonic BM's and Fay's pose 2) put the neck or a hand in the portrait. */
static int ak_head_centre(Fighter* fp, Vec3* pos, float* height) {
    FighterBone* head;
    int i;
    for (i = 0; i < fp->hurt_capsules_len; i++) {
        HurtCapsule* cap = &fp->hurt_capsules[i].capsule;
        Vec3 a, b, r;
        if (fp->hurt_capsules[i].height != HurtHeight_High || cap->bone == NULL) {
            continue;
        }
        lb_8000B1CC(cap->bone, &cap->a_offset, &a);
        lb_8000B1CC(cap->bone, &cap->b_offset, &b);
        /* The radius is in the bone's units: measure it in the world the same way. */
        r = cap->a_offset;
        r.x += cap->scale;
        lb_8000B1CC(cap->bone, &r, &r);
        *height = sqrtf((a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y) +
                        (a.z - b.z) * (a.z - b.z)) +
                  2.0f * sqrtf((r.x - a.x) * (r.x - a.x) + (r.y - a.y) * (r.y - a.y) +
                               (r.z - a.z) * (r.z - a.z));
        pos->x = 0.5f * (a.x + b.x);
        pos->y = 0.5f * (a.y + b.y);
        pos->z = 0.5f * (a.z + b.z);
        return 1;
    }
    head = ftParts_GetBone(fp, FtPart_HeadN);
    if (head == NULL || head->joint == NULL) {
        return 0;
    }
    lb_8000B1CC(head->joint, NULL, pos);
    *height = 0.0f;
    return 1;
}

/* fn_80179990, before a winner's camera draws. On the frame the portrait is copied, for a fighter
 * whose row is not its own, move the camera across, eye and interest together, so the fighter's
 * head is in the middle of the copy, and back it off until the whole head fits. A fighter with
 * neither a high hurt capsule nor a head bone keeps its row's framing. */
void mu_ak_results_aim(HSD_CObj* cobj, int slot, int big_loser) {
    const int ckind = lbl_8046E3AC.char_kind[slot];
    const HSD_ImageDesc* img = &lbl_8046E1B0.player_img2[slot];
    const int pose = lbl_8046E3AC.variant[slot];
    HSD_GObj* gobj;
    Vec3 eye, interest, pos;
    float head_h, half_h, ppu_x, ppu_y, left, top, dx, dy;
    if (big_loser != 0 || !MU_AK_CKIND(ckind) || !mu_result_cam[ckind - MU_AK_CKIND_BASE].aim ||
        lbl_8046E3AC.player_flags[slot] != 0 || !lbl_8046E3AC.x0_6 ||
        (gobj = Player_GetEntity(slot)) == NULL || ftLib_IsFramesRemaining(gobj))
    {
        return;
    }
    if (!ak_head_centre(GET_FIGHTER(gobj), &pos, &head_h)) {
        return;
    }
    HSD_CObjGetEyePosition(cobj, &eye);
    HSD_CObjGetInterest(cobj, &interest);
    /* The camera looks straight down -z (fn_8017A318 gives eye and interest the same x and y) at
     * the 640x480 screen; the copy is fn_80179990's for a winner. */
    half_h = (eye.z - pos.z) * tanf(0.5f * HSD_CObjGetFov(cobj) * (float)M_PI / 180.0f);
    if (!(half_h > 0.0f)) {
        return;
    }
    /* Mario's row frames Mario's head; a bigger one (Meta Knight's round body) overflowed the
     * copy, and his pose 2 close-up shows about four units, so back the eye off until the whole
     * head fits. */
    if (head_h > img->height * half_h / 240.0f) {
        const float k = head_h / (img->height * half_h / 240.0f);
        eye.z = pos.z + (eye.z - pos.z) * k;
        half_h *= k;
    }
    ppu_y = 240.0f / half_h;
    ppu_x = 320.0f / (half_h * HSD_CObjGetAspect(cobj));
    left = (float)(lbl_8046E3AC.scissor_x[0] + 0x140 - (lbl_8046E3AC.dim_w1[0] / 4) * 2);
    top = (float)(lbl_8046E3AC.scissor_y[0] + 0xF4 - (lbl_8046E3AC.dim_h1[0] / 2) * 2);
    dx = pos.x - eye.x - (left + 0.5f * img->width - 320.0f) / ppu_x;
    dy = pos.y - eye.y - (240.0f - (top + 0.5f * img->height)) / ppu_y;
    eye.x += dx;
    interest.x += dx;
    eye.y += dy;
    interest.y += dy;
    HSD_CObjSetEyePosition(cobj, &eye);
    HSD_CObjSetInterest(cobj, &interest);
    OSReport("[ak] results: character kind %d win pose %d portrait moved (%g, %g, eye z %g) onto "
             "its head\n",
        ckind, pose, (double)dx, (double)dy, (double)eye.z);
}
