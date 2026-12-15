#!/usr/bin/env python3
"""Compile (with precompiled bits/stdc++.h) and run a C++ solution file."""

from __future__ import annotations

import argparse
import hashlib
import shutil
import subprocess
import sys
from pathlib import Path

from scripts.url_parser import REPO_ROOT, SUPPORTED_URLS_HELP, display_path, resolve_target

PCH_DIR = REPO_ROOT / ".pch"
PCH_FILE = PCH_DIR / "bits" / "stdc++.h.gch"
PCH_KEY_FILE = PCH_DIR / "key"
LAST_SOURCE_FILE = PCH_DIR / "last_source"

CXX_FLAGS = [
    "-O1",
    "-g1",
    "-Wall",
    "-Wextra",
    "-Wpedantic",
    "-std=c++23",
    "-fsanitize=address,undefined",
    "-fno-sanitize-recover=all",
    "-D_GLIBCXX_DEBUG",
    "-DLOCAL",
]


def compute_pch_key() -> str:
    result = subprocess.run(
        ["g++", "--version"],
        check=True,
        capture_output=True,
        text=True,
    )
    gpp_version = result.stdout.splitlines()[0] if result.stdout else ""
    payload = f"{' '.join(CXX_FLAGS)}\n{gpp_version}\n"
    return hashlib.sha256(payload.encode()).hexdigest()


def find_stdc_header() -> str:
    result = subprocess.run(
        ["g++", "-E", "-x", "c++", "-", "-M"],
        input="#include <bits/stdc++.h>\n",
        check=True,
        capture_output=True,
        text=True,
    )
    for token in result.stdout.split():
        if token.endswith("bits/stdc++.h"):
            return token
    raise RuntimeError("Could not locate bits/stdc++.h")


def ensure_pch() -> bool:
    pch_key = compute_pch_key()
    current_key = PCH_KEY_FILE.read_text().strip() if PCH_KEY_FILE.is_file() else None
    if PCH_FILE.is_file() and current_key == pch_key:
        return True

    print("Precompiling bits/stdc++.h (one-time per flag/compiler change)...")
    try:
        std_header = find_stdc_header()
    except (subprocess.CalledProcessError, RuntimeError) as exc:
        print(f"Error: {exc}", file=sys.stderr)
        print("=== PCH Compilation Failed ===")
        return False

    PCH_FILE.parent.mkdir(parents=True, exist_ok=True)
    res = subprocess.run(
        ["g++", *CXX_FLAGS, "-x", "c++-header", std_header, "-o", str(PCH_FILE)]
    )
    if res.returncode == 0:
        PCH_KEY_FILE.write_text(f"{pch_key}\n")
        return True

    PCH_FILE.unlink(missing_ok=True)
    PCH_KEY_FILE.unlink(missing_ok=True)
    print("=== PCH Compilation Failed ===")
    return False


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(
        description="Compile and run a C++ solution from a file path or problem URL.",
        epilog=SUPPORTED_URLS_HELP,
        formatter_class=argparse.RawDescriptionHelpFormatter,
    )
    parser.add_argument(
        "source",
        metavar="TARGET",
        help="Path to C++ source file or problem URL",
    )
    args = parser.parse_args(argv)

    try:
        source = resolve_target(args.source)
    except ValueError as exc:
        print(f"Error: {exc}", file=sys.stderr)
        return 1

    target = Path("solution")

    if not source.is_file():
        print(f"Error: Source file '{display_path(source)}' not found.", file=sys.stderr)
        return 1

    if not ensure_pch():
        return 1

    ld_flags = ["-fuse-ld=lld"] if shutil.which("ld.lld") else []

    resolved_source = str(source.resolve())
    last_source = LAST_SOURCE_FILE.read_text().strip() if LAST_SOURCE_FILE.is_file() else None
    needs_compile = (
        not target.is_file()
        or last_source != resolved_source
        or source.stat().st_mtime > target.stat().st_mtime
    )

    if needs_compile:
        print(f"Compiling {display_path(source)}...")
        cmd = [
            "g++",
            f"-I{PCH_DIR}",
            "-Winvalid-pch",
            *CXX_FLAGS,
            *ld_flags,
            str(source),
            "-o",
            str(target),
        ]
        res = subprocess.run(cmd)
        if res.returncode == 0:
            LAST_SOURCE_FILE.write_text(f"{resolved_source}\n")
            print("=== Compilation Successful ===")
        else:
            print("=== Compilation Failed ===")
            return 1
    else:
        print(f"Skipping compilation ({target} is up to date).")

    print("----------------------------------------")

    input_file = None
    for candidate in (Path("input.txt"), Path("in.txt")):
        if candidate.is_file():
            input_file = candidate
            break

    if input_file is not None:
        with input_file.open("rb") as f:
            run_res = subprocess.run([str(target.resolve())], stdin=f)
    else:
        run_res = subprocess.run([str(target.resolve())])

    print("----------------------------------------")
    return run_res.returncode


if __name__ == "__main__":
    sys.exit(main())
