/* SPDX-License-Identifier: GPL-3.0-or-later */
/* The disc check: only a clean Melee USA 1.02 image passes. Runs melee-pc's
 * header check and full-image hash (src/pc/launcher_data.cpp) on a
 * background thread. */
#pragma once
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    DESKTOP_MELEE_DISC_CHECKING = 0,
    DESKTOP_MELEE_DISC_VERIFIED = 1,
    DESKTOP_MELEE_DISC_REJECTED = 2, /* the header check failed (PAL included) */
    DESKTOP_MELEE_DISC_MODIFIED = 3, /* the size or hash does not match the clean disc */
    DESKTOP_MELEE_DISC_ERROR = 4     /* the image could not be read */
} DesktopMeleeDiscState;

typedef struct DesktopMeleeDiscCheck DesktopMeleeDiscCheck;

/* Starts checking the image at path. */
DesktopMeleeDiscCheck* desktop_melee_disc_check_start(const char* path);
/* The state so far, the hash progress (0..100) and, once finished, a message
 * for the player. Never blocks. */
DesktopMeleeDiscState desktop_melee_disc_check_poll(
    DesktopMeleeDiscCheck* check, int* percent, char* message, int message_size);
/* Cancels the check if it is still running, waits for it, and frees it. */
void desktop_melee_disc_check_free(DesktopMeleeDiscCheck* check);
/* Checks the image at path and waits for the result, which can take a few
 * seconds (the full-image hash). For a UI that has nothing to show
 * meanwhile, such as the platform skeletons. */
DesktopMeleeDiscState desktop_melee_disc_check_wait(
    const char* path, char* message, int message_size);

/* The optional mod disc (docs/desktop-melee/akaneia-fighters.md, F1): a mod's
 * disc the player built from their own 1.02 image with the mod's official
 * patch. It is checked as strictly as the 1.02 disc, against the published
 * size and hash of each supported release, and never replaces that check.
 * Returns the release's name ("Akaneia 1.0.1", "ACE 2.0.1") when the image
 * is exactly one, else NULL, and its SHA-1 (40 hex digits) in sha1 (41
 * bytes, may be NULL).
 * message says why, for the log. Blocks for the full-image hash. */
const char* desktop_melee_mod_disc_verify(
    const char* path, char* sha1, char* message, int message_size);
/* The supported release with this SHA-1, else NULL: a remembered check. */
const char* desktop_melee_mod_disc_release(const char* sha1);
/* desktop_melee_mod_disc_verify on a background thread, for a UI: poll and free it with
 * desktop_melee_disc_check_poll and _free. VERIFIED's message is the image's SHA-1 (pass it
 * to desktop_melee_mod_disc_release); REJECTED is a file that is not a USA Melee image,
 * MODIFIED one that matches no supported release, ERROR one that could not be read. */
DesktopMeleeDiscCheck* desktop_melee_mod_disc_check_start(const char* path);

#ifdef __cplusplus
}
#endif
