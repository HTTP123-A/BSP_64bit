# run.py - the Linux boot program (clean/linux/boot/main_linux.cpp + quit_linux.cpp, the real ones) with a made-up game around it (boot_fakes.cpp):
# what boot/main.cpp does on Windows and Linux left out until 24.12 (lxparity). Linux only.
#   python3 -B src/x64/clean/tests/lx_boot/run.py [--plant]      exit 0 = all hold
# owner: a fault of the owner memory (own/shared/handles.h ownerStop) is a STOP line in the log and exit code 3, not an abort without a word.
# exit: the drawing counts are logged, sound and films are closed. order: Lua's print goes to engine.log before the rows are installed.
import concurrent.futures, os, re, shutil, subprocess, sys, tempfile
HERE = os.path.dirname(os.path.abspath(__file__)); X = os.path.abspath(os.path.join(HERE, '..', '..', '..')); B = 'clean/linux/boot/'
F = '-std=c++20 -O1 -w -pthread -include clean/linux/native/compat_gcc.h -Iclean/linux/boot/inc -Iruntime -fnon-call-exceptions -DBOOT_ROWS -no-pie'.split()
MK = open(os.path.join(X, B, 'boot.mk'), encoding='utf-8').read()            # the link flags of the real program: it stops at its start without the clock page (sweep146)
BOOT_LINK = re.search(r'(?m)^BOOT_LINK=(.*)$', MK)[1].replace('$(TEXT)', re.search(r'(?m)^TEXT\?=(\w+)', MK)[1]).split()
MAIN = open(os.path.join(X, B, 'main_linux.cpp'), encoding='utf-8').read()
def cc(d, name, src, *more):
    r = subprocess.run(['g++', *F, *more, '-c', src, '-o', d + '/' + name + '.o'], cwd=X, capture_output=True, text=True)
    if r.returncode: sys.exit('LX_BOOT FAIL: %s does not compile: %s' % (src, r.stderr[-1500:]))
def link(d, objects):
    r = subprocess.run(['g++', *BOOT_LINK, '-o', d + '/t', *[d + '/' + o + '.o' for o in objects]], cwd=X, capture_output=True, text=True)
    if r.returncode: sys.exit('LX_BOOT FAIL link: ' + r.stderr[-2500:])
def judge(d, objects):
    link(d, objects); bad = []; go = lambda fake: subprocess.run([d + '/t'], env=dict(os.environ, FAKE=fake, G64_BASE='/tmp', G64_OVERLAY='/tmp'), capture_output=True, text=True, errors='replace', timeout=40)
    r = go('owner')
    if r.returncode != 3 or not re.search(r'^STOP: native64: owner memory stops: heap block is below 4 GB', r.stdout, re.M): bad.append('owner fault: exit %d, log: %s' % (r.returncode, (r.stdout + r.stderr)[-160:].replace('\n', ' / ')))
    r = go('exit'); o = r.stdout; at = lambda w: o.find(w)
    if r.returncode: bad.append('a normal end gives exit %d: %s' % (r.returncode, (o + r.stderr)[-300:]))
    if o.count('native64: owner heap at 0x') != 1: bad.append('no owner heap line (tools/checks/owner_high.py log)')
    if at('gfx::report') < 0: bad.append('no drawing counts at the end')
    if at('sound_stop 1500') < 0 or 'QUIT: sound and films closed' not in o: bad.append('sound and films are not closed at the end')
    if not 0 <= at('engine_log') < at('replace_install'): bad.append('engine_log is not called before replace_install')
    return bad
PLANTS = [('no sink', 'game::ownerSink() = ', 'auto unused = '), ('no owner heap line', 'game::ownerHeapStart();', ''), ('no report', 'if (gfx::report) gfx::report();', ''),
          ('sound not closed', 'if (sound_stop) quit_add', 'if (false) quit_add'), ('no Lua log', '    engine_log();\n', '')]
def main():
    if os.name == 'nt' or not shutil.which('g++'): print('SKIP: lx_boot needs Linux and g++'); return 0
    d = tempfile.mkdtemp(prefix='lx_boot_')
    try:
        with concurrent.futures.ThreadPoolExecutor(3) as pool:
            list(pool.map(lambda a: cc(d, *a), [('main', B + 'main_linux.cpp'), ('quit', B + 'quit_linux.cpp'), ('mem', 'runtime/mem.cpp'), ('fakes', 'clean/tests/lx_boot/boot_fakes.cpp')]))
            bad = judge(d, ['main', 'quit', 'fakes', 'mem']); n = 0
            if bad and '--plant' in sys.argv: print('plants not run: the program as it is does not pass')     # every plant would look caught
            elif '--plant' in sys.argv:
                def plant(p):
                    name, old, new = p; e = d + '/' + re.sub(r'\W', '_', name); os.makedirs(e)
                    if MAIN.count(old) != 1: return name, None
                    src = os.path.join(X, B, 'plant_%s_%d.cpp' % (os.path.basename(e), os.getpid()))   # beside main_linux.cpp: its #includes are relative
                    try: open(src, 'w', encoding='utf-8').write(MAIN.replace(old, new)); cc(e, 'main', src)
                    finally: os.path.exists(src) and os.remove(src)
                    for o in ('quit', 'fakes', 'mem'): os.symlink(d + '/' + o + '.o', e + '/' + o + '.o')
                    return name, judge(e, ['main', 'quit', 'fakes', 'mem'])
                for name, w in pool.map(plant, PLANTS):
                    n += 1; print('plant %-20s %s' % (name, 'its place is gone from main_linux.cpp' if w is None else 'caught: ' + w[0][:120] if w else 'NOT caught'))
                    if not w: bad.append('plant "%s" not caught' % name)
    finally: shutil.rmtree(d, ignore_errors=True)
    for b in bad: print('FAIL', b)
    print('LX_BOOT', 'FAIL' if bad else 'PASS', '%d plants' % n); return 1 if bad else 0
if __name__ == '__main__': sys.exit(main())
