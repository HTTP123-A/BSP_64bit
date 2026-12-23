# run.py - builds and runs the offline test of the observer registry (own/shared/observers.cpp, compiled against stub.h), then the same test against
# planted copies of observers.cpp, each of which must FAIL (or crash: the B20.3 fault was a null list read 42 s into every mission).
#   python -B src/x64/clean/tests/observers/run.py      no game, no install
import os, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__)); C = os.path.dirname(os.path.dirname(HERE)); REPO = os.path.dirname(os.path.dirname(os.path.dirname(C)))
sys.path.insert(0, os.path.join(REPO, 'tools', 'build')); import toolchain
SRC = os.path.join(C, 'own', 'shared')
# fault -> (text in observers.cpp, planted text)
PLANTS = {
    'B20.3: find() reads the list of an endpoint without links': ('    if (!a || !b) return nullptr;', '    if (!b) return nullptr;'),
    'an unwatch during a telling still reaches the watcher': ('    for (Link*& on : telling()) if (on == link) on = nullptr;               // the message does not reach it any more', ''),
    'a second registration makes a second link': ('    if (Link* link = find(a, b)) { ++link->registrations; return; }', ''),
    'B20.31: 925C40 reads the shell, not the registry': ('void tellSlot04IfAny(Endpoint* self) { if (count(self) != 0) tellEach(self, 1); }', 'void tellSlot04IfAny(Endpoint* self) { if (self->table != 0) tellEach(self, 1); }'),
}
STUBS = {'shared/owners.h': '', 'shared/containers.h': '', 'shared/memory.h': '', 'shared/game.h': '', 'shared/own/shared/k3_direct.h': '', 'exe/addresses.h': ''}
def tree(name, text):                                                     # observers.cpp beside one-line headers that all take stub.h
    root = os.path.join(C, 'obj', 't', 'observers', name)
    for rel in list(STUBS) + ['shared/observers.h']:
        os.makedirs(os.path.dirname(os.path.join(root, rel)), exist_ok=True)
    for rel in STUBS:
        open(os.path.join(root, rel), 'w', encoding='utf-8').write('#pragma once\n#include "%s"\n' % os.path.join(HERE, 'stub.h').replace('\\', '/'))
    open(os.path.join(root, 'shared', 'observers.h'), 'w', encoding='utf-8').write(open(os.path.join(SRC, 'observers.h'), encoding='utf-8').read())
    open(os.path.join(root, 'shared', 'observers.cpp'), 'w', encoding='utf-8').write(text)
    return root
def build(name, text):
    root = tree(name, text); out = os.path.join(root, 'bin'); os.makedirs(out, exist_ok=True)
    exe = os.path.join(out, 'observers_test.exe')
    flags = ['/nologo', '/std:c++20', '/EHsc', '/O1', '/W4', '/WX', '/wd4505', '/wd4100']
    r = subprocess.run([toolchain.tool('cl.exe')] + flags + ['/I' + os.path.join(root, 'shared'), '/Fo' + out + '\\', '/Fe' + exe, os.path.join(HERE, 'observers_test.cpp')],
                       env=toolchain.env(), capture_output=True)
    if r.returncode: print(r.stdout.decode('mbcs', 'replace')[-3000:]); return None
    return exe
def run(exe):
    try:
        p = subprocess.run([exe], capture_output=True, text=True, timeout=20)
        return p.returncode, (p.stdout.strip().splitlines() or ['exit %d (0x%08X)' % (p.returncode, p.returncode & 0xFFFFFFFF)])
    except subprocess.TimeoutExpired:
        return 1, ['no end within 20 s']
def main():
    text = open(os.path.join(SRC, 'observers.cpp'), encoding='utf-8').read()
    exe = build('real', text)
    if not exe: return 1
    rc, lines = run(exe); print('\n'.join(lines))
    if rc: return 1
    missed = []
    for i, (fault, (good, planted)) in enumerate(PLANTS.items()):
        assert text.count(good) == 1, 'plant %r: its line is not in observers.cpp any more' % fault
        pexe = build('plant%d' % i, text.replace(good, planted))
        if not pexe: return 1
        rc, lines = run(pexe)
        print('plant %-60s %s  (%s)' % (fault, 'caught' if rc else 'MISSED', lines[0]))
        if not rc: missed.append(fault)
    print('observers plants: %d of %d caught' % (len(PLANTS) - len(missed), len(PLANTS)))
    return 1 if missed else 0
if __name__ == '__main__':
    sys.exit(main())
