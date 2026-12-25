r"""Data-stage check for the modern / what-if ships: hull_skin_check on every modern ship MMOD found under DIR/models/ships (an overlay
or the game folder). FAIL = see-through hole in the hull skin (missing triangles, the Kongo wedge of B20.11). Coplanar overlap and
dark-uv are printed as WARN only (the shimmer agent's job).  python -B check_modern_ships.py DIR [--plant] [--all]
 --plant  runs hull_skin_check's four planted defects on the game's kongo_ultra.mmod (hole, flipped, coplanar, dark: every one must be
          caught); without it on the first ship of DIR (hole and coplanar).
 --all    every *.mmod of models/ships (default: the modern list below)
Allowlist: hull_skin_check_allow.tsv (holes judged from renders as walls / recesses)."""
import os, sys, glob
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import hull_skin_check as H

MODERN = ("kongo_ultra", "burke_ultra", "tico_ultra", "ohp_ultra", "saar5_ultra", "kilmuir_ultra", "liberty_ultra", "kirov_ultra", "slava_ultra",
          "stereg_ultra", "t055_ultra", "salem", "typhoon_ultra", "akula_ultra", "kilo_ultra", "surcoufultra", "admirable_v2", "black_swan_v2",
          "petya", "pc461", "g5_mtb")


def allow_for(name):
    out = []
    p = os.path.join(os.path.dirname(os.path.abspath(__file__)), "hull_skin_check_allow.tsv")
    for line in open(p, encoding="utf-8"):
        if line.startswith("#") or not line.strip():
            continue
        f = line.rstrip("\n").split("\t")
        if f[0] == name:
            out.append(tuple(float(v) for v in f[1:5]))
    return out


def main():
    a = [x for x in sys.argv[1:] if not x.startswith("--")]
    plant, every = "--plant" in sys.argv, "--all" in sys.argv
    if not a:
        print("usage: check_modern_ships.py DIR [--plant] [--all]"); return 2
    files = sorted(glob.glob(os.path.join(a[0], "models", "ships", "**", "*.mmod"), recursive=True) + glob.glob(os.path.join(a[0], "models", "ships", "**", "*.MMOD"), recursive=True))
    files = sorted({os.path.normcase(f): f for f in files}.values())
    files = [f for f in files if every or os.path.splitext(os.path.basename(f))[0].lower() in MODERN]
    if plant:
        game = r"C:\BSP\BSP_Source\out\game\models\ships\japan\kongo_ultra.mmod"       # all four plants are verified on this hull
        tgt = game if os.path.isfile(game) else (files[0] if files else None)
        if not tgt:
            print("HULL SKIN plant: no model to plant on"); return 1
        r = H.plant(tgt)
        print("plant", os.path.basename(tgt), r)
        need = ("hole", "flipped", "coplanar", "dark") if tgt == game else ("hole", "coplanar")      # flipped / dark depend on the hull's own data
        miss = [k for k in need if isinstance(r.get(k), dict) and r[k].get("caught") is False]
        print("HULL SKIN plant:", "MISSED " + ",".join(miss) if miss else "all planted defects caught")
        return 1 if miss else 0
    rc = 0
    for f in files:
        name = os.path.splitext(os.path.basename(f))[0].lower()
        m, rep, _ = H.check_model(f, allow=allow_for(name))
        bad = [r for r in rep if r["holes"]]                 # coplanar overlap is the shimmer check's: WARN here
        warn = sorted({(r["item"], "coplanar %.0f m2" % r["coplanar_m2"]) for r in rep if r["coplanar_m2"] >= 2.0})
        print(("FAIL " if bad else "ok   ") + name + ": %d skins" % len(rep) + ("" if not warn else "  (warn: %s)" % "; ".join("%s %s" % w for w in warn[:2])))
        for r in bad:
            if r["holes"]:
                print("   hull hole %s LOD%d: %s" % (r["item"], r["lod"], ", ".join("%dv %.1f m2 at %s" % (h["n"], h["area"], h["at"]) for h in r["holes"])))
        rc |= bool(bad)
    print("HULL SKIN: %d ships, %s" % (len(files), "FAIL" if rc else "ok"))
    return rc


if __name__ == "__main__":
    sys.exit(main())
