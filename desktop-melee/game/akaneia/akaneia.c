/* SPDX-License-Identifier: GPL-3.0-or-later */
/* The decomp's hooks into the Akaneia layer (akaneia.h). Each one does nothing on the 1.02 disc.
 *
 * desktop_melee_ak_reset_files is ported from Melee Unlocked's ft/ftdata.c ft_800852B0 hunk
 * (sourceport/patches/melee-native.patch, commit 6bd5b51516051761228e386d79a7589cb346fd0a),
 * Copyright (C) 2026 Hero88go and the Melee Unlocked contributors, GPL-3.0-or-later. */
#include "akaneia.h"

#include <dolphin/dvd.h>
#include <dolphin/os.h>
#include <melee/ft/ftdata.h>
#include <melee/ft/types.h>
#include <sysdolphin/baselib/archive.h>

#include "desktop_melee_game.h"
#include "mu_ak_fighter.h"
#include "mu_mex.h"

#include <stdio.h>

void desktop_melee_ak_boot(void) {
    /* At the first major mode, where disc reads complete (they do not at boot), and before
     * anything reads a per-kind table. Reads MxDt.dat once; later calls return at once. */
    mu_mex_boot();
}

/* PlCo.dat's data block, where every CPU list of its tables lives. */
static const u8* plco_start;
static const u8* plco_end;

void desktop_melee_ak_plco_archive(HSD_Archive* archive) {
    plco_start = archive != NULL ? archive->data : NULL;
    plco_end = archive != NULL ? archive->data + archive->header.data_size : NULL;
}

void* desktop_melee_ak_cpu_list(u32 row) {
    /* Zeros end every list walk at once (Melee Unlocked's mu_ak_cpu_list). */
    static u64 empty[0x80];
    static int reported;
    u8* list = DP(u8, row);
    if (desktop_melee_mod_disc() == NULL || list == NULL || plco_start == NULL ||
        (list >= plco_start && list < plco_end))
    {
        return list;
    }
    if (!reported) {
        reported = 1;
        OSReport("[ak] CPU table row %08X is no list in PlCo.dat; read as an empty list\n",
            (unsigned)row);
    }
    return empty;
}

void desktop_melee_ak_reset_files(void) {
    int i, c;
    for (i = MU_AK_KIND_BASE; i < FT_KIND_TABLE_MAX; ++i) {
        struct UnkCostumeList* list = &CostumeListsForeachCharacter[i];
        gFtDataList[i] = NULL;
        /* An empty slot has no costume list. */
        for (c = 0; list->costume_list != NULL && c < (int)list->numCostumes; ++c) {
            list->costume_list[c].joint = NULL;
            list->costume_list[c].pad_x8 = 0;
        }
        ftData_Table_Unk0[i].data = NULL;
        ftData_UnkIntPairs[i].data = NULL;
    }
}

void desktop_melee_ak_ssm_sizes(const char* const* files, u32 (*sizes)[2], int count) {
    /* m-ex sizes every bank from its own table; at this point (audio init, before the first
     * major mode) MxDt.dat is not read yet, so the size comes from the file itself: an .ssm
     * starts with its header size and its sample size. Akaneia 1.0.1's nr_name.ssm holds 471168
     * sample bytes against the retail 335552, which overflowed its resident bank. Sizes only
     * grow, so every retail bank still fits. */
    /* The game reads a bank from /audio/us/ or /audio/ by the saved language, not known yet
     * here: both are read and the larger size kept. */
    static const char* const dirs[] = {"/audio/us/", "/audio/"};
    int i, d;
    if (desktop_melee_mod_disc() == NULL) {
        return;
    }
    for (i = 0; i < count; i++) {
        if (files[i] == NULL) {
            continue;
        }
        for (d = 0; d < 2; d++) {
            char path[64];
            DVDFileInfo info;
            u8 header[32] ATTRIBUTE_ALIGN(32);
            u32 size;
            snprintf(path, sizeof path, "%s%s", dirs[d], files[i]);
            if (DVDConvertPathToEntrynum(path) < 0 || !DVDOpen(path, &info)) {
                continue;
            }
            if (DVDReadPrio(&info, header, sizeof header, 0, 2) == (s32)sizeof header) {
                size =
                    (u32)header[4] << 24 | (u32)header[5] << 16 | (u32)header[6] << 8 | header[7];
                if (size > sizes[i][0]) {
                    OSReport("[ak] sound: %s holds %u sample bytes (retail %u)\n", path,
                        (unsigned)size, (unsigned)sizes[i][0]);
                    sizes[i][0] = size;
                }
            }
            DVDClose(&info);
        }
    }
}

int desktop_melee_ak_dev_ckind(int port) {
    const char* file = desktop_melee_ak_dev_port(port);
    int ckind;
    if (file == NULL) {
        return -1;
    }
    ckind = mu_ak_ckind_of_file(file);
    if (ckind < 0) {
        OSReport("[ak] DESKTOP_MELEE_AK_P%d=%s: no selectable added fighter has that file\n",
            port + 1, file);
        return -1;
    }
    OSReport("[ak] DESKTOP_MELEE_AK_P%d=%s: character kind %d\n", port + 1, file, ckind);
    return ckind;
}

int desktop_melee_ak_dev_color(int port, int ckind) {
    const int costume = desktop_melee_ak_dev_costume(port);
    const int count = mu_mex_costume_info(ckind, 0);
    if (costume < 0) {
        return -1;
    }
    if (costume >= count) {
        OSReport("[ak] DESKTOP_MELEE_AK_P%d: costume %d, but character kind %d has %d; costume 0\n",
            port + 1, costume, ckind, count);
        return 0;
    }
    OSReport("[ak] DESKTOP_MELEE_AK_P%d: costume %d\n", port + 1, costume);
    return costume;
}
