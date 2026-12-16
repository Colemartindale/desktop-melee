// SPDX-License-Identifier: GPL-3.0-or-later
#include "disc_check.h"

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <mutex>
#include <string>
#include <thread>

#include "../../src/pc/launcher_data.hpp"

namespace {
constexpr const char* k_pal =
    "This is the European (PAL) disc. Desktop Melee needs the USA version, 1.02.";
constexpr const char* k_modified =
    "This disc image has been modified or is a bad copy. Desktop Melee needs a "
    "clean, unmodified USA 1.02 image.";
constexpr const char* k_not_disc =
    "This file isn't a GameCube disc image. Choose your Melee .iso, .gcm, .ciso or .rvz file.";

struct ModDiscRelease {
    const char* name;
    uint64_t size;
    const char* sha1;
};
// The published images, built from a clean USA 1.02 disc with each mod's
// official patch. Akaneia 1.0.1: GALE01, the same size as the 1.02 disc. ACE 2.0.1 (Team ACE's
// ACE Builder 2.0.1): GALE01, larger than the 1.02 disc; SHA-256
// 34e3c3db4eceb4a4adbdfb904b88ec4a0b5717b5b732de465b9faf48d6a74f4e.
constexpr ModDiscRelease k_mod_discs[] = {
    {"Akaneia 1.0.1", 1459978240, "66eaca53bb33824118345378b32cb56516d0308f"},
    {"ACE 2.0.1", 1692377632, "5a2784093388af4c394e5400c13631f17414d53a"},
};

// The mod disc check: VERIFIED with the image's SHA-1 in sha1 and the release's name in
// message, else the reason in message.
DesktopMeleeDiscState check_mod_disc(const std::string& path, std::atomic_bool& cancel,
    std::atomic_uint& progress, std::string& sha1, std::string& message) {
    if (path.empty()) {
        message = "no mod disc given";
        return DESKTOP_MELEE_DISC_ERROR;
    }
    try {
        const auto info = launcher::inspect_disc(path);
        if (!info.supported || info.message.find("PAL") != std::string::npos) {
            message = "not a USA Melee image: " + info.message;
            return DESKTOP_MELEE_DISC_REJECTED;
        }
        uint64_t size = 0;
        std::string hex, error;
        if (!launcher::sha1_disc(path, cancel, progress, size, hex, error)) {
            message = "could not read it: " + error;
            return DESKTOP_MELEE_DISC_ERROR;
        }
        for (const auto& release : k_mod_discs) {
            if (size == release.size && hex == release.sha1) {
                sha1 = hex;
                message = release.name;
                return DESKTOP_MELEE_DISC_VERIFIED;
            }
        }
        message = "SHA-1 " + hex + " matches no supported mod release";
        return DESKTOP_MELEE_DISC_MODIFIED;
    } catch (const std::exception& e) {
        message = std::string("could not read it: ") + e.what();
        return DESKTOP_MELEE_DISC_ERROR;
    }
}
}  // namespace

struct DesktopMeleeDiscCheck {
    std::string path;
    bool mod = false; /* a mod disc check (desktop_melee_mod_disc_check_start) */
    std::atomic_bool cancel{false};
    std::atomic_uint progress{0};
    std::mutex lock;
    DesktopMeleeDiscState state = DESKTOP_MELEE_DISC_CHECKING;
    std::string message;
    std::thread worker;

    void finish(DesktopMeleeDiscState s, std::string m) {
        std::lock_guard<std::mutex> guard(lock);
        state = s;
        message = std::move(m);
    }

    void run() {
        if (mod) {
            std::string sha1, why;
            const auto state = check_mod_disc(path, cancel, progress, sha1, why);
            finish(state, state == DESKTOP_MELEE_DISC_VERIFIED ? sha1 : why);
            return;
        }
        try {
            const auto info = launcher::inspect_disc(path);
            if (!info.supported) {
                // nod's own error ("disc format error: ...") means nothing to
                // a player.
                const bool unreadable = info.message.rfind("Cannot open disc image", 0) == 0;
                finish(DESKTOP_MELEE_DISC_REJECTED, unreadable ? k_not_disc : info.message);
                return;
            }
            // melee-pc runs the PAL disc experimentally; Desktop Melee does not.
            if (info.message.find("PAL") != std::string::npos) {
                finish(DESKTOP_MELEE_DISC_REJECTED, k_pal);
                return;
            }
            const auto verified = launcher::verify_disc(path, cancel, progress);
            switch (verified.state) {
            case launcher::VerifyState::Verified:
                finish(
                    DESKTOP_MELEE_DISC_VERIFIED, "Super Smash Bros. Melee · USA · 1.02 · verified");
                break;
            case launcher::VerifyState::Mismatch:
                finish(DESKTOP_MELEE_DISC_MODIFIED, k_modified);
                break;
            case launcher::VerifyState::Canceled:
            case launcher::VerifyState::Error:
                finish(DESKTOP_MELEE_DISC_ERROR, verified.message);
                break;
            }
        } catch (const std::exception& e) {
            finish(DESKTOP_MELEE_DISC_ERROR, std::string("Could not read this file: ") + e.what());
        }
    }
};

static DesktopMeleeDiscCheck* start_check(const char* path, bool mod) {
    auto* check = new DesktopMeleeDiscCheck();
    check->path = path != nullptr ? path : "";
    check->mod = mod;
    check->worker = std::thread([check] { check->run(); });
    return check;
}

extern "C" DesktopMeleeDiscCheck* desktop_melee_disc_check_start(const char* path) {
    return start_check(path, false);
}

extern "C" DesktopMeleeDiscCheck* desktop_melee_mod_disc_check_start(const char* path) {
    return start_check(path, true);
}

extern "C" DesktopMeleeDiscState desktop_melee_disc_check_poll(
    DesktopMeleeDiscCheck* check, int* percent, char* message, int message_size) {
    if (check == nullptr) {
        return DESKTOP_MELEE_DISC_ERROR;
    }
    if (percent != nullptr) {
        *percent = static_cast<int>(std::min(check->progress.load(), 100u));
    }
    std::lock_guard<std::mutex> guard(check->lock);
    if (message != nullptr && message_size > 0) {
        snprintf(message, static_cast<size_t>(message_size), "%s", check->message.c_str());
    }
    return check->state;
}

extern "C" void desktop_melee_disc_check_free(DesktopMeleeDiscCheck* check) {
    if (check == nullptr) {
        return;
    }
    check->cancel = true;
    if (check->worker.joinable()) {
        check->worker.join();
    }
    delete check;
}

extern "C" DesktopMeleeDiscState desktop_melee_disc_check_wait(
    const char* path, char* message, int message_size) {
    DesktopMeleeDiscCheck* check = desktop_melee_disc_check_start(path);
    DesktopMeleeDiscState state;
    while ((state = desktop_melee_disc_check_poll(check, nullptr, message, message_size)) ==
           DESKTOP_MELEE_DISC_CHECKING)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
    desktop_melee_disc_check_free(check);
    return state;
}

extern "C" const char* desktop_melee_mod_disc_release(const char* sha1) {
    for (const auto& release : k_mod_discs) {
        if (sha1 != nullptr && std::strcmp(sha1, release.sha1) == 0) {
            return release.name;
        }
    }
    return nullptr;
}

extern "C" const char* desktop_melee_mod_disc_verify(
    const char* path, char* sha1, char* message, int message_size) {
    std::atomic_bool cancel{false};
    std::atomic_uint progress{0};
    std::string hex, why;
    const auto state = check_mod_disc(path != nullptr ? path : "", cancel, progress, hex, why);
    if (state == DESKTOP_MELEE_DISC_VERIFIED) {
        if (sha1 != nullptr) {
            snprintf(sha1, 41, "%s", hex.c_str());
        }
        why += ", SHA-1 " + hex;
    }
    if (message != nullptr && message_size > 0) {
        snprintf(message, static_cast<size_t>(message_size), "%s", why.c_str());
    }
    return state == DESKTOP_MELEE_DISC_VERIFIED ? desktop_melee_mod_disc_release(hex.c_str()) :
                                                  nullptr;
}
