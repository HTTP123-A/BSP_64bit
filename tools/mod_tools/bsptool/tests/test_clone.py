"""new-plane --from (bspclone): clone a plane in a tiny datatables folder + fake game folder (no game, no mmodtool)."""
import json
import os
import shutil
import sys

import pytest

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
import bspclassdb as K     # noqa: E402
import bspclassfix as F    # noqa: E402
import bspclone as C       # noqa: E402
import bspnewplane as N    # noqa: E402
import bsptool             # noqa: E402

VEH = (b'VehicleClass = {}\r\n'
       b'VehicleClass[1] = -- ship\r\n{\r\n\t["Name"] = "Ship",\r\n}\r\n'
       b'VehicleClass[1000] = -- plane\r\n{\r\n\t["Name"] = "Plane",\r\n\t["ShortName"] = "Plane",\r\n\t["MaxSpd"] = 120,\r\n'
       b'\t["Mesh"] = Platform("models/planes/p.mmod", "models/planes/p.MMOD"),\r\n'
       b'\t["Platforms"] = {\r\n'
       b'\t\t[50] = { ["Name"] = "missile", ["DefaultGun"] = -1, ["Gun"] = { [1] = 11 } },\r\n'
       b'\t\t[51] = { ["Name"] = "missile", ["DefaultGun"] = -1, ["Gun"] = { [1] = 11 } },\r\n'
       b'\t},\r\n'
       b'\t["Equipments"] = { [1] = { [50] = { ["Ammo"] = 2, ["Platform"] = 11, ["ReloadTime"] = 45 },'
       b' [51] = { ["Ammo"] = 2, ["Platform"] = 11, ["ReloadTime"] = 45 } } },\r\n}\r\n')
DEV = (b'ArcadeTable = {}\r\nArcadeTable[2000] = { ["Name"] = "Gun A", ["Bullet"] = { [1] = { ["Bullet"] = 5 } } }\r\n'
       b'ArcadeTable[11] = { ["Name"] = "Missile rail", ["Bullet"] = { [1] = { ["Bullet"] = 5 } } }\r\n')
BUL = b'ArcadeTable = {}\r\nArcadeTable[5] = { ["Name"] = "Shell", ["Mass"] = 2 }\r\n'
UNIT = (b'UnitLib =\r\n{\r\n\t{\r\n\t\t["GroupName"] = "planes",\r\n'
        b'\t\t{ -- plane\r\n\t\t\t["Name"] = "Plane",\r\n\t\t\t["VehicleClass"] = 1000,\r\n\t\t\t["Description"] = { "", "old" },\r\n\t\t},\r\n'
        b'\t\t{ -- ship\r\n\t\t\t["Name"] = "Ship",\r\n\t\t\t["VehicleClass"] = 1,\r\n\t\t},\r\n\t},\r\n'
        b'\t{\r\n\t\t["GroupName"] = "other",\r\n\t\t{\r\n\t\t\t["Name"] = "X",\r\n\t\t\t["VehicleClass"] = 1,\r\n\t\t},\r\n\t},\r\n}\r\n')


def put(root, rel, data):
    p = os.path.join(root, *rel.split('/'))
    os.makedirs(os.path.dirname(p), exist_ok=True)
    open(p, 'wb').write(data)
    return p


@pytest.fixture
def game(tmp_path, monkeypatch):
    g = str(tmp_path / 'game')
    dt = os.path.join(g, 'scripts', 'datatables')
    for rel, data in (('autoload/vehicleclasses.lua', VEH), ('classtables/arcade/deviceclasses.lua', DEV),
                      ('classtables/arcade/bulletclasses.lua', BUL), ('unitlib.lua', UNIT)):
        put(dt, rel, data)
    put(g, 'models/planes/P.mmod', b'MMODfake')
    slots = {'v': {50, 51, 52}}
    monkeypatch.setattr(C, 'mmod_slots', lambda path: slots['v'])
    pkg = str(tmp_path / 'pkg')
    os.makedirs(pkg)
    return {'game': g, 'dt': dt, 'pkg': pkg, 'slots': slots, 'tmp': str(tmp_path)}


def clone(game, spec):
    db, _ = K.build(game['dt'])
    defn, extra, problems, warns, info = C.build_definition(spec, db, game['game'], pkg_dir=game['pkg'])
    st, changed, blocks, placed, classes, db0 = N.apply(defn, game['dt'], say=lambda *a: None)
    try:
        p2, others, db1 = N.verify(classes, db0, st)
        return defn, extra, problems + p2, others, F.game_view(db1), db1
    finally:
        shutil.rmtree(st)


def test_clone_basic(game):
    defn, extra, problems, others, v, db1 = clone(game, {'from': 1000, 'name': 'Jet', 'model': {'dst': 'models/planes/jet.mmod'}})
    assert problems == [] and others == []
    vc = defn['vehicles'][0]['id']
    assert vc == 1001                                     # next id in the mod range (1000..1899), not after VC 1
    j = v['vehicleclass', 'autoload', vc]
    assert j['Name'] == 'Jet' and j['MaxSpd'] == 120 and j['Mesh'] == 'models/planes/jet.mmod'
    assert j['Equipments'] == v['vehicleclass', 'autoload', 1000]['Equipments']
    assert extra == [(os.path.join(game['game'], 'models', 'planes', 'P.mmod'), 'models/planes/jet.mmod')]
    # unitlib: copy of the template entry at the END of its group (nothing else moves)
    ul = sorted((r['key'][0], r['key'][1], F.effective(r['fields']).get('VehicleClass')) for r in db1['records'] if r['family'] == 'unitlib')
    assert ul == [(1, 1, 1000), (1, 2, 1), (1, 3, vc), (2, 1, 1)]


def test_clone_hardpoints_loadouts_devices(game):
    spec = {'from': 1000, 'name': 'Jet', 'vc': 1500, 'model': {'dst': 'models/planes/jet.mmod'},
            'hardpoints': {'52': [11], '51': None}, 'loadouts': {'1': {'50': 11, '52': {'Platform': 11, 'Ammo': 4}}},
            'devices': {'11': 'new'}}
    defn, extra, problems, others, v, _ = clone(game, spec)
    assert problems == [] and others == []
    j = v['vehicleclass', 'autoload', 1500]
    assert sorted(j['Platforms']) == [50, 52]
    new_dev = defn['devices'][0]['id']
    assert new_dev == 2001                                  # after 2000 (mod device range)
    assert j['Platforms'][52]['Gun'] == {1: new_dev} and j['Platforms'][52]['Name'] == 'missile'
    assert j['Equipments'][1] == {50: {'Ammo': 2, 'Platform': new_dev, 'ReloadTime': 45},   # Ammo/Reload from the template
                                  52: {'Ammo': 4, 'Platform': new_dev}}
    assert v['deviceclasses', 'arcade', new_dev]['Name'] == 'Missile rail (Jet)'
    assert v['deviceclasses', 'arcade', 11]['Name'] == 'Missile rail'


def test_clone_refuses(game):
    game['slots']['v'] = {50}
    many = {str(s): 11 for s in range(50, 59)}
    spec = {'from': 1000, 'name': 'Jet', 'vc': 1, 'model': {'dst': 'models/PLANES/p.mmod'},
            'hardpoints': {str(s): [11] for s in range(52, 59)}, 'loadouts': {'2': many}}
    _, _, problems, _, _, _ = clone(game, spec)
    txt = '\n'.join(problems)
    assert 'VehicleClass 1 da co' in txt
    assert 'da co trong game' in txt                          # model name taken (case-insensitive)
    assert '9 hardpoint > 8' in txt
    assert 'khong co trong model' in txt                      # slots 51.. not in the mmod
    # a package claiming VC 1001 pushes the automatic id on
    game['slots']['v'] = {50, 51, 52}
    put(game['pkg'], 'x/autoload/vehicleclasses.lua', b'VehicleClass[1001] = {}\r\n')
    defn, _, problems, _, _, _ = clone(game, {'from': 1000, 'name': 'Jet', 'model': {'dst': 'models/planes/jet.mmod'}})
    assert defn['vehicles'][0]['id'] == 1002 and problems == []


def test_clone_command_writes_package(game, capsys):
    out = os.path.join(game['tmp'], 'out')
    rc = bsptool.main(['classdb', 'new-plane', '--from', '1000', '--name', 'Jet', '--model-dst', 'models/planes/jet.mmod',
                       '--game', game['game'], '--out', out, '--package', 'JET_TEST', '--pkg-dir', game['pkg']])
    assert rc == 0, capsys.readouterr().out
    m = json.load(open(os.path.join(game['pkg'], 'jet_test.json'), encoding='utf-8'))
    assert [f['dst'] for f in m['files']] == ['scripts/datatables/autoload/vehicleclasses.lua', 'scripts/datatables/unitlib.lua',
                                             'models/planes/jet.mmod']
    assert 'base_md5' not in m['files'][-1] and m['status'].startswith('CHUA THU')
    assert open(os.path.join(game['pkg'], 'jet_test', 'models', 'planes', 'jet.mmod'), 'rb').read() == b'MMODfake'
    # the game folder was only read
    assert open(os.path.join(game['dt'], 'autoload', 'vehicleclasses.lua'), 'rb').read() == VEH


SHIP = (b'VehicleClass[1001] = -- ship\r\n{\r\n\t["Name"] = "Ship",\r\n\t["Comment"] = "Ship",\r\n\t["Hull"] = { ["Segments"] = 5 },\r\n'
        b'\t["Mesh"] = Platform("models/planes/p.mmod", "models/planes/p.mmod"),\r\n'
        b'\t["Platforms"] = {\r\n'
        b'\t\t[1] = { ["Name"] = "Turret A", ["Gun"] = { [1] = 11 }, ["MainPlatform"] = true },\r\n'
        b'\t\t[34] = { ["Name"] = "DC A", ["Gun"] = { [1] = 11 } },\r\n'
        b'\t},\r\n'
        b'\t["PlatformDirections"] = { ["AFT"] = { [1] = 3, [2] = 34 }, ["RIGHT"] = { [1] = 95, [2] = 13 } },\r\n}\r\n')


def test_new_ship(game):
    p = os.path.join(game['dt'], 'autoload', 'vehicleclasses.lua')
    open(p, 'ab').write(SHIP)
    game['slots']['v'] = {1, 30, 34}
    spec = {'kind': 'ship', 'from': 1001, 'name': 'Ship2', 'vc': 1500, 'model': {'dst': 'models/planes/ship2.mmod'}}
    # 34 is removed before 30 copies it: "like" still sees the template's hardpoints
    defn, extra, problems, others, v, _ = clone(game, dict(spec, hardpoints={'34': None, '30': {'like': 34, 'direction': 'AFT'}}))
    assert problems == [] and others == []
    s = v['vehicleclass', 'autoload', 1500]
    assert sorted(s['Platforms']) == [1, 30] and s['Platforms'][30]['Name'] == 'DC A' and s['Comment'] == 'Ship2'
    assert 'ShortName' not in s                                        # not added when the template has none
    assert s['PlatformDirections']['AFT'] == {1: 3, 2: 34, 3: 30}      # 34 stays unless "direction": null
    assert s['PlatformDirections']['RIGHT'] == {1: 95, 2: 13}          # untouched list keeps its order
    defn, extra, problems, others, v, _ = clone(game, dict(spec, hardpoints={'34': {'direction': None, 'Gun': [11]}}))
    assert v['vehicleclass', 'autoload', 1500]['PlatformDirections']['AFT'] == {1: 3}
    _, _, problems, _, _, _ = clone(game, dict(spec, hardpoints={}, loadouts={'1': {}}))
    assert any('no loadouts' in x for x in problems)
    with pytest.raises(ValueError):                                    # a plane template is refused by new-ship
        clone(game, dict(spec, **{'from': 1000}))
    with pytest.raises(ValueError):                                    # and a ship template by new-plane
        clone(game, dict(spec, kind='plane'))
