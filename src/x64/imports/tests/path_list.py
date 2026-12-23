# path_list.py - the list of game files for path_test (plan L3): the spellings the game uses for its files, and what Windows opens for each.
#   python -B path_list.py make <game folder> <exe> <out.tsv>     (on Windows: NTFS is case-blind, so its answer is the golden one)
#   python -B path_list.py check <game folder> <list.tsv>        (the list still matches the folder: size and hash of every row)
# Sources of spellings (no game run: a guest64.log with every opened path is the next source):
#   - quoted names with a file extension in the game's text data (lua, def, scn, ...), e.g. "fe/badges/bw_aam.tga";
#   - names with an extension in the exe's strings, e.g. "scripts\fundamentals.lua".
# A name is kept when it ends one or more real paths of the folder, compared case-blind (the game's own file system adds the folder in
# front: "fe/badges/x.tga" is found as interface\FE\Badges\X.tga). The guest path = that real folder in front + the name as the data
# spells it. Rows: guest path (backslashes, relative to the game folder), the real relative path, size, SHA-1 of all bytes.
# Plus the folder itself in a scrambled case (every other letter flipped): the first part of each row checks the real case, this part
# checks that no name is found only because it happened to be spelled as on the disk.
import hashlib, os, re, sys

TEXT = ('.lua', '.def', '.scn', '.shfx', '.pes', '.ats', '.mws', '.ema', '.tdt', '.cs', '.ini', '.txt', '.xml')
EXT = r'(?:dds|mmod|lua|fsb|bik|tga|scn|def|nav|shfx|pes|dat|cso|pso|vso|hlsl|ema|mws|ats|tdt|ini|txt|ttf|xml|fev|png|bmp)'
QUOTED = re.compile(rb'"([A-Za-z0-9_ .\\/-]{1,200}\.' + EXT.encode() + rb')"', re.I)
BARE = re.compile(rb'([A-Za-z0-9_][A-Za-z0-9_ .\\/-]{0,200}\.' + EXT.encode() + rb')(?![A-Za-z0-9])', re.I)
SKIP_TOP = ('logs', 'user', '_ultra_tools')        # written by runs, not game data


def sha1(path):
    h = hashlib.sha1()
    with open(path, 'rb') as f:
        while True:
            b = f.read(1 << 20)
            if not b: return h.hexdigest()
            h.update(b)


def walk(game):
    real = []
    for r, ds, fs in os.walk(game):
        rel = os.path.relpath(r, game)
        if rel == '.': ds[:] = [d for d in ds if d.lower() not in SKIP_TOP]; rel = ''
        for f in fs:
            real.append((rel + '\\' + f).lstrip('\\').replace('/', '\\'))
    return real


def names(game, exe, real):
    seen = set()
    for p in real:
        if os.path.splitext(p)[1].lower() in TEXT and os.path.getsize(os.path.join(game, p)) < (4 << 20):
            for m in QUOTED.finditer(open(os.path.join(game, p), 'rb').read()): seen.add(m.group(1).decode('ascii'))
    data = open(exe, 'rb').read()
    for m in BARE.finditer(data): seen.add(m.group(1).decode('ascii'))
    return seen


def scramble(rel):
    out, k = [], 0
    for ch in rel:
        if ch.isalpha(): out.append(ch.swapcase() if k % 2 else ch); k += 1
        else: out.append(ch)
    return ''.join(out)


def make(game, exe, out):
    real = walk(game)
    low = {}
    for p in real: low.setdefault(p.lower(), p)
    by_tail = {}
    for p in real:
        parts = p.lower().split('\\')
        for i in range(len(parts)): by_tail.setdefault('\\'.join(parts[i:]), []).append(p)
    rows, used = {}, set()
    for n in sorted(names(game, exe, real)):
        t = n.replace('/', '\\').lstrip('.\\').strip()
        while '\\\\' in t: t = t.replace('\\\\', '\\')
        if not t or '..' in t: continue
        for p in by_tail.get(t.lower(), [])[:4]:                # one name may end several files (the same model in two folders)
            g = p[:len(p) - len(t)] + t
            rows[g] = p; used.add(p)
    case_rows = sum(1 for g, p in rows.items() if g != p)
    for p in sorted(used)[::7]: rows.setdefault(scramble(p), p)   # a seventh of the files once more, in scrambled case
    hashes, w = {}, []
    for g in sorted(rows, key=str.lower):
        p = rows[g]; f = os.path.join(game, p)
        if p not in hashes: hashes[p] = (os.path.getsize(f), sha1(f))
        s, h = hashes[p]; w.append('%s\t%s\t%d\t%s\n' % (g, p, s, h))
    with open(out, 'w', encoding='utf-8', newline='\n') as f:
        f.write('# guest\treal\tsize\tsha1   (path_list.py make; %d rows, %d spelled other than on the disk, %d files)\n' % (len(w), case_rows, len(used)))
        f.writelines(w)
    print('path_list: %d rows, %d spelled other than on the disk, %d files -> %s' % (len(w), case_rows, len(used), out))


def check(game, lst):
    bad = 0; n = 0
    for line in open(lst, encoding='utf-8'):
        if line.startswith('#'): continue
        g, p, s, h = line.rstrip('\n').split('\t'); n += 1
        f = os.path.join(game, g)                                # Windows: opened by the guest's spelling, as the game does
        if not os.path.isfile(f) or os.path.getsize(f) != int(s) or sha1(f) != h: bad += 1; print('  MISS', g); continue
    print('path_list check: %d rows, %d bad' % (n, bad)); return bad == 0


if __name__ == '__main__':
    a = sys.argv[1:]
    if a[:1] == ['make'] and len(a) == 4: make(*a[1:])
    elif a[:1] == ['check'] and len(a) == 3: sys.exit(0 if check(*a[1:]) else 1)
    else: sys.exit('usage: path_list.py make <game> <exe> <out.tsv> | check <game> <list.tsv>')
