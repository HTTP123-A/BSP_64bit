"""Stage J2 after the vehicle HUD layer. Read GAME and write a separate overlay."""
import ctypes
import os
if os.name == "nt":
    ctypes.windll.kernel32.SetErrorMode(3)

import argparse
from pathlib import Path
import re
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "checks"))
import kept_effects

GUI = Path("interface/gui_ship.lua")
FX = Path("scripts/datatables/autoload/zz_shellkind_fx.lua")
SOURCES = {"AP": "bullethit_mg_armour_big", "APHE": "explosion_bomb_small",
           "SAP": "SAP_AP_HIT", "HE": "msl_blast_fire"}
# 23.12: on the left of the hud layer's ship_info_plate above the dial (hud_stage make.py INFO_PLATE; the range is on its right)
WIDGET = """
    GuiScreen["ship_shell_Text"] = {
        ["Pos"] = { 1.212693, 0.649414, -17.000000 },
        ["Size"] = { 0.046000, 0.026000 },
        ["Pivot"] = { 0.000000, 0.500000 },
        ["geOrder"] = 13,
        ["Font"] = "Arial16",
        ["Align"] = "Left",
        ["VerticalAlign"] = "Center",
        ["DefaultShadow"] = 0,
    }
"""


def particle(path, kind):
    data = path.read_bytes().decode("latin1")
    if kind == "AP":
        # Keep the spark and flash. Turn the fireball into a short dark mark.
        start = data.index("Particle Particle0 SpriteParticle")
        end = data.index("Particle Particle0 SpriteParticle", start + 1)
        mark = data[start:end].replace("Shader Additive", "Shader Alpha").replace("p_fireball_a0000", "p_glow_add")
        for key, value in (("Size", "Const 1.6000"), ("Lifetime", "Const 0.8500"),
                           ("Alpha", "Linear 3 0 1 65 1 100 0"), ("Color_[RGB]", "Const 0.0250")):
            mark, count = re.subn(r"(Param " + key + r" 0\.0000 )[^\r\n]+", r"\g<1>" + value, mark)
            if count != (3 if key.startswith("Color") else 1):
                raise ValueError("Unexpected AP particle field " + key)
        data = data[:start] + mark + data[end:]
    if kind == "HE":
        # Shrink the missile flash and shorten its smoke trail to a puff.
        def shrink(match):
            curve = match[2].split()
            for i in range(1, len(curve), 2):
                curve[i] = f"{float(curve[i]) * 0.4:.4f}"
            return match[1] + " ".join(curve)
        data = re.sub(r"(Param Size [\d.]+ Linear \d+ )([^\r\n]+)", shrink, data)
        data = data.replace("Lifetime 30.0000 Const 6.0000", "Lifetime 30.0000 Const 1.5000")
    # Keep impacts visible at the same ranges as the artillery sights.
    data = re.sub(r"(Param (?:LODOuterDistance|LODFadeOut) 0\.0000 Const )[\d.]+", r"\g<1>14000.0000", data)
    return data.encode("latin1")


def stage(game, out):
    if game.resolve() == out.resolve():
        raise ValueError("Use a separate overlay directory")
    gui = (game / GUI).read_bytes()
    if b'ship_speed_num1_Icon' not in gui or b'ship_shell_Text' in gui:
        raise ValueError("Expected the ship layout before J2")
    existing = kept_effects.definitions(game.as_posix())
    files = {GUI: gui + WIDGET.encode(), FX: Path(__file__).with_name(FX.name).read_bytes()}
    for number, (kind, source) in enumerate(SOURCES.items(), 953):
        if number in existing:
            raise ValueError(f"Effects[{number}] already in use")
        files[Path(f"particles/shell_hit_{kind.lower()}.pes")] = particle(game / "particles" / (source + ".pes"), kind)
    for path, data in files.items():
        dest = out / path
        dest.parent.mkdir(parents=True, exist_ok=True)
        dest.write_bytes(data)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("game", type=Path)
    parser.add_argument("out", type=Path)
    args = parser.parse_args()
    stage(args.game, args.out)
