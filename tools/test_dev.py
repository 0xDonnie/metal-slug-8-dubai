"""Isolated tests for developer plumbing. No game, Git mutations or real worktree locks."""
import json
from pathlib import Path
import sys
import tempfile
import unittest
from unittest.mock import patch

import dev_index
import dev_runner
import dev_workspace as ws
import recomp_registry as registry


class DeveloperTools(unittest.TestCase):
    def test_stage_coverage_and_truncation(self):
        with patch.object(ws, "ROOT", Path(__file__).resolve().parents[1]):
            self.assertGreaterEqual(ws.check_stage_sources(), 1375)
        folder = self.root / "tools/stage"
        folder.mkdir(parents=True)
        (folder / "groups.inc").write_text("STAGE_GROUP(sample)\n")
        (folder / "sample.cpp").write_text("int stage_sample() {")
        with self.assertRaisesRegex(ValueError, "truncation"):
            ws.check_stage_sources()
        (folder / "groups.inc").write_text("STAGE_GROUP(sample)\n" * 2)
        with self.assertRaisesRegex(ValueError, "Duplicate"):
            ws.check_stage_sources()

    def setUp(self):
        temp = tempfile.TemporaryDirectory()
        self.addCleanup(temp.cleanup)
        self.root = Path(temp.name).resolve()
        self.state = self.root / "build/dev"
        for mock in (patch.multiple(ws, ROOT=self.root, BUILD=self.root / "build", STATE=self.state),
                     patch.multiple(dev_runner, ROOT=self.root, BUILD=self.root / "build", STATE=self.state)):
            mock.start()
            self.addCleanup(mock.stop)

    def test_exclusive_and_released_on_exception(self):
        with self.assertRaisesRegex(RuntimeError, "busy"):
            with ws.lease(), ws.lease():
                self.fail("concurrent workspace access")
        with ws.lease():
            self.assertTrue((self.state / "workspace.lock").is_file())

    def test_replacement_preserves_previous_source_and_rejects_stale_hash(self):
        f, candidate = self.root / "suite.cpp", self.root / "candidate"
        f.write_bytes(b"original")
        candidate.write_bytes(b"improved")
        old = ws.digest(f.read_bytes())
        with patch.object(ws, "sources", lambda: [(f.name, f)]):
            ws.replace_source(f.name, candidate, old)
            self.assertEqual((self.state / "objects" / old).read_bytes(), b"original")
            with self.assertRaises(RuntimeError):
                ws.replace_source(f.name, candidate, old)
            candidate.write_bytes(b"")
            with self.assertRaises(ValueError):
                ws.replace_source(f.name, candidate, ws.digest(f.read_bytes()))
        self.assertEqual(f.read_bytes(), b"improved")

    def test_classification_and_timeouts(self):
        cmd = [sys.executable, "-c"]
        self.assertEqual(dev_runner.run("bad", cmd + ["raise SystemExit(7)"], 10, "test")["status"], "test")
        self.assertEqual(dev_runner.run("missing", [self.root / "no-program"], 10)["status"], "infrastructure")
        self.assertEqual(dev_runner.run("wait", cmd + ["import time; time.sleep(30)"], 0.15)["status"], "timeout")

    def test_deployment_does_not_overwrite_a_running_copy(self):
        f = dev_runner.binary("Release", "MSlug2")
        f.parent.mkdir(parents=True)
        with patch.object(dev_runner, "git", return_value="rev"):
            f.write_bytes(b"one")
            first = dev_runner.deploy("Release")
            self.assertEqual(first, dev_runner.deploy("Release"))
            f.write_bytes(b"two")
            second = dev_runner.deploy("Release")
            self.assertNotEqual(first["executable"], second["executable"])
            self.assertEqual(Path(first["executable"]).read_bytes(), b"one")

    def test_registry_rejects_duplicate_identifiers_and_classifications(self):
        f = self.root / "rows.jsonl"
        row = json.dumps(next(iter(registry.RECORDS.values())))
        f.write_text(row + "\n" + row)
        with self.assertRaisesRegex(ValueError, "duplicate"):
            registry.load(f)
        f.write_text(row[:-1] + ', "evidence": "SYNTHETIC"}')
        with self.assertRaisesRegex(ValueError, "Duplicate field"):
            registry.load(f)

    def test_incremental_index_replaces_and_removes_rows(self):
        import sqlite3
        file = self.root / "source.cpp"
        file.write_text("bool first() {}")
        entries = [("src/source.cpp", file)]
        with sqlite3.connect(":memory:") as db, patch.object(dev_index, "candidates", lambda: entries):
            self.assertEqual(dev_index.update(db)["updated"], 1)
            self.assertEqual(dev_index.update(db)["updated"], 0)
            file.write_text("bool second() {}")
            self.assertEqual(dev_index.update(db)["updated"], 1)
            self.assertEqual(db.execute("select symbol from lines").fetchall(), [("second",)])
            entries.clear()
            self.assertEqual(dev_index.update(db)["removed"], 1)
            self.assertFalse(db.execute("select * from lines").fetchall())
