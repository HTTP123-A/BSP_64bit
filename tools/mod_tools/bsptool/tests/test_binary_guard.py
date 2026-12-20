"""11/12: hybrid\\tools\\binary_guard.ps1 - make_game copies a binary into out\\game only when its MD5 is approved"""
import hashlib
import json
import os
import subprocess

GUARD = os.path.join(os.path.dirname(__file__), '..', '..', '..', 'hybrid', 'tools', 'binary_guard.ps1')


def _md5(b):
    return hashlib.md5(b).hexdigest().upper()


def _run(tmp, ok_lines):
    ok = tmp / 'ok.txt'
    ok.write_text('# header\n' + ''.join(l + '\n' for l in ok_lines))
    own = [{'src': 'x86/a.dll', 'dst': 'a.dll'}, {'src': 'x86/a.pdb', 'dst': 'a.pdb'},
           {'src': 'x64/b.exe', 'dst': 'b.exe'}, {'src': 'x86/c.dll', 'dst': 'c.dll'}, {'src': 'x86/new.dll', 'dst': 'new.dll'}]
    ps = (f". '{os.path.abspath(GUARD)}'; $own = (ConvertFrom-Json '{json.dumps(own)}') | % {{ @{{ src = $_.src; dst = $_.dst }} }}; "
          f"$r = Select-ApprovedBinaries -Own $own -OutDir '{tmp / 'out'}' -Game '{tmp / 'game'}' -OkFiles @('{ok}', '{tmp / 'none.txt'}'); "
          "'COPY ' + (($r.copy | % { $_.dst }) -join ','); $r.keep")
    r = subprocess.run(['powershell', '-NoProfile', '-ExecutionPolicy', 'Bypass', '-Command', ps], capture_output=True, text=True, timeout=120)
    assert r.returncode == 0, r.stderr
    lines = r.stdout.splitlines()
    copy = next(l for l in lines if l.startswith('COPY '))[5:].split(',')
    return [c for c in copy if c], [l.strip() for l in lines if 'KEEP' in l]


def test_only_approved_binaries_copied(tmp_path):
    (tmp_path / 'out' / 'x86').mkdir(parents=True)
    (tmp_path / 'out' / 'x64').mkdir()
    (tmp_path / 'game').mkdir()
    files = {'x86/a.dll': b'A new', 'x86/a.pdb': b'pdb', 'x64/b.exe': b'B new', 'x86/c.dll': b'same', 'x86/new.dll': b'N'}
    for k, v in files.items():
        (tmp_path / 'out' / k).write_bytes(v)
    (tmp_path / 'game' / 'a.dll').write_bytes(b'A old')
    (tmp_path / 'game' / 'b.exe').write_bytes(b'B old')
    (tmp_path / 'game' / 'c.dll').write_bytes(b'same')
    # nothing approved: a/b/new kept (pdb with a), c already identical
    copy, keep = _run(tmp_path, [])
    assert copy == [] and len(keep) == 3 and any(k.startswith('KEEP b.exe') for k in keep)
    # a approved by full MD5, b by an 8-hex prefix: both copied, pdb follows a; new.dll still kept
    copy, keep = _run(tmp_path, [f'{_md5(b"A new")}  dll  x | ok', f'{_md5(b"B new")[:8]} host'])
    assert sorted(copy) == ['a.dll', 'a.pdb', 'b.exe'] and len(keep) == 1 and 'new.dll' in keep[0]
