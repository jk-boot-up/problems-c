#!/usr/bin/env python3
"""Runs `make test` in every project, or in those of the given problems:  python3 tools/test_all.py [-j N] [NUMBER...]"""
import argparse
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent


def run(project):
    try:
        r = subprocess.run(["make", "-s", "test"], cwd=project, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, timeout=300)
        return project, r.returncode == 0, r.stdout.decode("utf-8", "replace")
    except subprocess.TimeoutExpired:
        return project, False, "timed out after 300 s"


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("-j", type=int, default=4)
    ap.add_argument("problems", nargs="*")
    args = ap.parse_args()
    patterns = [f"{int(n):04d}-*/v*/" for n in args.problems] or ["[0-9]*/v*/"]
    projects = sorted(d for pat in patterns for d in ROOT.glob(pat))
    with ThreadPoolExecutor(args.j) as pool:
        results = list(pool.map(run, projects))
    failed = [(d, out) for d, ok, out in results if not ok]
    for d, out in failed:
        print(f"=== FAILED {d.relative_to(ROOT)}\n{out}")
    tests = sum(line.startswith("PASS ") for _, _, out in results for line in out.splitlines())
    print(f"{len(projects) - len(failed)} of {len(projects)} projects pass, {tests} tests")
    sys.exit(bool(failed) or not projects)


if __name__ == "__main__":
    main()
