#!/usr/bin/env python3
"""Local development entry point. Python 3.10+, CMake 3.25+, no network services."""
import argparse
import json
import os
from pathlib import Path
import sqlite3
import statistics
import subprocess
import sys
import time

from dev_workspace import ROOT, STATE, BUILD, git, lease, protect, replace_source, write_json
from dev_runner import build, tests, replay, binary


def positive(value):
    n = int(value)
    if n < 1:
        raise argparse.ArgumentTypeError("expected a positive integer")
    return n


def parse(argv):
    parser = argparse.ArgumentParser(description=__doc__)
    actions = parser.add_subparsers(dest="action", required=True)
    for name in "status protect replace build test verify replay diagnose benchmark search index".split():
        sub = actions.add_parser(name)
        sub.add_argument("--timeout", type=positive, default=600, help="seconds per child process")
        sub.add_argument("--config", choices=["Debug", "Release"], default="Debug" if name == "diagnose" else "Release")
        sub.add_argument("--json", action="store_true")
        if name == "replace":
            sub.add_argument("path")
            sub.add_argument("replacement", type=Path)
            sub.add_argument("--sha256", required=True)
        if name == "build":
            sub.add_argument("--jobs", type=positive, default=min(os.cpu_count() or 1, 4))
            sub.add_argument("--target", action="append", default=[])
            sub.add_argument("--headless", action="store_true", help="configure without SDL3")
            sub.add_argument("--configure", action="store_true", help="configure with SDL3")
        if name in ("test", "verify"):
            sub.add_argument("names", nargs="*")
            sub.add_argument("--list", action="store_true")
            sub.add_argument("--suite", choices=["unit", "verify", "regression", "all"],
                             default="verify" if name == "verify" else "unit")
        if name in ("replay", "diagnose", "benchmark"):
            sub.add_argument("--periods", type=positive, default=600)
            sub.add_argument("--inputs", default="-")
            sub.add_argument("--start", default="boot", help="machine (power-on), attract, boot (title with a credit) or a start state")
            sub.add_argument("--pacing", choices=["fixed", "original"], default="fixed")
            sub.add_argument("--report", help="*_report.txt of a stop or F6 capture: sets periods, start, pacing and inputs")
            sub.add_argument("--runs", type=positive, default=3 if name == "benchmark" else 1)
        if name == "search":
            sub.add_argument("query")
            sub.add_argument("--kind", choices="docs source test definition declaration dependency metadata failure".split())
            sub.add_argument("--limit", type=positive, default=15)
    return parser.parse_args(argv)


def execute(args):
    if args.action == "status":
        return [], {"revision": git("rev-parse", "HEAD"), "changes": git("status", "--short").splitlines(),
                    "worktrees": git("worktree", "list").splitlines(), "build": str(BUILD),
                    "configured": (BUILD/"CMakeCache.txt").is_file(),
                    "probe": str(binary(args.config, "display_probe"))}
    if args.action == "protect":
        return [], protect()
    if args.action == "replace":
        return [], replace_source(args.path, args.replacement, args.sha256)
    if args.action in ("index", "search"):
        from dev_index import query
        return [], query(args)
    if args.action == "build":
        if any(not n or not n.replace("_", "").isalnum() for n in args.target):
            raise ValueError("Invalid CMake target")
        return build(args)
    if args.action in ("test", "verify"):
        return tests(args)
    if args.action == "diagnose" and args.config != "Debug":
        raise ValueError("Use a Debug build for diagnostics")
    results = []
    for i in range(args.runs):
        result = replay(args, args.action + (str(i+1) if args.runs > 1 else ""))
        results.append(result)
        if result["status"] != "passed":
            break
        if result["hashes"] != results[0]["hashes"]:
            result.update(status="test", output="Replay RAM or image changed between runs")
            break
    return results, {"median_wall_seconds": statistics.median(r["seconds"] for r in results)}


def main(argv=None):
    argv = sys.argv[1:] if argv is None else argv
    started = time.monotonic()
    os.chdir(ROOT)
    try:
        args = parse(argv)
    except SystemExit as exc:
        if exc.code and "--json" in argv:
            print(json.dumps({"status":"usage", "seconds":time.monotonic()-started, "code":2}))
        return exc.code
    report = {"action": args.action, "configuration": args.config, "status": "passed", "steps":[]}
    try:
        with lease():
            steps, info = execute(args)
            report.update(steps=steps, **info)
            for category in ("infrastructure", "timeout", "build", "test"):
                if any(s["status"] == category for s in steps):
                    report["status"] = category
                    break
            report["seconds"] = round(time.monotonic()-started, 4)
            write_json(STATE / (args.action + ".json"), report)
            if report["status"] != "passed":
                write_json(STATE / "failures" / f"{args.action}-{time.time_ns()}.json", report)
    except (OSError, RuntimeError, ValueError, subprocess.SubprocessError, sqlite3.Error, KeyError) as exc:
        report.update(status="infrastructure", error=str(exc), seconds=round(time.monotonic()-started, 4))
    if args.json:
        print(json.dumps(report))
    else:
        for step in report["steps"]:
            print(f"{step['status']:15} {step['name']}  {step['seconds']:.3f}s")
            if step["status"] != "passed" or args.action in ("replay", "benchmark", "diagnose"):
                print(step["output"].strip())
        for key, value in report.items():
            if key in ("action", "status", "configuration", "steps", "seconds"):
                continue
            if key == "matches":
                for hit in value:
                    print(f"{hit['path']}:{hit['line']} [{hit['kind']}] {hit['text']}")
            elif isinstance(value, list):
                print(*value, sep="\n")
            else:
                print(key, value)
        print(f"{args.action} {report['status']} in {report['seconds']:.3f}s")
    return {"passed":0, "test":1, "infrastructure":2, "timeout":3, "build":4}[report["status"]]


if __name__ == "__main__":
    sys.exit(main())
