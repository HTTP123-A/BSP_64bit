import ctypes
if hasattr(ctypes, "windll"):
    ctypes.windll.kernel32.SetErrorMode(3)

import unittest
import csv
import io
from contextlib import redirect_stdout
from pathlib import Path
from tempfile import TemporaryDirectory
from frame_report import check, report, CUTS, VIEWS


class ReportTest(unittest.TestCase):
    def test_scene_estimates_and_missing_view(self):
        values = dict(draws=3, triangles=24, tested=0, repeats=1, sections=3, sprites=0,
                      offscreen=0, submitted_tris=24, scene_tested=3, est_foliage_tris=0)
        for key in CUTS:
            values[key] = values[key+"_tris"] = 0
            values["scene_"+key] = 2 if key == "outside" else 0
            values["scene_"+key+"_tris"] = 16 if key == "outside" else 0
        with TemporaryDirectory() as folder:
            path = Path(folder)/"frame.csv"
            with path.open("w", newline="") as stream:
                writer = csv.writer(stream)
                writer.writerow(["frame","view",*values])
                for view in sorted(VIEWS):
                    writer.writerow([0,view,*values.values()])
            output = io.StringIO()
            with redirect_stdout(output):
                report(path)
            self.assertIn("outside: 16.00 draws, 128.00 triangles", output.getvalue())
            path.write_text("\n".join(path.read_text().splitlines()[:-1]))
            with self.assertRaisesRegex(ValueError, "incomplete"):
                report(path)

    def test_planted_miscount(self):
        row = dict(draws=6, triangles=12, tested=5, repeats=0, sections=0, sprites=0, offscreen=0)
        for key in CUTS:
            row[key], row[key+"_tris"] = 1, 2
        check(row)
        row["px2"] = 2
        with self.assertRaisesRegex(ValueError, "thresholds"):
            check(row)


if __name__ == "__main__":
    unittest.main()
