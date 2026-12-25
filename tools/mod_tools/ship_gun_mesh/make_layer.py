"""ship_gun_mesh layer (aawheels, 23.12): ship gun slots that showed the wheeled island AA gun get a naval mount.
  python -B tools/mod_tools/ship_gun_mesh/make_layer.py BASE_OVERLAY OUT_LAYER
BASE_OVERLAY = the release overlay this goes on (e.g. D:/BSP_work/b2011/data_B2011/overlay); OUT_LAYER gets 2 files:
  scripts/datatables/classtables/zz_ship_gun_mesh.lua   new: DeviceClass 34 and 21 Mesh -> 76_gun.mmod (IJN 8 cm/40 3rd Year Type, naval pedestal)
  scripts/datatables/autoload/deviceclasses.lua          BASE copy + one DoFile line after one_mode_devices.lua (deterministic order, no folder scan)
Why: devices 34 "Coastal Gun DP JP" and 21 "Rocket, AA Launcher" use models/devices/japan/flak_gun.mmod = the field AA gun of the island
emplacements (wheeled carriage, outriggers, IslandFlakJP.dds). Only ships use these two devices (77 Gyoraitei slot 4, 372 Kii/Tosa slots 40-43,
967 Akagi 1941 slots 1,2,3,5,10,13), so only the mesh changes: same bullets, reload, HP, arcs (no balance change). flak_gun.mmod stays for
any land use. Check: tools/checks/ship_gun_models.py."""
import sys
from pathlib import Path

LUA = """-- aawheels (23.12): ship gun slots that showed the wheeled island AA gun (flak_gun.mmod: field carriage, wheels, IslandFlakJP.dds) get a naval mount.
-- Devices 34 "Coastal Gun DP JP" (Gyoraitei VC 77 slot 4, Kii/Tosa 1944 VC 372 slots 40-43) and 21 "Rocket, AA Launcher" (Akagi 1941 VC 967, 6 HA slots)
-- are used by ships only. Mesh only: bullets, reload, HP, arcs unchanged. 76_gun.mmod = IJN 8 cm/40 3rd Year Type single (one fire point, like flak_gun).
-- Loaded by autoload/deviceclasses.lua after one_mode_devices.lua. Check: tools/checks/ship_gun_models.py (no ship slot may show a land model).
ArcadeTable[34].Mesh = Platform("models/devices/japan/76_gun.MMOD", "models/devices/japan/76_gun.MMOD")
ArcadeTable[21].Mesh = Platform("models/devices/japan/76_gun.MMOD", "models/devices/japan/76_gun.MMOD")
"""
LINE = 'DoFile("Scripts/datatables/classtables/zz_ship_gun_mesh.lua") -- aawheels 23.12: ship slots off the wheeled island AA gun (devices 34, 21)'
ANCHOR = 'DoFile("Scripts/datatables/classtables/one_mode_devices.lua")'


def make(base, out):
    src = (Path(base) / "scripts/datatables/autoload/deviceclasses.lua").read_bytes().decode("latin1")
    if "zz_ship_gun_mesh.lua" not in src:
        i = src.index(ANCHOR)
        j = src.index("\n", i) + 1
        nl = "\r\n" if src[j - 2:j] == "\r\n" else "\n"
        src = src[:j] + LINE + nl + src[j:]
    a = Path(out) / "scripts/datatables/autoload/deviceclasses.lua"
    b = Path(out) / "scripts/datatables/classtables/zz_ship_gun_mesh.lua"
    a.parent.mkdir(parents=True, exist_ok=True)
    b.parent.mkdir(parents=True, exist_ok=True)
    a.write_bytes(src.encode("latin1"))
    b.write_bytes(LUA.replace("\n", "\r\n").encode("ascii"))
    return [a, b]


if __name__ == "__main__":
    for p in make(sys.argv[1], sys.argv[2]):
        print(p)
