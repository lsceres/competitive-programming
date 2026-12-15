"""Resolve competitive programming problem URLs and paths to repository file paths."""

from __future__ import annotations

import re
from pathlib import Path
from urllib.parse import urlparse

REPO_ROOT = Path(__file__).resolve().parent.parent

SUPPORTED_URLS_HELP = (
    "Supported URLs:\n"
    "  AtCoder:        https://atcoder.jp/contests/abc153/tasks/abc153_d\n"
    "  Advent of Code: https://adventofcode.com/2024/day/1\n"
    "  Project Euler:  https://projecteuler.net/problem=15"
)


def resolve_url(url: str, repo_root: Path = REPO_ROOT) -> Path:
    """Resolve an AtCoder, Advent of Code, or Project Euler URL to a target path."""
    parsed = urlparse(url)
    host = parsed.netloc.lower()
    if host.startswith("www."):
        host = host[4:]
    path = parsed.path.rstrip("/")

    # AtCoder: https://atcoder.jp/contests/<contest>/tasks/<task_id>
    if host == "atcoder.jp":
        match = re.fullmatch(r"/contests/([^/]+)/tasks/([^/]+)", path)
        if not match:
            raise ValueError(f"Unsupported AtCoder URL format: {url}")
        contest, task_id = match.group(1), match.group(2)
        if "_" in task_id:
            problem = task_id.rsplit("_", 1)[1].lower()
        else:
            problem = task_id.lower()
        return repo_root / "atcoder" / contest / f"{problem}.cpp"

    # Advent of Code: https://adventofcode.com/<year>/day/<day>
    if host == "adventofcode.com":
        match = re.fullmatch(r"/(\d{4})/day/(\d+)(?:/input)?", path)
        if not match:
            raise ValueError(f"Unsupported Advent of Code URL format: {url}")
        year = match.group(1)
        day = int(match.group(2))
        return repo_root / "advent-of-code" / year / f"{day:02d}.cpp"

    # Project Euler: https://projecteuler.net/problem=<number>
    if host == "projecteuler.net":
        match = re.fullmatch(r"/(?:problem|minimal)=(\d+)", path)
        if not match:
            raise ValueError(f"Unsupported Project Euler URL format: {url}")
        number = int(match.group(1))
        return repo_root / "project-euler" / f"{number:04d}.cpp"

    raise ValueError(
        f"Unsupported URL host '{parsed.netloc}'. "
        "Supported sites: atcoder.jp, adventofcode.com, projecteuler.net"
    )


def resolve_target(arg: str, repo_root: Path = REPO_ROOT) -> Path:
    """Resolve a CLI argument (URL or file path) into a target file Path."""
    if arg.startswith(("http://", "https://")):
        return resolve_url(arg, repo_root=repo_root)
    return Path(arg)


def display_path(path: Path) -> str:
    """Format a path relative to cwd when possible for cleaner output."""
    try:
        return str(path.resolve().relative_to(Path.cwd().resolve()))
    except ValueError:
        return str(path)
