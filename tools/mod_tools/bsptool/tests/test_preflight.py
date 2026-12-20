import os
import sys

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
import bsppreflight as F  # noqa: E402


def _man(tmp_path, ini=(), dll_text=b''):
    dll = tmp_path / 'bsp_ultra.dll'
    dll.write_bytes(b'\x00\x01' + dll_text + b'\x00')
    return {'name': 'PKG', 'files': [{'src': 'x', 'dst': 'bsp_ultra.dll', 'src_abs': str(dll), 'md5': 'A' * 32}],
            'ini': [{'file': 'bsp_ultra.ini', 'section': a, 'key': b, 'value': c} for a, b, c in ini]}


def _script(tmp_path, monkeypatch, text):
    mod = tmp_path / 'MOD'
    (mod / 'scen').mkdir(parents=True)
    (mod / 'scen' / 's.ps1').write_text(text, encoding='utf-8')
    monkeypatch.setattr(F, '_mod', lambda: str(mod))
    monkeypatch.setattr(F, '_automation_text', lambda: '')
    return 'scen/s.ps1'


def test_literal_parts_and_alternatives():
    assert F.literal_parts(r'DYN64 replace: ghi [1-9]') == ['DYN64 replace: ghi ']
    assert F.literal_parts(r'Crash: (?!no\.)') == ['Crash: ']
    assert F._alternatives(r'A (x|y)|B') == ['A (x|y)', 'B']
    c = 'r7g %-7s mode %u: ops %llu replaced %llu'
    assert F.text_printable(r'r7g gui +mode 2: .*replaced [1-9]', c + ' gui %u', (c + ' gui %u').lower()) is None
    assert F.text_printable(r'DYN64 fast: worker chay dynf [1-9]', 'DYN64 fast: worker', 'dyn64 fast: worker')


def test_run_key_as_mission_caught(tmp_path, monkeypatch):
    """R7_REPLACE 09/12: IJN02P (a shadow_all run key) given to a script that does not know it"""
    sc = _script(tmp_path, monkeypatch, 'param($Missions) "report: x"')
    s = {'package': 'PKG', 'scenario': {'script': sc, 'args': ['-Missions', 'TRN3', 'IJN02P', '-Seconds', '300']},
         'pass': {'must': ['report:']}}
    p = F.preflight(s, _man(tmp_path))
    assert len(p) == 1 and '"IJN02P"' in p[0]
    sc2 = _script(tmp_path / 'b', monkeypatch, "if ($_ -in 'IJN01P', 'IJN02P') {} ; 'report: x'")
    s['scenario']['script'] = sc2
    assert F.preflight(s, _man(tmp_path)) == []


def test_dyn64_without_shadow_caught(tmp_path, monkeypatch):
    """LOGIC64_DR1 09/12: [dyn64] replace=1 without shadow=1"""
    sc = _script(tmp_path, monkeypatch, 'x')
    s = {'package': 'PKG', 'scenario': {'script': sc, 'args': []}, 'pass': {'must': ['DYN64 replace: BAT']}}
    txt = b'DYN64 replace: BAT %u'
    p = F.preflight(s, _man(tmp_path, [('dyn64', 'replace', '1')], txt))
    assert len(p) == 1 and 'shadow=1' in p[0]
    assert F.preflight(s, _man(tmp_path, [('dyn64', 'replace', '1'), ('dyn64', 'shadow', '1')], txt)) == []
    assert F.preflight(s, _man(tmp_path, [('replace_all', 'enabled', '1')], txt)) == []


def test_manifold_needs_contact_segment(tmp_path, monkeypatch):
    sc = _script(tmp_path, monkeypatch, 'x')
    s = {'package': 'PKG', 'scenario': {'script': sc, 'args': ['-Duration', '150']},
         'pass': {'must': ['manifold ca hai [1-9]']}}
    man = _man(tmp_path, [('dyn64', 'shadow', '1')], b'manifold ca hai %u')
    p = F.preflight(s, man)
    assert len(p) == 1 and p[0].startswith('scenario:')
    s['scenario']['args'] = ['-Segments', 'cvops,land', '-Duration', '150']
    assert F.preflight(s, man) == []


def test_expected_line_not_printed(tmp_path, monkeypatch):
    """DF1J 09/12: 'DYN64 fast: worker chay dynf' never printed"""
    sc = _script(tmp_path, monkeypatch, 'x')
    s = {'package': 'PKG', 'scenario': {'script': sc, 'args': []}, 'pass': {'must': ['DYN64 fast: worker chay dynf [1-9]']}}
    p = F.preflight(s, _man(tmp_path, [('dyn64', 'shadow', '1'), ('dyn64', 'fast', '1')], b'DYN64 fast: worker %u'))
    assert len(p) == 1 and p[0].startswith('strings:')


def test_files_host_log_and_main_md5(tmp_path, monkeypatch):
    sc = _script(tmp_path, monkeypatch, 'report:')
    s = {'package': 'PKG', 'scenario': {'script': sc, 'args': []}, 'pass': {'must': ['report:']}}
    man = _man(tmp_path)
    p = F.preflight(s, man, host_exe=str(tmp_path / 'nohost.exe'), host_log=str(tmp_path / 'no' / 'x.log'),
                    main_ok_set={'B' * 32}, wants_main=True)
    assert len(p) == 3 and all(x.startswith('files:') for x in p)
    assert F.preflight(s, man, main_ok_set={'A' * 32}, wants_main=True) == []
    s['scenario']['script'] = 'scen/missing.ps1'
    assert any('scenario script missing' in x for x in F.preflight(s, man))
    assert F.preflight(dict(s, preflight=False), man) == []

def test_exit_only_line_flagged(tmp_path, monkeypatch):
    """REMOTE64_G1 09/12: 'guns exit:' printed at atexit, the runner kills the game first"""
    sc = _script(tmp_path, monkeypatch, 'x')
    man = _man(tmp_path, [], b'REMOTE64 guns exit: %u calls run by the 64-bit worker')
    s = {'package': 'PKG', 'scenario': {'script': sc, 'args': []},
         'pass': {'must': ['REMOTE64 guns exit: [1-9]\\d* calls run by the 64-bit worker'], 'must_not': ['guns exit: .*broken [1-9]']}}
    p = F.preflight(s, man)
    assert len(p) == 1 and p[0].startswith('exit:')
    assert F.preflight(dict(s, preflight_skip=['exit']), man) == []


def test_manifest_name_must_match_package(tmp_path, monkeypatch):
    sc = _script(tmp_path, monkeypatch, 'x')
    man = _man(tmp_path, [], b'')
    man['name'] = 'REPLACE_ALL_B11'
    s = {'package': 'REPLACE_ALL_B11L', 'scenario': {'script': sc, 'args': []}, 'pass': {'must': [], 'must_not': []}}
    p = F.preflight(s, man)
    assert len(p) == 1 and p[0].startswith('name:')
    man['name'] = 'REPLACE_ALL_B11L'
    assert F.preflight(s, man) == []
