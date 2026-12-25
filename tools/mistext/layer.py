"""layer.py - stage data layer "mistext": a text of its own for one objective of one mission (24.12).

  python -B tools/mistext/layer.py --src STAGE --out STAGE --in-place        a step of build_release.py: after newmis, before brief and loc
  python -B tools/mistext/layer.py --src STAGE --out NEW                     copy of the stage + this layer
  python -B tools/mistext/layer.py --out STAGE --check [--plant]             only the checks
The clean game under the overlay: env BSP_GAME (as newmis and brief).

Why: a literal text is looked up by its English (key L.<hash>, tools/loc/strings.py), so "Protect your transports!" is ONE text for the 14 missions that use
it and data/loc/en_polish.tsv can only change all of them at once. IJN02 is lost when 5 or fewer of its 9 transports are left, other missions count
differently: each needs its own sentence. This layer writes the new English into the slot of that mission; the translations are ordinary rows of
data/loc/<lang>.tsv under the new text's own L.<hash>.

Sources (in git):
  data/loc/mission_own.tsv    mission, slot, old, new, reason. slot = "brief primary 1", "hint hidden 1", "menu helpline 1" (missiontree.lua), "hud primary 1" (the objective tables
                              of the mission's script), "run" (a text the script shows while it runs: every place of that literal in the script)
  data/loc/script_fix.tsv     script, old, new, times, reason. a piece of a script line that makes a text wrong. A sentence glued to a number with .. is not for
                              here: tools/loc/loctext_patch.py (a later layer) turns it into luaLocText and stops if the line is another one
Both name the old text: another old text in the stage = stop, someone changed the mission.
Files: EDITED scripts/datatables/missiontree.lua and mission scripts, only inside the strings named above.
Checks (each with a plant that must be caught):
  M1 every slot holds its new text                                             plants slot_lost, run_over_slot
  M2 the edited files = the input but for those strings                        plants tree_edit, script_edit
  M3 every new text has a row of the present English in every language         plants no_language, stale_language
  M4 a new text is one Lua string: latin-1, no bare quote, no line break       plant bare_quote
  M5 files.tsv lists every edited file                                         plant not_listed
"""
import argparse, os, re, shutil, sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, os.path.join(REPO, 'tools', 'loc'))
import lan, strings
import mission_texts as MTX

GAME = os.environ.get('BSP_GAME') or r'C:\BSP\BSP_Source\out\game'
LAYER, INPUT, CHANGES = 'mistext', 'mistext_input', 'mistext_changes.tsv'
MT = MTX.MT
LANGS = MTX.LANGS
TREE_FIELD = {('brief', 'primary'): 'primaryObjectives', ('brief', 'secondary'): 'secondaryObjectives', ('brief', 'hidden'): 'hiddenObjectives',
              ('hint', 'hidden'): 'hiddenHints'}


def own_rows():
    return lan.read_tsv(os.path.join(REPO, 'data', 'loc', 'mission_own.tsv'))


def fix_rows():
    return lan.read_tsv(os.path.join(REPO, 'data', 'loc', 'script_fix.tsv'))


def quoted(t):
    """a text as the inside of a Lua "..." string"""
    return t.replace('\\', '\\\\').replace('"', '\\"').replace('\n', '\\n')


def blank(lua):
    """the same length, comments as spaces: places found in it are places of the file"""
    return strings.LUA_TOKEN.sub(lambda m: m[0] if m[0][0] == '"' else re.sub(r'[^\r\n]', ' ', m[0]), lua)


def tree_places(tree):
    """{(mission, slot): (start, end, text)} of the strings of the objective lists, start/end inside the quotes"""
    out, bare = {}, blank(tree)
    for _, _, _, ents in MTX.newmis_module().groups_of(tree):
        for e in ents:
            a, b = e['span']
            for (where, kind), field in TREE_FIELD.items():
                m = re.compile(r'\["%s"\]\s*=\s*\{([^{}]*)\}' % field).search(bare, a, b)
                for n, s in enumerate(strings.LUA_LIT.finditer(bare, m.start(1), m.end(1)) if m else [], 1):
                    out[(e['id'], '%s %s %d' % (where, kind, n))] = (s.start(1), s.end(1), strings.lua_unquote(s[1]))
            m = re.compile(r'\["helpline"\]\s*=\s*' + strings.LUA_LIT.pattern).search(bare, a, b)
            if m:
                out[(e['id'], 'menu helpline 1')] = (m.start(1), m.end(1), strings.lua_unquote(m[1]))
    return out


def script_places(lua, slot, old):
    """[(start, end)] of the strings of a script that belong to a slot and hold the text old"""
    bare = blank(lua)
    if slot == 'run':
        return [(m.start(1), m.end(1)) for m in strings.LUA_LIT.finditer(bare) if strings.lua_unquote(m[1]) == old]
    _, kind, num = slot.split()
    out = []
    for m in MTX.OBJ_TABLE.finditer(bare):
        end = MTX.block_end(bare, m.end() - 1)
        for s in strings.LUA_TEXT.finditer(bare, m.end(), end):
            if strings.lua_unquote(s[1]) == old and (kind, int(num)) in {(k, n) for k, n, raw, _ in MTX.script_objectives(bare) if raw == s[1]}:
                out.append((s.start(1), s.end(1)))
    return out


def scripts_of(d):
    return {e['id']: MTX.script_of(d, e) for _, e, _, _ in MTX.missions(d)}


def put(text, places):
    """places [(start, end, new)]"""
    for a, b, new in sorted(places, reverse=True):
        text = text[:a] + new + text[b:]
    return text


def edited(d, own, fixes):
    """{rel: (text before, text after)}"""
    tree, places, by = d.text(MT), [], scripts_of(d)
    at = tree_places(tree)
    lua, spots = {}, {}
    for r in sorted(own, key=lambda r: r['slot'] != 'run'):                       # 'run' names every place of a text: a row for one slot comes after it and wins
        if r['slot'].startswith(('brief', 'hint', 'menu')):
            p = at.get((r['mission'], r['slot']))
            if not p or p[2] != r['old']:
                raise SystemExit('%s %s: the tree has %r, mission_own.tsv expects %r' % (r['mission'], r['slot'], p and p[2], r['old']))
            places.append((p[0], p[1], quoted(r['new'])))
            continue
        rel = by[r['mission']]
        lua.setdefault(rel, d.text(rel))
        hit = script_places(lua[rel], r['slot'], r['old'])
        if not hit:
            raise SystemExit('%s %s: %s has no %r' % (r['mission'], r['slot'], rel, r['old']))
        spots.setdefault(rel, {}).update({(a, b): quoted(r['new']) for a, b in hit})
    out = {rel: (lua[rel], put(lua[rel], [(a, b, n) for (a, b), n in s.items()])) for rel, s in spots.items()}
    if places:
        out[MT] = (tree, put(tree, places))
    for r in fixes:
        rel = r['script']
        first, now = out.get(rel) or (d.text(rel),) * 2
        if now.count(r['old']) != int(r['times']):
            raise SystemExit('%s: %d times %r, script_fix.tsv expects %s' % (rel, now.count(r['old']), r['old'], r['times']))
        out[rel] = (first, now.replace(r['old'], r['new']))
    return out


def rd(p): return open(p, 'rb').read().decode('latin-1')


def wr(p, t):
    os.makedirs(os.path.dirname(p), exist_ok=True)
    with open(p, 'wb') as f:
        f.write(t.encode('latin-1'))


def real_rel(d, rel):
    """rel with the case the stage or the game uses, so that the overlay replaces that file on Linux too"""
    for r in d.roots:
        p = strings.find_file(r, rel)
        if p:
            return os.path.relpath(p, r).replace('\\', '/')
    return rel


def build(src, out, in_place):
    if not in_place:
        if os.path.abspath(src) == os.path.abspath(out) or os.path.exists(out):
            raise SystemExit('--out must be a new folder (or --in-place)')
        shutil.copytree(src, out)
    elif os.path.abspath(src) != os.path.abspath(out):
        raise SystemExit('--in-place: --src and --out must be the same stage')
    if os.path.exists(os.path.join(out, INPUT)):
        raise SystemExit('the stage has layer mistext already')
    ov = os.path.join(out, 'overlay')
    d = MTX.Data(ov, GAME)
    todo = {real_rel(d, rel): v for rel, v in edited(d, own_rows(), fix_rows()).items()}
    ft = os.path.join(out, 'files.tsv')
    lines = [l for l in open(ft, encoding='utf-8').read().split('\n') if l]
    at = {l.split('\t')[0].lower(): n for n, l in enumerate(lines)}
    for rel, (old, new) in sorted(todo.items()):
        wr(os.path.join(out, INPUT, rel), old)
        if not strings.find_file(ov, rel):                                      # the game's own file: keep a copy, as the other layers do
            wr(os.path.join(out, 'before', rel), old)
        wr(os.path.join(ov, rel), new)
        if rel.lower() in at:
            c = lines[at[rel.lower()]].split('\t')
            c[1] += '+' + LAYER
            lines[at[rel.lower()]] = '\t'.join(c)
        else:
            lines.append('%s\t%s\tTrue' % (rel, LAYER))
    with open(ft, 'w', encoding='utf-8', newline='\n') as f:
        f.write('\n'.join(lines) + '\n')
    lan.write_tsv(os.path.join(out, CHANGES), ['file'], [{'file': rel} for rel in sorted(todo)])
    print('layer mistext: %d texts of single missions, %d script repairs, %d files' % (len(own_rows()), len(fix_rows()), len(todo)))


# ---------------------------------------------------------------- checks
def load(out):
    ov = os.path.join(out, 'overlay')
    d = MTX.Data(ov, GAME)
    rels = [r['file'] for r in lan.read_tsv(os.path.join(out, CHANGES))]
    listed = {l.split('\t')[0].lower(): l.split('\t')[1].split('+') for l in open(os.path.join(out, 'files.tsv'), encoding='utf-8').read().split('\n') if '\t' in l}
    left = {}                                                              # the file as this layer left it: the input copy of the next layer that edited it
    for r in rels:
        chain = listed.get(r.lower(), [])
        for later in chain[chain.index(LAYER) + 1:] if LAYER in chain else []:
            if strings.find_file(os.path.join(out, later + '_input'), r):
                left[r.lower()] = rd(strings.find_file(os.path.join(out, later + '_input'), r))
                break
    return dict(own=own_rows(), fixes=fix_rows(), scripts=scripts_of(d), now={r.lower(): d.text(r) for r in set(rels) | {MT}}, left=left,
                was={r.lower(): rd(os.path.join(out, INPUT, r)) for r in rels}, listed=listed,
                lang={c: {r['id']: r for r in lan.read_tsv(os.path.join(REPO, 'data', 'loc', c + '.tsv'))} for c in LANGS})


def checks(o):
    bad = []
    try:
        at = tree_places(o['now'][MT.lower()])
    except (SyntaxError, AssertionError) as e:
        return ['M4 missiontree.lua is no Lua any more: %s' % e]
    for r in o['own']:
        who = '%s %s' % (r['mission'], r['slot'])
        if r['slot'].startswith(('brief', 'hint', 'menu')):
            ok = (at.get((r['mission'], r['slot'])) or (0, 0, None))[2] == r['new']
        else:
            ok = bool(script_places(o['now'].get(o['scripts'][r['mission']].lower(), ''), r['slot'], r['new']))
        if not ok:
            bad.append('M1 %s: the text is not in its slot' % who)
        for c in LANGS:
            t = o['lang'][c].get(strings.literal_id(r['new']))
            if not t or not t['text'].strip():
                bad.append('M3 %s: no %s text for %r' % (who, c, r['new']))
            elif t['src'] != strings.src_hash(r['new']):
                bad.append('M3 %s: the %s text was made from other English' % (who, c))
        try:
            r['new'].encode('latin-1')
        except UnicodeEncodeError:
            bad.append('M4 %s: %r is not latin-1' % (who, r['new']))
    # M2: with every string of the file blanked the two versions are the same, and only named strings differ
    named = {quoted(r['new']) for r in o['own']}
    for rel, was in o['was'].items():
        for r in o['fixes']:
            if r['script'].lower() == rel:
                was = was.replace(r['old'], r['new'])
        a, b = strings.LUA_LIT.split(blank(was)), strings.LUA_LIT.split(blank(o['left'].get(rel, o['now'][rel])))
        if a[::2] != b[::2]:
            bad.append('M2 %s: more than texts changed' % rel)
        else:
            odd = [y for x, y in zip(a[1::2], b[1::2]) if x != y and y not in named]
            if odd:
                bad.append('M2 %s: a text nobody asked for: %r' % (rel, odd[0]))
        if LAYER not in o['listed'].get(rel, []):
            bad.append('M5 files.tsv: %s not listed for %s' % (rel, LAYER))
    for rel, t in o['now'].items():
        for n, l in enumerate(blank(t).split('\n'), 1):
            if any(x in l for x in named) and strings.LUA_LIT.sub('', l).count('"'):
                bad.append('M4 %s:%d: a quote without its partner' % (rel, n))
    return bad


def _now(o, rel, f):
    for k in ('now', 'left'):
        if rel in o[k]:
            o[k] = dict(o[k], **{rel: f(o[k][rel])})


def _lang(o, f):
    c, i = 'th', strings.literal_id(o['own'][0]['new'])
    o['lang'] = dict(o['lang'], **{c: {k: v for k, v in ((k, f(v) if k == i else v) for k, v in o['lang'][c].items()) if v}})


def _script(o):
    return next(r for r in o['now'] if r != MT.lower())


def _run_over_slot(o):
    """the text of a 'run' row also in the objective that has a row of its own"""
    a, b = next((x, y) for x in o['own'] for y in o['own'] if x['slot'].startswith('hud') and y['slot'] == 'run' and (x['mission'], x['old']) == (y['mission'], y['old']) and x['new'] != y['new'])
    _now(o, o['scripts'][a['mission']].lower(), lambda t: t.replace('"' + quoted(a['new']) + '"', '"' + quoted(b['new']) + '"'))


PLANTS = {
    'run_over_slot': _run_over_slot,
    'slot_lost': lambda o: _now(o, MT.lower(), lambda t: put(t, [(p[0], p[1], quoted(r['old'])) for r in o['own'][:40] for p in [tree_places(t).get((r['mission'], r['slot']))] if p][:1])),
    'tree_edit': lambda o: _now(o, MT.lower(), lambda t: t.replace('["id"] = "IJN02",', '["id"] = "IJN02", ["description"] = "x",', 1)),
    'script_edit': lambda o: _now(o, _script(o), lambda t: re.sub(r'\["Active"\]\s*=\s*false', '["Active"] = true', t, count=1)),
    'no_language': lambda o: _lang(o, lambda r: None),
    'stale_language': lambda o: _lang(o, lambda r: dict(r, src='00000000')),
    'bare_quote': lambda o: _now(o, MT.lower(), lambda t: t.replace(quoted(o['own'][0]['new']) + '"', quoted(o['own'][0]['new']) + '""', 1)),
    'not_listed': lambda o: o.update(listed={k: v for k, v in o['listed'].items() if k != MT.lower()}),
}


def run_checks(out, plants):
    o = load(out)
    bad = checks(o)
    for b in bad:
        print('FAIL', b)
    if not bad:
        print('mistext checks M1 M2 M3 M4 M5: PASS (%d texts, %d files)' % (len(o['own']), len(o['was'])))
    ok = not bad
    if plants:
        for name, f in PLANTS.items():
            p = dict(o)
            f(p)
            new = [b for b in checks(p) if b not in bad]
            print('  plant %-14s %s' % (name, 'caught: ' + new[0][:150] if new else 'NOT CAUGHT'))
            ok &= bool(new)
    return ok


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--src')
    ap.add_argument('--out', required=True)
    ap.add_argument('--in-place', action='store_true')
    ap.add_argument('--check', action='store_true')
    ap.add_argument('--plant', action='store_true')
    a = ap.parse_args()
    if not a.check:
        build(a.src, a.out, a.in_place)
    sys.exit(0 if run_checks(a.out, a.plant) else 1)


if __name__ == '__main__':
    main()
