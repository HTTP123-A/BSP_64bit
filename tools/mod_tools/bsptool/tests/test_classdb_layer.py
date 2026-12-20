"""bspclassdb on a tiny datatables folder: duplicate ID, broken reference, Platform(pc, xenon), comma number, mode."""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
import bspclassdb as K   # noqa: E402

VEH = b'''VehicleClass = {}
VehicleClass[1] = { ["Name"] = "Ship", ["Platforms"] = { [1] = { ["Gun"] = { [1] = Platform(10, 99), [2] = 11 } } } }
VehicleClass[2] = { ["Name"] = "Bad", ["Platforms"] = { [1] = { ["Gun"] = { [1] = 77 } } }, ["MaxSpeed"] = KTS(30) }
VehicleClass[3] = { ["Name"] = "Fast", ["MaxSpeed"] = 12 }
'''
DEV = b'''ArcadeTable = {}
ArcadeTable[10] = { ["Name"] = "Gun A", ["Bullet"] = { [1] = { ["Bullet"] = 5 } } }
ArcadeTable[11] = { ["Name"] = "Gun B", ["Bullet"] = { [1] = { ["Bullet"] = 6 } } }
ArcadeTable[11] = { ["Name"] = "Gun B again" }
'''
BUL = b'''ArcadeTable = {}
ArcadeTable[5] = { ["Name"] = "Shell", ["Mass"] = 12 }
ArcadeTable[7] = { ["Name"] = "Shell2", ["Mass"] = 11 }
ArcadeTable[8] = { ["Name"] = "Shell3", ["Mass"] = "25,03" }
'''
REAL = b'RealisticTable = {}\nRealisticTable[10] = { ["Name"] = "Gun A" }\n'


def put(root, rel, data):
    p = os.path.join(root, *rel.split('/'))
    os.makedirs(os.path.dirname(p), exist_ok=True)
    open(p, 'wb').write(data)


def test_layer(tmp_path):
    dt = str(tmp_path / 'datatables')
    put(dt, 'autoload/vehicleclasses.lua', VEH)
    put(dt, 'classtables/arcade/deviceclasses.lua', DEV)
    put(dt, 'classtables/arcade/bulletclasses.lua', BUL)
    put(dt, 'classtables/realistic/deviceclasses.lua', REAL)
    put(str(tmp_path), 'gamemode.lua', b'GameMode = 0\r\n')
    assert K.game_mode(str(tmp_path)) == 0
    db, _ = K.build(dt)
    res = K.check(db, 0)
    assert any('Duplicate key 11' in m for _, _, m in res['dup'])
    refs = [m for _, _, m in res['ref']]
    assert any('= 77' in m for m in refs)            # Gun 77 missing
    assert any('= 6' in m for m in refs)             # device 11 (second definition wins? both checked) -> bullet 6 missing
    assert not any('= 99' in m for m in refs)        # Platform(10, 99): only the PC value 10 counts
    assert len(res['numstr']) == 1
    assert not any(k[1] == 'MaxSpeed' for k in res['types'])   # KTS(30) is a number
    assert res['ref_inactive']['Platforms[].Gun[]'] == 2       # 11 and 77 not in realistic
