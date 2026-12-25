"""Guard the thread handoffs reviewed in tests/thread_order. Plants run in memory."""
from pathlib import Path
import argparse
import re

ROOT = Path(__file__).resolve().parents[2] / 'src/x64'
BOOT = 'clean/linux/boot/'
THREAD = BOOT + 'threads_linux.cpp'
PLAYER = 'clean/linux/native_player/native_player.cpp'
STOPS = 'runtime/quit_stops.h'


def review(files):
    errors = []

    def require(path, rule, pattern, old, bad):
        source = files[path]
        def matches(s):
            return re.search(pattern, re.sub(r'//[^\n]*', '', s), re.S)
        if not matches(source):
            errors.append(path + ': ' + rule)
        elif selftest:
            if source.count(old) != 1 or matches(source.replace(old, bad)):
                errors.append(path + ': missed plant for ' + rule)

    for path in ('runtime/quit.cpp', BOOT + 'quit_linux.cpp'):
        require(path, 'shutdown snapshot', r'g_stop\.add\(name, fn, ms\).*?k = g_stop\.size\(\)',
                'g_stop.size()', 'g_stops++')
    for method, action in [('add', 'if'), ('size', 'return')]:
        guard = 'std::lock_guard<std::mutex> lock(mutex);'
        require(STOPS, method + ' under the registry mutex',
                method + r'\([^{}]*\)\s*\{\s*' + re.escape(guard) + r'\s*' + action,
                guard + '\n        ' + action, action)
    require(THREAD, 'publish id under predicate mutex',
            r'unique_lock startup\(o->m\);\s*o->tid = GetCurrentThreadId\(\);',
            'std::unique_lock startup(o->m);', '')
    require(THREAD, 'watch before wake', r'expect\([^;]+;\s*o->cv.notify_all\(\);',
            'expect((int64_t)o->tid, s->fn, !o->suspended);', '')
    require(THREAD, 'inspect only free stacks under pool lock',
            r'host_stacks_report\(\)\s*\{[^{}]*lock_guard l\(g_hl\);\s*for \(HStack\* h = g_hfree; h; h = h->next\)',
            'HStack* h = g_hfree;', 'HStack* h = g_pool;')
    require(THREAD, 'priority atomic', r'std::atomic<int> priority', 'std::atomic<int> priority', 'int priority')
    require(THREAD, 'one-time diagnostic', r'atomic_flag once_.*?!once_.test_and_set\(\)',
            '!once_.test_and_set()', '!once_')
    require('runtime/quit.h', 'atomic stop poll',
            r'__atomic_load_n\(&g_quit, __ATOMIC_ACQUIRE\).*?InterlockedCompareExchange\(&g_quit, 0, 0\).*?t_low && quitting\(\)',
            't_low && quitting()', 't_low && g_quit')
    require(THREAD, 'atomic TLS exit poll', r't_me == v && !quitting\(\)', '!quitting()', '!g_quit')
    require('renderer/src/host_dx11/bsp_r4host.cpp', 'cross-thread ring stop',
            r'std::atomic<bool> g_quit', 'std::atomic<bool> g_quit', 'bool g_quit')
    require(PLAYER, 'consume async slot on dequeue', r'if \(!sync\) pending = false;\s*dots.swap',
            'if (!sync) pending = false;', '')
    require(PLAYER, 'only acknowledge sync after draw',
            r'backend->frame.*?if \(sync\) \{ \{ std::lock_guard<std::mutex> l\(m\); pending = false;',
            'if (sync) { {', '{ {')
    require(PLAYER, 'no post after stop', r'if \(!ready \|\| stop\) return;', '!ready || stop', '!ready')
    require('runtime/rt.cpp', 'host lookup shares registration lock',
            r'Fn find\(u32 va\).*?std::lock_guard l\(g_mx\);\s*const u32 k = \(va - STUB0\) / 8;',
            'std::lock_guard l(g_mx);\n    const u32 k = (va - STUB0)', 'const u32 k = (va - STUB0)')
    require('imports/imp_fmod.cpp', 'sound stop', r'std::atomic<bool> g_stop', 'std::atomic<bool> g_stop', 'volatile bool g_stop')
    require('imports/imp_films.cpp', 'read decoder statistics under its mutex',
            r'lock_guard stats\(f->m\); made = f->made; sum = f->msSum; worst = f->msMax; failed = f->failed; \}',
            'std::lock_guard stats(f->m);', '')
    for path in ('../shared/perf_overlay.h', 'renderer/src/shared/perf_overlay.h'):
        require(path, 'atomic GPU process selection', r'std::atomic<DWORD> gpuPid.*?pid = gpuPid.load\(\)',
                'std::atomic<DWORD> gpuPid', 'DWORD gpuPid')
    return errors


if __name__ == '__main__':
    parser = argparse.ArgumentParser()
    parser.add_argument('--selftest', action='store_true')
    selftest = parser.parse_args().selftest
    paths = ['runtime/rt.cpp', 'imports/imp_fmod.cpp', 'imports/imp_films.cpp', '../shared/perf_overlay.h',
             'renderer/src/shared/perf_overlay.h', THREAD, PLAYER, STOPS, 'runtime/quit.cpp', BOOT + 'quit_linux.cpp',
             'runtime/quit.h', 'renderer/src/host_dx11/bsp_r4host.cpp']
    failures = review({p: (ROOT / p).read_text(encoding='utf-8') for p in paths})
    print('\n'.join(failures) or 'thread_order: OK')
    raise SystemExit(bool(failures))
