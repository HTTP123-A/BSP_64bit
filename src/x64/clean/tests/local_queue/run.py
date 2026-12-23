# run.py - builds and runs the offline test of the local session's queue (own/net/local_queue.h), then the same test against planted
# copies of local_queue.h, each of which must FAIL (the test would catch that fault).
#   python -B src/x64/clean/tests/local_queue/run.py      no game, no install
import os, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__)); C = os.path.dirname(os.path.dirname(HERE)); REPO = os.path.dirname(os.path.dirname(os.path.dirname(C)))
sys.path.insert(0, os.path.join(REPO, 'tools', 'build')); import toolchain
SRC = os.path.join(C, 'own', 'net')
# fault -> (text in local_queue.h, planted text)
PLANTS = {
    'a send while handling goes to the end': ('        q.setInsertAt(i + 1);', ''),
    'the insertion place stays set after the drain': ('    q.clearInsertAt();', ''),
    'a message whose tick has not come is dropped': ('if (q.keepsWaiting(message)) { ++i; continue; }', 'if (false) { ++i; continue; }'),
    'a late message before the mission waits for ever': ('if (q.keepsWaiting(message)) { ++i; continue; }', '{ ++i; continue; }'),
    'a taken message is freed': ('if (outcome == kDone && message) q.discard(message);', 'if (message) q.discard(message);'),
    'a full list does not grow outside a drain': ('    if (q.size() == q.room()) q.grow();', '    if (nested && q.size() == q.room()) q.grow();'),
    'the insertion place does not move behind a nested send': ('    if (nested) q.setInsertAt(at + 1);', ''),
    'the place is taken after the list moved': ('    const uint32_t at = nested ? q.insertAt() : q.size();', '    if (q.size() == q.room()) q.grow();\n    const uint32_t at = nested ? q.insertAt() + 1 : q.size();'),
    'a purged message is taken out and freed again': ('            if (i >= q.size() || q.at(i) != message) continue;', '            if (i >= q.size()) continue;'),
    'two sends at once write the same place': ('    const auto guard = q.lock();                                           // two job threads', '    // two job threads'),
    'the drain reads the list while a send changes it': ('            const auto guard = q.lock();\n            if (i >= q.size()) break;', '            if (i >= q.size()) break;'),
    'the drain takes a message out while a send moves the list': ('            const auto guard = q.lock();\n            if (i >= q.size() || q.at(i)', '            if (i >= q.size() || q.at(i)'),
    'a handler runs under the lock': ('        int32_t outcome = kDone;\n        if (q.live() && message) {', '        int32_t outcome = kDone;\n        const auto held = q.lock();\n        if (q.live() && message) {'),
}
def build(name, include):
    out = os.path.join(C, 'obj', 't', 'local_queue', name); os.makedirs(out, exist_ok=True)
    exe = os.path.join(out, 'local_queue_test.exe')
    flags = ['/nologo', '/std:c++20', '/EHsc', '/O1', '/W4', '/WX']
    r = subprocess.run([toolchain.tool('cl.exe')] + flags + ['/I' + include, '/Fo' + out + '\\', '/Fe' + exe, os.path.join(HERE, 'local_queue_test.cpp')],
                       env=toolchain.env(), capture_output=True)
    if r.returncode: print(r.stdout.decode('mbcs', 'replace')[-3000:]); return None
    return exe
def main():
    exe = build('real', SRC)
    if not exe: return 1
    r = subprocess.run([exe], capture_output=True, text=True); print(r.stdout.strip())
    if r.returncode: return r.returncode
    text = open(os.path.join(SRC, 'local_queue.h'), encoding='utf-8').read()
    missed = []
    for i, (fault, (good, planted)) in enumerate(PLANTS.items()):
        assert text.count(good) == 1, 'plant %r: its line is not in local_queue.h any more' % fault
        d = os.path.join(C, 'obj', 't', 'local_queue', 'plant%d' % i); os.makedirs(d, exist_ok=True)
        open(os.path.join(d, 'local_queue.h'), 'w', encoding='utf-8').write(text.replace(good, planted))
        pexe = build('plant%d_bin' % i, d)
        if not pexe: return 1
        try:                                                                  # a plant that loops for ever is caught by the time limit
            p = subprocess.run([pexe], capture_output=True, text=True, timeout=20)
            caught, why = p.returncode != 0, (p.stdout.strip().splitlines() or ['exit %d' % p.returncode])[0]
        except subprocess.TimeoutExpired:
            caught, why = True, 'no end within 20 s'
        print('plant %-48s %s  (%s)' % (fault, 'caught' if caught else 'MISSED', why))
        if not caught: missed.append(fault)
    print('local_queue plants: %d of %d caught' % (len(PLANTS) - len(missed), len(PLANTS)))
    return 1 if missed else 0
if __name__ == '__main__':
    sys.exit(main())
