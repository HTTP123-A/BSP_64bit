"""tiny_rows.py - the game's one-to-three-instruction functions (answer a number, read a field, set a class table, jump on) as rows of
own/shared/tiny_functions.cpp. Reads out/census_shapes.tsv (object_census.py + the shape pass), writes own/shared/tiny_rows.inc.

python -B tools/build/tiny_rows.py [--skip VA,VA]
"""
import argparse, os, re

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
N = r'(0x[0-9a-f]+|\d+)'
SHAPES = [
    (r'ret(?: ' + N + r')?', lambda m: 'NOTHING(%s, %s)' % ('{va}', pop(m.group(1)))),
    (r'xor eax, eax ; ret(?: ' + N + r')?', lambda m: 'RETURNS(%s, 0, %s)' % ('{va}', pop(m.group(1)))),
    (r'mov eax, ' + N + r' ; ret(?: ' + N + r')?', lambda m: 'RETURNS(%s, %s, %s)' % ('{va}', num(m.group(1)), pop(m.group(2)))),
    (r'xor al, al ; ret(?: ' + N + r')?', lambda m: 'RETURNS_BYTE(%s, 0, %s)' % ('{va}', pop(m.group(1)))),
    (r'mov al, ' + N + r' ; ret(?: ' + N + r')?', lambda m: 'RETURNS_BYTE(%s, %s, %s)' % ('{va}', num(m.group(1)), pop(m.group(2)))),
    (r'mov eax, dword ptr \[ecx(?: \+ ' + N + r')?\] ; ret', lambda m: 'FIELD(%s, %s)' % ('{va}', num(m.group(1) or '0'))),
    (r'mov al, byte ptr \[ecx(?: \+ ' + N + r')?\] ; ret', lambda m: 'FIELD_BYTE(%s, %s)' % ('{va}', num(m.group(1) or '0'))),
    (r'fld dword ptr \[ecx(?: \+ ' + N + r')?\] ; ret', lambda m: 'FIELD_FLOAT(%s, %s)' % ('{va}', num(m.group(1) or '0'))),
    (r'lea eax, \[ecx \+ ' + N + r'\] ; ret', lambda m: 'PART(%s, %s)' % ('{va}', num(m.group(1)))),
    (r'mov dword ptr \[ecx\], ' + N + r' ; ret', lambda m: 'SET_TABLE(%s, %s)' % ('{va}', num(m.group(1)))),
    (r'mov eax, ecx ; mov dword ptr \[eax\], 0 ; ret', lambda m: 'CLEAR_FIRST(%s)' % '{va}'),
    (r'mov byte ptr \[ecx \+ ' + N + r'\], 0 ; ret', lambda m: 'CLEAR_BYTE(%s, %s)' % ('{va}', num(m.group(1)))),
    (r'jmp ' + N, lambda m: 'FORWARD(%s, 0, %s)' % ('{va}', num(m.group(1)))),
    (r'sub ecx, ' + N + r' ; jmp ' + N, lambda m: 'FORWARD(%s, -%s, %s)' % ('{va}', num(m.group(1)), num(m.group(2)))),
    (r'add ecx, ' + N + r' ; jmp ' + N, lambda m: 'FORWARD(%s, %s, %s)' % ('{va}', num(m.group(1)), num(m.group(2)))),
    (r'mov ecx, ' + N + r' ; jmp ' + N, lambda m: 'FORWARD_WITH(%s, %s, %s)' % ('{va}', num(m.group(1)), num(m.group(2)))),
]


TEMPLATE = {'NOTHING': 'nothing', 'RETURNS': 'returns', 'RETURNS_BYTE': 'returnsByte', 'FIELD': 'field', 'FIELD_BYTE': 'fieldByte',
            'FIELD_FLOAT': 'fieldFloat', 'PART': 'part', 'SET_TABLE': 'setTable', 'CLEAR_BYTE': 'clearByte', 'FORWARD': 'forward',
            'FORWARD_WITH': 'forwardWith'}


NAMES = {}
for _line in open(ROOT + '/src/game/exe/exe.tsv', encoding='utf-8', errors='replace'):
    _p = _line.split('\t')
    if len(_p) > 2 and _p[0] in ('fn', 'var', 'vtable'):
        NAMES.setdefault(int(_p[1], 16), '::game::exe::%s::%s' % (_p[0], _p[2]))


def num(t):
    v = int(t, 16) if t.startswith('0x') else int(t)
    if 0x401000 <= v < 0x1261000:                              # an address of the game: by its name (exe.tsv)
        if v not in NAMES:
            raise KeyError('no name for %X' % v)
        return NAMES[v]
    return str(v)


def pop(t):
    return str((int(t, 16) if t and t.startswith('0x') else int(t or 0)) // 4)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--skip', default='')
    ap.add_argument('--k3', default='', help='VAs whose K3 direct target moves here (retire_generated.py lists them)')
    a = ap.parse_args()
    skip = set(v.strip().upper() for v in a.skip.split(',') if v.strip())
    k3 = set(v.strip().upper() for v in a.k3.split(',') if v.strip())
    k3lines = []
    out, left = [], 0
    for line in open(ROOT + '/out/census_shapes.tsv', encoding='utf-8'):
        va, cls, _, kind, shape = (line.rstrip('\n').split('\t') + [''] * 5)[:5]
        if kind == 'body' or va in skip:
            continue
        shape = shape.strip().rstrip(';').strip()
        for rx, make in SHAPES:
            m = re.fullmatch(rx, shape)
            if m:
                try:
                    row = make(m).format(va='0x' + va)
                except KeyError:
                    left += 1
                    break
                macro, args = re.match(r'([A-Z_]+)\((.*)\)$', row).groups()
                args = [x.strip() for x in args.split(',')][1:]
                body = 'tiny::clearFirst' if macro == 'CLEAR_FIRST' else 'tiny::%s<%s>' % (TEMPLATE[macro], ', '.join(args))
                out.append((int(va, 16), 'ROW(0x%s, "%s", (%s))  // %s: %s' % (va, TEMPLATE.get(macro, 'clearFirst'), body, cls, shape)))
                if va in k3:
                    k3lines.append('extern "C" const x32::Fn k3a_00%s = &%s; extern "C" void k3_00%s(x32::Cpu& c) { k3a_00%s(c); }   // K3 direct target' % (va, body, va, va))
                break
        else:
            left += 1
    out.sort()
    path = ROOT + '/src/x64/clean/own/shared/tiny_rows.inc'
    with open(path, 'w', encoding='utf-8', newline='\n') as f:
        f.write('// tiny_rows.inc - functions of one to three instructions (bodies: tiny_functions.cpp); made by tools/build/tiny_rows.py from the census\n')
        for _, text in out:
            f.write(text + '\n')
    with open(ROOT + '/src/x64/clean/own/shared/tiny_k3.inc', 'w', encoding='utf-8', newline='\n') as f:
        f.write('// tiny_k3.inc - K3 direct targets of tiny functions (made by tools/build/tiny_rows.py)\n')
        for line in sorted(k3lines):
            f.write(line + '\n')
    print('%d K3 targets' % len(k3lines))
    print('%d rows, %d tiny functions of other shapes left' % (len(out), left))


if __name__ == '__main__':
    main()
