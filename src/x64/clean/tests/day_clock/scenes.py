# scenes.py - the light of every scene and the clock calls of its script, from the game's data, as scenes.tsv for run.py.
#   python -B scenes.py --make <data> [<data laid over it>]     writes scenes.tsv (<data>: a folder with universe/scenes and scripts/missions)
#   python -B scenes.py --check <data>                          the light in scenes.tsv is the one of the scene files (exit 1 if not)
# Columns: scene | FogColor R G B, each x Alpha | the Sun effect | SetDayTime of the single player script, in hours | the least SetSimplifiedReconMultiplier
# below 1 in it. "-" = none. Comments of a script do not count.
import os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__)); REPO = os.path.abspath(os.path.join(HERE, *['..'] * 5)); TSV = os.path.join(HERE, 'scenes.tsv')
sys.path.insert(0, os.path.join(REPO, 'tools', 'checks')); import sea_presets
def text(path): return open(path, encoding='latin1').read()
def block(t, name):
    m = re.search(r'"?\b%s"?\s*\{' % name, t)
    if not m: return ''
    i = m.end(); deep = 1
    while deep and i < len(t): deep += {'{': 1, '}': -1}.get(t[i], 0); i += 1
    return t[m.end():i - 1]
def value(t, name):
    m = re.search(r'(?<!\w)%s\s*=\s*\w\s*"?([^";]*)"?\s*;' % name, t); return m[1].strip() if m else ''
def light(t):
    fog = block(block(t, 'g_Weather'), 'FogColor'); alpha = value(fog, 'L')
    rgb = ['%.4f' % (float(value(fog, c)) * float(alpha)) for c in 'RGB'] if alpha else ['-'] * 3
    return rgb + [value(block(t, 'g_Environment') or t, 'Sun') or '-']
def scripts(roots):
    out = {}
    for root in roots:
        top = os.path.join(root, 'scripts', 'missions')
        for d, _, fs in os.walk(top):
            for f in fs:
                if f.lower().endswith('.lua'): out[os.path.relpath(os.path.join(d, f), top).replace('\\', '/').lower()[:-4]] = os.path.join(d, f)
    return out
def calls(path):
    t = re.sub(r'--\[\[.*?\]\]', '', text(path), flags=re.S); t = re.sub(r'--[^\n]*', '', t)
    hour = re.search(r'\bSetDayTime\s*\(\s*([\d.]+)\s*(?:,\s*([\d.]+))?', t); cuts = [float(c) for c in re.findall(r'\bSetSimplifiedReconMultiplier\s*\(\s*([\d.]+)\s*\)', t)]
    return ['%g' % round(float(hour[1]) + float(hour[2] or 0) / 60, 3) if hour else '-', '%g' % min(cuts) if cuts and min(cuts) < 1 else '-']
def make(roots):
    files = {}
    for r in roots: files.update(sea_presets.scenes(r))
    lua = scripts(roots); rows = []
    for k, p in sorted(files.items()):
        t = text(p); s = value(t, 'StageScript').replace('\\', '/').replace('//', '/').lower()
        rows.append([k] + light(t) + (calls(lua[s]) if s in lua else ['-', '-']))
    return rows
def read(path=TSV): return [l.rstrip('\r\n').split('\t') for l in open(path, encoding='utf-8') if l.strip() and not l.startswith('#')]
def differences(data, rows):
    mine = {r[0]: r[1:5] for r in rows}; bad = []
    for k, p in sorted(sea_presets.scenes(data).items()):
        if k not in mine: bad.append('%s is not in scenes.tsv (scenes.py --make)' % k)
        elif light(text(p)) != mine[k]: bad.append('%s: the file has %s, scenes.tsv %s' % (k, light(text(p)), mine[k]))
    return bad
if __name__ == '__main__':
    if sys.argv[1:2] == ['--make']:
        rows = make(sys.argv[2:])
        with open(TSV, 'w', encoding='utf-8', newline='\n') as f:
            f.write('# made by scenes.py --make; see there\n# scene\tred\tgreen\tblue\tsun\tscript_hour\tscript_cut\n' + ''.join('\t'.join(r) + '\n' for r in rows))
        print('%d scenes' % len(rows))
    elif sys.argv[1:2] == ['--check']:
        bad = differences(sys.argv[2], read()); print('\n'.join(bad[:20]) or 'scenes.tsv is the light of the scene files'); sys.exit(1 if bad else 0)
    else: sys.exit(__doc__ or 'scenes.py --make <data> [<over>] | --check <data>')
