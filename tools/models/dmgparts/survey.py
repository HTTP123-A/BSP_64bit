r"""Damage-part survey of ship models: per model the sections (ep/roncs pairs), intact and wreck LOD 0 triangles, how
much of the wreck is flat dark slab (mean vertex colour, triangles per m2), and whether its intact part was rebuilt.
python -B survey.py <models folder> <out.tsv>"""
import glob, os, sys
import numpy as np
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "mod", "validate"))
import mmodio  # noqa
import dmgparts as D


def row(path):
    s = D.Ship(path)
    if not s.sections:
        return None
    out = dict(model=path.replace("\\", "/").split("/models/")[-1], sections=len(s.sections), ep=0, wreck=0, area_ep=0.0, area_wr=0.0, dark=[], tex=set())
    for num, pre, epb, rob in s.sections:
        for b, key in ((epb, "ep"), (rob, "wreck")):
            S, keys = s.soup(0, [b], ("ship",))
            if S is None:
                continue
            out[key] += len(S["P"])
            A = 0.5 * np.linalg.norm(np.cross(S["P"][:, 1] - S["P"][:, 0], S["P"][:, 2] - S["P"][:, 0]), axis=1)
            out["area_" + ("ep" if key == "ep" else "wr")] += A.sum()
            if key == "wreck":
                out["dark"].append(float((S["C"].mean(-1).mean(1) * A).sum() / max(A.sum(), 1e-9)))
                for k in keys:
                    out["tex"].update(t for t in k[1] if "camo" in t or "_trim" in t)
            else:
                for k in keys:
                    out["tex"].update(t for t in k[1] if "_trim" in t or "x_" in t)
    return out


def main(folder, dst):
    files = sorted(glob.glob(os.path.join(folder, "**", "*.mmod"), recursive=True) + glob.glob(os.path.join(folder, "**", "*.MMOD"), recursive=True))
    rows = []
    for f in files:
        try:
            r = row(f)
        except Exception as e:
            print("skip", f, e)
            continue
        if r:
            rows.append(r)
    with open(dst, "w", encoding="utf-8") as o:
        o.write("model\tsections\tintact_tris\twreck_tris\twreck_per_intact\twreck_tris_per_m2\twreck_mean_colour\tkit_rebuilt\n")
        for r in rows:
            kit = any("_trim" in t for t in r["tex"])
            o.write("%s\t%d\t%d\t%d\t%.2f\t%.2f\t%.2f\t%s\n" % (r["model"], r["sections"], r["ep"], r["wreck"], r["wreck"] / max(r["ep"], 1), r["wreck"] / max(r["area_wr"], 1e-9),
                                                         np.mean(r["dark"]) if r["dark"] else -1, "yes" if kit else ""))
    print(len(rows), "models with damage sections ->", dst)


if __name__ == "__main__":
    main(sys.argv[1], sys.argv[2])
