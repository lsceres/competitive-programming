#!/usr/bin/env python3
"""Commit each new, modified, deleted, or renamed file as its own commit."""

from __future__ import annotations

import argparse
import os
import subprocess
import sys
from pathlib import Path


def parse_args(argv: list[str] | None = None) -> argparse.Namespace:
    parser = argparse.ArgumentParser(
        description="Commits each new, modified, deleted, or renamed file as its own commit.",
        epilog=(
            "Examples:\n"
            "  %(prog)s                Commit all changed/untracked files one by one\n"
            "  %(prog)s atcoder/       Commit only files under atcoder/ one by one\n"
            "  %(prog)s -n             Preview commits without creating them"
        ),
        formatter_class=argparse.RawDescriptionHelpFormatter,
    )
    parser.add_argument(
        "-n",
        "--dry-run",
        action="store_true",
        help="Show the commits that would be created without committing",
    )
    parser.add_argument(
        "-p",
        "--push",
        action="store_true",
        help="Push to the remote after committing",
    )
    parser.add_argument(
        "paths",
        nargs="*",
        metavar="path",
        help="Optional path(s) to limit commits to",
    )
    return parser.parse_args(argv)


def git_output(args: list[str], cwd: Path | None = None) -> bytes:
    res = subprocess.run(
        ["git", *args],
        cwd=cwd,
        check=True,
        capture_output=True,
    )
    return res.stdout


def main(argv: list[str] | None = None) -> int:
    args = parse_args(argv)

    repo_root = Path(git_output(["rev-parse", "--show-toplevel"]).decode().strip())
    hook_path = Path(
        git_output(
            ["rev-parse", "--path-format=absolute", "--git-path", "hooks/pre-commit"],
            cwd=repo_root,
        )
        .decode()
        .strip()
    )

    setup_script = repo_root / "scripts" / "setup.py"
    if not (hook_path.is_file() and os.access(hook_path, os.X_OK)) and setup_script.is_file():
        if args.dry_run:
            print("[dry-run] Would run scripts/setup.py to install pre-commit hook")
        else:
            print("Pre-commit hook not found. Running scripts/setup.py...")
            subprocess.run([sys.executable, str(setup_script)], check=True)

    status_cmd = ["status", "--porcelain", "-z", "-uall"]
    if args.paths:
        status_cmd.extend(["--", *args.paths])

    raw_status = git_output(status_cmd)
    tokens = [tok for tok in raw_status.split(b"\0") if tok]

    count = 0
    idx = 0
    while idx < len(tokens):
        entry = tokens[idx].decode()
        idx += 1

        xy = entry[:2]
        path = entry[3:]
        old_path = ""

        # For renames/copies, git status -z emits the original path as the next NUL-delimited field
        if xy[0] in ("R", "C") and idx < len(tokens):
            old_path = tokens[idx].decode()
            idx += 1

        if xy in ("??", "A ", "AM", "AD"):
            msg = f"Add {path}"
        elif xy in ("D ", " D"):
            msg = f"Remove {path}"
        elif xy.startswith("R"):
            msg = f"Rename {old_path} to {path}"
        else:
            msg = f"Update {path}"

        if args.dry_run:
            print(f"[dry-run] {msg}")
        else:
            subprocess.run(["git", "-C", str(repo_root), "add", "--", path], check=True)
            commit_targets = [old_path, path] if old_path else [path]
            subprocess.run(
                ["git", "-C", str(repo_root), "commit", "--only", "-m", msg, "--", *commit_targets],
                check=True,
            )
            # Refresh index entry in case a pre-commit hook (e.g. clang-format) modified the file
            if (repo_root / path).exists():
                subprocess.run(["git", "-C", str(repo_root), "add", "--", path], check=True)

        count += 1

    if count == 0:
        print("Nothing to commit.")
        return 0

    if args.dry_run:
        print(f"Would create {count} commit(s).")
    else:
        print(f"Created {count} commit(s).")
        if args.push:
            subprocess.run(["git", "-C", str(repo_root), "push"], check=True)

    return 0


if __name__ == "__main__":
    sys.exit(main())
