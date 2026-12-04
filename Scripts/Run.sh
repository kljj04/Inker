#!/usr/bin/env bash
# Run.sh
# Inker Project
# Copyright (C) 2026 Inker Developer kljj04

set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$ROOT_DIR"

MAKEFILE="Makefiles/Makefile"
JOBS="$(nproc 2>/dev/null || echo 4)"
VERSION="0.3.0"

LOG_DIR="Logs"
LOG_FILE="$LOG_DIR/Build.log"

INSTALL_DIR="$HOME/.local/bin"
INKER_BIN="Build/Binaries/inker"
INKERD_BIN="Build/Binaries/inkerd"

PrintUsage() {
    printf "\033[1;36mInker Project Runner\033[0m\n"
    printf "Usage: ./Scripts/Run.sh <command> [args...]\n\n"
    printf "Commands:\n"
    printf "  --build             Build and link both Inker and Inkerd (default)\n"
    printf "  --rebuild           Clean, rebuild, and re-link everything\n"
    printf "  --inker [args...]   Build, link, and run Inker compiler\n"
    printf "  --inkerd [args...]  Build, link, and run Inkerd daemon\n"
    printf "  --format            Format all C/H source files\n"
    printf "  --clean             Remove build artifacts and symlinks\n"
}

CMD="${1:---build}"
if [[ $# -gt 0 ]]; then
    shift
fi

printf "\n"

PrintBanner() {
    local Width
    Width="$(tput cols 2>/dev/null || echo "${COLUMNS:-80}")"
    printf "\033[1;36mInker Builder v%s\033[0m\n" "$VERSION"
    printf '━%.0s' $(seq 1 "$Width")
    printf "\n"
}

OnError() {
    local ExitCode=$?
    printf "\n\033[1;31m[ERROR]\033[0m Process exited with code %d. (See %s)\n" "$ExitCode" "$LOG_FILE" >&2
    exit "$ExitCode"
}

OnExit() {
    printf "\n"
}

trap 'OnError "$LINENO" "$BASH_COMMAND"' ERR
trap 'OnExit' EXIT

EnsurePath() {
    case ":$PATH:" in
        *":$INSTALL_DIR:"*) return 0 ;;
    esac

    local RcFile="$HOME/.bashrc"
    local ExportLine='export PATH="$HOME/.local/bin:$PATH"'

    if [[ -f "$RcFile" ]] && ! grep -Fq "$INSTALL_DIR" "$RcFile" && ! grep -Fq '$HOME/.local/bin' "$RcFile"; then
        printf "\n# Added by Inker Builder\n%s\n" "$ExportLine" >> "$RcFile"
        printf "\033[1;33m[PATH]\033[0m Added %s to %s (run 'source ~/.bashrc' to apply in current shell).\n" "$INSTALL_DIR" "$RcFile"
    fi
}

InstallArtifacts() {
    mkdir -p "$INSTALL_DIR"

    if [[ -f "$INKER_BIN" ]]; then
        ln -sf "$ROOT_DIR/$INKER_BIN" "$INSTALL_DIR/inker"
    fi

    if [[ -f "$INKERD_BIN" ]]; then
        ln -sf "$ROOT_DIR/$INKERD_BIN" "$INSTALL_DIR/inkerd"
    fi

    EnsurePath
}

CleanArtifacts() {
    [[ -L "$INSTALL_DIR/inker" ]] && rm -f "$INSTALL_DIR/inker"
    [[ -L "$INSTALL_DIR/inkerd" ]] && rm -f "$INSTALL_DIR/inkerd"
}

FilterBuildOutput() {
    awk '
    BEGIN { skip = 0 }
    {
        plain = $0
        gsub(/\033\[[0-9;]*m/, "", plain)

        if (plain ~ /^(\[(CC|LD|AR|OK)\]|make(\[[0-9]+\])?:)/) {
            skip = 0
        } else if (plain ~ /^[^:]+:[0-9]+:[0-9]+: warning:/) {
            skip = 1
        } else if (plain ~ /^[^:]+:[0-9]+:[0-9]+: (fatal )?error:/) {
            skip = 0
        } else if (plain ~ /^[0-9]+ warnings? generated\./) {
            next
        } else if (plain ~ /^[0-9]+ warnings? and [0-9]+ errors? generated\./) {
            sub(/[0-9]+ warnings? and /, "")
        }

        if (!skip) print $0
    }'
}

RunMake() {
    local Target="$1"
    mkdir -p "$LOG_DIR"

    if make -f "$MAKEFILE" -q "$Target" 2>/dev/null; then
        printf "\033[1;32m✔ Already Up To Date.\033[0m\n"
        return 0
    fi

    set +e
    make -f "$MAKEFILE" -j"$JOBS" -Otarget "$Target" 2>&1 \
        | tee >(sed -E 's/\x1b\[[0-9;]*m//g' > "$LOG_FILE") \
        | FilterBuildOutput
    local MakeStatus=${PIPESTATUS[0]}
    set -e

    return "$MakeStatus"
}

PrintBanner

case "$CMD" in
    --build)
        RunMake All
        InstallArtifacts
        ;;
    --rebuild)
        make -f "$MAKEFILE" -j"$JOBS" -Otarget Clean
        RunMake All
        InstallArtifacts
        ;;
    --inker)
        RunMake Inker
        InstallArtifacts
        exec "./$INKER_BIN" "$@"
        ;;
    --inkerd)
        RunMake Inkerd
        InstallArtifacts
        exec "./$INKERD_BIN" "$@"
        ;;
    --format|-f|--Format|-F)
        make -f "$MAKEFILE" -j"$JOBS" -Otarget Format
        ;;
    --clean|-c|--Clean|-C)
        make -f "$MAKEFILE" -j"$JOBS" -Otarget Clean
        CleanArtifacts
        ;;
    -h|--help|help)
        PrintUsage
        ;;
    *)
        printf "\033[31mUnknown command:\033[0m %s\n\n" "$CMD" >&2
        PrintUsage
        exit 1
        ;;
esac