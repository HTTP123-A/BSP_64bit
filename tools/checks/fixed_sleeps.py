"""fixed_sleeps.py - no thread of the game sleeps a fixed time unless the table says which thread, when and why (ng2_hitch, 25.12.2026).
Why: 78 of 107 long frames in the owner's log were one Sleep(100): the unit gallery slept before it looked whether the loading thread was done (exe 5092E0).
How: every sleep in the C++ of the player (src/x64 without tests and tools; the 64-bit rows call Windows' Sleep through the import table) whose time is not a plain
0, 1 or 2 ms needs a line in fixed_sleeps.tsv: FILE, CODE (the line without white space, or a piece of it), THREAD, WHEN, WHY. A line that fits nothing any more is a fault.
What it cannot see: waits for an event or a lock with a long time-out (they end with the event), functions that only exist as translated code.
  python -B tools/checks/fixed_sleeps.py              the tree and the plants; exit 0 = right, 1 = a hole          fixed_sleeps.py list    the table by thread and time"""
import re, sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
R = Path(__file__).resolve().parents[2]; X = R / 'src/x64'; TABLE = Path(__file__).with_suffix('.tsv'); SHORT = 2
NOT = re.compile(r'(^|/)(tests?|replay|package|ffmpeg|gen|obj)/|_test\.|miniaudio|rt_flicker|/prof\.h|d3d9_posix\.h|win_shim\.h|/windows\.h|k32_posix\.h')      # programs of their own, vendor code, the names of Windows on Linux
SLEEP = re.compile(r'(?<![\w.>])(?:exe::|::)?(?:Sleep|SleepEx|usleep|sleep|nanosleep|quit_sleep|nap|sleep_ms)\s*\(([^()]*(?:\([^()]*(?:\([^()]*\)[^()]*)*\)[^()]*)*)\)|\bsleep_(?:for|until)\s*\((.*?)\)\s*;'
                   r'|\bcall\s*(?:<\w+>)?\s*\([^;{}]*(?:kernel32_Sleep|kImport_Sleep|g_CE2230|global_CE2230)\b[^;{}]*\{([^{}]*)\}|(\benter\s*\([^;]*kernel32_Sleep)|\bsystem\s*\(var::import::kernel32_Sleep,\s*\{([^{}]*)\}')
def code(text):
    """comments out, lines kept"""
    return re.sub(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"', lambda m: '""' if m[0][0] == '"' else '\n' * m[0].count('\n'), text, flags=re.S)
def milliseconds(argument, text):
    a = argument.strip()
    if re.fullmatch(r'[A-Za-z_]\w*', a):
        m = re.findall(r'\bconstexpr\s+[\w:]+\s+%s\s*=\s*(\w+)\s*;' % a, text); a = m[0] if len(m) == 1 else a
    if c := re.search(r'\b(milliseconds|seconds)\((\d+)\)', a): a = c[2] if c[1] == 'milliseconds' else c[2] + '000'
    return int(a.rstrip('uUlL'), 0) if re.fullmatch(r'(0x[0-9A-Fa-f]+|\d+)[uUlL]*', a) else None
def sites(name, text):
    t = code(text); lines = t.split('\n')
    for m in SLEEP.finditer(t):
        argument = next((g for g in m.groups() if g is not None), ''); before = t[t.rfind('\n', 0, m.start()) + 1:m.start()]
        if re.search(r'\b(?:inline|static|void|IMP|DWORD|s32)\s+[\w:]*$', before) or re.match(r'\s*(?:DWORD|unsigned|uint32_t|Word|int)\s+\w+\s*$', argument): continue                # the function itself
        ms = milliseconds(argument, t); at = t.count('\n', 0, m.start())
        if ms is None and m[4] is not None:                                # a call with the words of the machine: the time was put on the stack in one of the lines before
            words = re.findall(r'(?:push\(c, |word\w+ = )(0x[0-9A-Fa-f]+|\d+)u?\b', '\n'.join(lines[max(0, at - 2):at])); ms = int(words[-1], 0) if words else None
        if ms is None or ms > SHORT: yield name, at + 1, re.sub(r'\s+', '', lines[at]), ms
def table(): return [l.rstrip('\r\n').split('\t') for l in open(TABLE, encoding='utf-8') if l.strip() and not l.startswith('#')]
def tree():
    files = [p for d in ('boot', 'clean', 'd3d9', 'eh', 'imports', 'renderer', 'runtime', 'watch') for e in ('*.cpp', '*.h') for p in (X / d).rglob(e) if not NOT.search(p.relative_to(X).as_posix())]
    def read(p):
        b = p.read_bytes(); return p.relative_to(X).as_posix(), b.decode('utf-8', 'replace') if re.search(rb'leep|CE2230|\bnap\(', b) else None
    with ThreadPoolExecutor(8) as pool: return {n: t for n, t in pool.map(read, files) if t}
def check(texts, rows):
    bad, used = ['fixed_sleeps.tsv: %d columns, not 5: %s' % (len(r), r[0]) for r in rows if len(r) != 5], set(); rows = [r for r in rows if len(r) == 5]
    for name, text in sorted(texts.items()):
        for n, line, words, ms in sites(name, text):
            fit = [i for i, r in enumerate(rows) if r[0] == n and re.sub(r'\s+', '', r[1]) in words]; used.update(fit)
            if not fit: bad.append('src/x64/%s:%d sleeps %s and is not in fixed_sleeps.tsv: %s' % (n, line, '%d ms' % ms if ms is not None else 'a time that is not plain', words[:150]))
    return bad + ['fixed_sleeps.tsv: nothing fits any more: %s %s' % (r[0], r[1]) for i, r in enumerate(rows) if i not in used]
def main():
    if sys.argv[1:] == ['list']: print('\n'.join('%-22s %-34s %s: %s' % (r[2], r[3], r[0], r[4]) for r in sorted(table(), key=lambda r: r[2:4]))); return 0
    texts, rows = tree(), table(); bad = check(texts, rows); print('\n'.join(bad)) if bad else None; Q = 'clean/own/files/loading_queue.cpp'; missed = 0
    def plant(what, name, old, new, rows_=rows):
        nonlocal missed; t = texts.get(name) or (X / name).read_text(encoding="utf-8")
        if old not in t: print('plant %-52s its text is gone' % what); missed += 1; return
        found = [b for b in check({**texts, name: t.replace(old, new, 1)}, rows_) if b not in bad]; missed += not found; print('plant %-52s %s' % (what, 'caught' if found else 'NOT CAUGHT'))
    plant("the game's own 100 ms before the first look", Q, '    for (;;) {\n', '    for (;;) {\n        call(global<u32>(exe::var::import::kernel32_Sleep), 0, {100});\n')
    plant('100 ms by the name of the constant', Q, 'kLookAgainMs = 1;', 'kLookAgainMs = 100;')
    plant('the form of the generator', 'clean/own/generated_scene/xscene5048f0e_01.cpp', '    --self->field_14;\n', '    --self->field_14;\n    call(u32(global_CE2230), 0, {100});\n')
    plant('a sleep in our renderer side', 'd3d9/ring.cpp', 'void pace() {', 'void pace() { Sleep(20);')
    plant('a sleep of the C++ library', 'd3d9/ring.cpp', 'void pace() {', 'void pace() { std::this_thread::sleep_for(std::chrono::milliseconds(20));')
    plant('a line of the table that fits nothing', Q, 'kLookAgainMs', 'kLookAgainMs', rows + [['d3d9/ring.cpp', 'Sleep(77)', 'game', 'never', 'x']])
    print('FIXED SLEEPS %s: %d files with sleeps, %d in the table, %d faults, %d plants missed' % ('FAILED' if bad or missed else 'PASS', len(texts), len(rows), len(bad), missed)); return 1 if bad or missed else 0
if __name__ == '__main__': sys.exit(main())
