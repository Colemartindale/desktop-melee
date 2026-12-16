/* SPDX-License-Identifier: GPL-3.0-or-later */
/* MexSelectChr adapted on 2026-12-16 from Melee Unlocked's melee-native.patch.
 * Copyright (C) 2026 Hero88go and the Melee Unlocked contributors, GPL-3.0-or-later. */
/* Finds textures inside the game's own archives for the menu bar app (built
 * with the game code, so the disc structures read correctly). Each texture
 * is handed to desktop_melee_asset_found() as a GcTexture pointing into game memory. */
#include "desktop_melee_assets.h"

#include <stdio.h>
#include <stdlib.h>
#include <dolphin/os.h>
#include <string.h>

#include <melee/lb/lbarchive.h>
#include <melee/gm/gm_1601.h>
#include <melee/lb/lbaudio_ax.h>
#include <melee/mn/forward.h>
#include <melee/mn/mncharsel.h>
#include <melee/mn/types.h>
#include <sysdolphin/baselib/aobj.h>
#include <sysdolphin/baselib/fobj.h>
#include <melee/sc/types.h>
#include <sysdolphin/baselib/archive.h>
#include <sysdolphin/baselib/dobj.h>
#include <sysdolphin/baselib/jobj.h>
#include <sysdolphin/baselib/mobj.h>
#include <sysdolphin/baselib/tobj.h>

#include "gctex.h"
#include "desktop_melee_game.h"
#include "../ui/bridge/desktop_melee_bridge.h"
#include "akaneia/akaneia.h"
#include "akaneia/mu_ak_fighter.h"

/* While set, emit() hands matching textures to desktop_melee_asset_named() instead. */
static const struct NamedCapture {
    const char* tag;
    int index;
    const char* name;
}* s_capture;

/* Set while the boot walk keeps the seven select-screen pieces and must not hand them to the
 * dump. The dump walk is unchanged and writes the PNGs in its own order. */
static bool s_css_only;
/* css_menu 114's pixels. A P2 candidate that points at them is P1 and is dropped. */
static const void* s_css_p1_pixels;
static bool s_css_p2_kept;

static void keep_css_p2(const char* tag, int tex_index, HSD_TexAnim* ta);

static void keep_css(const char* tag, int index, const GcTexture* tex) {
    static const struct {
        const char* tag;
        int index;
        int which;
    } want[] = {
        {"css_menu", 114, DESKTOP_MELEE_CSS_P1},
        {"css_menu", 113, DESKTOP_MELEE_CSS_HMN},
        {"css_hand_tex00", 0, DESKTOP_MELEE_CSS_HAND},
        {"css_menu", 98, DESKTOP_MELEE_CSS_SWEEP},
        {"css_menu", 99, DESKTOP_MELEE_CSS_CORNER},
    };
    for (int i = 0; i < (int)(sizeof want / sizeof want[0]); i++) {
        if (index == want[i].index && strcmp(tag, want[i].tag) == 0) {
            desktop_melee_asset_css(want[i].which, tex);
            return;
        }
    }
}

static void emit(const char* tag, int index, HSD_ImageDesc* img, HSD_TlutDesc* tlut) {
    GcTexture tex;
    if (img == NULL) {
        return;
    }
    memset(&tex, 0, sizeof tex);
    tex.data = DP(const uint8_t, img->image_ptr);
    tex.width = img->width;
    tex.height = img->height;
    tex.format = (int)img->format;
    if (tlut != NULL) {
        tex.tlut = DP(const uint8_t, tlut->lut);
        tex.tlut_format = (int)tlut->fmt;
        tex.tlut_entries = tlut->n_entries;
    }
    keep_css(tag, index, &tex);
    if (s_css_only) {
        return;
    }
    if (s_capture != NULL) {
        for (const struct NamedCapture* c = s_capture; c->tag != NULL; c++) {
            if (strcmp(c->tag, tag) == 0 && c->index == index) {
                desktop_melee_asset_named(c->name, &tex);
            }
        }
        return;
    }
    desktop_melee_asset_found(tag, index, &tex);
}

static void walk_joint(HSD_Joint* joint, const char* tag, int* counter) {
    for (; joint != NULL; joint = DP(HSD_Joint, joint->next)) {
        if (!(joint->flags & (JOBJ_PTCL | JOBJ_SPLINE))) {
            HSD_DObjDesc* dobj = DP(HSD_DObjDesc, joint->u.dobjdesc);
            for (; dobj != NULL; dobj = DP(HSD_DObjDesc, dobj->next)) {
                HSD_MObjDesc* mobj = DP(HSD_MObjDesc, dobj->mobjdesc);
                HSD_TObjDesc* tobj = mobj != NULL ? DP(HSD_TObjDesc, mobj->texdesc) : NULL;
                for (; tobj != NULL; tobj = DP(HSD_TObjDesc, tobj->next)) {
                    emit(tag, (*counter)++, DP(HSD_ImageDesc, tobj->imagedesc),
                        DP(HSD_TlutDesc, tobj->tlutdesc));
                }
            }
        }
        walk_joint(DP(HSD_Joint, joint->child), tag, counter);
    }
}

/* Texture animations: each TexAnim swaps between the images in its table. */
static void walk_matanim(HSD_MatAnimJoint* mj, const char* tag, int* table) {
    char name[96];
    for (; mj != NULL; mj = DP(HSD_MatAnimJoint, mj->next)) {
        HSD_MatAnim* ma = DP(HSD_MatAnim, mj->matanim);
        for (; ma != NULL; ma = DP(HSD_MatAnim, ma->next)) {
            HSD_TexAnim* ta = DP(HSD_TexAnim, ma->texanim);
            for (; ta != NULL; ta = DP(HSD_TexAnim, ta->next)) {
                DiscU32* images = DP(DiscU32, ta->imagetbl);
                DiscU32* tluts = DP(DiscU32, ta->tluttbl);
                int tex_index = (*table)++;
                snprintf(name, sizeof name, "%s_tex%02d", tag, tex_index);
                keep_css_p2(tag, tex_index, ta);
                for (int i = 0; images != NULL && i < ta->n_imagetbl; i++) {
                    HSD_TlutDesc* tl =
                        (tluts != NULL && i < ta->n_tluttbl) ? DP(HSD_TlutDesc, tluts[i].v) : NULL;
                    emit(name, i, DP(HSD_ImageDesc, images[i].v), tl);
                }
            }
        }
        walk_matanim(DP(HSD_MatAnimJoint, mj->child), tag, table);
    }
}

/* One frame of a texture animation, with its palette when the image has one. */
static void css_frame(HSD_TexAnim* ta, int i, HSD_ImageDesc** img, HSD_TlutDesc** tlut) {
    DiscU32* images = DP(DiscU32, ta->imagetbl);
    DiscU32* tluts = DP(DiscU32, ta->tluttbl);
    *img = (images != NULL && i < ta->n_imagetbl) ? DP(HSD_ImageDesc, images[i].v) : NULL;
    *tlut = (tluts != NULL && i < ta->n_tluttbl) ? DP(HSD_TlutDesc, tluts[i].v) : NULL;
}

static void keep_frame(int which, HSD_ImageDesc* img, HSD_TlutDesc* tlut) {
    GcTexture tex;
    if (img == NULL) {
        return;
    }
    memset(&tex, 0, sizeof tex);
    tex.data = DP(const uint8_t, img->image_ptr);
    tex.width = img->width;
    tex.height = img->height;
    tex.format = (int)img->format;
    if (tlut != NULL) {
        tex.tlut = DP(const uint8_t, tlut->lut);
        tex.tlut_format = (int)tlut->fmt;
        tex.tlut_entries = tlut->n_entries;
    }
    desktop_melee_asset_css(which, &tex);
}

/* Stock P2 is css_menu_tex82 frame 0 (56x16). ACE's menu numbers it tex78; tex82 there
 * is P4, also 56x16. tex78 is visited first, so that frame, when it is 56x16 and not
 * P1's pixels, is the mod layout and tex82 is skipped. Otherwise tex82. P3 is neither
 * index. Akaneia's menu matches ACE. */
static void keep_css_p2(const char* tag, int tex_index, HSD_TexAnim* ta) {
    HSD_ImageDesc* img;
    HSD_TlutDesc* tlut;
    const void* pixels;
    if (s_css_p2_kept || strcmp(tag, "css_menu") != 0 || (tex_index != 78 && tex_index != 82)) {
        return;
    }
    css_frame(ta, 0, &img, &tlut);
    if (img == NULL || img->width != 56 || img->height != 16) {
        return;
    }
    pixels = DP(const uint8_t, img->image_ptr);
    if (pixels == NULL || pixels == s_css_p1_pixels) {
        return;
    }
    keep_frame(DESKTOP_MELEE_CSS_P2, img, tlut);
    s_css_p2_kept = true;
}

/* First frame of this joint's texture animation with this size, unless its pixels are
 * `skip` (the static image already kept for the other label). */
static void keep_label(HSD_MatAnimJoint* mj, int which, int w, int h, const void* skip) {
    if (mj == NULL) {
        return;
    }
    for (HSD_MatAnim* ma = DP(HSD_MatAnim, mj->matanim); ma != NULL; ma = DP(HSD_MatAnim, ma->next))
    {
        for (HSD_TexAnim* ta = DP(HSD_TexAnim, ma->texanim); ta != NULL;
             ta = DP(HSD_TexAnim, ta->next))
        {
            HSD_ImageDesc* img;
            HSD_TlutDesc* tlut;
            const void* pixels;
            css_frame(ta, 0, &img, &tlut);
            if (img == NULL || img->width != w || img->height != h) {
                continue;
            }
            pixels = DP(const uint8_t, img->image_ptr);
            if (pixels == NULL || pixels == skip) {
                continue;
            }
            keep_frame(which, img, tlut);
            return;
        }
    }
}

/* CPU is the 72x28 frame on the joint that owns css_menu 113 and 114 (not the static
 * HMN image). That joint's next is null, so P2 is not the following sibling. */
static void css_label_joints(HSD_Joint* joint, HSD_MatAnimJoint* mj, int* counter) {
    for (; joint != NULL;) {
        HSD_Joint* next = DP(HSD_Joint, joint->next);
        HSD_MatAnimJoint* mnext = mj != NULL ? DP(HSD_MatAnimJoint, mj->next) : NULL;
        int anchor = 0;
        const void* hmn_pixels = NULL;
        if (!(joint->flags & (JOBJ_PTCL | JOBJ_SPLINE))) {
            HSD_DObjDesc* dobj = DP(HSD_DObjDesc, joint->u.dobjdesc);
            for (; dobj != NULL; dobj = DP(HSD_DObjDesc, dobj->next)) {
                HSD_MObjDesc* mobj = DP(HSD_MObjDesc, dobj->mobjdesc);
                HSD_TObjDesc* tobj = mobj != NULL ? DP(HSD_TObjDesc, mobj->texdesc) : NULL;
                for (; tobj != NULL; tobj = DP(HSD_TObjDesc, tobj->next)) {
                    HSD_ImageDesc* img = DP(HSD_ImageDesc, tobj->imagedesc);
                    int index = (*counter)++;
                    if (img == NULL) {
                        continue;
                    }
                    if (index == 113 && img->width == 72 && img->height == 28) {
                        hmn_pixels = DP(const uint8_t, img->image_ptr);
                        anchor |= 1;
                    } else if (index == 114 && img->width == 56 && img->height == 16) {
                        s_css_p1_pixels = DP(const uint8_t, img->image_ptr);
                        anchor |= 2;
                    }
                }
            }
        }
        css_label_joints(DP(HSD_Joint, joint->child),
            mj != NULL ? DP(HSD_MatAnimJoint, mj->child) : NULL, counter);
        if (anchor == 3) {
            keep_label(mj, DESKTOP_MELEE_CSS_CPU, 72, 28, hmn_pixels);
        }
        joint = next;
        mj = mnext;
    }
}

static void walk_model(StaticModelDesc* model, const char* tag) {
    int counter = 0, table = 0;
    if (strcmp(tag, "css_menu") == 0) {
        int labels = 0;
        s_css_p1_pixels = NULL;
        s_css_p2_kept = false;
        css_label_joints(
            DP(HSD_Joint, model->joint), DP(HSD_MatAnimJoint, model->matanim_joint), &labels);
    }
    walk_joint(DP(HSD_Joint, model->joint), tag, &counter);
    walk_matanim(DP(HSD_MatAnimJoint, model->matanim_joint), tag, &table);
}

void desktop_melee_assets_scan_css(void) {
    HSD_Archive* archive = lbArchive_LoadArchive("MnSlChr.usd");
    struct MnSelectChrDataTable* table;
    if (archive == NULL) {
        return;
    }
    table = HSD_ArchiveGetPublicAs(struct MnSelectChrDataTable, archive, "MnSelectChrDataTable");
    if (table == NULL) {
        return;
    }
    walk_model(&table->models.background, "css_background");
    walk_model(&table->models.hand, "css_hand");
    walk_model(&table->models.token, "css_token");
    walk_model(&table->models.menu, "css_menu");
    walk_model(&table->models.press_start, "css_press_start");
    walk_model(&table->models.door, "css_door");
}

/* The title screen's logo and background (the Smash emblem lives here). */
static void scan_title(void) {
    HSD_Archive* archive = lbArchive_LoadArchive("GmTtAll.usd");
    static const char* const names[][2] = {
        {"TtlMoji_Top_joint", "TtlMoji_Top_matanim_joint"},
        {"TtlBg_Top_joint", "TtlBg_Top_matanim_joint"},
    };
    if (archive == NULL) {
        return;
    }
    for (int i = 0; i < 2; i++) {
        int counter = 0, table = 0;
        const char* tag = i == 0 ? "title_moji" : "title_bg";
        HSD_Joint* joint = HSD_ArchiveGetPublicAddress(archive, names[i][0]);
        HSD_MatAnimJoint* mat = HSD_ArchiveGetPublicAddress(archive, names[i][1]);
        walk_joint(joint, tag, &counter);
        walk_matanim(mat, tag, &table);
    }
}

/* ---- the character roster for the menu bar app -------------------------- */

/* The character select grid, in Melee's order (top, middle, bottom row):
 * character kind, the menu joint that holds its face icon, and the
 * announcer's name callout (sound id, as the select screen plays it). */
static const struct {
    u8 ckind;
    u8 joint;
    u16 name_sfx;
} roster[DESKTOP_MELEE_ROSTER_SIZE] = {
    {CKind_DrMario, ICONJOINT_DRMARIO, 0xC5},
    {CKind_Mario, ICONJOINT_MARIO, 0xCD},
    {CKind_Luigi, ICONJOINT_LUIGI, 0xCC},
    {CKind_Koopa, ICONJOINT_KOOPA, 0xCA},
    {CKind_Peach, ICONJOINT_PEACH, 0xD1},
    {CKind_Yoshi, ICONJOINT_YOSHI, 0xD7},
    {CKind_Donkey, ICONJOINT_DONKEY, 0xC4},
    {CKind_Captain, ICONJOINT_CAPTAIN, 0xC2},
    {CKind_Ganon, ICONJOINT_GANON, 0xD9},
    {CKind_Falco, ICONJOINT_FALCO, 0xC6},
    {CKind_Fox, ICONJOINT_FOX, 0xC7},
    {CKind_Ness, ICONJOINT_NESS, 0xD0},
    {CKind_PopoNana, ICONJOINT_POPONANA, 0xC8},
    {CKind_Kirby, ICONJOINT_KIRBY, 0xC9},
    {CKind_Samus, ICONJOINT_SAMUS, 0xD5},
    {CKind_Zelda, ICONJOINT_ZELDA, 0xD6},
    {CKind_Link, ICONJOINT_LINK, 0xCB},
    {CKind_CLink, ICONJOINT_CLINK, 0xC3},
    {CKind_Pichu, ICONJOINT_PICHU, 0xD2},
    {CKind_Pikachu, ICONJOINT_PIKACHU, 0xD3},
    {CKind_Purin, ICONJOINT_PURIN, 0xD4},
    {CKind_Mewtwo, ICONJOINT_MEWTWO, 0xCF},
    {CKind_GameWatch, ICONJOINT_GAMEWATCH, 0xD8},
    {CKind_Mars, ICONJOINT_MARS, 0xCE},
    {CKind_Emblem, ICONJOINT_EMBLEM, 0xDA},
};

/* The joint at a preorder index (how lb_80011E24 numbers a model's joints). */
static HSD_Joint* joint_at(HSD_Joint* joint, int target, int* counter) {
    for (; joint != NULL; joint = DP(HSD_Joint, joint->next)) {
        if ((*counter)++ == target) {
            return joint;
        }
        HSD_Joint* found = joint_at(DP(HSD_Joint, joint->child), target, counter);
        if (found != NULL) {
            return found;
        }
    }
    return NULL;
}

/* The face icon: the joint's 64x56 palette (CI8) texture; the icon joints
 * also carry a shared 64x56 intensity overlay, which is not the face. Searched
 * in the joint and below it. */
static bool icon_texture(HSD_Joint* joint, GcTexture* out) {
    if (joint == NULL) {
        return false;
    }
    if (!(joint->flags & (JOBJ_PTCL | JOBJ_SPLINE))) {
        HSD_DObjDesc* dobj = DP(HSD_DObjDesc, joint->u.dobjdesc);
        for (; dobj != NULL; dobj = DP(HSD_DObjDesc, dobj->next)) {
            HSD_MObjDesc* mobj = DP(HSD_MObjDesc, dobj->mobjdesc);
            HSD_TObjDesc* tobj = mobj != NULL ? DP(HSD_TObjDesc, mobj->texdesc) : NULL;
            for (; tobj != NULL; tobj = DP(HSD_TObjDesc, tobj->next)) {
                HSD_ImageDesc* img = DP(HSD_ImageDesc, tobj->imagedesc);
                HSD_TlutDesc* tlut = DP(HSD_TlutDesc, tobj->tlutdesc);
                if (img != NULL && img->width == 64 && img->height == 56 &&
                    img->format == GX_TF_C8 && tlut != NULL)
                {
                    memset(out, 0, sizeof *out);
                    out->data = DP(const uint8_t, img->image_ptr);
                    out->width = img->width;
                    out->height = img->height;
                    out->format = (int)img->format;
                    if (tlut != NULL) {
                        out->tlut = DP(const uint8_t, tlut->lut);
                        out->tlut_format = (int)tlut->fmt;
                        out->tlut_entries = tlut->n_entries;
                    }
                    return true;
                }
            }
        }
    }
    for (HSD_Joint* child = DP(HSD_Joint, joint->child); child != NULL;
         child = DP(HSD_Joint, child->next))
    {
        if (icon_texture(child, out)) {
            return true;
        }
    }
    return false;
}

/* The portrait table: the menu's texture animation with the most images. */
static HSD_TexAnim* portrait_texanim(HSD_MatAnimJoint* mj, HSD_TexAnim* best) {
    for (; mj != NULL; mj = DP(HSD_MatAnimJoint, mj->next)) {
        HSD_MatAnim* ma = DP(HSD_MatAnim, mj->matanim);
        for (; ma != NULL; ma = DP(HSD_MatAnim, ma->next)) {
            HSD_TexAnim* ta = DP(HSD_TexAnim, ma->texanim);
            for (; ta != NULL; ta = DP(HSD_TexAnim, ta->next)) {
                if (best == NULL || ta->n_imagetbl > best->n_imagetbl) {
                    best = ta;
                }
            }
        }
        best = portrait_texanim(DP(HSD_MatAnimJoint, mj->child), best);
    }
    return best;
}

/* Captures the image index the TIMG track yields at the requested frame. */
static void capture_timg(void* obj, enum_t type, HSD_ObjData* val) {
    if (type == HSD_A_T_TIMG) {
        *(int*)obj = (int)val->fv;
    }
}

/* The character select screen's portrait frame: the character's HUD index
 * (its external number, Sheik excluded) plus 30 per costume. */
static int portrait_frame(int ckind, int costume) {
    int hud = ckind < CKind_Seak ? ckind : ckind - 1;
    return hud + costume * 0x1E;
}

static void texture_of(HSD_TexAnim* ta, int index, GcTexture* out) {
    DiscU32* images = DP(DiscU32, ta->imagetbl);
    DiscU32* tluts = DP(DiscU32, ta->tluttbl);
    HSD_ImageDesc* img = DP(HSD_ImageDesc, images[index].v);
    HSD_TlutDesc* tlut =
        (tluts != NULL && index < ta->n_tluttbl) ? DP(HSD_TlutDesc, tluts[index].v) : NULL;
    memset(out, 0, sizeof *out);
    if (img == NULL) {
        return;
    }
    out->data = DP(const uint8_t, img->image_ptr);
    out->width = img->width;
    out->height = img->height;
    out->format = (int)img->format;
    if (tlut != NULL) {
        out->tlut = DP(const uint8_t, tlut->lut);
        out->tlut_format = (int)tlut->fmt;
        out->tlut_entries = tlut->n_entries;
    }
}

/* ---- a mod disc's select screen (m-ex) ------------------------------------ */

/* m-ex's own select screen data in MnSlChr (public "mexSelectChr"), as Melee Unlocked reads it
 * (sourceport/patches/melee-native.patch, mncharsel.c, MexSelectChr): an icon model and one texture
 * animation holding every portrait. */
typedef struct MexSelectChr {
    DISC_PTR(HSD_Joint) icon_joint; /* a root plus one joint per icon (preorder i + 1 = icon i) */
    DISC_PTR(HSD_AnimJoint) icon_animjoint;
    DISC_PTR(HSD_MatAnimJoint) icon_matanim;
    DISC_PTR(HSD_MatAnim) csp_matanim; /* every portrait; frame = external id + costume * stride */
    u32 csp_stride;
} DISC_STRUCT MexSelectChr;

static MexSelectChr* s_mex_select;
static HSD_TexAnim* s_mex_portraits;
static u16 s_added_sfx[DESKTOP_MELEE_ROSTER_MAX - DESKTOP_MELEE_ROSTER_SIZE];

/* The portrait for a character on a mod disc: m-ex keeps them all in its own animation, and the
 * retail one in MnSlChr then holds emblems. False on the 1.02 disc. */
static bool mex_portrait(int ckind, int costume, GcTexture* out) {
    const int ext = mu_ak_mex_external(ckind);
    int index = -1;
    HSD_AObj* aobj;
    if (s_mex_portraits == NULL || ext < 0) {
        return false;
    }
    aobj = HSD_AObjLoadDesc(DP(HSD_AObjDesc, s_mex_portraits->aobjdesc));
    if (aobj == NULL) {
        return false;
    }
    HSD_AObjReqAnim(aobj, (f32)(ext + costume * (int)s_mex_select->csp_stride));
    HSD_AObjInterpretAnim(aobj, &index, capture_timg);
    HSD_AObjRemove(aobj);
    if (index < 0 || index >= s_mex_portraits->n_imagetbl) {
        return false;
    }
    texture_of(s_mex_portraits, index, out);
    return out->data != NULL;
}

/* m-ex's select data, when the disc is a verified mod disc and MnSlChr carries it. */
static void mex_select_find(HSD_Archive* archive) {
    MexSelectChr* sel;
    HSD_MatAnim* csp;
    s_mex_select = NULL;
    s_mex_portraits = NULL;
    if (!mu_mex_active()) {
        return;
    }
    sel = HSD_ArchiveGetPublicAddress(archive, "mexSelectChr");
    csp = sel != NULL ? DP(HSD_MatAnim, sel->csp_matanim) : NULL;
    if (csp == NULL || sel->csp_stride == 0 || DP(HSD_TexAnim, csp->texanim) == NULL) {
        return;
    }
    s_mex_select = sel;
    s_mex_portraits = DP(HSD_TexAnim, csp->texanim);
}

/* The fighters a mod disc adds that this build can play (ported, MU_AK_READY), after Melee's
 * 25, in the disc's select grid order; a locked one is left out. Returns the roster size. */
static int load_added(void) {
    int n = DESKTOP_MELEE_ROSTER_SIZE;
    int ext, sfx;
    if (s_mex_select == NULL) {
        return n;
    }
    for (int icon = 0; n < DESKTOP_MELEE_ROSTER_MAX && mu_mex_css_icon(icon, &ext, &sfx); icon++) {
        const int ckind = mu_ak_ckind_from_mex(ext);
        const int costumes = gm_GetNumCostumesForCKind((u8)ckind);
        int counter = 0;
        GcTexture tex;
        if (!MU_AK_CKIND(ckind) || !mu_ak_ckind_selectable(ckind) || costumes <= 0) {
            continue;
        }
        memset(&tex, 0, sizeof tex);
        icon_texture(joint_at(DP(HSD_Joint, s_mex_select->icon_joint), icon + 1, &counter), &tex);
        desktop_melee_asset_roster(n, ckind, costumes, &tex);
        desktop_melee_asset_roster_name(n, mu_mex_fighter_name(ext));
        desktop_melee_asset_costumes(ckind, costumes);
        for (int c = 0; c < costumes && c < DESKTOP_MELEE_MAX_COSTUMES; c++) {
            if (mex_portrait(ckind, c, &tex)) {
                desktop_melee_asset_portrait(ckind, c, &tex);
            }
        }
        s_added_sfx[n - DESKTOP_MELEE_ROSTER_SIZE] = (u16)sfx;
        OSReport("desktop-melee: roster %d: %s, character kind %d, %d costumes\n", n,
            mu_mex_fighter_name(ext), ckind, costumes);
        n++;
    }
    return n;
}

void desktop_melee_assets_load_roster(void) {
    HSD_Archive* archive = lbArchive_LoadArchive("MnSlChr.usd");
    struct MnSelectChrDataTable* table;
    StaticModelDesc* menu;
    HSD_TexAnim* portraits;
    HSD_AObj* aobj;

    if (archive == NULL) {
        return;
    }
    table = HSD_ArchiveGetPublicAs(struct MnSelectChrDataTable, archive, "MnSelectChrDataTable");
    if (table == NULL) {
        return;
    }
    menu = &table->models.menu;
    mex_select_find(archive);
    portraits = portrait_texanim(DP(HSD_MatAnimJoint, menu->matanim_joint), NULL);
    aobj = portraits != NULL ? HSD_AObjLoadDesc(DP(HSD_AObjDesc, portraits->aobjdesc)) : NULL;

    /* Every playable kind, including Sheik, who has no tile of their own. */
    for (int ck = 0; ck < CKind_Playable_Count; ck++) {
        desktop_melee_asset_costumes(ck, gm_GetNumCostumesForCKind((u8)ck));
    }
    for (int i = 0; i < DESKTOP_MELEE_ROSTER_SIZE; i++) {
        int counter = 0;
        int ckind = roster[i].ckind;
        int costumes = gm_GetNumCostumesForCKind((u8)ckind);
        GcTexture icon;
        memset(&icon, 0, sizeof icon);
        icon_texture(joint_at(DP(HSD_Joint, menu->joint), roster[i].joint, &counter), &icon);
        desktop_melee_asset_roster(i, ckind, costumes, &icon);

        for (int c = 0; aobj != NULL && c < costumes && c < DESKTOP_MELEE_MAX_COSTUMES; c++) {
            int index = -1;
            GcTexture portrait;
            if (mex_portrait(ckind, c, &portrait)) {
                desktop_melee_asset_portrait(ckind, c, &portrait);
                continue;
            }
            HSD_AObjReqAnim(aobj, (f32)portrait_frame(ckind, c));
            HSD_AObjInterpretAnim(aobj, &index, capture_timg);
            if (index < 0 || index >= portraits->n_imagetbl) {
                continue;
            }
            texture_of(portraits, index, &portrait);
            desktop_melee_asset_portrait(ckind, c, &portrait);
        }
    }
    if (aobj != NULL) {
        HSD_AObjRemove(aobj);
    }
    load_added();
    /* Hand and menu hold the seven pieces. CPU is the joint that owns static P1 and HMN;
     * P2 is css_menu_tex78 or tex82. The rest match a tag and index. A different size is
     * dropped, so this walk does not decode the rest of the archive. */
    s_css_only = true;
    walk_model(&table->models.hand, "css_hand");
    walk_model(&table->models.menu, "css_menu");
    s_css_only = false;
}

/* ---- menu sounds ------------------------------------------------------- */

/* The character select screen's sound banks: menu sounds and the
 * announcer's character names. A match loads its own banks, so the idle
 * scene loads these each time it starts. */
void desktop_melee_assets_load_menu_sounds(void) {
    lbAudioAx_80026F2C(0x1E);
    lbAudioAx_8002702C(2, 8);
    lbAudioAx_80027168();
    lbAudioAx_80027648();
}

void desktop_melee_sound_menu(int kind) {
    if (kind >= 0 && kind <= 3) {
        lbAudioAx_80024030(kind);
    }
}

void desktop_melee_sound_announce(int roster_index) {
    if (roster_index >= 0 && roster_index < DESKTOP_MELEE_ROSTER_MAX) {
        /* An added fighter's call is its mod disc icon's, as m-ex's select screen plays it. */
        const int sfx = roster_index < DESKTOP_MELEE_ROSTER_SIZE ?
                            roster[roster_index].name_sfx :
                            s_added_sfx[roster_index - DESKTOP_MELEE_ROSTER_SIZE];
        int voice = lbAudioAx_80023870(sfx, 0x7F, 0x40, roster_index + 0x8A);
        if (getenv("DESKTOP_MELEE_DUMP") != NULL) {
            OSReport("desktop-melee: announce %d -> voice %d\n", roster_index, voice);
        }
    }
}

void desktop_melee_assets_scan_title(void) {
    scan_title();
}

/* Named pieces of the title logo (NTSC 1.02 layout): the Smash emblem (the
 * "O" of BROS.) and the "Melee" wordmark. */
void desktop_melee_assets_load_named(void) {
    static const struct NamedCapture captures[] = {
        {"title_moji", 31, "emblem"},
        {"title_moji", 27, "melee"},
        {NULL, 0, NULL},
    };
    s_capture = captures;
    scan_title();
    s_capture = NULL;
}
