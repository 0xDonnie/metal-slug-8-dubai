#!/usr/bin/env python3
"""Tests for reference-capture integrity and replay comparison."""
import contextlib
import io
from pathlib import Path
import tempfile
import unittest

from audit_recomp import ROOT
from mission1_capture import compare_traces, sha, validate_capture_identity


class CaptureTests(unittest.TestCase):
    def setUp(self):
        self.tmp=tempfile.TemporaryDirectory(prefix="capture_test_",dir=ROOT/"build")
        self.root=Path(self.tmp.name)
        (self.root/"record").mkdir()
        (self.root/"replay").mkdir()
        (self.root/"mission1.inp").write_bytes(b"test input")
        (self.root/"record/frames.csv").write_text("frame,joy\n1,ff\n2,fe\n",encoding="utf-8")
        (self.root/"replay/frames.csv").write_text("frame,joy\n1,ff\n2,fe\n",encoding="utf-8")
        self.identity={k:k for k in ("p1_sha256","p2_sha256","bios_archive_sha256","mame_exe_sha256")}
        self.metadata={**self.identity,"input_sha256":sha(self.root/"mission1.inp"),
                       "recorded_frames_sha256":sha(self.root/"record/frames.csv")}

    def tearDown(self):
        self.tmp.cleanup()

    def test_identity_rejects_tampered_input_and_frames(self):
        validate_capture_identity(self.metadata,self.identity,self.root)
        (self.root/"mission1.inp").write_bytes(b"changed")
        with self.assertRaisesRegex(ValueError,"Input recording differs"):
            validate_capture_identity(self.metadata,self.identity,self.root)
        (self.root/"mission1.inp").write_bytes(b"test input")
        (self.root/"record/frames.csv").write_text("frame,joy\n1,00\n",encoding="utf-8")
        with self.assertRaisesRegex(ValueError,"frame trace differs"):
            validate_capture_identity(self.metadata,self.identity,self.root)

    def test_comparison_reports_frame_and_screenshot_mismatches(self):
        (self.root/"record/frame_00000600.png").write_bytes(b"first")
        (self.root/"replay/frame_00000600.png").write_bytes(b"different")
        (self.root/"replay/frames.csv").write_text("frame,joy\n1,ff\n2,fd\n",encoding="utf-8")
        with contextlib.redirect_stdout(io.StringIO()):
            _,_,summary=compare_traces(self.root,self.root/"replay")
        self.assertEqual(summary["first_mismatch_frame"],2)
        self.assertEqual(summary["screenshot_mismatches"],["frame_00000600.png"])

    def test_matching_prefix_does_not_hide_early_replay_exit(self):
        (self.root/"replay/frames.csv").write_text("frame,joy\n1,ff\n",encoding="utf-8")
        with contextlib.redirect_stdout(io.StringIO()):
            _,_,summary=compare_traces(self.root,self.root/"replay")
        self.assertIsNone(summary["first_mismatch_frame"])
        self.assertEqual(summary["missing_recorded_frames"],1)
        self.assertFalse(summary["complete_recording_match"])


if __name__=="__main__":
    unittest.main()
