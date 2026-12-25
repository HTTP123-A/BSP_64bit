"""Offline source invariants for the host lifetime, sample handler and frame jobs."""
from collections import Counter
from pathlib import Path
import re
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[2]
OWN = 'src/x64/clean/own/'
HOST = 'src/x64/renderer/src/host_dx11/'
TABLE = Path(__file__).with_name('frame_statics.tsv')


def declarations(source):
    # Include file and class storage too. Keep multiplicity for identical local names.
    for match in re.finditer(r'\bstatic\s+([^;]*)', source.split('//')[0]):
        decl = ' '.join(match[1].split())
        if re.match(r'^(?:inline )?[\w:<>*& ]+\s+\w+\([^)]*\)\s*(?:const\s*)?\{', decl):
            continue
        yield decl or '<continued>'


def inventory():
    args = ['git', 'grep', '--threads=2', '--untracked', '-I', '-w', 'static', '--']
    args += [OWN + '*.' + ext for ext in ('cpp', 'h', 'hpp', 'inl', 'inc', 'cc')]
    args += [':(exclude,glob,icase)**/' + pattern for pattern in
             ('gen*/**', 'asm*/**', '*dlss*', '*dlss*/**', '*private*/**')]
    lines = subprocess.check_output(args, cwd=ROOT).decode('utf8', 'replace')
    return Counter((path[len(OWN):], decl) for line in lines.splitlines()
                   for path, source in [line.split(':', 1)] for decl in declarations(source))


def uncovered(found, rows):
    return found - Counter((path, decl) for path, decl, reason in rows if reason.strip())


def ordered(text, *parts):
    for part in parts:
        _, sep, text = text.partition(part)
        if not sep:
            return False
    return True


# File, required sequence, token to damage in the in-memory test.
RULES = [
    ('src/x64/imports/imp_live.cpp', ['std::atomic<HWND> g_wnd{nullptr}', 'GetForegroundWindow() == g_wnd.load()',
        'void window(HWND h)', 'g_wnd.store(h)', 'const HWND target = g_wnd.load()', 'GetForegroundWindow() == target',
        'void posted(HWND h)', 'g_wnd.store(h)'], 'std::atomic<HWND>'),
    (OWN+'weapons/dispersion.h', ['inline float nextUnit()', 'static std::atomic<uint32_t> state{kStreamStart}',
        'do {', 'next = mixed(prior + kGoldenStep)', 'while (!state.compare_exchange_weak(prior, next, std::memory_order_relaxed))',
        'return unitOf(next);'], 'state.compare_exchange_weak'),
    (OWN+'weapons/racks/launch.cpp', ['void tellUnfinished(', 'static std::atomic<unsigned> told', 'told.fetch_add('], 'told.fetch_add('),
    (HOST+'bsp_r4host.cpp', ['std::atomic<bool> g_snapStop', 'while (!g_snapStop.load())',
        'g_snapStop.store(false)', 'std::thread(snapWorker, nullptr)', 'void snapWorkerStop()',
        'g_snapStop.store(true)', 'g_snapThread.join()', 'CloseHandle(g_snapEv)', 'wSpecDrop(',
        'static void hostExit() {\n    oc::snapWorkerStop();', 'oc::summary(true)', 'UnmapViewOfFile(oc::g_snap)'], 'g_snapThread.join()'),
    (HOST+'bsp_r4host.cpp', ['static int hostMain(', 'hostExit();', 'return 0;'], 'hostExit();'),
    (HOST+'lib/bsp_r4lib_impl.inl', ['void Shutdown()', 'hostExit();', 'fflush(g_logf)'], 'hostExit();'),
    (HOST+'lib/bsp_r4ring_impl.inl', ['const int rc = hostMain(', 'fclose(g_logf)', 'return rc;'], 'fclose(g_logf)'),
    (OWN+'effects/effect_library.cpp', ['void tellUnused(', 'static std::atomic<unsigned> told', 'told.fetch_add('], 'told.fetch_add('),
    (OWN+'scene/step_jobs.cpp', ['for (int list = 0;', 'node = node->next.get()', 'callVirtual(pool, 1, {call(job, 0), node});',
        'if (jobs) callVirtual(jobPool(), 2,', 'BSP_StepJobWave2_GetDescriptor', 'BSP_StepJobWave3_GetDescriptor',
        'BSP_TickRegistry_FlushPendingGroups', 'BSP_World_ReleaseExpiredObjects'], 'if (jobs) callVirtual(jobPool(), 2,'),
    (OWN+'shared/frame_queue.h', ['open.compare_exchange_weak', 'job(int(unsigned(word)) - 1)', 'left.fetch_sub(1)', 'while (count > 0) job(--count)', 'left.store(count)', 'take(number, job)', '(n = left.load()) != 0'], 'left.fetch_sub(1)'),
    (OWN+'fx/splash_foam.cpp', ['guard(p.lock)', 'n = p.count;', 'p.count = 0;', 'guard(p.lock)', 'const u32 slot = p.count;',
        'if (slot >= splash::kMaxSeeds)', 'return;', 'p.seeds[slot] = s;', 'p.count = slot + 1;'], 'slot >= splash::kMaxSeeds'),
    (OWN+'ships/heel.cpp', ['guard(a.lock)', 'if (a.count < kMostAsks) a.items[a.count++] = ask;', 'n = a.count;', 'a.count = 0;'], 'a.count < kMostAsks'),
    ('src/game/core/app_core/src/appc_jobs.h', ['if (i >= kFrameJobPlaces)', 'call_v(e, vfn(e, target, 0)', 'return i;', 'e.w32(self + i * 8u + 0x24, target)', 'e.w32(self + 0x20,'], 'i >= kFrameJobPlaces'),
]
for name, array in [('launch', 'launches'), ('step', 'steps')]:
    RULES.append((OWN+'weapons/missiles/shot_inbox.h', ['guard(lock_)', f'if ({name}Count_ >= kCapacity)',
        'dropped_.fetch_add(', 'return false;', f'{array}_[{name}Count_++]'], f'{name}Count_ >= kCapacity'))


def safe_handler(s):
    body = s.partition('static void sample_sig(')[2].partition('{')[2].partition('}')[0]
    return (''.join(body.split()) == 'sample_pc.store(static_cast<ucontext_t*>(context)->uc_mcontext.gregs[REG_RIP],std::memory_order_relaxed);'
            and 'static_assert(std::atomic<uintptr_t>::is_always_lock_free);' in s
            and 'action.sa_sigaction = sample_sig;' in s and 'SA_SIGINFO' in s)


def main(test):
    bad = []
    for path, parts, token in RULES:
        s = (ROOT/path).read_text('utf8')
        if not ordered(s, *parts):
            bad.append(path + ' missing sequence ' + token)
        if test and ordered(s.replace(token, 'BROKEN'), *parts):
            bad.append('missed plant ' + token)
    s = (ROOT/'src/x64/clean/linux/boot/main_linux.cpp').read_text('utf8')
    if not safe_handler(s) or (test and safe_handler(s.replace('sample_pc.store', 'backtrace(b, 48); sample_pc.store'))):
        bad.append('unsafe SIGUSR2 capture or missed plant')
    rows = [line.split('\t') for line in TABLE.read_text('utf8').splitlines()[1:]]
    found = inventory()
    bad.extend(map(str, uncovered(found, rows)))
    if test:
        for plant in ['void f() { static int unreviewed;', '    static const int same = 1;']:
            extra = Counter(('plant.cpp', d) for d in declarations(plant))
            if not uncovered(found + extra, rows):
                bad.append('missed static plant')
    print(*bad, sep='\n')
    print('frame_threads:', sum(found.values()), 'static entries,', len(bad), 'errors')
    return int(bool(bad))


if __name__ == '__main__':
    sys.exit(main('--selftest' in sys.argv))
