#!/usr/bin/env python3
"""Create competitive programming solution files from paths or problem URLs."""

from __future__ import annotations

import argparse
import shutil
import sys
from pathlib import Path

from scripts.url_parser import REPO_ROOT, SUPPORTED_URLS_HELP, display_path, resolve_target

TEMPLATE = REPO_ROOT / "template.cpp"


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(
        description="Create solution files from template.cpp using file paths or problem URLs.",
        epilog=SUPPORTED_URLS_HELP,
        formatter_class=argparse.RawDescriptionHelpFormatter,
    )
    parser.add_argument(
        "targets",
        nargs="+",
        metavar="TARGET",
        help="File path(s) or problem URL(s)",
    )
    args = parser.parse_args(argv)

    if not TEMPLATE.is_file():
        print(f"Error: template not found at {TEMPLATE}", file=sys.stderr)
        return 1

    resolved_targets: list[Path] = []
    for raw in args.targets:
        try:
            target = resolve_target(raw)
        except ValueError as exc:
            print(f"Error: {exc}", file=sys.stderr)
            return 1
        if target.exists():
            print(f"Error: {display_path(target)} already exists", file=sys.stderr)
            return 1
        resolved_targets.append(target)

    for target in resolved_targets:
        target.parent.mkdir(parents=True, exist_ok=True)
        shutil.copy2(TEMPLATE, target)
        print(f"Created {display_path(target)}")

    return 0


if __name__ == "__main__":
    sys.exit(main())
