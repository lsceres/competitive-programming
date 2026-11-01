#!/bin/bash

# Check if a file path was provided
if [ -z "$1" ]; then
    echo "Usage: $0 <source_file.cpp>"
    exit 1
fi

SOURCE="$1"
TARGET="solution"

if [ ! -f "$SOURCE" ]; then
    echo "Error: Source file '$SOURCE' not found."
    exit 1
fi

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PCH_DIR="$SCRIPT_DIR/.pch"
PCH_FILE="$PCH_DIR/bits/stdc++.h.gch"
PCH_KEY_FILE="$PCH_DIR/key"

CXX_FLAGS="-O1 -g1 -Wall -Wextra -Wpedantic -std=c++23 -fsanitize=address,undefined -fno-sanitize-recover=all -D_GLIBCXX_DEBUG -DLOCAL"
LD_FLAGS=""
if command -v ld.lld >/dev/null 2>&1; then
    LD_FLAGS="-fuse-ld=lld"
fi

# Build/rebuild precompiled bits/stdc++.h when flags or compiler change
PCH_KEY="$(printf '%s\n%s\n' "$CXX_FLAGS" "$(g++ --version | head -n 1)" | sha256sum | cut -d' ' -f1)"
if [ ! -f "$PCH_FILE" ] || [ ! -f "$PCH_KEY_FILE" ] || [ "$(cat "$PCH_KEY_FILE")" != "$PCH_KEY" ]; then
    echo "Precompiling bits/stdc++.h (one-time per flag/compiler change)..."
    STD_HEADER="$(g++ -E -x c++ - -M <<< '#include <bits/stdc++.h>' | tr ' ' '\n' | grep 'bits/stdc++.h$' | head -n 1)"
    mkdir -p "$PCH_DIR/bits"
    if g++ $CXX_FLAGS -x c++-header "$STD_HEADER" -o "$PCH_FILE"; then
        printf '%s\n' "$PCH_KEY" > "$PCH_KEY_FILE"
    else
        rm -f "$PCH_FILE" "$PCH_KEY_FILE"
        echo "=== PCH Compilation Failed ==="
        exit 1
    fi
fi

if [ ! -f "$TARGET" ] || [ "$SOURCE" -nt "$TARGET" ]; then
    echo "Compiling $SOURCE..."
    if g++ -I"$PCH_DIR" -Winvalid-pch $CXX_FLAGS $LD_FLAGS "$SOURCE" -o "$TARGET"; then
        echo "=== Compilation Successful ==="
    else
        echo "=== Compilation Failed ==="
        exit 1
    fi
else
    echo "Skipping compilation ($TARGET is up to date)."
fi

echo "----------------------------------------"

# Automatically use input.txt or in.txt if available, otherwise run interactively
if [ -f "input.txt" ]; then
    ./"$TARGET" < input.txt
elif [ -f "in.txt" ]; then
    ./"$TARGET" < in.txt
else
    ./"$TARGET"
fi

echo "----------------------------------------"
