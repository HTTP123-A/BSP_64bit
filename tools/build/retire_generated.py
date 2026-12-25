"""retire_generated.py - remove the generated text of functions that now have a readable row (one path): the function body
("// VA" block), its row lines, its enter_VA adapter and its K3 direct target line. A unit left without functions is removed with its _calls.h, _types.h
and its modules.json entry. A function whose C++ name is still used elsewhere in its unit is left alone and reported.

python -B tools/build/retire_generated.py [--dry] VA [VA ...]      prints: retired, kept (used), K3 targets that must move
"""
import argparse, glob, json, os, re, subprocess

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
OWN = ROOT + '/src/x64/clean/own'
MARK = re.compile(r'^// ([0-9A-F]{6})\n', re.M)


def read(p):
    b = open(p, 'rb').read()
    return b.decode('utf-8'), b'\r\n' in b


def write(p, s, crlf):
    open(p, 'wb').write((s.replace('\n', '\r\n') if crlf else s).encode('utf-8'))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--dry', action='store_true')
    ap.add_argument('vas', nargs='+')
    a = ap.parse_args()
    want = set(v.upper().lstrip('0').rjust(6, '0') for v in a.vas)
    files = glob.glob(OWN + '/generated_*/*.cpp') + glob.glob(OWN + '/lanec_*/*.cpp')
    retired, kept, k3 = [], [], []
    emptied = []
    for path in files:
        raw, crlf = read(path)
        s = raw.replace('\r\n', '\n')
        found = [m for m in MARK.finditer(s) if m.group(1) in want]
        if not found:
            continue
        for m in reversed(found):
            va = m.group(1)
            lines = s[m.end():].split('\n')
            k = 0
            while k < len(lines) and (not lines[k] or lines[k].startswith('//')):
                k += 1
            head = lines[k] if k < len(lines) else ''
            if head.rstrip().endswith('}') and head.count('{') == head.count('}'):
                stop = k + 1                                      # a one-line function
            else:
                stop = next((i + 1 for i in range(k, len(lines)) if lines[i] == '}'), len(lines))
            while stop < len(lines) and lines[stop] == '':
                stop += 1
            block = s[m.start():m.end() + len('\n'.join(lines[:stop])) + (1 if stop < len(lines) else 0)]
            name = (re.search(r'([A-Za-z_][A-Za-z0-9_]*)\(', head) or [None, None])[1]
            rest = s[:m.start()] + s[m.start() + len(block):]
            rest = re.sub(r'^.*\benter_0*' + va + r'\b.*\n', '', rest, flags=re.M)   # arguments in registers: the adapter and its row
            body_rest = re.sub(r'^.*GAME_[A-Z]+\(\(?' + re.escape(name or '#') + r'\)?\).*$', '', rest, flags=re.M) if name else rest
            if not name or re.search(r'(?<!exe::)\b' + re.escape(name) + r'\b', body_rest):   # exe::Name( is the call helper (it goes through K3)
                kept.append((va, os.path.relpath(path, OWN), name))
                continue
            if re.search(r'k3a_00' + va + r'\b', s):
                k3.append(va)
            rest = re.sub(r'^// -+ functions whose arguments come in registers\n(?!void enter_)', '', rest, flags=re.M)
            rest = re.sub(r'^.*GAME_[A-Z]+\(\(?' + re.escape(name) + r'\)?\).*\n', '', rest, flags=re.M)
            s = rest
            retired.append((va, os.path.relpath(path, OWN)))
        if not MARK.search(s):
            emptied.append(path)
        elif not a.dry:
            write(path, s, crlf)
    if not a.dry:
        mods_path = ROOT + '/src/x64/clean/modules.json'
        mods, mcrlf = read(mods_path)
        for path in emptied:
            base = path[:-len('_01.cpp')] if path.endswith('_01.cpp') else path[:-4]
            siblings = [f for f in glob.glob(base + '_*.cpp') if os.path.normcase(f) != os.path.normcase(path)]
            for f in [path] + ([] if siblings else [base + '_calls.h', base + '_types.h']):
                if os.path.exists(f):
                    subprocess.run(['git', 'rm', '-qf', f], cwd=ROOT, check=True)
            rel = os.path.relpath(path, OWN).replace('\\', '/')
            mods = re.sub(r'^ "[^"]+": \{"own": "' + re.escape(rel) + r'".*\n', '', mods.replace('\r\n', '\n'), flags=re.M)
        write(mods_path, mods.replace('\r\n', '\n'), mcrlf)
    print('retired %d: %s' % (len(retired), ' '.join(v for v, _ in retired)))
    print('units removed %d: %s' % (len(emptied), ' '.join(os.path.relpath(p, OWN) for p in emptied)))
    print('kept (name used in its unit) %d: %s' % (len(kept), ' '.join('%s(%s)' % (v, n) for v, _, n in kept)))
    print('K3 targets to define in the readable text %d: %s' % (len(k3), ' '.join(k3)))


if __name__ == '__main__':
    main()
