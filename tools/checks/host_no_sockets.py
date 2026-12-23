"""host_no_sockets.py - check: the host of a game alone has no network I/O (N1 step 5d, 22.12).
A solo skirmish is hosted by the game itself (role 1); its one peer is the local player and nothing travels over the network. The host
side's open (A3D480) and step (A3D6F0) are owned by own/net/local_host_transport.cpp and only there; that file makes no socket,
registers no network key or socket, answers no LAN probe and pumps no receive.
  python -B tools/checks/host_no_sockets.py              exit 0 = so, 1 = a fault
  python -B tools/checks/host_no_sockets.py --selftest   the tree passes and each plant is caught
"""
import os
import re
import shutil
import sys
import tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
OWN_REL = os.path.join('src', 'x64', 'clean', 'own')
OWNER = 'net/local_host_transport.cpp'
ROWS = ('BSP_cNetworkServer_Open', 'BSP_cNetworkServer_Update')
COMMENT = re.compile(r'//[^\n]*|/\*.*?\*/', re.S)
FORBIDDEN = re.compile(r'\b(cNetworkConsole_OpenSockets|cNetworkConsole_RegisterKey|NetworkConsoleSend_RegisterSocket|cNetworkServer_AnswerLanProbes|'
                       r'cNetworkConsole_PumpReceive|XSocketCreate|NetworkConsoleSend_SetOption150)\s*\(|\bcallVirtual\s*(<[^>]*>)?\s*\(\s*self\s*,\s*[45]\b')


def code(path):
    return COMMENT.sub('', open(path, encoding='utf-8', errors='replace').read())


def check(own):
    faults = []
    owner = os.path.join(own, OWNER)
    if not os.path.exists(owner): return ['%s is missing' % OWNER]
    text = code(owner)
    for row in ROWS:
        if not re.search(r'EXE_ROW\(fn::network::%s\)\s*,\s*"' % row, text): faults.append('%s: no row %s' % (OWNER, row))
    for m in FORBIDDEN.finditer(text): faults.append('%s: network I/O: %s' % (OWNER, m.group(0)))
    for d, dirs, files in os.walk(own):
        dirs.sort()
        for f in sorted(files):
            p = os.path.join(d, f)
            if not f.endswith('.cpp') or os.path.samefile(p, owner): continue
            t = code(p)
            for row in ROWS:
                if re.search(r'EXE_ROW\(fn::network::%s\)\s*,\s*"' % row, t): faults.append('%s: a second owner of %s' % (os.path.relpath(p, own).replace('\\', '/'), row))
    return faults


def selftest():
    own = os.path.join(ROOT, OWN_REL)
    bad = ['tree: ' + f for f in check(own)]
    text = open(os.path.join(own, OWNER), encoding='utf-8').read()
    good = '    self->running = 1;\n'
    assert text.count(good) == 1, 'plant line gone from ' + OWNER
    plants = {
        'a socket opened': (OWNER, text.replace(good, good + '    exe::cNetworkConsole_OpenSockets(self);\n')),
        'the receive pump run': (OWNER, text.replace(good, good + '    callVirtual(self, 5);\n')),
        'the open row lost': (OWNER, text.replace('EXE_ROW(fn::network::BSP_cNetworkServer_Open)', 'EXE_ROW(fn::network::BSP_cNetworkServer_Other)')),
        'a second owner': ('generated_network/plant_second.cpp', 'x32::Rep rows[] = {{EXE_ROW(fn::network::BSP_cNetworkServer_Update), "x", "y", f}};\n'),
    }
    for name, (rel, planted) in plants.items():
        with tempfile.TemporaryDirectory() as d:
            for sub in ('net', 'generated_network'): os.makedirs(os.path.join(d, sub))
            shutil.copy(os.path.join(own, OWNER), os.path.join(d, OWNER))
            open(os.path.join(d, rel), 'w', encoding='utf-8').write(planted)
            if not check(d): bad.append('plant %s: not caught' % name)
    print('\n'.join(bad) or 'host_no_sockets selftest: ok (4 plants caught)')
    return 1 if bad else 0


if __name__ == '__main__':
    if '--selftest' in sys.argv: sys.exit(selftest())
    f = check(os.path.join(ROOT, OWN_REL))
    print('\n'.join(f) or 'host_no_sockets: the host side of a game alone has no network I/O')
    sys.exit(1 if f else 0)
