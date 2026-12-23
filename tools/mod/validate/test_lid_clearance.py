"""Plants for lid_clearance.py (no ship or lid part inside a VLS lid, closed or open; no hull inside a device's static parts).
The owner's picture of 22 Dec 2026: the Iowa 1984 Mk 143 boxes (device 770, abl_iowa.mmod, on Iowa45 slots 26 / 27 / 30 / 31) cut
through the 1945 Bofors tubs and the after deckhouse. python test_lid_clearance.py [models dir]
- synthetic: a lid lying on a deck passes; a lid sunk 0.2 m into the deck fails (closed and standing); a lid seated 4 cm in its coaming
  only warns; a wall just behind the hinge, that the lid sweeps into when it stands up, fails open only; a two-sided lid (both windings)
  is still solid; a static part through a deck fails, one standing on it passes.
  The rule sees a hull SURFACE inside a lid (that is what shows); a lid buried whole inside a solid block shows nothing and is not looked for.
- game files: the installed abl_iowa.mmod on the four slots must fail (skipped when the files are not there)."""
import os, sys, subprocess
import numpy as np
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import lid_clearance as lc


def box(lo, hi, two_sided=False):
    (ax, ay, az), (bx, by, bz) = lo, hi
    q = [[(ax, by, az), (ax, by, bz), (bx, by, bz), (bx, by, az)], [(ax, ay, az), (bx, ay, az), (bx, ay, bz), (ax, ay, bz)],
         [(ax, ay, az), (ax, by, az), (bx, by, az), (bx, ay, az)], [(bx, ay, bz), (bx, by, bz), (ax, by, bz), (ax, ay, bz)],
         [(ax, ay, bz), (ax, by, bz), (ax, by, az), (ax, ay, az)], [(bx, ay, az), (bx, by, az), (bx, by, bz), (bx, ay, bz)]]
    t = []
    for a, b, c, d in q:
        t += [(a, b, c), (a, c, d)] + ([(a, c, b), (a, d, c)] if two_sided else [])
    return np.array(t, float)


def node(o):
    M = np.eye(4); M[3, :3] = o; return M


def run(hull, lid_at, lid=None, solids=(), name="vls_lid1_a90"):
    lid = box((-0.5, 0, 0), (0.5, 0.1, 1.0)) if lid is None else lid
    return lc.check(hull, ["hull"] * len(hull), [(name, node(lid_at), lid)], list(solids), out=lambda *a: None)


deck = box((-5, -1, -5), (5, 0, 5))
ok = True
def want(label, got, exp):
    global ok; ok &= got == exp; print(("PASS " if got == exp else "FAIL ") + f"{label}: (fail, warn) = {got}, wanted {exp}")
want("lid lying on the deck", run(deck, (0, 0, 0)), (0, 0))
thick = box((-0.5, 0, 0), (0.5, 0.4, 1.0))                                 # a 0.4 m thick lid, hinge on its z = 0 edge
want("plant: lid sunk 0.2 m into the deck (closed and standing)", run(deck, (0, -0.2, 0), lid=thick), (2, 0))
want("lid seated 4 cm in its coaming (closed and standing)", run(deck, (0, -0.04, 0), lid=box((-0.5, 0, 0), (0.5, 0.2, 1.0))), (0, 2))
want("plant: wall behind the hinge, swept when standing", run(np.r_[deck, box((-1, 0, -0.3), (1, 2, -0.25))], (0, 0, 0), lid=thick), (1, 0))
want("plant: two-sided lid sunk into the deck", run(deck, (0, -0.2, 0), lid=box((-0.5, 0, 0), (0.5, 0.4, 1.0), True)), (2, 0))
want("plant: static leg through a deck", lc.check(box((-5, 1, -5), (5, 1.2, 5)), ["hull"] * 12, [], [("leg", box((-0.2, 0, -0.2), (0.2, 2, 0.2)))], out=lambda *a: None), (1, 0))
want("static leg standing on a deck", lc.check(deck, ["hull"] * 12, [], [("leg", box((-0.2, 0, -0.2), (0.2, 2, 0.2)))], out=lambda *a: None), (0, 0))

base = sys.argv[1] if len(sys.argv) > 1 else r"C:\BSP\BSP_Source\out\game\models"
ship, dev = os.path.join(base, "ships", "us", "Iowa45.MMOD"), os.path.join(base, "devices", "us", "abl_iowa.mmod")
if os.path.exists(ship) and os.path.exists(dev):
    r = subprocess.run([sys.executable, "-B", os.path.join(os.path.dirname(os.path.abspath(__file__)), "lid_clearance.py"), ship, "--device", dev, "26,27,30,31"],
                       capture_output=True, text=True)
    res = [l for l in r.stdout.splitlines() if l.startswith("RESULT")]
    caught = r.returncode == 1 and res and "FAIL" in res[-1]
    ok &= bool(caught); print(("PASS " if caught else "FAIL ") + "plant: Iowa 1984 boxes as installed (owner's picture) -> " + (res[-1] if res else r.stderr[-300:]))
else:
    print("skip: game files not found:", ship, dev)
print("RESULT", "PASS" if ok else "FAIL"); sys.exit(0 if ok else 1)
