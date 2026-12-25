"""mk_script.py - the mission script of a redesign, kept in git without the game's own text.

A redesign usually starts from the game's script and keeps parts of it. Git holds only a recipe (lua/<name>.luarecipe): line ranges kept from
the game's script + our own lines. The full script (lua/<name>.lua) is a local working file (git-ignored).

  python -B mk.py script unpack <mission.json> [--src STAGE]   recipe + game script -> lua/<name>.lua (to edit)
  python -B mk.py script pack   <mission.json> [--src STAGE]   lua/<name>.lua + game script -> recipe (commit this)
  python -B mk.py script check  <mission.json> [--src STAGE]   the working file, when there, equals what the recipe gives

Recipe format: first line `missionkit-recipe/1 <source path> <sha1 of the source, CR removed> <source lines>`, then `=<first>-<last>` (copy
these source lines, 1-based) or `+<text>` (our line). A script that is ours alone (no source needed) is a plain .lua in git: name it
lua/<name>.own.lua in the JSON's mk.script. mk_compile.py calls text().
"""
import difflib, glob, hashlib, json, os, re, sys

HERE = os.path.dirname(os.path.abspath(__file__))
MAGIC = 'missionkit-recipe/1'
MINKEEP = 1


def _src(m, src):
    import mk_compile as C
    p, _ = C.source(m['source']['lua'], src)
    if not p: raise SystemExit('mk_script: %s not found (stage / game)' % m['source']['lua'])
    return C.rd(p).replace('\r', '').split('\n')


def _sha(lines): return hashlib.sha1('\n'.join(lines).encode('latin-1')).hexdigest()


def paths(m):
    if not m['mk'].get('script'): return '', ''                                  # adapter / data only: the source script stays as it is
    lua = os.path.join(HERE, m['mk']['script'])
    return lua, os.path.splitext(lua)[0] + '.luarecipe'


def pack_lines(src_rel, a, b):
    out = ['%s %s %s %d' % (MAGIC, src_rel, _sha(a), len(a))]
    i = 0
    for t in difflib.SequenceMatcher(None, a, b, autojunk=False).get_matching_blocks():
        out += ['+' + l for l in b[i:t.b]]
        if t.size: out.append('=%d-%d' % (t.a + 1, t.a + t.size))
        i = t.b + t.size
    return out


def unpack_lines(rec, a):
    h = rec[0].split()
    if h[0] != MAGIC: raise SystemExit('mk_script: not a recipe')
    if h[2] != _sha(a):
        raise SystemExit('mk_script: the game script %s is not the one the recipe was made from (sha1 %s, want %s, %d / %s lines): unpack with the '
                         'old one, carry the new changes over, pack again' % (h[1], _sha(a)[:12], h[2][:12], len(a), h[3]))
    out = []
    for l in rec[1:]:
        if l[:1] == '+': out.append(l[1:])
        elif l[:1] == '=':
            x, y = l[1:].split('-'); out += a[int(x) - 1:int(y)]
        elif l: raise SystemExit('mk_script: bad recipe line %r' % l[:60])
    return out


def recipe_text(m, src=None):
    _, rec = paths(m)
    r = open(rec, 'rb').read().decode('latin-1').replace('\r', '').rstrip('\n').split('\n')
    return '\n'.join(unpack_lines(r, _src(m, src)))


def map_number(m):
    """place of the mission in messagemaps/mkdlg.lua (mk_stage.py message_map: the released missions in the order of their files); None: not released, no map"""
    ids = []
    for p in sorted(glob.glob(os.path.join(HERE, 'missions', '*.json'))):
        x = json.load(open(p, encoding='utf-8'))
        if x.get('format') == 'missionkit/1' and x.get('release'): ids.append(x['tree_id'])
    return ids.index(m['tree_id']) + 1 if m.get('tree_id') in ids else None


def with_subtitles(m, s):
    """25.12: the script loads the map of ITS subtitles. The number was written by hand; train 6 put Okinawa before the River Plate missions and all three showed
    <missionglobals...> instead of their lines. Now the number is set here, and the line is added where a script has none."""
    n = map_number(m)
    if not n or not m.get('strings'): return s
    call = 'LoadMessageMap("mkdlg", %d)' % n
    if re.search(r'LoadMessageMap\("mkdlg", \d+\)', s): return re.sub(r'LoadMessageMap\("mkdlg", \d+\)', call, s)
    out, k = re.subn(r'(?m)^(\t(?:this|Mission)\.Party = SetParty\([^\n]*)$', lambda q: q[1] + '\n\t' + call + '\t-- the subtitles of this mission; without it the player reads <missionglobals...>', s, count=1)
    if not k: raise SystemExit('mk_script: %s: no place for %s (no "this.Party = SetParty(..)" line)' % (m['tree_id'], call))
    return out


def text(m, src=None): return with_subtitles(m, raw_text(m, src))


def raw_text(m, src=None):
    """the full script: the working file when it is there, else from the recipe; a plain file in git (.own.lua) as it is"""
    lua, rec = paths(m)
    if not lua: return '\n'.join(_src(m, src))
    if os.path.exists(lua): return open(lua, 'rb').read().decode('latin-1').replace('\r', '')
    if os.path.exists(rec): return recipe_text(m, src)
    raise SystemExit('mk_script: neither %s nor %s' % (lua, rec))


def main(argv):
    if len(argv) < 2 or argv[0] not in ('pack', 'unpack', 'check'): print(__doc__); return 2
    src = argv[argv.index('--src') + 1] if '--src' in argv else None
    m = json.load(open(argv[1], encoding='utf-8'))
    lua, rec = paths(m)
    if argv[0] == 'pack':
        b = open(lua, 'rb').read().decode('latin-1').replace('\r', '').split('\n')
        r = pack_lines(m['source']['lua'], _src(m, src), b)
        open(rec, 'wb').write(('\n'.join(r) + '\n').encode('latin-1'))
        same = recipe_text(m, src) == '\n'.join(b)
        print('packed %s: %d own lines, %d ranges kept, round trip %s' % (rec, sum(l[0] == '+' for l in r[1:]), sum(l[0] == '=' for l in r[1:]), 'OK' if same else 'FAILED'))
        return 0 if same else 1
    if argv[0] == 'unpack':
        t = recipe_text(m, src)
        if os.path.exists(lua) and open(lua, 'rb').read().decode('latin-1').replace('\r', '') != t and '--force' not in argv:
            print('mk_script: %s differs from the recipe (edited, not packed?): --force overwrites it' % lua); return 1
        open(lua, 'wb').write(t.encode('latin-1')); print('wrote', lua); return 0
    ok = not os.path.exists(lua) or open(lua, 'rb').read().decode('latin-1').replace('\r', '') == recipe_text(m, src)
    print('script %s' % ('SAME as the recipe' if ok else 'DIFFERS from the recipe: run mk.py script pack')); return 0 if ok else 1


if __name__ == '__main__': sys.exit(main(sys.argv[1:]))
