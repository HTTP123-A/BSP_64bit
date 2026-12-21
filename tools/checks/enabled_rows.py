"""Check player registrations before the dispatcher picks its first row."""
import ctypes
import sys
if sys.platform == "win32":
    ctypes.windll.kernel32.SetErrorMode(3)

from collections import defaultdict
import json
from pathlib import Path
import re

ROOT = Path(__file__).resolve().parents[2]
CLEAN = ROOT / "src/x64/clean"
sys.path.insert(0, str(CLEAN))
import exe_rows

KEY = r'(?:0x[\da-fA-F]+[uU]?|EXE_ROW\([\w:]+\)|(?:s32\()?(?:(?:::)?game::)?(?:exe::)?fn::[\w:]+\)?)'
ROW = re.compile(r'\{\s*(' + KEY + r')\s*,\s*"([\w.-]+)"\s*,\s*"')
MACRO = re.compile(r'\bREPLACE\(\s*(' + KEY + r')\s*,\s*(\w+)\s*,')
SHORT = re.compile(r'^(?:ROW|MEMBER|REGISTERS|STDCALL|CDECL)\(\s*(' + KEY + r')\s*,', re.M)


def address(key, names):
    if key.startswith("0x"):
        return int(key.rstrip("uU"), 16)
    return names[key[key.index("fn::"):].rstrip(")")]


def entries(text, names):
    text = re.sub(r'//[^\n]*|/\*.*?\*/', '', text, flags=re.S)
    for pattern in (ROW, MACRO):
        for key, module in pattern.findall(text):
            yield address(key, names), module


def duplicates(rows, switches, origins):
    active = defaultdict(list)
    for va, module in rows:
        h = f"{va:08X}"
        old = origins.get(va)
        keys = [h + ":" + module, h, module]
        if old:
            keys.extend([h + ":" + old, old])
        keys.append("all")
        if next((switches[k] for k in keys if k in switches), 0):
            active[h].append(module)
    return {h: v for h, v in active.items() if len(v) > 1}


def check():
    names = exe_rows.names(str(CLEAN))
    modules = json.loads((CLEAN / "modules.json").read_text())
    ini = (ROOT / "config/game/replace.ini").read_text(encoding="utf8")
    switches = {k: int(v) for k, v in re.findall(r'^\s*([^;\s=]+)\s*=\s*(-?\d+)', ini, re.M)}
    origins, rows = {}, []
    own = CLEAN / "own"
    for name, spec in modules.items():
        for vas in spec.get("moved", {}).values():
            for va in vas:
                origins[int(va, 16)] = spec.get("module", name)
        if "own" in spec and not spec.get("instrument"):
            rows.extend(entries((own / spec["own"]).read_text(encoding="utf8"), names))
    for path in CLEAN.glob("*.cpp"):
        rows.extend(entries(path.read_text(encoding="utf8"), names))
    for path in (own / "shared").glob("*.inc"):
        if path.name == "tiny_rows.inc" or path.name.startswith("library_"):
            module = "tiny_functions" if path.name == "tiny_rows.inc" else "shared_library"
            rows.extend((address(k, names), module) for k in SHORT.findall(path.read_text(encoding="utf8")))
    natives = (own / "lua64/natives.inc").read_text()
    rows.extend((int(k, 16), "lua64") for k in re.findall(r'\{(0x\w+),', natives))
    lua = (own / "lua64.cpp").read_text(encoding="utf8").split(" kRows[] = {", 1)[1].split("};", 1)[0]
    rows.extend((int(k, 16), "lua64") for k in re.findall(r'(?:R_\(|\{)(0x\w+),', lua))
    rows.append((names["fn::lua::math_pow"], "lua64"))
    for module, source in (("game_world", "gw_game32"), ("scene_data", "scd_game32")):
        text = (ROOT / "src/game/world" / module / "src" / (source + ".cpp")).read_text(encoding="utf8")
        sites = re.findall(r'^\s*S_\(\d+,\s*(' + KEY + r')\s*,', text, re.M)
        assert sites, module
        for key in sites:
            va = address(key, names)
            if origins.get(va) != module:
                rows.append((va, module))
    plant = list(entries('{0x875BB0, "step_jobs", "run", f}, {EXE_ROW(fn::mission::Game_RunFixedSimulationSteps), "auto_mission", "run", g}', names))
    assert duplicates(plant, switches, origins) == {"00875BB0": ["step_jobs", "auto_mission"]}
    assert not duplicates(plant, {**switches, "00875BB0:auto_mission": 0}, origins)
    assert len(rows) > 17000 and (0xB21820, "draw_calls") in rows
    bad = duplicates(rows, switches, origins)
    assert not bad, f"multiple enabled player rows: {bad}"
    print(f"Checked {len(rows)} static registrations and a planted duplicate")


if __name__ == "__main__":
    check()
