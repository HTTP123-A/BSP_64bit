"""bsptool hosts diff on two fake game folders (local:<dir> targets; the laptop path is the same parser over ssh)."""
import json
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
import bsphosts as H   # noqa: E402


def put(root, rel, data):
    p = os.path.join(root, *rel.split('/'))
    os.makedirs(os.path.dirname(p), exist_ok=True)
    open(p, 'wb').write(data)


def game(tmp, name, ini, sw, model, extra=()):
    g = str(tmp / name)
    put(g, 'battlestationspacific.exe', b'EXE')
    put(g, 'bsp_ultra.dll', b'DLL-' + name.encode())
    put(g, 'bsp_ultra.ini', ini)
    put(g, 'bsp_ultra.log', b'log differs and is ignored ' + name.encode())
    put(g, 'scripts/global/smartweapons.lua', sw)
    put(g, 'scripts/datatables/unitlib.lua', b'UnitLib = {}\r\n')
    put(g, 'models/ships/japan/fubuki.MMOD', model)
    put(g, 'models/ships/japan/akizuki – kopija.mmod', b'x')
    put(g, 'bsp_status.json', json.dumps({'state_name': 'menu', 'host': name}).encode())
    for rel, data in extra:
        put(g, rel, data)
    return g


def test_parse_ini_first_wins():
    ini = b'; c\r\n[R4]\r\nEnabled = 1\r\nhost="C:\\h.exe"\r\n[r4]\r\nenabled=0\r\n;x=1\r\n[v]\r\naniso=16\r\n'
    assert H.parse_ini(ini) == {'r4.enabled': '1', 'r4.host': 'C:\\h.exe', 'v.aniso': '16'}


def test_diff_two_folders(tmp_path):
    ini_a = b'[r4]\r\nenabled=1\r\n[v]\r\naniso=16\r\n'
    ini_b = b'[r4]\r\nenabled=0\r\n[msl]\r\nenabled=1\r\n'
    pkg_model = b'MMOD-new'
    a = game(tmp_path, 'main', ini_a, b'-- sw A\r\n', b'MMOD-1234', [('models/planes/jet.mmod', pkg_model)])
    b = game(tmp_path, 'lap', ini_b, b'-- sw B\r\n', b'MMOD-5678')       # same size as main's fubuki, other bytes
    import hashlib
    md5 = lambda x: hashlib.md5(x).hexdigest().upper()
    pkg = {'models/planes/jet.mmod': [('JETPKG', md5(pkg_model))], 'scripts/global/smartweapons.lua': [('SWPKG', md5(b'-- sw B\r\n'))]}
    pkg_ini = {'VANISO16': [('v.aniso', '16')]}
    sa = H.snapshot_local(a, os.path.join(a, 'GAME_LOCK.txt'), pkg=pkg, main=False)
    sb = H.snapshot_local(b, os.path.join(b, 'GAME_LOCK.txt'), pkg=pkg, main=False)
    d = H.compare(sa, sb, pkg, pkg_ini)
    keys = {k: (x, y) for k, x, y, *_ in d['key_files']}
    assert keys['battlestationspacific.exe'][0] == keys['battlestationspacific.exe'][1]
    assert keys['bsp_ultra.dll'][0] != keys['bsp_ultra.dll'][1]
    assert ('r4.enabled', '1', '0') in d['ini'] and ('msl.enabled', None, '1') in d['ini'] and ('v.aniso', '16', None) in d['ini']
    files = dict(d['files'])
    assert 'scripts/global/smartweapons.lua' in files
    assert 'models/planes/jet.mmod' in files                    # package file: MD5 on main, absent on the laptop
    assert 'models/ships/japan/fubuki.mmod' not in files        # same size: equal without --md5
    assert not any('kopija' in k for k in files)                # non-ASCII names compare as the same file
    assert not any(k.endswith('.log') for k in files)
    st = {n: (x, y) for n, x, y in d['packages']}
    assert st['JETPKG'] == ('INSTALLED', '-') and st['SWPKG'] == ('-', 'INSTALLED') and st['VANISO16'] == ('INSTALLED', '-')
    # --md5 fubuki: those model files are hashed and the difference shows
    sa = H.snapshot_local(a, os.path.join(a, 'GAME_LOCK.txt'), deep='fubuki', pkg=pkg, main=False)
    sb = H.snapshot_local(b, os.path.join(b, 'GAME_LOCK.txt'), deep='fubuki', pkg=pkg, main=False)
    d = H.compare(sa, sb, pkg, pkg_ini)
    assert 'models/ships/japan/fubuki.mmod' in dict(d['files'])
    text = H.render(sa, sb, d)
    assert '**KHAC**' in text and 'fubuki.mmod' in text and 'r4.enabled' in text


def test_record_without_files_is_flagged(tmp_path):
    a = game(tmp_path, 'main', b'', b'-- a\r\n', b'M')
    b = game(tmp_path, 'lap', b'', b'-- a\r\n', b'M')
    put(b, '_ultra_tools/backup/pre_SWPKG_20261208/_bsptool.json',
        json.dumps({'package': 'SWPKG', 'installed_at': '2026-12-08 01:00'}).encode())
    pkg = {'scripts/global/smartweapons.lua': [('SWPKG', '0' * 32)]}
    sa = H.snapshot_local(a, 'nolock', pkg=pkg, main=False)
    sb = H.snapshot_local(b, 'nolock', pkg=pkg, main=False)
    d = H.compare(sa, sb, pkg)
    assert ('SWPKG', '-', '- (ghi cai, file khac goi)') in d['packages']
    assert ('SWPKG', '-', 'cai 2026-12-08 01:00') in d['records']


def test_sync_plan():
    md5 = lambda s: s.upper().ljust(32, '0')
    pkg = {'bsp_ultra.dll': [('ULTRA_NEW', md5('aa')), ('AUTO', md5('bb'))],
           'scripts/datatables/unitlib.lua': [('BOMBSLOT', md5('cc'))],
           'scripts/global/smartweapons.lua': [('MSLTEST', md5('dd'))]}
    pkg_ini = {'OCEAN': [('ocean.enabled', '1')], 'VANISO16': [('v.aniso', '16')], 'AUTORUN_MAIN': [('autostart.enabled', '1')]}
    snap = lambda md5s, ini, recs: {'md5': md5s, 'size': {}, 'ini': ini, 'records': recs}
    sa = snap({'bsp_ultra.dll': md5('aa'), 'scripts/datatables/unitlib.lua': md5('cc'), 'scripts/x.lua': md5('11')},
              {'ocean.enabled': '1', 'v.aniso': '16', 'autostart.enabled': '1', 'wpn.enabled': '1'},
              [{'package': 'ULTRA_NEW', 'installed_at': '2026-12-08 02:19'}, {'package': 'BOMBSLOT', 'installed_at': '2026-12-07 20:00'},
               {'package': 'OCEAN', 'installed_at': '2026-12-07 23:57'}])
    sb = snap({'bsp_ultra.dll': md5('bb'), 'scripts/global/smartweapons.lua': md5('dd'), 'scripts/x.lua': md5('22')},
              {'r4.enabled': '0', 'wpn.enabled': '0'},
              [{'package': 'AUTO', 'installed_at': '2026-12-08 00:53'}, {'package': 'MSLTEST', 'installed_at': '2026-12-08 02:19'}])
    cfg = {'keep_ini': ['r4.*', 'v.*', 'autostart.*'], 'skip_packages': set(), 'laptop_keep': set(),
           'needs_approval': {'AUTO': 'auto-test'}}
    p = H.plan_sync(sa, sb, pkg, pkg_ini, cfg, {'ULTRA_NEW': ['laptop', 'main']})
    assert [n for n, _ in p['uninstall']] == ['MSLTEST', 'AUTO']          # newest install comes off first
    assert [n for n, _ in p['install']] == ['BOMBSLOT', 'OCEAN', 'ULTRA_NEW']   # in the order main installed them
    sk = dict(p['skipped'])
    assert 'v.aniso' in sk['VANISO16'] and 'autostart.enabled' in sk['AUTORUN_MAIN']
    assert p['unowned'] == [('scripts/x.lua', md5('11'), md5('22'))]
    assert p['unowned_ini'] == [('wpn.enabled', '1', '0')]              # r4.* is a kept difference
    assert 'dll_note' not in p
    text = H.render_sync(p, cfg)
    assert 'can auto-test dong y' in text and 'uninstall MSLTEST' in text
    # the DLL package only allowed on main: no install, and the note says why
    p = H.plan_sync(sa, sb, pkg, pkg_ini, cfg, {'ULTRA_NEW': ['main']})
    assert 'ULTRA_NEW' not in [n for n, _ in p['install']] and "['main']" in p['dll_note']


def test_sync_keep_blocks_clashing_install():
    md5 = lambda s: s.upper().ljust(32, '0')
    pkg = {'bsp_ultra.dll': [('ULTRA_NEW', md5('aa')), ('AUTO', md5('bb'))]}
    sa = {'md5': {'bsp_ultra.dll': md5('aa')}, 'size': {}, 'ini': {}, 'records': [{'package': 'ULTRA_NEW', 'installed_at': '1'}]}
    sb = {'md5': {'bsp_ultra.dll': md5('bb')}, 'size': {}, 'ini': {}, 'records': [{'package': 'AUTO', 'installed_at': '1'}]}
    cfg = {'keep_ini': [], 'skip_packages': set(), 'laptop_keep': {'AUTO'}, 'needs_approval': {}}
    p = H.plan_sync(sa, sb, pkg, {}, cfg, {'ULTRA_NEW': ['main', 'laptop']})
    assert p['uninstall'] == [] and p['install'] == []
    assert 'laptop_keep' in dict(p['skipped'])['ULTRA_NEW'] and 'laptop_keep' in dict(p['skipped'])['AUTO']


def test_ssh_target_and_alias(monkeypatch):
    import bsptargets as BT
    t = BT.make_target('lggram')
    assert isinstance(t, BT.LapTarget) and t.label == 'lggram' and not t.inline_ok
    assert t.lock_path == t.game + r'\GAME_LOCK.txt' and t.backup_root == t.game + r'\_ultra_tools\backup'
    seen = []
    monkeypatch.setattr(BT.LapTarget, '_remote_file', lambda self, body: seen.append(body) or ['@@OK', '@@END'])
    assert t._remote("'@@OK'") == []                     # short bodies go as a file too (no lap.ps1 on that machine)
    assert seen
    # packages written for the laptop are allowed on lggram (same setup); a main-only package is not
    md5 = lambda s: s.upper().ljust(32, '0')
    pkg = {'x.dll': [('LAPPKG', md5('a')), ('MAINPKG', md5('a'))]}
    sa = {'md5': {'x.dll': md5('a')}, 'size': {}, 'ini': {}, 'records': []}
    sb = {'md5': {}, 'size': {}, 'ini': {}, 'records': []}
    cfg = {'keep_ini': [], 'skip_packages': set(), 'laptop_keep': set(), 'needs_approval': {}}
    p = H.plan_sync(sa, sb, pkg, {}, cfg, {'LAPPKG': ['laptop'], 'MAINPKG': ['main']}, 'lggram')
    assert [n for n, _ in p['install']] == ['LAPPKG'] and 'cai tren lggram' in dict(p['skipped'])['MAINPKG']
