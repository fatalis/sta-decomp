#!/usr/bin/env bash
# =============================================================================
# tools/setup.sh — one-shot, idempotent host setup.
#
#   1. Python venv at .venv with tools/requirements.txt.
#   2. The compilers the build uses, from decompme/compilers into tools/cc/:
#        mwcps2-3.0b52-030722     Metrowerks CodeWarrior for PS2: the game
#        mwcps2-3.0b38-030307     the game units marked mwcc= in
#                                 config/game_cflags.txt
#        ee-gcc 2.9-ee-991111-01  most of the Sony SDK 2.5 libraries
#        ee-gcc 2.96-ee-001003-1  libc, libm, libgcc and the game's ee-gcc
#                                 modules; its ee-as assembles every .s
#   3. wibo (pinned release binary) to run the Win32 CodeWarrior tools.
#   4. GNU ld 2.10 (+ the R5900 patch), built from public source.
#
# The binutils patch and the obstack shim come from the ico decompilation
# (github.com/nathanialf/ico, MIT), by way of kfiv-decomp.
#
# Nothing downloaded here is game data.  SKIP_TOOLCHAIN=1 skips steps 2-4.
# =============================================================================
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
cd "$ROOT"

PYTHON="${PYTHON:-python3}"
VENV="${VENV:-.venv}"
CC_DIR="$ROOT/tools/cc"
CCSRC="$CC_DIR/src"
# binutils' autoconf trees and LD_PRELOAD (tools/period_env.sh) both break on
# paths with spaces.
case "$ROOT" in *" "*) echo "==> the checkout path must not contain spaces: $ROOT" >&2; exit 1 ;; esac

echo "==> sta setup at $ROOT"

# --- 1. Python venv ----------------------------------------------------------
if [[ ! -d "$VENV" ]]; then
    echo "==> creating venv at $VENV"
    "$PYTHON" -m venv "$VENV"
fi
"$VENV/bin/python" -m pip install -q --upgrade pip
"$VENV/bin/python" -m pip install -q -r tools/requirements.txt

[[ "${SKIP_TOOLCHAIN:-0}" == "1" ]] && { echo "==> SKIP_TOOLCHAIN=1; done"; exit 0; }

# --- 2. Compilers ------------------------------------------------------------
DECOMPME="https://github.com/decompme/compilers/releases/download/compilers"
# name sha256 (of the release asset)
COMPILERS=(
    "ee-gcc2.9-991111-01.tar.xz    ed684fd98f89d36b0121caab311052089103e3b36241fcef4338cc9ea41c75b8"
    "ee-gcc2.96.tar.xz             0590d2ca9da8f5903889d66761220d14b47a8d14ba987ca53db84a1650a1fd0a"
    "mwcps2-3.0b38-030307.tar.gz   db3d0606c77d4335d2ad884a1285a4bc3b9e68cdd6161dd46d6e2a2cd3313276"
    "mwcps2-3.0b52-030722.tar.gz   5c2f5f96c0a360cc6d4fc866226768f7ab9b290777bcd5cadeeba030b1d596a5"
)
fetch_compiler() {
    local asset="$1" sha="$2" name dir tmp strip=0
    name="${asset%.tar.*}"; dir="$CC_DIR/$name"
    if [[ "$(cat "$dir/.stamp" 2>/dev/null)" == "$sha" ]]; then
        echo "==> $name already at $dir"; return 0
    fi
    echo "==> fetching $name"
    rm -rf "$dir"; mkdir -p "$dir"
    tmp="$dir.part"
    curl -fsSL -o "$tmp" "$DECOMPME/$asset" || { rm -rf "$dir" "$tmp"; echo "==> $name fetch failed" >&2; return 1; }
    echo "$sha  $tmp" | sha256sum -c --status || { rm -rf "$dir" "$tmp"; echo "==> $name sha256 mismatch" >&2; return 1; }
    # the ee-gcc archives have a top-level directory, the mwcps2 ones do not
    [[ "$name" == ee-gcc* ]] && strip=1
    tar -xf "$tmp" -C "$dir" --strip-components=$strip
    rm -f "$tmp"
    echo "$sha" > "$dir/.stamp"
}
for c in "${COMPILERS[@]}"; do fetch_compiler $c || exit 1; done

if ! "$CC_DIR/ee-gcc2.9-991111-01/bin/as" --version >/dev/null 2>&1; then
    cat >&2 <<'EOF'
==> ee-as is a 32-bit i386 binary and does not run on this host.
    Install 32-bit glibc (Arch: lib32-glibc; Fedora: glibc.i686 libstdc++.i686;
    Debian: libc6:i386 libstdc++6:i386) and re-run.
EOF
fi

# --- 3. wibo -----------------------------------------------------------------
WIBO_VERSION="1.2.0"
WIBO_BIN="$CC_DIR/wibo"
case "$(uname -m)" in
    x86_64) WIBO_ASSET="wibo-x86_64"; WIBO_SHA256="13f86a2d618f0dbe67179d349625345eabf9b46450295cb4c904e49f6aff85af" ;;
    i686)   WIBO_ASSET="wibo-i686";   WIBO_SHA256="2575d3b0a2f408b2c2b0850db56f1af5d005a138394a6774eba77b6708ecc304" ;;
    *)      WIBO_ASSET="" ;;
esac
fetch_wibo() {
    if [[ -z "$WIBO_ASSET" ]]; then
        echo "==> warning: no pinned wibo for $(uname -m); the CodeWarrior tools need wibo or wine" >&2
        return 0
    fi
    if [[ -x "$WIBO_BIN" && "$(cat "$WIBO_BIN.stamp" 2>/dev/null)" == "$WIBO_SHA256" ]]; then
        echo "==> wibo $WIBO_VERSION already at $WIBO_BIN"; return 0
    fi
    echo "==> fetching wibo $WIBO_VERSION ($WIBO_ASSET)"
    local tmp="$WIBO_BIN.part"
    curl -fsSL -o "$tmp" "https://github.com/decompals/wibo/releases/download/$WIBO_VERSION/$WIBO_ASSET" ||
        { rm -f "$tmp"; echo "==> wibo fetch failed" >&2; return 1; }
    echo "$WIBO_SHA256  $tmp" | sha256sum -c --status || { rm -f "$tmp"; echo "==> wibo sha256 mismatch" >&2; return 1; }
    chmod +x "$tmp"; mv -f "$tmp" "$WIBO_BIN"
    echo "$WIBO_SHA256" > "$WIBO_BIN.stamp"
}
fetch_wibo || exit 1

# --- 4. GNU ld 2.10 -----------------------------------------------------------
BU210_URL="https://ftp.gnu.org/gnu/binutils/binutils-2.10.tar.gz"
BU210_SHA256="fd7d227c0dd15cf5448385e56b8ad8313cd491839834b57c0c086ac7b7819a15"
BU210_PATCHES=("$ROOT/tools/binutils-2.10-ee.patch")
BU210_DIR="$CC_DIR/binutils-2.10-ee"
# binutils 2.10's config.sub/config.guess predate x86_64 hosts: newer ones,
# from ps2dev's binutils-gdb at dvp-v2.45.1
CONFIG_URL="https://raw.githubusercontent.com/ps2dev/binutils-gdb/3eb45ea37f0efd498d1de3cf9562de07197aefa8"
CONFIG_FILES=(
    "config.sub    1ac8a22b5b6c9c47775e016bf06ca672467925e11e4c91cf0a244da1564f5a7f"
    "config.guess  e3d148130e9151735f8b9a8e69a70d06890ece51468a9762eb7ac0feddddcc2f"
)

apply_patch() {  # host may lack patch(1); git apply works outside a repo
    if command -v patch >/dev/null 2>&1; then patch -s -p1 < "$1"; else git apply -p1 "$1"; fi
}

build_ld210() {
    local stamp="$BU210_DIR/.stamp" want
    want="$BU210_SHA256 $(cat "${BU210_PATCHES[@]}" | sha256sum | cut -d' ' -f1)"
    if [[ -x "$BU210_DIR/bin/ld" && "$(cat "$stamp" 2>/dev/null)" == "$want" ]]; then
        echo "==> ld 2.10 already at $BU210_DIR"; return 0
    fi
    mkdir -p "$CCSRC" "$BU210_DIR/bin"
    local tgz="$CCSRC/binutils-2.10.tar.gz"
    if [[ ! -f "$tgz" ]] || ! echo "$BU210_SHA256  $tgz" | sha256sum -c --status; then
        echo "==> fetching GNU binutils 2.10"
        curl -fsSL -o "$tgz" "$BU210_URL"
        echo "$BU210_SHA256  $tgz" | sha256sum -c --status ||
            { echo "==> binutils-2.10.tar.gz sha256 mismatch" >&2; return 1; }
    fi
    echo "==> building ld 2.10"
    rm -rf "$CCSRC/binutils-2.10" "$CCSRC/build-ld210"
    tar -xzf "$tgz" -C "$CCSRC"
    ( cd "$CCSRC/binutils-2.10" && for p in "${BU210_PATCHES[@]}"; do apply_patch "$p"; done ) || return 1
    local f
    for f in "${CONFIG_FILES[@]}"; do
        set -- $f
        curl -fsSL -o "$CCSRC/binutils-2.10/$1" "$CONFIG_URL/$1" &&
            echo "$2  $CCSRC/binutils-2.10/$1" | sha256sum -c --status ||
            { echo "==> $1 fetch failed or sha256 mismatch" >&2; return 1; }
        chmod +x "$CCSRC/binutils-2.10/$1"
    done
    mkdir -p "$CCSRC/build-ld210"
    ( cd "$CCSRC/build-ld210" &&
      ac_cv_prog_lex_root=lex.yy ac_cv_prog_LEX=flex ac_cv_prog_YACC="bison -y" LEXLIB= \
      CC="gcc -std=gnu89 -fcommon -w -g -O1" \
          ../binutils-2.10/configure --target=mipsel-elf --disable-nls > configure.log 2>&1 &&
      make -j"$(nproc)" all-ld MAKEINFO=true > make.log 2>&1 ) ||
        { echo "==> ld 2.10 build failed; see $CCSRC/build-ld210/*.log" >&2; return 1; }
    cp "$CCSRC/build-ld210/ld/ld-new" "$BU210_DIR/bin/ld"
    echo "$want" > "$stamp"
}

build_ld210 || exit 1

echo "==> setup complete"
