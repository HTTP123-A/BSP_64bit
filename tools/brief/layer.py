"""layer.py - stage data layer "brief": the briefing page lists every objective of its mission (24.12).

  python -B tools/brief/layer.py --src STAGE --out STAGE --in-place          a step of build_release.py, after newmis (the tree must be final)
  python -B tools/brief/layer.py --src STAGE --out NEW                       copy of the stage + this layer
  python -B tools/brief/layer.py --out STAGE --check [--plant]               only the checks
  python -B tools/brief/layer.py --report DATA                               missions of a game data folder whose briefing hides or invents lines
The clean game under the overlay: env BSP_GAME (as newmis).

Why: the page does not count the mission's objectives. MainMenu_BindObjectiveGroups (58F5B0) counts the groups 1_pri_objective_Group, 2_pri_.. and
1_sec_objective_Group .. of the mission's map page (interface/briefings/<briefingGuiLayer>.lua) and MainMenu_BuildObjectiveRows (594BF0) makes that
many rows. More objectives than groups: the rest is not listed (IJN02: 3 primary + 1 secondary, page IJN02 has 2 + 0 groups). Fewer: the row says
"Primary Objective Placeholder" / "Secondary Objective". No page (briefingGuiLayer = ""): the page pointer is null and its first call goes through it.
The mod's missions borrow pages of other missions, so 121 of 155 were wrong in B20.11.

What: every mission whose page does not fit gets a page of its own numbers: <PAGE>_P<n>S<m> = the same page, groups above the count removed, missing ones
added empty (the game ships empty groups too: usn10 1_pri_Group). A mission without a page gets one from NO_PAGE. Files: NEW interface/briefings/
<page>_p<n>s<m>.lua; EDITED scripts/datatables/missiontree.lua (briefingGuiLayer of those missions, nothing else).
Checks (each with a plant that must be caught):
  B1 every menu mission: groups of its page = objectives of the tree, primary and secondary   plants drop_group, extra_group, old_page
  B2 the page exists, has BG_01_Group, every N_x_objective_Group has its N_x_Group            plants no_page, no_background, no_partner
  B3 the tree = the input but for briefingGuiLayer                                            plant tree_edit
  B4 files.tsv lists every file                                                               plant not_listed
"""
import argparse, os, re, shutil, sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, os.path.join(REPO, 'tools', 'loc'))
import mission_texts as MTX

GAME = os.environ.get('BSP_GAME') or r'C:\BSP\BSP_Source\out\game'
LAYER = 'brief'
MT = MTX.MT
INPUT = 'brief_input'
PAGES = 'interface/briefings/'
KINDS = (('pri', 'primaryObjectives'), ('sec', 'secondaryObjectives'))
MAP_ONLY = {'WW2SAVO': 'IJN08', 'WW2TASS': 'IJN08'}                         # Guadalcanal: the map of IJN08 without the marks of that battle
NO_PAGE = 'NOMAP'                                                           # no map of these waters in the game: the list alone
GROUP = ('    GuiScreen["%s"] = {\r\n        ["Pos"] = { 0.500000, 0.500000, 0.000000 },\r\n\t\t["Size"] = { 0.500000, 0.500000 },\r\n'
         '\t\t["Pivot"] = { 0.500000, 0.500000 },\r\n\t\t["geOrder"] = 0,\r\n\t}\r\n')
HEAD = re.compile(r'^[ \t]*GuiScreen\["([^"]+)"\]\s*=\s*\{', re.M)
WHOLE = re.compile(r'^[ \t]*GuiScreen\s*=\s*\{', re.M)
ENTRY = re.compile(r'\["([^"]+)"\]\s*=\s*(\{|)')


def rd(p): return open(p, 'rb').read().decode('latin-1')


def wr(p, t):
    os.makedirs(os.path.dirname(p), exist_ok=True)
    with open(p, 'wb') as f:
        f.write(t.encode('latin-1'))


def groups(page):
    """{name: (start, end)} of the top-level tables of a page. Two styles: GuiScreen["x"] = {...} lines (IJN, USN, BSM) and one table
    GuiScreen = { ["x"] = {...}, ... } (ESMP, LOMP); the end of the second takes its comma along"""
    out, pos = {}, 0
    for m in HEAD.finditer(page):
        if m.start() >= pos:
            pos = MTX.block_end(page, m.end() - 1)
            out[m[1]] = (m.start(), pos)
    m = WHOLE.search(page)
    end = MTX.block_end(page, m.end() - 1)
    pos = m.end()
    while True:
        k = ENTRY.search(page, pos, end)
        if not k:
            return out
        pos = MTX.block_end(page, k.end() - 1) if k[2] == '{' else k.end()
        if k[2] == '{':
            comma = re.compile(r'[ \t]*,').match(page, pos)
            out[k[1]] = (k.start(), comma.end() if comma else pos)


def count(names, kind):
    n = 0
    while '%d_%s_objective_Group' % (n + 1, kind) in names:
        n += 1
    return n


def objectives(side):
    """(primary, secondary) lines of the tree the page must list ({""} = none)"""
    return tuple(sum(1 for x in side.get(f, {}).get('arr', []) if isinstance(x, str) and x.strip()) if isinstance(side.get(f), dict) else 0 for _, f in KINDS)


def fitted(page, want, marks=True):
    """the page with exactly want = (primary, secondary) groups; marks False: every objective group empty"""
    page = MTX.strip_comments(page.replace('\r\n', '\n')).replace('\n', '\r\n')
    g = groups(page)
    for name, (a, b) in sorted(g.items(), key=lambda kv: -kv[1][0]):
        m = re.fullmatch(r'(\d+)_(pri|sec)(_objective)?_Group', name)
        if m and (not marks or int(m[1]) > want[m[2] == 'sec']):
            page = page[:a] + page[b:].lstrip('\r\n')
    have = groups(page)
    page = page.rstrip() + '\r\n'
    for k, (kind, _) in enumerate(KINDS):
        for n in range(1, want[k] + 1):
            for name in ('%d_%s_Group' % (n, kind), '%d_%s_objective_Group' % (n, kind)):
                if name not in have:
                    page += GROUP % name
    return page


def plan(d):
    """[(mission id, old page, new page, page text)] of the missions whose page does not fit"""
    out = []
    for _, e, _, side in MTX.missions(d):
        old, want = side.get('briefingGuiLayer') or '', objectives(side)
        path = d.path(PAGES + old.lower() + '.lua') if old else None
        if path:
            text = rd(path)
            g = groups(MTX.strip_comments(text))
            if (count(g, 'pri'), count(g, 'sec')) == want:
                continue
            base, new = old, fitted(text, want)
        elif e['id'] in MAP_ONLY:
            base = MAP_ONLY[e['id']] + '_MAP'
            new = fitted(rd(d.path(PAGES + MAP_ONLY[e['id']].lower() + '.lua')), want, marks=False)
        else:
            base, new = NO_PAGE, fitted('GuiScreen = {}\r\n\r\n    GuiScreen["geOrder"] = 0\r\n' + GROUP % 'BG_01_Group', want)
        out.append((e['id'], old, '%s_P%dS%d' % ((base.upper(),) + want), new))
    return out


def edit_tree(text, changes):
    """the tree with the new briefingGuiLayer of each mission in changes {id: page}"""
    NM = MTX.newmis_module()
    spans = [(e['span'], e['id']) for _, _, _, ents in NM.groups_of(text) for e in ents if e['id'] in changes]
    for (a, b), mid in sorted(spans, reverse=True):
        body, n = re.subn(r'(?m)^([ \t]*\["briefingGuiLayer"\]\s*=\s*)"[^"]*"', lambda m: '%s"%s"' % (m[1], changes[mid]), text[a:b])
        if n != 1:
            raise SystemExit('%s: %d briefingGuiLayer lines' % (mid, n))
        text = text[:a] + body + text[b:]
    return text


def build(src, out, in_place):
    if not in_place:
        if os.path.abspath(src) == os.path.abspath(out):
            raise SystemExit('--out must be a new folder (or --in-place)')
        if os.path.exists(out):
            raise SystemExit('--out exists: %s' % out)
        shutil.copytree(src, out)
    elif os.path.abspath(src) != os.path.abspath(out):
        raise SystemExit('--in-place: --src and --out must be the same stage')
    if os.path.exists(os.path.join(out, INPUT)):
        raise SystemExit('the stage has layer brief already')
    ov = os.path.join(out, 'overlay')
    d = MTX.Data(ov, GAME)
    todo = plan(d)
    tree = d.text(MT)
    wr(os.path.join(out, INPUT, MT), tree)
    files = {MT: 'edit'}
    for _, _, page, text in todo:
        rel = PAGES + page.lower() + '.lua'
        wr(os.path.join(ov, rel), text)
        files[rel] = 'new'
    if not os.path.exists(os.path.join(ov, MT)):                                # the game's own tree: keep a copy, as the other layers do
        wr(os.path.join(out, 'before', MT), tree)
    wr(os.path.join(ov, MT), edit_tree(tree, {mid: page for mid, _, page, _ in todo}))
    ft = os.path.join(out, 'files.tsv')
    lines = [l for l in open(ft, encoding='utf-8').read().split('\n') if l]
    at = {l.split('\t')[0].lower(): n for n, l in enumerate(lines)}
    for rel in sorted(files):
        if rel.lower() in at:
            c = lines[at[rel.lower()]].split('\t')
            if LAYER not in c[1].split('+'):
                c[1] += '+' + LAYER
            lines[at[rel.lower()]] = '\t'.join(c)
        else:
            lines.append('%s\t%s\t%s' % (rel, LAYER, rel == MT))
    with open(ft, 'w', encoding='utf-8', newline='\n') as f:
        f.write('\n'.join(lines) + '\n')
    MTX.lan.write_tsv(os.path.join(out, 'brief_changes.tsv'), ['mission', 'old', 'new'], [{'mission': a, 'old': b, 'new': c} for a, b, c, _ in todo])
    print('layer brief: %d missions get a page of their own numbers, %d new pages' % (len(todo), len(files) - 1))


# ---------------------------------------------------------------- checks
def load(out):
    ov = os.path.join(out, 'overlay')
    d = MTX.Data(ov, GAME)
    o = dict(tree=d.text(MT), tree_in=rd(os.path.join(out, INPUT, MT)), files=[l.split('\t') for l in open(os.path.join(out, 'files.tsv'), encoding='utf-8').read().split('\n') if l],
             changes=MTX.lan.read_tsv(os.path.join(out, 'brief_changes.tsv')))
    o['pages'] = pages_of(d)
    return o


def pages_of(d):
    p = {}
    for _, _, _, side in MTX.missions(d):
        name = (side.get('briefingGuiLayer') or '').lower()
        path = d.path(PAGES + name + '.lua') if name else None
        if path and name not in p:
            p[name] = set(groups(MTX.strip_comments(rd(path))))
    return p


def tree_missions(text):
    return [(e['id'], e['d'][s]['d']) for _, _, _, ents in MTX.newmis_module().groups_of(text) for e in ents for s in e['side']]


def check_pages(tree, pages):
    bad = []
    for mid, side in tree_missions(tree):
        page, want = (side.get('briefingGuiLayer') or '').lower(), objectives(side)
        g = pages.get(page)
        if g is None:
            bad.append('B2 %s: %s' % (mid, 'no briefing page %s.lua' % page if page else 'no briefing page: the objectives page has no widget to open'))
            continue
        for k, (kind, _) in enumerate(KINDS):
            n = count(g, kind)
            if n < want[k]:
                bad.append('B1 %s: page %s lists %d of %d %s objectives' % (mid, page, n, want[k], ('primary', 'secondary')[k]))
            elif n > want[k]:
                bad.append('B1 %s: page %s shows %d placeholder lines (%d %s groups, %d objectives)' % (mid, page, n - want[k], n, ('primary', 'secondary')[k], want[k]))
        if 'BG_01_Group' not in g:
            bad.append('B2 %s: page %s has no BG_01_Group' % (mid, page))
        for name in g:
            if name.endswith('_objective_Group') and name.replace('_objective', '') not in g:
                bad.append('B2 %s: page %s: %s without its _Group' % (mid, page, name))
    return bad


def checks(o):
    bad = check_pages(o['tree'], o['pages'])
    blank = lambda t: re.sub(r'(\["briefingGuiLayer"\]\s*=\s*)"[^"]*"', r'\1""', t)
    if blank(o['tree']) != blank(o['tree_in']):
        bad.append('B3 missiontree: more than briefingGuiLayer changed')
    listed = {r[0].lower(): r[1].split('+') for r in o['files'] if len(r) > 1}
    for rel in [MT] + sorted({PAGES + r['new'].lower() + '.lua' for r in o['changes']}):
        if LAYER not in listed.get(rel.lower(), []):
            bad.append('B4 files.tsv: %s not listed for %s' % (rel, LAYER))
    return bad


def _page(o, mid):
    return next((s.get('briefingGuiLayer') or '').lower() for i, s in tree_missions(o['tree']) if i == mid)


def _edit(o, mid, f):
    p = _page(o, mid)
    o['pages'] = dict(o['pages'], **{p: f(set(o['pages'][p]))})


PLANTS = {
    'drop_group': lambda o: _edit(o, 'IJN02', lambda g: g - {'3_pri_objective_Group'}),
    'extra_group': lambda o: _edit(o, 'IJN02', lambda g: g | {'2_sec_objective_Group', '2_sec_Group'}),
    'old_page': lambda o: o.update(tree=edit_tree(o['tree'], {'IJN02': 'IJN01'}), pages=dict(o['pages'], ijn01={'BG_01_Group', '1_pri_objective_Group', '1_pri_Group'})),
    'no_page': lambda o: o.update(tree=edit_tree(o['tree'], {'IJN02': ''})),
    'no_background': lambda o: _edit(o, 'IJN02', lambda g: g - {'BG_01_Group'}),
    'no_partner': lambda o: _edit(o, 'IJN02', lambda g: g - {'1_sec_Group'}),
    'tree_edit': lambda o: o.update(tree=o['tree'].replace('["id"] = "IJN02",', '["id"] = "IJN02", ["description"] = "x",', 1)),
    'not_listed': lambda o: o.update(files=[r for r in o['files'] if not r[0].startswith(PAGES)]),
}


def run_checks(out, plants):
    o = load(out)
    bad = checks(o)
    for b in bad:
        print('FAIL', b)
    if not bad:
        print('brief checks B1 B2 B3 B4: PASS (%d missions, %d pages)' % (len(tree_missions(o['tree'])), len(o['pages'])))
    ok = not bad
    if plants:
        for name, f in PLANTS.items():
            p = dict(o)
            f(p)
            new = [b for b in checks(p) if b not in bad]
            print('  plant %-14s %s' % (name, 'caught: ' + new[0] if new else 'NOT CAUGHT'))
            ok &= bool(new)
    return ok


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--src')
    ap.add_argument('--out')
    ap.add_argument('--in-place', action='store_true')
    ap.add_argument('--check', action='store_true')
    ap.add_argument('--plant', action='store_true')
    ap.add_argument('--report', metavar='DATA', help='only list the wrong pages of a game data folder; exit 1 when there are any')
    a = ap.parse_args()
    if a.report:
        d = MTX.Data(a.report)
        bad = check_pages(d.text(MT), pages_of(d))
        print('\n'.join(bad))
        print('%d missions with a wrong briefing page' % len({b.split()[1] for b in bad}))
        sys.exit(1 if bad else 0)
    if not a.check:
        build(a.src, a.out, a.in_place)
    sys.exit(0 if run_checks(a.out, a.plant) else 1)


if __name__ == '__main__':
    main()
