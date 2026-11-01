#!/bin/bash
set -e

if [ "$#" -lt 1 ]; then
    echo "Usage: $0 <path/to/file.cpp> [more files...]"
    exit 1
fi

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
TEMPLATE="$SCRIPT_DIR/template.cpp"

if [ ! -f "$TEMPLATE" ]; then
    echo "Error: template not found at $TEMPLATE" >&2
    exit 1
fi

for TARGET in "$@"; do
    if [ -e "$TARGET" ]; then
        echo "Error: $TARGET already exists" >&2
        exit 1
    fi

    mkdir -p "$(dirname "$TARGET")"
    cp "$TEMPLATE" "$TARGET"
    echo "Created $TARGET"
done
