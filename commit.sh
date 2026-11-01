#!/bin/bash
set -euo pipefail

DRY_RUN=false
PUSH=false
PATHS=()

usage() {
    cat <<EOF
Usage: $0 [options] [path...]

Commits each new, modified, deleted, or renamed file as its own commit.

Options:
  -n, --dry-run   Show the commits that would be created without committing
  -p, --push      Push to the remote after committing
  -h, --help      Show this help message

Examples:
  $0                Commit all changed/untracked files one by one
  $0 atcoder/       Commit only files under atcoder/ one by one
  $0 -n             Preview commits without creating them
EOF
}

while [[ $# -gt 0 ]]; do
    case "$1" in
        -n|--dry-run)
            DRY_RUN=true
            shift
            ;;
        -p|--push)
            PUSH=true
            shift
            ;;
        -h|--help)
            usage
            exit 0
            ;;
        --)
            shift
            PATHS+=("$@")
            break
            ;;
        -*)
            echo "Unknown option: $1" >&2
            usage >&2
            exit 1
            ;;
        *)
            PATHS+=("$1")
            shift
            ;;
    esac
done

REPO_ROOT="$(git rev-parse --show-toplevel)"

HOOK_PATH="$(git -C "$REPO_ROOT" rev-parse --path-format=absolute --git-path hooks/pre-commit)"
if [[ ! -x "$HOOK_PATH" && -f "$REPO_ROOT/setup.sh" ]]; then
    if $DRY_RUN; then
        echo "[dry-run] Would run setup.sh to install pre-commit hook"
    else
        echo "Pre-commit hook not found. Running setup.sh..."
        sh "$REPO_ROOT/setup.sh"
    fi
fi

STATUS_CMD=(git status --porcelain -z -uall)
if [[ ${#PATHS[@]} -gt 0 ]]; then
    STATUS_CMD+=(-- "${PATHS[@]}")
fi

COUNT=0

while IFS= read -r -d '' entry; do
    xy="${entry:0:2}"
    path="${entry:3}"
    old_path=""

    # For renames/copies, git status -z emits the original path as the next NUL-delimited field
    if [[ "${xy:0:1}" == "R" || "${xy:0:1}" == "C" ]]; then
        IFS= read -r -d '' old_path
    fi

    case "$xy" in
        "??"|"A "|"AM"|"AD")
            msg="Add $path"
            ;;
        "D "|" D")
            msg="Remove $path"
            ;;
        R*)
            msg="Rename $old_path to $path"
            ;;
        *)
            msg="Update $path"
            ;;
    esac

    if $DRY_RUN; then
        echo "[dry-run] $msg"
    else
        if [[ -n "$old_path" ]]; then
            git -C "$REPO_ROOT" add -- "$path"
            git -C "$REPO_ROOT" commit --only -m "$msg" -- "$old_path" "$path"
        else
            git -C "$REPO_ROOT" add -- "$path"
            git -C "$REPO_ROOT" commit --only -m "$msg" -- "$path"
        fi
        # Refresh index entry in case a pre-commit hook (e.g. clang-format) modified the file
        if [[ -e "$REPO_ROOT/$path" ]]; then
            git -C "$REPO_ROOT" add -- "$path"
        fi
    fi

    COUNT=$((COUNT + 1))
done < <("${STATUS_CMD[@]}")

if [[ $COUNT -eq 0 ]]; then
    echo "Nothing to commit."
    exit 0
fi

if $DRY_RUN; then
    echo "Would create $COUNT commit(s)."
else
    echo "Created $COUNT commit(s)."
    if $PUSH; then
        git -C "$REPO_ROOT" push
    fi
fi
