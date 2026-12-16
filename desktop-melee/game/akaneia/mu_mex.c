/* SPDX-License-Identifier: GPL-3.0-or-later */
/* m-ex content, read natively from a verified mod disc.
 *
 * Ported from Melee Unlocked (sourceport/game/shim/mu_mex.c and mu_mex_data.h, commit
 * 6bd5b51516051761228e386d79a7589cb346fd0a), Copyright (C) 2026 Hero88go and the Melee Unlocked
 * contributors, GPL-3.0-or-later. Adaptations are listed in PORT_NOTES.md; the main one: Melee
 * Unlocked relocates MxDt.dat in place in a 32-bit addressable buffer. Here the file stays as the
 * disc has it, in host memory, and each pointer slot is resolved through the archive's own
 * relocation table (mex_ptr), so nothing needs MEM1.
 *
 * A disc built with m-ex carries MxDt.dat: an HSD archive whose one public object, "mexData",
 * holds the tables m-ex's engine reads instead of the game's fixed ones. Only the fighter tables
 * are read here (stages, music and menus are out of scope). */
#include "mu_mex.h"

#include <dolphin/dvd.h>
#include <dolphin/os.h>
#include <melee/ft/forward.h>
#include <melee/ft/ftdata.h>
#include <melee/ft/types.h>
#include <melee/lb/lbfile.h>

#include <stdlib.h>
#include <string.h>

#include "akaneia.h"
#include "desktop_melee_game.h"
#include "mu_ak_fighter.h"

extern Fighter_CostumeStrings* ftData_803C2360[FT_KIND_TABLE_MAX];

/* ---- MxDt.dat layout (big-endian; m-ex MexTK mxdt.h, checked by Melee Unlocked on Akaneia
 * 1.0.1 and ACE 2.0.0). A pointer slot is a DiscU32 holding a file offset: read it with MX(). */
typedef DiscU32 MexSlot;

typedef struct DISC_STRUCT MexMeta {
    u8 major, minor;
    u16 flags;
    u32 ft_internal, ft_external, css_icons, gr_internal, gr_external, sss_icons, ssm, bgm, effects,
        boot_scene, last_major, last_minor, trophies, trophy_sd;
} MexMeta;

typedef struct DISC_STRUCT MexCostumeFile {
    MexSlot file;
    MexSlot joint;
    MexSlot matanim;
    u32 visibility; /* the retail costume whose parts tables this costume reuses */
} MexCostumeFile;

typedef struct MexCostumeInfo {
    u8 count, red, blue, green;
} MexCostumeInfo;

typedef struct MexExtMap {
    u8 internal, sub, flags; /* external id -> internal fighter kind */
} MexExtMap;

typedef struct DISC_STRUCT MexPlFile {
    MexSlot file;   /* "PlWf.dat" */
    MexSlot symbol; /* "ftDataWolf" */
} MexPlFile;

typedef struct DISC_STRUCT MexItemLookup {
    u32 count;
    MexSlot ids; /* count big-endian u16 item kinds */
} MexItemLookup;

typedef struct DISC_STRUCT MexFtDemo {
    MexSlot result, intro, ending, wait;
} MexFtDemo;

typedef struct DISC_STRUCT MexSsmFile {
    u8 ssm_id;
    u8 pad[3];
    u32 x04, x08, x0C;
} MexSsmFile;

/* MexData.fighter; the index of each field is its m-ex table number. */
typedef struct DISC_STRUCT MexFighter {
    MexSlot names;                         /* 0 [external] display names */
    MexSlot pl_files;                      /* 1 [internal] MexPlFile */
    MexSlot insignia;                      /* 2 [external] emblem frame */
    MexSlot ext_map;                       /* 3 [external] MexExtMap */
    MexSlot costume_info;                  /* 4 [external] MexCostumeInfo */
    MexSlot costume_files;                 /* 5 [internal] -> MexCostumeFile[costume] */
    MexSlot ftdemo;                        /* 6 [internal] -> MexFtDemo */
    MexSlot anim_files;                    /* 7 [internal] PlXxAJ.dat */
    MexSlot anim_num;                      /* 8 [internal] two big-endian words each: {0, count} */
    MexSlot effect_index;                  /* 9 [internal] the fighter's effect file */
    MexSlot result_file;                   /* 10 [external] */
    MexSlot result_scale;                  /* 11 [external] big-endian floats */
    MexSlot victory_theme;                 /* 12 [external] big-endian words */
    MexSlot announcer_call;                /* 13 [external] big-endian words */
    MexSlot ssm_files;                     /* 14 [external, see mu_mex_fighter_ssm] MexSsmFile */
    MexSlot costume_pointers, ft_archives; /* 15, 16 runtime */
    MexSlot walljump;                      /* 17 [internal] */
    MexSlot rst_runtime;                   /* 18 runtime */
    MexSlot item_lookup;                   /* 19 [internal] MexItemLookup: the fighter's articles */
    MexSlot target_stage;                  /* 20 [external] */
} MexFighter;

typedef struct DISC_STRUCT MexEffectFile {
    MexSlot file;   /* "EfWfData.dat" */
    MexSlot symbol; /* "effWolfDataTable" */
    u32 runtime;
} MexEffectFile;

typedef struct DISC_STRUCT MexSsm {
    MexSlot files; /* file name, no folder ("wolf.ssm") */
    MexSlot sizes; /* {sample data bytes, flag}, two big-endian words per bank */
    MexSlot rows;  /* {group, load priority, unload priority, pitch threshold} */
    MexSlot runtime;
} MexSsm;

typedef struct DISC_STRUCT MexKirby {
    MexSlot cap_files; /* [internal] MexPlFile {hat file, its symbol} */
    MexSlot x4;
    MexSlot costume_files;
    MexSlot costume_runtime;
    MexSlot effect_ids; /* [internal] the effect file loaded with the hat, 0xFF none */
    MexSlot x14;
} MexKirby;

typedef struct DISC_STRUCT MexData {
    MexSlot metadata;
    MexSlot menu;
    MexSlot fighter;
    MexSlot fighter_function; /* [ftFunction index] -> [internal] console addresses */
    MexSlot ssm;
    MexSlot music;
    MexSlot effect; /* -> {MexEffectFile* files} */
    MexSlot item;
    MexSlot kirby;
    MexSlot kirby_function;
    MexSlot stage;
    MexSlot stage_desc;
} MexData;

/* The HSD archive header, big-endian. */
typedef struct DISC_STRUCT MexArchiveHeader {
    u32 file_size, data_size, nb_reloc, nb_public, nb_extern;
    u8 pad[12];
} MexArchiveHeader;

/* ---- the file ---- */
#define MEX_MAX_COSTUMES 255
/* The most fighters an MxDt may list (Akaneia 1.0.1 has 41, ACE 2.0.0 has 65). Ids past it would
 * not fit the signed bytes that hold them. */
#define MEX_MAX_EXTERNAL 127
#define MEX_KINDS FT_KIND_TABLE_MAX

static u8* mex_file;  /* MxDt.dat as the disc has it (host memory) */
static u8* mex_base;  /* its data section: every offset is from here */
static u32 mex_size;  /* the data section's size */
static u8* mex_reloc; /* one bit per 4-byte word of the data section: a pointer slot */
static MexData* mex;  /* the root; NULL on the 1.02 disc */

/* Segment scale compensation in HSD_JObjMakeMatrix (m-ex's hook at 0x8036F3FC): on once an
 * Akaneia disc's fighters are in use (mu_ak_apply), never on the 1.02 disc. */
int mu_mex_jobj_scale_compensate;
static int mex_ext_count;
static int mex_tried;

static u8 mex_widened[MEX_KINDS];
static u8 mex_costume_count[MEX_KINDS];
static u8 mex_vis[MEX_KINDS][MEX_MAX_COSTUMES];
static UnkCostumeStruct* mex_costume_pool[MEX_KINDS];
static Fighter_CostumeStrings* mex_costume_strings[MEX_KINDS];

/* The object a pointer slot of MxDt.dat points at, NULL when the slot is not a relocated pointer
 * (m-ex leaves an empty entry 0) or points outside the data section. Melee Unlocked's mex_ptr_ok
 * check (a table entry that holds a file name's bytes stopped the game) is this range test. */
static void* mex_ptr(const MexSlot* slot) {
    const u8* at = (const u8*)slot;
    size_t word;
    u32 off;
    if (mex_base == NULL || at < mex_base || at + 4 > mex_base + mex_size) {
        return NULL;
    }
    word = (size_t)(at - mex_base) / 4;
    if (((size_t)(at - mex_base) & 3) != 0 || !(mex_reloc[word / 8] & (1u << (word % 8)))) {
        return NULL;
    }
    off = slot->v;
    return off < mex_size ? mex_base + off : NULL;
}
#define MX(T, slot) ((T*)mex_ptr(&(slot)))

static u32 mex_be32(const u8* p) {
    return (u32)p[0] << 24 | (u32)p[1] << 16 | (u32)p[2] << 8 | p[3];
}

static MexMeta* mex_meta(void) {
    return mex != NULL ? MX(MexMeta, mex->metadata) : NULL;
}

static MexFighter* mex_fighter(void) {
    return mex != NULL ? MX(MexFighter, mex->fighter) : NULL;
}

int mu_mex_active(void) {
    return mex != NULL;
}

int mu_mex_fighter_internal_count(void) {
    return mex != NULL ? (int)mex_meta()->ft_internal : 0;
}

int mu_mex_fighter_external_count(void) {
    return mex != NULL ? mex_ext_count : 0;
}

static int mex_internal_ok(int mex_internal) {
    return mex != NULL && mex_internal >= 0 && mex_internal < mu_mex_fighter_internal_count();
}

static int mex_external_ok(int ext) {
    return mex != NULL && ext >= 0 && ext < mex_ext_count;
}

/* A string a slot names, NULL when empty. */
static const char* mex_str(const MexSlot* slot) {
    const char* s = (const char*)mex_ptr(slot);
    return s != NULL && s[0] != '\0' ? s : NULL;
}

static const char* mex_name(int ext) {
    MexSlot* names = MX(MexSlot, mex_fighter()->names);
    const char* name = names != NULL ? mex_str(&names[ext]) : NULL;
    return name != NULL ? name : "?";
}

int mu_mex_special_kind_shift(void) {
    int shift;
    if (mex == NULL) {
        return 0;
    }
    shift = (int)mex_meta()->ft_internal - Ft_Kind_Max;
    return shift > 0 ? shift : 0;
}

/* The archive's public "mexData" object, with the relocation bitmap built. 0 when the file is not
 * a usable archive. */
static int mex_parse(size_t length) {
    const MexArchiveHeader* h = (const MexArchiveHeader*)mex_file;
    u32 data_size, nb_reloc, nb_public, nb_extern, i;
    const u8* reloc;
    const u8* roots;
    const char* strings;
    size_t strings_at;
    if (length < sizeof *h || h->file_size != length) {
        return 0;
    }
    data_size = h->data_size;
    nb_reloc = h->nb_reloc;
    nb_public = h->nb_public;
    nb_extern = h->nb_extern;
    strings_at =
        0x20 + (size_t)data_size + 4 * (size_t)nb_reloc + 8 * ((size_t)nb_public + nb_extern);
    if (data_size > length || strings_at > length) {
        return 0;
    }
    mex_base = mex_file + 0x20;
    mex_size = data_size;
    mex_reloc = calloc(data_size / 32 + 1, 1);
    if (mex_reloc == NULL) {
        return 0;
    }
    reloc = mex_base + data_size;
    for (i = 0; i < nb_reloc; i++) {
        const u32 off = mex_be32(reloc + 4 * i);
        if (off + 4 <= data_size && (off & 3) == 0) {
            mex_reloc[off / 32] |= (u8)(1u << ((off / 4) % 8));
        }
    }
    roots = reloc + 4 * (size_t)nb_reloc;
    strings = (const char*)mex_file + strings_at;
    for (i = 0; i < nb_public; i++) {
        const u32 obj = mex_be32(roots + 8 * i);
        const u32 name = mex_be32(roots + 8 * i + 4);
        if (strings_at + name < length && obj < data_size && strcmp(strings + name, "mexData") == 0)
        {
            mex = (MexData*)(mex_base + obj);
            return 1;
        }
    }
    return 0;
}

static void mex_log_fighters(void) {
    MexFighter* ft = mex_fighter();
    MexPlFile* files = MX(MexPlFile, ft->pl_files);
    int i;
    for (i = 0; i < mu_mex_fighter_internal_count(); i++) {
        const int ext = mu_mex_external_of_internal(i);
        const char* file = files != NULL ? mex_str(&files[i].file) : NULL;
        OSReport("[mex] fighter %d: %s (%s), external %d\n", i, ext >= 0 ? mex_name(ext) : "-",
            file != NULL ? file : "no file", ext);
    }
}

static void mex_load(void) {
    MexMeta* meta;
    size_t length;
    mex_tried = 1;
    if (DVDConvertPathToEntrynum("MxDt.dat") < 0) {
        OSReport("[mex] the mod disc has no MxDt.dat; no added fighters\n");
        return;
    }
    length = lbFileGetSize("MxDt.dat");
    if (length == 0 || length > 16 * 1024 * 1024) {
        OSReport("[mex] MxDt.dat is %u bytes; not read\n", (unsigned)length);
        return;
    }
    /* m-ex keeps its tables for the whole session, so the file lives outside the scene heaps. */
    mex_file = malloc((length + 31) & ~(size_t)31);
    if (mex_file == NULL) {
        return;
    }
    lbFile_8001668C("MxDt.dat", mex_file, &length);
    if (!mex_parse(length) || MX(MexMeta, mex->metadata) == NULL ||
        MX(MexFighter, mex->fighter) == NULL)
    {
        OSReport("[mex] MxDt.dat has no usable mexData; no added fighters\n");
        mex = NULL;
        return;
    }
    meta = mex_meta();
    if (meta->major != 1 || meta->ft_external == 0 || meta->ft_external > MEX_MAX_EXTERNAL ||
        meta->ft_internal > MEX_MAX_EXTERNAL || meta->ft_internal < Ft_Kind_Max)
    {
        OSReport("[mex] MxDt.dat version %d.%d with %u fighters is not supported\n", meta->major,
            meta->minor, (unsigned)meta->ft_external);
        mex = NULL;
        return;
    }
    mex_ext_count = (int)meta->ft_external;
    OSReport("[mex] MxDt.dat %d.%d: %u internal fighters, %u external, %u effect files, %u sound "
             "banks\n",
        meta->major, meta->minor, (unsigned)meta->ft_internal, (unsigned)meta->ft_external,
        (unsigned)meta->effects, (unsigned)meta->ssm);
    mex_log_fighters();
}

void mu_mex_boot(void) {
    if (mex_tried || desktop_melee_mod_disc() == NULL) {
        return;
    }
    mex_load();
    mu_ak_apply();
}

/* ---- costumes ---- */

static void mex_commit_costumes(int kind, int count) {
    mex_costume_count[kind] = (u8)count;
    CostumeListsForeachCharacter[kind].costume_list = mex_costume_pool[kind];
    CostumeListsForeachCharacter[kind].numCostumes = (u8)count;
    ftData_803C2360[kind] = mex_costume_strings[kind];
    mex_widened[kind] = 1;
}

int mu_mex_ak_costumes(int kind, int mex_internal) {
    MexFighter* ft;
    MexSlot* files;
    MexCostumeFile* list;
    MexCostumeInfo* info;
    int ext, count, c;
    if (mex == NULL || !MU_AK_KIND(kind) || !mex_internal_ok(mex_internal) || mex_widened[kind]) {
        return 0;
    }
    ft = mex_fighter();
    files = MX(MexSlot, ft->costume_files);
    info = MX(MexCostumeInfo, ft->costume_info);
    ext = mu_mex_external_of_internal(mex_internal);
    if (files == NULL || info == NULL || ext < 0 ||
        (list = MX(MexCostumeFile, files[mex_internal])) == NULL)
    {
        return 0;
    }
    if (mex_costume_pool[kind] == NULL) {
        mex_costume_pool[kind] = calloc(MEX_MAX_COSTUMES, sizeof(UnkCostumeStruct));
        mex_costume_strings[kind] = calloc(MEX_MAX_COSTUMES, sizeof(Fighter_CostumeStrings));
        if (mex_costume_pool[kind] == NULL || mex_costume_strings[kind] == NULL) {
            return 0;
        }
    }
    count = info[ext].count < MEX_MAX_COSTUMES ? info[ext].count : MEX_MAX_COSTUMES;
    for (c = 0; c < count; c++) {
        const u32 vis = list[c].visibility;
        const char* file = mex_str(&list[c].file);
        const char* joint = mex_str(&list[c].joint);
        if (file == NULL || joint == NULL || DVDConvertPathToEntrynum(lbFileGetFullName(file)) < 0)
        {
            OSReport("[mex] %s costume %d: file %s is not on the disc; stopping at %d costumes\n",
                mex_name(ext), c, file != NULL ? file : "(none)", c);
            break;
        }
        mex_costume_strings[kind][c].dat_filename = (char*)file;
        mex_costume_strings[kind][c].joint_name = (char*)joint;
        mex_costume_strings[kind][c].matanim_joint_name = (char*)mex_str(&list[c].matanim);
        mex_vis[kind][c] = vis < 256 ? (u8)vis : 0;
    }
    if (c == 0) {
        return 0;
    }
    memset(mex_costume_pool[kind], 0, MEX_MAX_COSTUMES * sizeof(UnkCostumeStruct));
    mex_commit_costumes(kind, c);
    return c;
}

int mu_mex_parts_costume(int kind, int costume) {
    if (kind >= 0 && kind < MEX_KINDS && mex_widened[kind] && costume >= 0 &&
        costume < mex_costume_count[kind])
    {
        return mex_vis[kind][costume];
    }
    return costume;
}

int mu_mex_costume_info(int ckind, int which) {
    MexCostumeInfo* info;
    int kind, ext;
    if (!MU_AK_CKIND(ckind) || mex == NULL) {
        return -1;
    }
    kind = MU_AK_KIND_BASE + (ckind - MU_AK_CKIND_BASE);
    ext = mu_ak_mex_external(ckind);
    if (ext < 0 || ext >= mex_ext_count || !mex_widened[kind]) {
        return 0;
    }
    info = &MX(MexCostumeInfo, mex_fighter()->costume_info)[ext];
    switch (which) {
    case 0:
        return mex_costume_count[kind];
    case 1:
        return info->red < mex_costume_count[kind] ? info->red : 0;
    case 2:
        return info->blue < mex_costume_count[kind] ? info->blue : 0;
    default:
        return info->green < mex_costume_count[kind] ? info->green : 0;
    }
}

/* ---- the tables behind the fighters m-ex adds ---- */

/* The character select block (m-ex MEXMenu.css): the icons follow the name and mode blocks at
 * 0xDC, 0x1C bytes each, laid out as the retail CSSIcon (as Melee Unlocked's mu_mex_css_icons
 * reads them). */
#define MEX_CSS_ICONS_AT 0xDC
#define MEX_CSS_ICON_SIZE 0x1C

int mu_mex_css_icon(int icon, int* ext, int* sfx) {
    const MexSlot* menu = mex != NULL ? MX(MexSlot, mex->menu) : NULL;
    const u8* table = menu != NULL ? MX(u8, menu[1]) : NULL;
    const u8* in;
    if (table == NULL || icon < 0 || (u32)icon >= mex_meta()->css_icons) {
        return 0;
    }
    in = table + MEX_CSS_ICONS_AT + (size_t)icon * MEX_CSS_ICON_SIZE;
    if (in + MEX_CSS_ICON_SIZE > mex_base + mex_size) {
        return 0;
    }
    *ext = in[1];
    *sfx = (int)mex_be32(in + 8);
    return 1;
}

int mu_mex_insignia(int ext) {
    u8* bytes;
    if (!mex_external_ok(ext) || (bytes = MX(u8, mex_fighter()->insignia)) == NULL) {
        return 0;
    }
    return bytes[ext];
}

const char* mu_mex_fighter_file(int mex_internal) {
    MexPlFile* files;
    if (!mex_internal_ok(mex_internal) || (files = MX(MexPlFile, mex_fighter()->pl_files)) == NULL)
    {
        return NULL;
    }
    return mex_str(&files[mex_internal].file);
}

const char* mu_mex_fighter_symbol(int mex_internal) {
    MexPlFile* files;
    if (!mex_internal_ok(mex_internal) || (files = MX(MexPlFile, mex_fighter()->pl_files)) == NULL)
    {
        return NULL;
    }
    return mex_str(&files[mex_internal].symbol);
}

/* m-ex's default for ftFunction slot `table` of an internal fighter: a console address (a retail
 * function or table), 0 when empty. Only compared, never called. */
unsigned int mu_mex_fighter_function(int table, int mex_internal) {
    MexSlot* tables;
    const u8* words;
    if (!mex_internal_ok(mex_internal) || table < 0 || table >= 64 ||
        (tables = MX(MexSlot, mex->fighter_function)) == NULL)
    {
        return 0;
    }
    words = MX(u8, tables[table]);
    return words != NULL ? mex_be32(words + 4 * mex_internal) : 0;
}

const char* mu_mex_fighter_anim_file(int mex_internal) {
    MexSlot* files;
    if (!mex_internal_ok(mex_internal) || (files = MX(MexSlot, mex_fighter()->anim_files)) == NULL)
    {
        return NULL;
    }
    return mex_str(&files[mex_internal]);
}

int mu_mex_fighter_anim_count(int mex_internal) {
    const u8* words;
    if (!mex_internal_ok(mex_internal) || (words = MX(u8, mex_fighter()->anim_num)) == NULL) {
        return 0;
    }
    /* {loaded data (0 on the disc), count}: eight bytes per fighter. */
    return (int)mex_be32(words + 8 * mex_internal + 4);
}

int mu_mex_fighter_effect_file(int mex_internal) {
    const u8* bytes;
    if (!mex_internal_ok(mex_internal) || (bytes = MX(u8, mex_fighter()->effect_index)) == NULL) {
        return -1;
    }
    return bytes[mex_internal];
}

int mu_mex_effect_file(int index, const char** file, const char** symbol) {
    MexSlot* effect;
    MexEffectFile* files;
    const char* name;
    const char* table;
    if (mex == NULL || index < 0 || index >= (int)mex_meta()->effects ||
        (effect = MX(MexSlot, mex->effect)) == NULL ||
        (files = MX(MexEffectFile, effect[0])) == NULL)
    {
        return 0;
    }
    name = mex_str(&files[index].file);
    table = mex_str(&files[index].symbol);
    if (name == NULL || table == NULL || DVDConvertPathToEntrynum(lbFileGetFullName(name)) < 0) {
        return 0;
    }
    *file = name;
    *symbol = table;
    return 1;
}

const char* mu_mex_fighter_demo(int mex_internal, int which) {
    MexSlot* demos;
    MexFtDemo* demo;
    if (!mex_internal_ok(mex_internal) || which < 0 || which > 3 ||
        (demos = MX(MexSlot, mex_fighter()->ftdemo)) == NULL ||
        (demo = MX(MexFtDemo, demos[mex_internal])) == NULL)
    {
        return NULL;
    }
    switch (which) {
    case 0:
        return mex_str(&demo->result);
    case 1:
        return mex_str(&demo->intro);
    case 2:
        return mex_str(&demo->ending);
    default:
        return mex_str(&demo->wait);
    }
}

/* Indexed by the EXTERNAL fighter id, like the retail table it replaces (Melee Unlocked: the m-ex
 * header says internal; the disc and every m-ex reader say external). */
int mu_mex_fighter_ssm(int ext) {
    MexSsmFile* files;
    if (!mex_external_ok(ext) || (files = MX(MexSsmFile, mex_fighter()->ssm_files)) == NULL) {
        return -1;
    }
    return files[ext].ssm_id;
}

int mu_mex_ssm_count(void) {
    return mex != NULL ? (int)mex_meta()->ssm : 0;
}

int mu_mex_ssm_bank(int id, const char** file, unsigned int* size, signed char row[4]) {
    MexSsm* ssm;
    MexSlot* files;
    const u8* sizes;
    const u8* rows;
    const char* name;
    if (mex == NULL || id < 0 || id >= mu_mex_ssm_count() || (ssm = MX(MexSsm, mex->ssm)) == NULL ||
        (files = MX(MexSlot, ssm->files)) == NULL || (sizes = MX(u8, ssm->sizes)) == NULL ||
        (rows = MX(u8, ssm->rows)) == NULL || (name = mex_str(&files[id])) == NULL)
    {
        return 0;
    }
    *file = name;
    *size = mex_be32(sizes + 8 * id);
    row[0] = (signed char)rows[4 * id];
    row[1] = (signed char)rows[4 * id + 1];
    row[2] = (signed char)rows[4 * id + 2];
    row[3] = (signed char)rows[4 * id + 3];
    return 1;
}

int mu_mex_fighter_walljump(int mex_internal) {
    const u8* bytes;
    if (!mex_internal_ok(mex_internal) || (bytes = MX(u8, mex_fighter()->walljump)) == NULL) {
        return -1;
    }
    return bytes[mex_internal];
}

const char* mu_mex_fighter_name(int ext) {
    return mex_external_ok(ext) ? mex_name(ext) : NULL;
}

const char* mu_mex_fighter_result_file(int ext) {
    MexSlot* files;
    const char* file;
    if (!mex_external_ok(ext) || (files = MX(MexSlot, mex_fighter()->result_file)) == NULL) {
        return NULL;
    }
    /* Only a file the disc has: the results screen opens it without a check. */
    file = mex_str(&files[ext]);
    if (file == NULL || DVDConvertPathToEntrynum(lbFileGetFullName(file)) < 0) {
        return NULL;
    }
    return file;
}

float mu_mex_fighter_result_scale(int ext) {
    const u8* words;
    u32 bits;
    float value;
    if (!mex_external_ok(ext) || (words = MX(u8, mex_fighter()->result_scale)) == NULL) {
        return 1.0f;
    }
    bits = mex_be32(words + 4 * ext);
    memcpy(&value, &bits, 4);
    return value;
}

int mu_mex_fighter_victory_theme(int ext) {
    const u8* words;
    if (!mex_external_ok(ext) || (words = MX(u8, mex_fighter()->victory_theme)) == NULL) {
        return -1;
    }
    return (int)mex_be32(words + 4 * ext);
}

int mu_mex_fighter_announcer(int ext) {
    const u8* words;
    if (!mex_external_ok(ext) || (words = MX(u8, mex_fighter()->announcer_call)) == NULL) {
        return -1;
    }
    return (int)mex_be32(words + 4 * ext);
}

int mu_mex_external_of_internal(int mex_internal) {
    MexExtMap* map;
    int ext;
    if (!mex_internal_ok(mex_internal) || (map = MX(MexExtMap, mex_fighter()->ext_map)) == NULL) {
        return -1;
    }
    for (ext = 0; ext < mex_ext_count; ext++) {
        if (map[ext].internal == mex_internal) {
            return ext;
        }
    }
    return -1;
}

int mu_mex_internal_of_external(int ext) {
    MexExtMap* map;
    if (!mex_external_ok(ext) || (map = MX(MexExtMap, mex_fighter()->ext_map)) == NULL) {
        return -1;
    }
    return map[ext].internal;
}

int mu_mex_fighter_item(int mex_internal, int local) {
    MexItemLookup* lookup;
    const u8* ids;
    if (!mex_internal_ok(mex_internal) || local < 0 ||
        (lookup = MX(MexItemLookup, mex_fighter()->item_lookup)) == NULL ||
        (u32)local >= lookup[mex_internal].count)
    {
        return -1;
    }
    ids = MX(u8, lookup[mex_internal].ids);
    return ids != NULL ? (int)(ids[2 * local] << 8 | ids[2 * local + 1]) : -1;
}

int mu_mex_kirby_cap(int mex_internal, const char** file, const char** symbol) {
    MexKirby* kirby;
    MexPlFile* files;
    const char* name;
    const char* data;
    if (!mex_internal_ok(mex_internal) || (kirby = MX(MexKirby, mex->kirby)) == NULL ||
        (files = MX(MexPlFile, kirby->cap_files)) == NULL)
    {
        return 0;
    }
    name = mex_str(&files[mex_internal].file);
    data = mex_str(&files[mex_internal].symbol);
    if (name == NULL || data == NULL || DVDConvertPathToEntrynum(lbFileGetFullName(name)) < 0) {
        return 0;
    }
    *file = name;
    *symbol = data;
    return 1;
}

int mu_mex_kirby_effect_file(int mex_internal) {
    MexKirby* kirby;
    const u8* bytes;
    if (!mex_internal_ok(mex_internal) || (kirby = MX(MexKirby, mex->kirby)) == NULL ||
        (bytes = MX(u8, kirby->effect_ids)) == NULL)
    {
        return -1;
    }
    return bytes[mex_internal];
}

/* ---- PlCo.dat ---- */

void desktop_melee_ak_plco(DiscU32** parts_table, DiscU32** table_804D6540) {
    /* With room for the added fighters' entries, copied to their native kinds. */
    static DiscU32 parts[FT_KIND_TABLE_MAX];
    static DiscU32 slots[FT_KIND_TABLE_MAX];
    const int shift = mu_mex_special_kind_shift();
    int k;
    if (shift <= 0 || *parts_table == NULL || *table_804D6540 == NULL) {
        return;
    }
    for (k = 0; k < Ft_Kind_Max; k++) {
        const int from = k < Ft_Kind_MasterH ? k : k + shift;
        parts[k] = (*parts_table)[from];
        slots[k] = (*table_804D6540)[from];
    }
    /* m-ex entry Ft_Kind_MasterH + n is native kind MU_AK_KIND_BASE + n. */
    for (k = 0; k < shift && k < MU_AK_KIND_SLOTS; k++) {
        parts[MU_AK_KIND_BASE + k] = (*parts_table)[Ft_Kind_MasterH + k];
        slots[MU_AK_KIND_BASE + k] = (*table_804D6540)[Ft_Kind_MasterH + k];
    }
    /* The entry after the last fighter is the shared skeleton of the animations every fighter file
     * marks with kind 33 (the thrown animations). The disc keeps it behind the special fighters;
     * the animation code indexes it as Ft_Kind_None. */
    parts[Ft_Kind_None] = (*parts_table)[Ft_Kind_None + shift];
    slots[Ft_Kind_None] = (*table_804D6540)[Ft_Kind_None + shift];
    *parts_table = parts;
    *table_804D6540 = slots;
}
