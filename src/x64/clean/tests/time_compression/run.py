# run.py - builds and runs the offline test of SetTimeCompression / GetTimeCompression (own/script/time_compression.h). No game, no install.
#   python -B src/x64/clean/tests/time_compression/run.py            the test (exit 0 = all hold) and the places in the game's code that use the rules
#   python -B src/x64/clean/tests/time_compression/run.py --plant    then every plant must fail: the test against a copy of the header with one rule broken,
#                                                                    and the list of places with one of them taken out (player.py runs this form)
import concurrent.futures, os, shutil, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__)); C = os.path.dirname(os.path.dirname(HERE)); REPO = os.path.dirname(os.path.dirname(os.path.dirname(C)))
OWN = 'src/x64/clean/own/'; HEADER = OWN + 'script/time_compression.h'; UNIT = OWN + 'script/time_compression.cpp'
PLANTS = {  # name: (text of the header, what stands there instead)
    'no_most': ('return wanted < kMost ? wanted : kMost;', 'return wanted;'),
    'no_least': ('if (!(wanted > kNormal)) return kNormal;', ''),
    'nan': ('if (!(wanted > kNormal)) return kNormal;', 'if (wanted <= kNormal) return kNormal;'),
    'no_reset': ('if (why) factor_ = kNormal;', ''),
    'multiplayer': ('if (now.isNetwork) return "multiplayer";', ''),
    'after_result': ('if (now.hasEnded || (', 'if (((void)now.hasEnded, false) || ('),
    'after_end': ('(hasPlayed_ && !now.playTimeRuns)', 'false'),
    'never_started': ('(hasPlayed_ && !now.playTimeRuns)', '!now.playTimeRuns'),
    'next_mission': ('if (isNew || !now.inMission) hasPlayed_ = false;', ''),
    'in_film': ('if (now.showsFilm) return "film";', ''),
    'in_menu': ('if (!now.inMission) return "no mission";', ''),
    'kept_by_load': ('if (!why && isNew) why = "new mission";', ''),
    'set_refused': ('return factor_ = refusal(now) ? kNormal : clamped(wanted);', 'return factor_ = clamped(wanted);'),
    'pause_steps': ('return now.isPaused ? seconds : seconds * factor_;', 'return now.isPaused ? seconds * factor_ : seconds * factor_;'),
    'pause_ends_it': ('        return nullptr;\n    }\n    // The one place', '        return now.isPaused ? "pause" : nullptr;\n    }\n    // The one place'),
    'no_factor': ('return now.isPaused ? seconds : seconds * factor_;', 'return now.isPaused ? seconds : seconds;'),
}
SITES = {   # the code of the game that runs the rules: each must still do it
    UNIT: ['wrap_fn(::game::exe::fn::app::BSP_Game_ScaleFrameDelta, &frame)', 'game->stepSeconds = pace.step(game->stepSeconds, now);',
           'lua64_library_opened = &libraryOpened;', '"SetTimeCompression", setFunction', '"GetTimeCompression", getFunction',
           'sessionMode != 0', 'game->result.get() != nullptr', 'scoring->playTimeRuns != 0', 'game->state == kInMission', 'game->isPaused != 0', 'now.showsFilm ='],
    OWN + 'lua64.cpp': ['if (::lua64_library_opened) ::lua64_library_opened(L, libname);'],
    'src/x64/clean/replace.cpp': ['    time_compression_install();'],
    'src/x64/clean/modules.json': ['"time_compression": {"own": "script/time_compression.cpp"'],
    'src/x64/clean/linux/boot/rows.mk': ['BOOT_EXTRA+=own/script/time_compression.cpp'],
}


def read(path):
    try:
        with open(os.path.join(REPO, path), encoding='utf-8') as f: return f.read()
    except OSError: return ''
def sites(texts): return ['%s: lost "%s"' % (f, w) for f, want in SITES.items() for w in want if w not in texts[f]]


def compiler():
    """(command for a source and a program, environment): MSVC on Windows, g++ on Linux."""
    if os.name != 'nt': return (lambda src, exe, header: ['g++', '-std=c++20', '-O1', '-Wall', '-Werror', '-DTIME_COMPRESSION_H="%s"' % header, '-o', exe, src]), None
    sys.path.insert(0, os.path.join(REPO, 'tools', 'build')); import toolchain
    return (lambda src, exe, header: [toolchain.tool('cl.exe'), '/nologo', '/std:c++20', '/EHsc', '/O1', '/W4', '/WX', '/DTIME_COMPRESSION_H="%s"' % header.replace('\\', '/'),
                                      '/Fo' + exe[:-4] + '.obj', '/Fe' + exe, src]), toolchain.env()


def build_and_run(name, text, out, command, env):
    header, exe = os.path.join(out, name + '.h'), os.path.join(out, name + '.exe')
    with open(header, 'w', encoding='utf-8') as f: f.write(text)
    r = subprocess.run(command(os.path.join(HERE, 'time_compression_test.cpp'), exe, header), env=env, capture_output=True)
    if r.returncode: return None, (r.stdout + r.stderr).decode('utf-8', 'replace')[-2000:]
    r = subprocess.run([exe], capture_output=True, text=True, timeout=60)
    return r.returncode, r.stdout.strip()


def main():
    out = os.path.join(C, 'obj', 't', 'time_compression'); shutil.rmtree(out, ignore_errors=True); os.makedirs(out)
    command, env = compiler()
    texts, header = {f: read(f) for f in SITES}, read(HEADER)
    code, said = build_and_run('rules', header, out, command, env); print(said)
    lost = sites(texts)
    if lost: print('FAIL time_compression sites:\n  ' + '\n  '.join(lost))
    if code != 0 or lost: return 1
    if '--plant' not in sys.argv: return 0
    missed = []
    with concurrent.futures.ThreadPoolExecutor(3) as pool:
        jobs = {}
        for name, (old, new) in PLANTS.items():
            if header.count(old) != 1: missed.append(name + ' (its text is not in the header once)'); continue
            jobs[name] = pool.submit(build_and_run, name, header.replace(old, new), out, command, env)
        for name, job in jobs.items():
            code, said = job.result()
            print('plant %-14s -> %s' % (name, 'caught: ' + said.split('\n')[0] if code == 1 else 'NOT CAUGHT (%s) %s' % (code, said[-300:])))
            if code != 1: missed.append(name)
    places = 0
    for f, want in SITES.items():
        for w in want:
            places += 1
            if len(sites({**texts, f: texts[f].replace(w, '')})) < 1: missed.append('site %s' % w)
    if missed: print('FAIL: plants not caught: ' + ', '.join(missed)); return 1
    print('time_compression: %d header plants and %d site plants caught' % (len(PLANTS), places)); return 0


if __name__ == '__main__':
    sys.exit(main())
