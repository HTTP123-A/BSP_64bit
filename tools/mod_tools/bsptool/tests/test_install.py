"""bsptool install/uninstall/status on a fake game folder (target local:<tmp>). Run: py -3 -m pytest tests -q"""
import json
import os
import sys

import pytest

HERE = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, HERE)
import bspinstall as I   # noqa: E402
import bsptext as T      # noqa: E402
from conftest import windows_only   # noqa: E402

CRLF_LUA = b'-- x\r\nA = { 1, 2 }\r\n'


def mk(path, data):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, 'wb') as f:
        f.write(data)


@pytest.fixture
def env(tmp_path, monkeypatch):
    game = tmp_path / 'game'
    pkgdir = tmp_path / 'pkg'
    monkeypatch.setattr(I, 'STATE_DIR', str(tmp_path / 'state'))
    mk(str(game / 'scripts' / 'a.lua'), b'-- old\r\nA = { 0 }\r\n')
    mk(str(game / 'scripts' / 'global' / 'smartweapons.lua'), b'-- sw\r\nX = 1\nY = 2\n')
    mk(str(game / '_ultra_tools' / 'docs' / 'install_log.txt'), b'old line\r\n')
    mk(str(game / '_mod' / 'rollback.md'), '| Muc | Thay doi | Rollback |\r\n|---|---|---|\r\n'.encode())
    mk(str(pkgdir / 'a.lua'), CRLF_LUA)
    mk(str(pkgdir / 'note.txt'), 'ghi chú\r\n'.encode('utf-8'))

    def manifest(files, name='TESTPKG', **kw):
        m = {'name': name, 'description': 'Thử gói – mô tả có dấu', 'status': 'CHUA THU', 'files': files, **kw}
        p = pkgdir / (name.lower() + '.json')
        p.write_text(json.dumps(m), encoding='utf-8')
        return str(p)
    return {'game': str(game), 'pkg': str(pkgdir), 'manifest': manifest, 'target': 'local:' + str(game), 'out': []}


def run(fn, *a, **kw):
    out = []
    rc = fn(*a, say=out.append, **kw)
    return rc, '\n'.join(out)


def test_install_uninstall_roundtrip(env):
    g = env['game']
    m = env['manifest']([{'src': 'a.lua', 'dst': 'scripts\\a.lua'}, {'src': 'note.txt', 'dst': 'docs\\new\\note.txt'}])
    orig = open(os.path.join(g, 'scripts', 'a.lua'), 'rb').read()

    rc, out = run(I.install, m, env['target'], dry_run=True)
    assert rc == 0 and 'dry run' in out
    assert open(os.path.join(g, 'scripts', 'a.lua'), 'rb').read() == orig          # dry run writes nothing
    assert not os.path.exists(os.path.join(g, '_mod', 'install_log.txt'))

    rc, out = run(I.install, m, env['target'])
    assert rc == 0, out
    assert open(os.path.join(g, 'scripts', 'a.lua'), 'rb').read() == CRLF_LUA
    assert os.path.isfile(os.path.join(g, 'docs', 'new', 'note.txt'))
    bks = [d for d in os.listdir(os.path.join(g, '_ultra_tools', 'backup')) if d.startswith('pre_TESTPKG_')]
    assert len(bks) == 1
    bk = os.path.join(g, '_ultra_tools', 'backup', bks[0])
    assert open(os.path.join(bk, 'scripts', 'a.lua'), 'rb').read() == orig
    assert not os.path.exists(os.path.join(bk, 'docs', 'new', 'note.txt'))         # new file: nothing to back up

    # both install_logs: ASCII, CRLF, one new line each
    for log in (os.path.join(g, '_mod', 'install_log.txt'), os.path.join(g, '_ultra_tools', 'docs', 'install_log.txt')):
        b = open(log, 'rb').read()
        assert b.endswith(b'\r\n') and b.count(b'\n') == b.count(b'\r\n')
        assert all(c < 128 for c in b)
        assert b'TESTPKG (CHUA THU) [bsptool]: Thu goi - mo ta co dau' in b
    # rollback row: UTF-8 without BOM, CRLF, 4 columns
    rb = open(os.path.join(g, '_mod', 'rollback.md'), 'rb').read()
    assert not rb.startswith(b'\xef\xbb\xbf') and rb.count(b'\n') == rb.count(b'\r\n')
    row = rb.decode().splitlines()[-1]
    assert row.count('|') == 5 and 'TESTPKG' in row and 'uninstall TESTPKG' in row

    rc, out = run(I.install, m, env['target'])
    assert rc == 0 and 'already installed' in out

    rc, out = run(I.status, m, env['target'])
    assert 'TESTPKG on' in out and ': INSTALLED' in out

    rc, out = run(I.uninstall, m, env['target'])
    assert rc == 0, out
    assert open(os.path.join(g, 'scripts', 'a.lua'), 'rb').read() == orig
    assert not os.path.exists(os.path.join(g, 'docs', 'new', 'note.txt'))
    assert os.path.isfile(os.path.join(bk, '_removed', 'docs', 'new', 'note.txt'))  # never deleted
    rc, out = run(I.status, m, env['target'])
    assert 'not installed' in out
    rc, out = run(I.uninstall, m, env['target'])
    assert 'already uninstalled' in out

    # reinstall the same day after a full uninstall: that backup is spent -> a new folder holding what is there now
    # (08/12 LG: reusing it restored a 2-hour-old smartweapons + DLL over newer installs)
    rc, out = run(I.install, m, env['target'])
    assert rc == 0, out
    bks2 = sorted(d for d in os.listdir(os.path.join(g, '_ultra_tools', 'backup')) if d.startswith('pre_TESTPKG_'))
    assert len(bks2) == 2 and bks2[0] == bks[0]
    assert open(os.path.join(g, '_ultra_tools', 'backup', bks2[1], 'scripts', 'a.lua'), 'rb').read() == orig


def test_blocks_running_lock_base_luacheck(env):
    g = env['game']
    m = env['manifest']([{'src': 'a.lua', 'dst': 'scripts\\a.lua'}])
    open(os.path.join(g, '_RUNNING'), 'w').close()
    rc, out = run(I.install, m, env['target'], dry_run=True)
    assert rc == 1 and 'game is running' in out
    with pytest.raises(I.Blocked):
        run(I.install, m, env['target'])
    os.remove(os.path.join(g, '_RUNNING'))

    with open(os.path.join(g, 'GAME_LOCK.txt'), 'w') as f:
        f.write('DX11 local_6fcd903b test')
    rc, out = run(I.install, m, env['target'], dry_run=True)
    assert rc == 1 and 'lock' in out
    rc, out = run(I.install, m, env['target'], dry_run=True, lock_owner='DX11')
    assert rc == 0
    with open(os.path.join(g, 'GAME_LOCK.txt'), 'w') as f:
        f.write('  \r\n')                                                          # empty lock = free
    rc, out = run(I.install, m, env['target'], dry_run=True)
    assert rc == 0

    m2 = env['manifest']([{'src': 'a.lua', 'dst': 'scripts\\a.lua', 'base_md5': '0' * 32}], name='BASEPKG')
    rc, out = run(I.install, m2, env['target'], dry_run=True)
    assert rc == 1 and 'built on' in out

    mk(os.path.join(env['pkg'], 'lf.lua'), b'A = 1\nB = 2\n')
    m4 = env['manifest']([{'src': 'lf.lua', 'dst': 'scripts\\a.lua'}], name='LFLUA')
    rc, out = run(I.install, m4, env['target'], dry_run=True)
    assert rc == 1 and 'CRLF only' in out


@windows_only
def test_luacheck_blocks(env):
    mk(os.path.join(env['pkg'], 'bad.lua'), b'A = {\r\n')
    m3 = env['manifest']([{'src': 'bad.lua', 'dst': 'scripts\\a.lua'}], name='BADLUA')
    rc, out = run(I.install, m3, env['target'], dry_run=True)
    assert rc == 1 and 'LuaCheck' in out
    rc, out = run(I.verify, m3, env['target'])
    assert rc == 1 and 'LuaCheck' in out


def test_smartweapons_rule(env):
    mk(os.path.join(env['pkg'], 'sw_ok.lua'), b'-- sw\r\nX = 1\nY = 3\n')
    mk(os.path.join(env['pkg'], 'sw_bad.lua'), b'-- sw\r\nX = 1\r\nY = 3\n')
    ok = env['manifest']([{'src': 'sw_ok.lua', 'dst': 'scripts\\global\\smartweapons.lua'}], name='SWOK')
    bad = env['manifest']([{'src': 'sw_bad.lua', 'dst': 'scripts\\global\\smartweapons.lua'}], name='SWBAD')
    assert run(I.install, ok, env['target'], dry_run=True)[0] == 0
    rc, out = run(I.install, bad, env['target'], dry_run=True)
    assert rc == 1 and 'exactly 1 CRLF' in out


def test_uninstall_refuses_changed_file(env):
    g = env['game']
    m = env['manifest']([{'src': 'a.lua', 'dst': 'scripts\\a.lua'}])
    assert run(I.install, m, env['target'])[0] == 0
    mk(os.path.join(g, 'scripts', 'a.lua'), b'-- someone else\r\n')
    with pytest.raises(I.Blocked):
        run(I.uninstall, m, env['target'])
    assert run(I.uninstall, m, env['target'], force=True)[0] == 0


def test_text_helpers():
    assert T.ascii_fold('Đã thử – OK → xong') == 'Da thu - OK -> xong'
    assert T.eol_stats(b'a\r\nb\nc')['kind'] == 'mixed'
    assert T.rollback_row('2026-12-08', 'X', 'a|b', 'c').count('|') == 5


# ---------------------------------------------------------------- ini entries (shared bsp_ultra.ini)
INI = (b'; bsp_ultra.dll settings\r\n[speed]\r\n; test only\r\nenabled=1\r\nfactor = 2\r\n\r\n'
       b'[R4]\r\nenabled=1\r\nhost=C:/x/h.exe\r\n[wpn]\r\nEnabled=0\r\n')


def test_bspini_unit():
    import bspini as B
    assert B.get(INI, 'r4', 'ENABLED') == '1' and B.get(INI, 'speed', 'factor') == '2' and B.get(INI, 'ocean', 'x') is None
    new, b = B.set_value(INI, 'speed', 'factor', '4')
    assert b['existed'] and b['old'] == '2' and b'factor = 4\r\n' in new and len(new) == len(INI)
    assert B.restore(new, dict(b, section='speed', key='factor', value='4')) == INI
    new, b = B.set_value(INI, 'speed', 'xlive', '1')                           # new key: after the section's last key
    assert new == INI.replace(b'factor = 2\r\n', b'factor = 2\r\nxlive=1\r\n')
    assert B.restore(new, dict(b, section='speed', key='xlive', value='1')) == INI
    new, b = B.set_value(INI, 'ocean', 'mode', 'replace')                      # new section at the end
    assert new == INI + b'[ocean]\r\nmode=replace\r\n' and not b['section_existed']
    assert B.restore(new, dict(b, section='ocean', key='mode', value='replace')) == INI


def test_ini_install_uninstall(env):
    g = env['game']
    mk(os.path.join(g, 'bsp_ultra.ini'), INI)
    m = env['manifest']([], name='INIPKG', ini=[
        {'file': 'bsp_ultra.ini', 'section': 'ocean', 'key': 'enabled', 'value': 1},
        {'file': 'bsp_ultra.ini', 'section': 'ocean', 'key': 'mode', 'value': 'replace'},
        {'file': 'bsp_ultra.ini', 'section': 'WPN', 'key': 'enabled', 'value': '1'}])
    rc, out = run(I.install, m, env['target'], dry_run=True)
    assert rc == 0 and "[WPN] enabled: '0' -> '1'" in out and '(new key, new section)' in out, out
    assert open(os.path.join(g, 'bsp_ultra.ini'), 'rb').read() == INI
    rc, out = run(I.install, m, env['target'])
    assert rc == 0, out
    now = open(os.path.join(g, 'bsp_ultra.ini'), 'rb').read()
    assert now == INI.replace(b'Enabled=0', b'Enabled=1') + b'[ocean]\r\nenabled=1\r\nmode=replace\r\n'
    assert os.path.isfile(os.path.join(g, '_ultra_tools', 'backup', 'pre_INIPKG_' + I._now().strftime('%Y%m%d'), 'bsp_ultra.ini'))
    log = open(os.path.join(g, '_mod', 'install_log.txt'), 'rb').read()
    assert b'ini bsp_ultra.ini [ocean] enabled (none) -> 1' in log and b'[WPN] enabled 0 -> 1' in log
    rc, out = run(I.status, m, env['target'])
    assert 'INIPKG on' in out and ': INSTALLED' in out
    # someone else edits another section meanwhile: kept on uninstall
    with open(os.path.join(g, 'bsp_ultra.ini'), 'ab') as f:
        f.write(b'[r5]\r\nx=1\r\n')
    rc, out = run(I.uninstall, m, env['target'])
    assert rc == 0, out
    assert open(os.path.join(g, 'bsp_ultra.ini'), 'rb').read() == INI + b'[r5]\r\nx=1\r\n'
    rc, out = run(I.status, m, env['target'])
    assert 'not installed' in out


def test_status_values_set_outside_bsptool(env):
    # 08/12 laptop: [speed] enabled=1 written by bspauto, not by SPEED_TEST_MAIN: 'not installed', never 'mixed/changed'
    g = env['game']
    mk(os.path.join(g, 'bsp_ultra.ini'), INI)
    m = env['manifest']([], name='SPEEDPKG', ini=[
        {'file': 'bsp_ultra.ini', 'section': 'WPN', 'key': 'enabled', 'value': '0'},
        {'file': 'bsp_ultra.ini', 'section': 'speed', 'key': 'xlive', 'value': '1'}])
    rc, out = run(I.status, m, env['target'])
    assert 'SPEEDPKG on' in out and 'not installed (1/2 values equal the package' in out, out
    assert 'mixed' not in out and ': INSTALLED' not in out and '  same ' in out


def test_ini_changed_since_blocks(env):
    g = env['game']
    mk(os.path.join(g, 'bsp_ultra.ini'), INI)
    m = env['manifest']([], name='INIPKG2', ini=[{'file': 'bsp_ultra.ini', 'section': 'speed', 'key': 'factor', 'value': '8'}])
    assert run(I.install, m, env['target'])[0] == 0
    p = os.path.join(g, 'bsp_ultra.ini')
    data = open(p, 'rb').read()
    assert b'factor = 8' in data
    open(p, 'wb').write(data.replace(b'factor = 8', b'factor = 3'))
    with pytest.raises(I.Blocked):
        run(I.uninstall, m, env['target'])
    assert run(I.uninstall, m, env['target'], force=True)[0] == 0
    assert open(p, 'rb').read() == INI


def test_verify(env):
    g = env['game']
    m = env['manifest']([{'src': 'a.lua', 'dst': 'scripts/a.lua', 'base_md5': T.md5_file(os.path.join(g, 'scripts', 'a.lua'))},
                         {'src': 'note.txt', 'dst': 'docs/note.txt'}])
    rc, out = run(I.verify, m, env['target'])
    assert rc == 0, out
    assert '28591 OK' in out and 'game copy = base' in out and 'new file' in out and 'never installed' in out
    assert run(I.verify, m, env['target'], offline=True)[0] == 0

    # UTF-8 text in a new Lua line, game file changed since the package was built
    mk(os.path.join(env['pkg'], 'u.lua'), '-- x\r\nA = "Đà"\r\n'.encode('utf-8'))
    m2 = env['manifest']([{'src': 'u.lua', 'dst': 'scripts/a.lua', 'base_md5': '0' * 32}], name='UTFPKG')
    rc, out = run(I.verify, m2, env['target'])
    assert rc == 1 and 'UTF-8' in out and 'built on' in out

    # after an install: backup copy checked against the install record; a damaged backup is a problem
    assert run(I.install, m, env['target'])[0] == 0
    rc, out = run(I.verify, m, env['target'])
    assert rc == 0 and 'installed' in out and '= record' in out
    bk = [d for d in os.listdir(os.path.join(g, '_ultra_tools', 'backup')) if d.startswith('pre_TESTPKG_')][0]
    mk(os.path.join(g, '_ultra_tools', 'backup', bk, 'scripts', 'a.lua'), b'damaged\r\n')
    rc, out = run(I.verify, m, env['target'])
    assert rc == 1 and 'the install record says' in out
    # nothing was written by verify: the game file is still the installed one
    assert open(os.path.join(g, 'scripts', 'a.lua'), 'rb').read() == CRLF_LUA


def test_freeze_rules(env):
    import bspfreeze
    g = env['game']
    build = os.path.join(env['pkg'], 'build')                     # a build output folder that keeps changing
    mk(os.path.join(build, 'x.dll'), b'DLL v1')
    m = env['manifest']([{'src': 'build/x.dll', 'dst': 'x.dll'}], name='DLLPKG')
    rc, out = run(I.install, m, env['target'], dry_run=True)
    assert rc == 0 and 'not frozen yet' in out
    assert run(I.install, m, env['target'])[0] == 0              # install freezes: copy + md5 in the manifest
    man = json.load(open(m, encoding='utf-8'))
    assert man['files'][0]['src'] == 'dllpkg/files/x.dll' and man['files'][0]['md5'] == T.md5_bytes(b'DLL v1')
    assert man['files'][0]['built_from'] == 'build/x.dll'
    mk(os.path.join(build, 'x.dll'), b'DLL v2')                   # the build moves on: the package keeps v1
    assert run(I.uninstall, m, env['target'])[0] == 0
    assert run(I.install, m, env['target'])[0] == 0
    assert open(os.path.join(g, 'x.dll'), 'rb').read() == b'DLL v1'
    assert run(I.verify, m, env['target'])[0] == 0
    # someone replaces the frozen copy: install and verify refuse, even with --force
    mk(os.path.join(env['pkg'], 'dllpkg', 'files', 'x.dll'), b'tampered')
    with pytest.raises(I.Blocked):
        run(I.install, m, env['target'], force=True)
    rc, out = run(I.verify, m, env['target'])
    assert rc == 1 and 'manifest pins' in out

    # an old-style package installed from a build folder, the build changed since: refused until a decision is made
    mk(os.path.join(build, 'y.dll'), b'Y v1')
    m2 = env['manifest']([{'src': 'build/y.dll', 'dst': 'y.dll'}], name='OLDPKG')
    raw = json.load(open(m2, encoding='utf-8'))
    assert run(I.install, m2, env['target'])[0] == 0
    open(m2, 'w', encoding='utf-8').write(json.dumps(raw))       # manifest as an old tool left it (not frozen)
    mk(os.path.join(build, 'y.dll'), b'Y v2')
    with pytest.raises(I.Blocked) as e:
        run(I.install, m2, env['target'], dry_run=True)
    assert 'installed before' in str(e.value)
    rc, out = run(I.verify, m2, env['target'])
    assert rc == 1 and 'installed before as' in out
    # freeze --from-record finds the installed bytes (Y v1) in the game folder and pins them
    mm = I.load_manifest(m2)
    rec = I._find_record(I.make_target(env['target']), 'OLDPKG')
    acts, probs = bspfreeze.plan(mm, bspfreeze.record_md5(rec), g)
    assert probs == [] and acts[0]['md5'] == T.md5_bytes(b'Y v1')
    bspfreeze.apply(mm, acts, 'pinned from record')
    assert run(I.verify, m2, env['target'])[0] == 0
    assert json.load(open(m2, encoding='utf-8'))['warning'] == 'pinned from record'


def test_reinstall_same_day_after_uninstall_backs_up_current(env):
    """08/12 LG: install/uninstall/(someone changes the file)/install again the same day -> the 2nd uninstall must
    give back what was there at the 2nd install, not the 1st backup"""
    g = env['game']
    p = os.path.join(g, 'scripts', 'a.lua')
    m = env['manifest']([{'src': 'a.lua', 'dst': 'scripts\\a.lua'}])
    orig = open(p, 'rb').read()
    assert run(I.install, m, env['target'])[0] == 0
    assert run(I.uninstall, m, env['target'])[0] == 0
    assert open(p, 'rb').read() == orig
    newer = b'-- keep version\r\nA = { 1 }\r\n'
    mk(p, newer)                                   # e.g. MSL_STABLE_LUA installed in between
    rc, out = run(I.install, m, env['target'])
    assert rc == 0, out
    assert run(I.uninstall, m, env['target'])[0] == 0
    assert open(p, 'rb').read() == newer
