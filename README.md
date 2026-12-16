<h1 align="center"><img src="docs/desktop-melee/images/header.png" alt="Desktop Melee" width="760"></h1>

Super Smash Bros. Melee on your Mac's desktop. The fighters stand on top of
the Dock. Blast zones sit just past the screen edges, and your apps keep
working underneath. Set up the match from the menu bar, plug in a controller, and
play.

![Desktop Melee on a Mac desktop](docs/desktop-melee/images/overlay.svg)

## About this fork

This is a fork of [Mwrnk's Desktop Melee](https://github.com/Mwrnk/desktop-melee).
On 2026-12-16 this fork modified Desktop Melee and adapted fighter code
from Melee Unlocked. See the [change and license notices](licenses/LICENSE.md).
The fork was built with help from AI coding agents. It's been tested only
on macOS and hasn't been compared side by side with a console.

- **Match → Stage** adds six stages just for fun. Battlefield, Final
  Destination, Dream Land, Yoshi's Story, Fountain of Dreams and Pokémon
  Stadium float over your desktop without their backgrounds.
- **Dock Stage** centers a visible Final Destination at the bottom of the
  screen, sized to the Dock. Try it if your Dock is hidden or on the side.
- **Match → Training → Flash on L-cancel** makes a human player's fighter
  flash white on a successful L-cancel. It's on by default.
- **Blast zones** sit just past the screen edges, giving you room to recover.
- **32 mod fighters** across Akaneia 1.0.1 and ACE 2.0.1 run as native C.
  Most of the fighter code came from [Melee Unlocked](https://github.com/Hero88go/melee-unlocked).
- **Players** has player cards styled after Melee's character select screen.

**Source only.** There's no app download for this fork. [Build it yourself](#build-and-run)
with `desktop-melee/package.sh`. Don't share the built app.

**Bring your own discs.** You need an unmodified Melee USA 1.02 disc image.
For extra fighters on macOS, choose a supported mod image in **Match → Mod disc** and restart
the app. ACE has all 32 extra fighters. Akaneia has seven of them.
The app checks the image size and SHA-1 and caches a successful check by
path, size and modification time. Without a saved choice, it tries the first
image in `~/Library/Application Support/Desktop Melee/mod-discs/`, preferring
filenames starting with ACE. Select **Off** and restart to play plain Melee.

This repository contains no models, textures, sounds or disc images.
Some [number tables](licenses/LICENSE.md#melee-unlocked) come from the mods' fighter files.

This independent fan project is unaffiliated with the projects and teams
credited below, Nintendo and HAL Laboratory.

## What it is

- **The real game.** It runs Melee's own code, built from the community
  decompilation, through the native melee-pc port.
- **A see-through overlay.** One transparent, click-through window covers the
  screen. You see the fighters, effects, HUD and any visible stage.
- **On the default Dock stage,** Final Destination's floor is stretched to the
  width of your Dock. Stocks and percents sit in a black "island" around the MacBook notch.
- **A menu bar app.** Pick characters and costumes (with Melee's own
  portraits and announcer), CPU levels, controller ports, button maps, tap
  jump, fighter size, HUD placement and more.
- **Pause and hide.** One shortcut (⌃⌥M by default) pauses the match and
  hides the fighters, for when someone walks by.

## How it works, in one picture

```mermaid
flowchart LR
    disc[("your disc<br/>Melee USA 1.02")] --> game["Melee's game code<br/>(decompiled C, built with GCC)"]
    game --> port["melee-pc + aurora<br/>GameCube hardware → Metal, SDL3"]
    port --> desktop_melee["Desktop Melee<br/>transparent window, Dock floor,<br/>menu bar app"]
    desktop_melee --> desk["your desktop"]
```

The full explanation, layer by layer, with diagrams: **[How Desktop Melee
works](docs/desktop-melee/how-it-works.md)**. It covers decompilation versus
emulation, how the window becomes see-through, the math that maps your screen
into Melee's world, the menu bar app and the project layout.

## Original project downloads

These instructions are for **upstream Desktop Melee 0.1.3**. The downloads
exclude this fork's changes. See the [upstream releases](https://github.com/Mwrnk/desktop-melee/releases) for these files.

- `Desktop-Melee-<version>-macOS-arm64.zip`: a Mac with Apple silicon and
  **macOS 27 or later**.
- `Desktop-Melee-<version>-linux-x86_64.AppImage`: a 64-bit PC with Linux,
  Ubuntu 24.04 or newer (Debian 13, Mint 22, Fedora 40, Arch...). See
  [On Linux](#on-linux).
- `Desktop-Melee-<version>-windows-x86_64.zip`: a 64-bit PC with Windows 10
  or 11. See [On Windows](#on-windows).

You still need your own disc (see
[Requirements](#requirements)).

### On macOS

The app isn't notarized by Apple, so macOS stops it the first time:

1. Unzip it and move **Desktop Melee** to `/Applications`.
2. Open it. macOS says it can't check the app for malware; click **Done**.
3. Open **System Settings → Privacy & Security**, scroll down to "Desktop
   Melee was blocked", and click **Open Anyway**. Confirm with your password.

You only do this once per version. If you granted Accessibility (see
[Permissions](#permissions)), macOS forgets it with each new version: remove
Desktop Melee from the Accessibility list and add it again.

### On Linux

Make the AppImage executable and run it:

```bash
chmod +x Desktop-Melee-*-linux-x86_64.AppImage
./Desktop-Melee-*-linux-x86_64.AppImage
```

The fighters play over your desktop in a transparent, click-through window,
on the panel at the bottom of the screen, and the tops of your other windows
are platforms. That needs a compositor (KDE Plasma, GNOME and most desktops
run one); without it the game plays in a normal window. A tray icon starts
matches, pauses and opens the settings; GNOME shows it only with the
AppIndicator extension, and otherwise the settings window opens instead.
Pause and hide is **Ctrl+Alt+M**: the desktop may ask you to confirm it once.

### On Windows

1. Right-click the zip and choose **Extract All**.
2. Open the **Desktop Melee** folder and run **Desktop Melee.exe** (the game
   itself is in the `game` folder; start it from here). The app isn't
   signed, so Windows may say "Windows protected your PC": click **More
   info**, then **Run anyway**.

The fighters stand on the taskbar, your stocks and percents sit on the
taskbar beside its buttons, and the tops of your other windows are
platforms. An icon in the notification area starts matches, pauses and opens
the settings. Pause and hide is **Ctrl+Alt+M**.

If Steam is running, its Desktop Layout can turn your controller into a
mouse and keyboard while you play, since Desktop Melee never takes the focus
from your other apps. Turn it off in Steam's **Settings → Controller**.

## Disc setup

On first launch, a welcome window asks for your disc image and checks it, then
shows what Desktop Melee is, has you pick up a controller, and shows where it
lives in the menu bar:

<p align="center"><img src="docs/desktop-melee/images/disc-setup.gif" alt="The welcome window: the disc is checked and verified, then what Desktop Melee is, Grab a controller with a PS4 controller as P1 and the keyboard keys, Accessibility, and You're set" width="440"></p>

## Requirements

The platform tests below are from the original project. This fork has only
been tested on macOS.

- A Mac with Apple silicon. Tested on macOS 27 only. If you build the app
  yourself, it runs on the macOS of the Mac that built it; older versions and
  Intel Macs are untested. Building needs Xcode 26 or later, for the Icon
  Composer app icon.
- Or a 64-bit PC with Linux, Ubuntu 24.04 or newer (glibc 2.39), with Vulkan
  graphics drivers. Tested on KDE Plasma 6.8 (Wayland) with an AMD GPU only;
  GNOME, X11 sessions and NVIDIA are untested. Building on Linux is in
  [porting.md section 2](docs/desktop-melee/porting.md).
- Or a 64-bit PC with Windows 10 or 11. Tested on Windows 11 only. Building
  on Windows (MSYS2) is in [porting.md section 2](docs/desktop-melee/porting.md).
- On macOS, Xcode (for Swift, `actool` and the macOS SDK) and these
  [Homebrew](https://brew.sh) packages:
  `brew install gcc cmake ninja sdl3 zstd libpng freetype`. GCC is required:
  the game code uses a GCC-only feature (see
  [how it works](docs/desktop-melee/how-it-works.md#41-big-endian-data-read-for-free)).
- Your own Super Smash Bros. Melee disc image: **USA, revision 2 (1.02),
  unmodified** (`.iso`, `.gcm`, `.ciso` or `.rvz`). Desktop Melee checks it on first
  launch and refuses other versions.
- A controller is recommended: an official GameCube controller with a USB
  adapter, or any gamepad macOS supports. The keyboard works too.

## Build and run

On macOS, clone this fork and run the packaging script. It replaces
any existing `/Applications/Desktop Melee.app`.

```sh
git clone https://github.com/Colemartindale/desktop-melee.git
cd desktop-melee
desktop-melee/package.sh
```

`desktop-melee/package.sh` builds everything, makes `Desktop Melee.app`, signs it and
installs it in `/Applications` (set `DESKTOP_MELEE_INSTALL=0` to keep it in
`build/macos`). For a build without packaging, run `desktop-melee/build.sh`.
The first build downloads dependencies and takes a while.

Open **Desktop Melee** from `/Applications`. On first launch the welcome
window asks for your disc, checks it, has you press a button on each
controller, and shows how to play.

**The first launch takes several minutes** ("Getting Melee ready…"): the game
builds all of its graphics shaders ahead of time. Later
launches take a few seconds. Then click the stage icon in the menu bar
and press **Start**. To start matches with Start on a controller too, turn
on **Start starts a match** in the Match tab.

To run it from a terminal with the log visible:

```sh
desktop-melee/run-overlay.sh path/to/melee.iso
```

### Permissions

- **Accessibility (optional):** lets Desktop Melee read the Dock's exact size
  and position, so the floor matches it to the point. Without it, the Dock's
  width is estimated from its settings. It is used for nothing else.
- **No network access.** Desktop Melee itself makes no network requests. It
  doesn't use melee-pc's online play or updater.

## Project layout

| Path | What |
|---|---|
| `desktop-melee/` | Desktop Melee: overlay, game mode, menu bar app, packaging. |
| `src/melee/`, `src/sysdolphin/` | Melee's decompiled game code (from doldecomp/melee). |
| `src/pc/` | melee-pc's platform layer. |
| `extern/aurora/` | aurora: GameCube SDK → WebGPU/SDL3. |
| `docs/desktop-melee/` | Desktop Melee's documentation. |
| `MELEE-PC.md` | melee-pc's own README: the port Desktop Melee is built on. |
| `docs/melee-pc/` | melee-pc's docs, roadmap and coding style, kept as they were. |

## Before you share anything

- **Don't share a built app or zip from this fork.** The default packaging
  script includes Melee's font if you've already cached it from your disc.
- **Never commit game data:** no disc images, no extracted textures, no
  `DESKTOP_MELEE_DUMP` output.
- **Bug reports:** don't attach or link to discs or mod downloads that contain game data.

## Legal

This is not legal advice.

- **Game code (`src/melee/`, `src/sysdolphin/`) is not licensed.** It is a
  decompilation of a Nintendo game, from
  [doldecomp/melee](https://github.com/doldecomp/melee). Neither this project
  nor melee-pc can grant a license to it. This is the same position as
  doldecomp and melee-pc.
- **Port code and Desktop Melee (`src/pc/`, `desktop-melee/`, tools, build files) are
  GPL-3.0-or-later.** Third-party parts keep their own licenses (MIT, zlib,
  BSD, OFL).
- No game assets are in this repository. Everything is read from your disc
  at runtime.
- "Super Smash Bros." and "Melee" are trademarks of Nintendo.

The details are in [licenses/LICENSE.md](licenses/LICENSE.md).

**Fork note.** Some number tables come from the mods' fighter files.
The GPL covers Melee Unlocked's own code. The repository as a whole
is not distributable under the GPL.

## Credits

- [Desktop Melee](https://github.com/Mwrnk/desktop-melee) by Mwrnk, the original desktop overlay.
- [Melee Unlocked](https://github.com/Hero88go/melee-unlocked) and its
  contributors, for the native fighter code used here (GPL-3.0-or-later).

Thanks to Team Akaneia, Team ACE, TDX Team, Team Beyond Melee, GayLordErika,
Rusher, ToadAwsom, Chri2, PigsSSBM, Team Knuckles and everyone in the
[fighter credits](docs/desktop-melee/credits.md).

If you made one of these fighters and want your credit changed or the fighter
removed, let us know and we'll do it.

Neither mod team has endorsed this fork. Please get each mod from its team's
official page for [Akaneia](https://github.com/akaneia/akaneia-build) or
[ACE](https://github.com/Chri222k/ACE-BUILD-PUBLIC-).

Desktop Melee stands on the work of:

- [doldecomp/melee](https://github.com/doldecomp/melee): the decompilation
  of Melee.
- [melee-pc](https://github.com/999sian/melee-pc): the native PC port that
  Desktop Melee builds on. Its README is kept as [MELEE-PC.md](MELEE-PC.md).
- [aurora](https://github.com/encounter/aurora): the GameCube SDK
  compatibility layer on WebGPU and SDL3.
- [Dawn](https://dawn.googlesource.com/dawn), [SDL3](https://libsdl.org),
  [nod](https://github.com/encounter/nod) and
  [RmlUi](https://github.com/mikke89/RmlUi).

## Original project status

The notes below describe upstream Desktop Melee 0.1.3. This fork already
includes the extra stages listed above.

Upstream supports two-player VS matches (human or CPU) on the Dock, the original roster, the menu bar app, the welcome window, the notch island and
Pause and hide.

### Known issues

- **The first launch takes about 5 minutes** while the game builds its
  graphics shaders. Later launches take a few seconds.
- **Tested on one Mac** (Apple silicon, macOS 27) **with one screen.** You can
  pick another screen in the Display tab, but that is untested.
- **Timer details:** with the timer at the top, the clock shows during a
  pause (Melee hides it). With the timer hidden, Melee's last-5-seconds
  countdown sound is silent too.
- **Player tags** switched on or off during a pause change only when the
  match resumes.
- **The Pause and hide shortcut** can fire while the welcome window is open.

See the [upstream issues](https://github.com/Mwrnk/desktop-melee/issues).

The [contributing guide](CONTRIBUTING.md) describes upstream testing. Its
macOS-only scope and disc policy predate the ports and this fork's optional mod disc.
