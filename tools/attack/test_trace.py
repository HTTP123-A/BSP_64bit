"""Offline plants for the attack log reader."""
import ctypes
if hasattr(ctypes, "windll"):
    ctypes.windll.kernel32.SetErrorMode(3)

import importlib.util
from pathlib import Path
import tempfile
import unittest
import xml.etree.ElementTree as ET

spec = importlib.util.spec_from_file_location("attack_reader", Path(__file__).with_name("trace.py"))
reader = importlib.util.module_from_spec(spec)
spec.loader.exec_module(reader)


class TraceTests(unittest.TestCase):
    def test_pending_refusal(self):
        log = """ATTACK t=2 plane=8 event=request
ATTACK t=2 plane=8 event=pending result=disconnected
ATTACK t=2 plane=8 event=sample task=level order=6 target=4 range=40 height=150 x=0 z=2 test.first_tick=1
"""
        with tempfile.TemporaryDirectory(dir=Path.cwd()) as folder:
            result = reader.report(reader.attacks(log.splitlines())[0], Path(folder) / "pending.svg")
            self.assertIn("gate order: pending.disconnected", result)

    def test_veto(self):
        log = """[0 t1] ATTACK t=0 plane=1 event=sample task=dive order=4 target=7 range=50 height=300 x=0 z=0 test.height=0
ATTACK t=0 plane=2 event=sample task=rocket order=3 target=8 range=200 height=100 x=1 z=2
ATTACK t=0.2 plane=1 event=sample task=glide order=4 target=7 range=12 height=170 x=20 z=8 test.delay=1 test.heading=0 test.spacing=0
ATTACK t=0.3 plane=1 event=order_left
ATTACK t=0.4 plane=1 event=sample task=dive order=4 target=7 range=10 height=200 x=5 z=4 test.height=1
ATTACK t=0.5 plane=1 event=sample task=dive order=4 target=7 range=0 height=nan x=0 z=0
"""
        groups = reader.attacks(log.splitlines())
        self.assertEqual([len(g) for g in groups], [2, 1, 1])
        with tempfile.TemporaryDirectory(dir=Path.cwd()) as folder:
            svg = Path(folder) / "plant.svg"
            result = reader.report(groups[0], svg)
            self.assertIn("False at closest approach: heading, spacing", result)
            self.assertIn("gate order: heading", result)
            self.assertEqual(len(ET.parse(svg).findall(".//{*}polyline")), 2)
            self.assertIn("unknown", reader.report(groups[1], svg))
            self.assertIn("gate order: none", reader.report(groups[2], svg))


if __name__ == "__main__":
    unittest.main()
