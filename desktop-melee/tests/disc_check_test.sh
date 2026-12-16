#!/bin/bash
# Tests the disc check (desktop-melee/src/disc_check.cpp) through its command-line
# tester: only a clean USA 1.02 image passes. Builds the tester, makes fake
# disc images (sparse, so they cost no disk) and checks each verdict. The
# real disc from launcher.cfg is checked too when it exists.
#
# Usage: desktop-melee/tests/disc_check_test.sh
set -uo pipefail
cd "$(dirname "$0")/../.."
export SDKROOT="${SDKROOT:-$(xcrun --show-sdk-path)}"
ninja -C build/macos desktop_melee_disc_check > /dev/null ||
    { echo "FAIL: build desktop_melee_disc_check"; exit 1; }
BIN="build/macos/desktop_melee_disc_check"
DIR="$(mktemp -d)"
trap 'rm -rf "${DIR}"' EXIT
SIZE=1459978240

# make_disc <file> <game id> <version>: a GameCube header, zeros after it.
make_disc() {
    python3 -I - "$1" "$2" "$3" "${SIZE}" <<'PY'
import sys
path, game_id, version, size = sys.argv[1], sys.argv[2], int(sys.argv[3]), int(sys.argv[4])
header = bytearray(0x440)
header[0:6] = game_id.encode()
header[7] = version
header[0x1C:0x20] = bytes.fromhex("c2339f3d")
header[0x20:0x40] = b"SUPER SMASH BROS. MELEE".ljust(32, b"\0")
with open(path, "wb") as f:
    f.write(header)
    f.truncate(size)
PY
}

PASS=0
FAIL=0
MODE= # --mod: the mod disc check (mod_check)
# check <name> <allowed exit codes, e.g. "1 3"> <text the output must contain> <path>
check() {
    local name="$1" codes="$2" want="$3" path="$4"
    local out code
    out="$("${BIN}" ${MODE} "${path}" 2>&1)"
    code=$?
    if [[ " ${codes} " == *" ${code} "* && "${out}" == *"${want}"* ]]; then
        echo "ok   ${name}: ${out}"
        PASS=$((PASS + 1))
    else
        echo "FAIL ${name}: exit ${code} (want ${codes}), output: ${out} (want \"${want}\")"
        FAIL=$((FAIL + 1))
    fi
}

echo hello > "${DIR}/notes.txt"
make_disc "${DIR}/pal.iso" GALP01 0
make_disc "${DIR}/rev0.iso" GALE01 0
make_disc "${DIR}/fake.iso" GALE01 2
mkdir "${DIR}/folder"
: > "${DIR}/empty.iso"

check "text file" "1" "isn't a GameCube disc image" "${DIR}/notes.txt"
check "empty file" "1" "isn't a GameCube disc image" "${DIR}/empty.iso"
check "folder" "1 3" "" "${DIR}/folder"
check "PAL disc" "1" "European (PAL)" "${DIR}/pal.iso"
check "revision 0" "1" "Unsupported revision" "${DIR}/rev0.iso"
check "modified USA 1.02" "2" "modified or is a bad copy" "${DIR}/fake.iso"

# Closing the window or dropping another file frees a running check: it must
# stop promptly and cleanly.
START=$(date +%s)
out="$("${BIN}" --cancel-after-ms 300 "${DIR}/fake.iso" 2>&1)"
code=$?
ELAPSED=$(( $(date +%s) - START ))
if [[ ${code} -eq 4 && "${out}" == canceled* && ${ELAPSED} -le 2 ]]; then
    echo "ok   cancel mid-check: ${out} (${ELAPSED} s)"
    PASS=$((PASS + 1))
else
    echo "FAIL cancel mid-check: exit ${code} (want 4), output: ${out}, ${ELAPSED} s (want <= 2)"
    FAIL=$((FAIL + 1))
fi

CFG="${HOME}/Library/Application Support/melee-pc/launcher.cfg"
REAL="$(sed -n 's/^disc "\(.*\)"$/\1/p' "${CFG}" 2> /dev/null | head -1)"
if [[ -n "${REAL}" && -f "${REAL}" ]]; then
    check "real disc" "0" "verified" "${REAL}"
else
    echo "skip real disc: none in launcher.cfg"
fi

# The mod disc check (the Match tab's Mod disc, DESKTOP_MELEE_MOD_DISC): only a supported
# release passes, by size and SHA-1; the 1.02 disc itself is not a mod disc.
mod_check() {
    MODE=--mod
    check "mod: $1" "$2" "$3" "$4"
    MODE=
}
mod_check "text file" "1" "not a USA Melee image" "${DIR}/notes.txt"
mod_check "PAL disc" "1" "not a USA Melee image" "${DIR}/pal.iso"
mod_check "unknown USA 1.02 image" "2" "matches no supported mod release" "${DIR}/fake.iso"
mod_check "missing file" "1 3" "" "${DIR}/missing.iso"

START=$(date +%s)
out="$("${BIN}" --mod --cancel-after-ms 300 "${DIR}/fake.iso" 2>&1)"
code=$?
ELAPSED=$(( $(date +%s) - START ))
if [[ ${code} -eq 4 && "${out}" == canceled* && ${ELAPSED} -le 2 ]]; then
    echo "ok   mod: cancel mid-check: ${out} (${ELAPSED} s)"
    PASS=$((PASS + 1))
else
    echo "FAIL mod: cancel mid-check: exit ${code} (want 4), output: ${out}, ${ELAPSED} s"
    FAIL=$((FAIL + 1))
fi

if [[ -n "${REAL}" && -f "${REAL}" ]]; then
    mod_check "the 1.02 disc" "2" "matches no supported mod release" "${REAL}"
fi
MODS="${HOME}/Library/Application Support/Desktop Melee/mod-discs"
for release in "Akaneia 1.0.1:Akaneia-1.0.1.iso" "ACE 2.0.1:ACE-2.0.1.iso"; do
    if [[ -f "${MODS}/${release#*:}" ]]; then
        mod_check "${release%%:*}" "0" "verified: ${release%%:*}" "${MODS}/${release#*:}"
    else
        echo "skip mod: ${release%%:*}: no ${release#*:} in ${MODS}"
    fi
done

echo "${PASS} passed, ${FAIL} failed"
[[ ${FAIL} -eq 0 ]]
