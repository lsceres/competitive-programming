#!/usr/bin/env python3
"""Install the pre-commit git hook for formatting C/C++ files with clang-format."""

from __future__ import annotations

import shutil
import stat
import subprocess
import sys
from pathlib import Path

PRE_COMMIT_HOOK = """#!/bin/sh
# Format staged C/C++ files with clang-format before each commit
files=$(git diff --cached --name-only --diff-filter=ACM -z | tr '\\0' '\\n' | grep -E '\\.(cpp|cc|cxx|h|hpp)$')
[ -z "$files" ] && exit 0

echo "$files" | while IFS= read -r f; do
  clang-format -i "$f"
  git add "$f"
done
"""


def main() -> int:
    repo_root = Path(
        subprocess.run(
            ["git", "rev-parse", "--show-toplevel"],
            check=True,
            capture_output=True,
            text=True,
        ).stdout.strip()
    )

    if shutil.which("clang-format") is None:
        print("Warning: clang-format not found in PATH. Install it before committing.")

    hook_rel = subprocess.run(
        ["git", "-C", str(repo_root), "rev-parse", "--path-format=absolute", "--git-path", "hooks/pre-commit"],
        check=True,
        capture_output=True,
        text=True,
    ).stdout.strip()
    hook_path = Path(hook_rel)

    hook_path.parent.mkdir(parents=True, exist_ok=True)
    hook_path.write_text(PRE_COMMIT_HOOK)
    hook_path.chmod(hook_path.stat().st_mode | stat.S_IXUSR | stat.S_IXGRP | stat.S_IXOTH)
    print("Done.")
    return 0


if __name__ == "__main__":
    sys.exit(main())
