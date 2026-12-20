"""classdb fixpkg logic, new-plane / export-plane and the 28591 rule on a tiny datatables folder (no game needed)."""
import os
import shutil
import sys

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
import bspclassdb as K     # noqa: E402
import bspclassfix as F    # noqa: E402
import bspnewplane as N    # noqa: E402
import bsptext as T        # noqa: E402

VEH = (b'VehicleClass = {}\r\n'
       b'VehicleClass[1] = -- ship\r\n{\r\n\t["Name"] = "Ship",\r\n\t["Platforms"] = \r\n\t{\r\n'
       b'\t\t[3] = { ["Name"] = "AA", ["Gun"] = { [1] = 10 } },\r\n'
       b'\t\t[3] = { ["Name"] = "AA", ["Gun"] = { [1] = 10 } },\r\n'
       b'\t\t[4] = { ["Name"] = "AA 2", ["Gun"] = { [1] = 10 } },\r\n'
       b'\t},\r\n}\r\n'
       b'VehicleClass[2] = -- plane\r\n{\r\n\t["Name"] = "Plane",\r\n\t["MaxSpd"] = 120,\r\n'
       b'\t["DropAngle"] = DEG(10),\r\n\t["Equipments"] = { [1] = { [50] = { ["Platform"] = 11, ["Ammo"] = 1 } } },\r\n}\r\n')
DEV = (b'ArcadeTable = {}\r\nArcadeTable[10] = { ["Name"] = "Gun A", ["Bullet"] = { [1] = { ["Bullet"] = 5 } } }\r\n'
       b'ArcadeTable[10] = { ["Name"] = "Gun A2", ["Bullet"] = { [1] = { ["Bullet"] = 5 } } }\r\n'
       b'ArcadeTable[11] = { ["Name"] = "Missile rail", ["Bullet"] = { [1] = { ["Bullet"] = 5 } } }\r\n')
BUL = b'ArcadeTable = {}\r\nArcadeTable[5] = { ["Name"] = "Shell", ["Mass"] = "25,03", ["Flags"] = { 1, 2, 3 } }\r\n'
UNIT = (b'UnitLib =\r\n{\r\n\t{\r\n\t\t["GroupName"] = "ships",\r\n'
        b'\t\t{ -- ship\r\n\t\t\t["Name"] = "Ship \xc3\xa9",\r\n\t\t\t["VehicleClass"] = 1,\r\n\t\t},\r\n'
        b'\t\t{ -- plane\r\n\t\t\t["Name"] = "Plane",\r\n\t\t\t["VehicleClass"] = 2,\r\n\t\t},\r\n\t},\r\n}\r\n')


def make(tmp):
    dt = os.path.join(str(tmp), 'datatables')
    for rel, data in (('autoload/vehicleclasses.lua', VEH), ('classtables/arcade/deviceclasses.lua', DEV),
                      ('classtables/arcade/bulletclasses.lua', BUL), ('unitlib.lua', UNIT)):
        p = os.path.join(dt, *rel.split('/'))
        os.makedirs(os.path.dirname(p), exist_ok=True)
        open(p, 'wb').write(data)
    return dt


def test_fix_edits(tmp_path):
    dt = make(tmp_path)
    db, _ = K.build(dt)
    files = {'autoload/vehicleclasses.lua', 'classtables/arcade/deviceclasses.lua', 'classtables/arcade/bulletclasses.lua'}
    edits, _, skipped = F.plan_edits(db, files)
    assert not skipped
    for rel in files:
        p = os.path.join(dt, *rel.split('/'))
        new, done = F.apply_edits(open(p, 'rb').read(), edits[rel])
        assert new.count(b'\r\n') == open(p, 'rb').read().count(b'\r\n')     # same lines, same endings
        open(p, 'wb').write(new)
    db1, _ = K.build(dt)
    res = K.check(db1, 0)
    assert not res['dup'] and not res['numstr']
    v0, v1 = F.game_view(db), F.game_view(db1)
    diff = [(k, p) for k in v0 for p, a, b in F.sem_diff(v0[k], v1[k])]
    assert diff == [(('bulletclasses', 'arcade', 5), 'Mass')]              # only the comma number changes for the game


def test_export_roundtrip_and_new(tmp_path):
    dt = make(tmp_path)
    db, _ = K.build(dt)
    d = N.export(db, 2, base=1, deep=True)
    assert [v['id'] for v in d['vehicles']] == [2] and [x['id'] for x in d['devices']] == [11]
    st, changed, blocks, placed, classes, db0 = N.apply(d, dt)
    try:
        problems, others, _ = N.verify(classes, db0, st)
        assert problems == [] and others == []
    finally:
        shutil.rmtree(st)
    # a new plane: copy of 2 with changes, a new device, a unitlib entry after VC 2
    new = {'vehicles': [{'id': 9, 'base': 2, 'set': {'Name': 'Jet', 'MaxSpd': 200, 'DropAngle': {'$call': 'DEG', 'args': [15]},
                                                    'Equipments': {'1': {'50': {'Platform': 12}}}}}],
           'devices': [{'id': 12, 'base': 11, 'set': {'Name': 'AIM rail'}}],
           'unitlib': [{'vc': 9, 'after_vc': 2, 'comment': 'jet', 'fields': {'Name': 'Jet', 'Description': ['', 'x']}}]}
    st, changed, blocks, placed, classes, db0 = N.apply(new, dt)
    try:
        problems, others, db1 = N.verify(classes, db0, st)
        assert problems == [] and others == []
        v = F.game_view(db1)
        assert v['vehicleclass', 'autoload', 9]['Equipments'][1][50] == {'Platform': 12, 'Ammo': 1}
        assert v['vehicleclass', 'autoload', 9]['DropAngle'] == ('call', 'DEG', ('15',))
        assert v['deviceclasses', 'arcade', 12]['Name'] == 'AIM rail'
        ul = [r for r in db1['records'] if r['family'] == 'unitlib']
        assert [F.effective(r['fields']).get('VehicleClass') for r in ul] == [1, 2, 9]
        out = open(os.path.join(st, 'unitlib.lua'), 'rb').read()
        assert b'\xc3\xa9' in out and out.count(b'\n') == out.count(b'\r\n')   # bytes kept, CRLF file stays CRLF
    finally:
        shutil.rmtree(st)


def test_lua_problems_only_new_lines():
    old = b'a = "caf\xc3\xa9"\r\nb = 1\r\n'
    assert T.lua_problems('x.lua', old + b'c = 2\r\n', old) == []
    assert T.lua_problems('x.lua', old + b'c = "\xc3\xa9"\r\n', old)
    assert T.lua_problems('x.lua', old + b'c = "\xe9"\r\n', old) == []          # 28591 byte, not UTF-8
