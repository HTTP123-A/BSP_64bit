"""mk_stage.py - puts the released missions of missionkit into a data stage (layer "missionkit" of scale_release_stage).

  python -B mk.py stage --stage DIR [--check] [--plant] [--revert] [--only <json name>]

Which missions: missions/*.json with "release": true. In place on the stage (overlay/, before/, files.tsv as build_release.py makes them), after
the last layer that writes the scenes, scripts and missiontree.lua (carrierfix) and BEFORE unitsel and loc:
  overlay: the mission's .scn and .lua as mk_compile.py makes them from the stage's own files; englishauthentic.lan + the English records
  (missionglobals.<key> in the mission, FE.mtree_<id>_* in the briefing); missiontree.lua: only this mission's side block (objective lines, hidden
  hint, hints, allunitsid / allunitsnum / changeables = the real fleet)
  <stage>/missionkit_loc_rows/<lang>.tsv: the translations, taken up by layer 22 (loc) like newmis_loc_rows
  <stage>/missionkit_input: the files as this layer found them (for --revert and for earlier(), see below)
earlier(): a context in which the overlay holds those input files again: the checks of the layers BEFORE this one compare the finished overlay with
what they wrote themselves and must see their own version of a mission this layer rebuilt.
Checks: C1-C3, C5-C7 of mk_compile.py on the staged files; S1 missiontree = input + exactly this layer's edit, rows = fleet, every key has its English
record; S2 records + loc rows complete in 5 languages; S3 files.tsv / before; S4 the mock runs (mk_mock.py: win, loss, or what the JSON's mock.plants names for them) when a Lua VM is there;
S6 the script loads its subtitles (messagemaps/mkdlg.lua, plant no_message_map).
S5 the released missions share no menu entry, scene, script, log id or text key (plant same_script_twice).
"""
import argparse, contextlib, glob, json, os, re, shutil, sys, tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
if HERE not in sys.path: sys.path.insert(0, HERE)
import mk_compile as C

LAYER, INPUT, CHANGES, ROWS = 'missionkit', 'missionkit_input', 'missionkit_changes.tsv', 'missionkit_loc_rows'
MT = 'scripts/datatables/missiontree.lua'
# Subtitles: a dialogue names a record of a message map; a name without a record is shown as "<name>". One map for all, a number a mission (as released()
# lists them), every string of the mission a record named by its lockit key. The script loads it: LoadMessageMap("mkdlg", number).
MESSAGES = 'scripts/datatables/messagemaps/mkdlg.lua'
CODES = ('ja', 'zh-TW', 'th', 'vi')


def released(only=None):
    out = []
    for p in sorted(glob.glob(os.path.join(HERE, 'missions', '*.json'))):
        m = json.load(open(p, encoding='utf-8'))
        if m.get('format') == 'missionkit/1' and (m.get('release') if not only else os.path.basename(p)[:-5] == only): out.append((p, m))
    return out


def menu_strings(m):
    """{FE key: {lang: text}} and {list name: [keys]} of the briefing: the objectives of the mission + JSON "briefing" {hiddenHints, hints}"""
    pre = 'FE.mtree_%s_' % m['tree_id'].lower()
    S, L = {}, {'primaryObjectives': [], 'secondaryObjectives': [], 'hiddenObjectives': []}
    for lv in ('primary', 'secondary', 'hidden'):
        if any(o['text'] not in (m.get('strings') or {}) for o in m['objectives'] if o['level'] == lv): del L[lv + 'Objectives']; continue   # unchanged lines
        for o in sorted((o for o in m['objectives'] if o['level'] == lv), key=lambda o: o['n']):
            k = '%sobj_%s%d' % (pre, lv[0], o['n']); S[k] = m['strings'][o['text']]; L[lv + 'Objectives'].append(k)
    b = m.get('briefing') or {}
    for name, short in (('hiddenHints', 'hhint'), ('hints', 'hint')):
        if name in b:
            L[name] = []
            for i, t in enumerate(b[name]): k = '%s%s%d' % (pre, short, i + 1); S[k] = t; L[name].append(k)
    return S, L


# No voice: the line needs its end (seconds, by its length); with end 0 the game waits for the end of a voice that is not there and stops (5BBF10). true: shown also when
# the player has the subtitles off - nobody speaks these lines.
def reading_time(text): return max(4.0, 1.5 + 0.07 * len(text))


def message_map(ms):
    out = 'CHAR = 0.08\nActors =\n{\n\t"crystal",\n}\nMessages =\n{\n'
    for i, (_, m) in enumerate(ms):
        side = 1 if m['player_party'].lower() in ('allied', 'party_allied') else 2        # whose flag stands beside the text
        out += '-- %s\n\t[%d] = {\n' % (m['tree_id'], i + 1)
        for k, v in (m.get('strings') or {}).items():
            k = C.GROUP + '.' + k
            out += '\t\t["%s"] = {\n\t\t\t["subtitles"] = {\n\t\t\t\t{"%d^%s",  0.000,  %.1f, "", true},  --  %s\n\t\t\t},\n\t\t\t["voice"] = "",\n\t\t},\n' % (k, side, k, reading_time(v['en']), re.sub(r'\s+', ' ', v['en']))
        out += '\t},\n'
    return out + '}\n'


def records(m):
    out = {C.GROUP + '.' + k: v for k, v in (m.get('strings') or {}).items()}
    out.update(menu_strings(m)[0])
    return out


# ---------------------------------------------------------------- missiontree
def entry_span(t, tid):
    a = re.search(r'\["id"\]\s*=\s*"%s"' % re.escape(tid), t)
    if not a: raise SystemExit('missiontree.lua has no mission %s' % tid)
    b = re.compile(r'\["id"\]\s*=\s*"').search(t, a.end())
    return a.start(), b.start() if b else len(t)


def edit_tree(t, m, planes):
    """(text, rows) - only the player's side block of this mission changes. planes(class id) -> True for a plane class (carrier stocks keep their rows)"""
    a, z = entry_span(t, m['tree_id'])
    side = m['unit_select']['side']
    s = re.compile(r'\["%s"\]\s*=\s*\{' % side).search(t, a, z)
    if not s: raise SystemExit('%s: no side block %s' % (m['tree_id'], side))
    seg, head, tail = t[s.start():z], t[:s.start()], t[z:]
    nl = '\r\n' if '\r\n' in seg else '\n'
    rows = []
    for name, keys in menu_strings(m)[1].items():
        x = re.search(r'(\["%s"\]\s*=\s*\{)([^{}]*)(\})' % name, seg)
        if not x: raise SystemExit('%s: no list %s' % (m['tree_id'], name))
        ind = seg[seg.rfind('\n', 0, x.start()) + 1:x.start()]
        eol = ('\r\n' if '\r\n' in x.group(2) else '\n') if '\n' in x.group(2) else nl         # the list's own line end: the file mixes both (newmis entries \n)
        body = eol + ''.join('%s\t"%s",%s' % (ind, k, eol) for k in (keys or [''])) + ind
        rows.append((name, ' | '.join(re.findall(r'"([^"]*)"', x.group(2))), ' | '.join(keys)))
        seg = seg[:x.start(2)] + body + seg[x.end(2):]
    def lst(k):
        x = re.search(r'\["%s"\]\s*=\s*\{([^{}]*)\}' % k, seg); return x, re.findall(r'-?\d+', x.group(1))
    ids, nums, chg = lst('allunitsid')[1], lst('allunitsnum')[1], lst('changeables')[1]
    want = {str(r['class_id']): r for r in m['unit_select']['rows']}
    new, missing = [], [c for c in want if c not in ids]
    for c, n in zip(ids, nums):
        if c in want: new.append((c, str(want[c]['count'])))
        elif planes(int(c)): new.append((c, n))                              # plane stock of a carrier: not a row of unit_select
        elif missing: k = missing.pop(0); new.append((k, str(want[k]['count'])))     # a class of the old fleet that is gone: its place goes to a new one
    new += [(c, str(want[c]['count'])) for c in missing]
    inn = {c for c, _ in new}
    nchg = [c for c in chg if c in inn and (c not in want or want[c]['kind'] == 'changeable')]
    nchg += [c for c, _ in new if c in want and want[c]['kind'] == 'changeable' and c not in nchg]
    for k, v in (('allunitsid', [c for c, _ in new]), ('allunitsnum', [n for _, n in new]), ('changeables', nchg)):
        x, old = lst(k)
        if old != v: rows.append((k, ','.join(old), ','.join(v)))
        seg = seg[:x.start(1)] + ','.join('"%s"' % i for i in v) + seg[x.end(1):]
    return head + seg + tail, rows


def plane_class():
    import mklib as M
    cl = M.Classes()
    return lambda i: (cl.get(i) or {}).get('kind') == 'plane'


# ---------------------------------------------------------------- apply / revert
def ov_file(stage, rel):
    return C.find(os.path.join(stage, 'overlay'), rel) or os.path.join(stage, 'overlay', C.game_rel(rel))


def read_tsv(stage):
    p = os.path.join(stage, 'files.tsv'); return p, open(p, encoding='utf-8').read().rstrip('\n').split('\n')


def apply(stage, only=None):
    ms = released(only)
    if os.path.exists(os.path.join(stage, INPUT)): raise SystemExit('missionkit: the stage has this layer already (--revert first)')
    C._CASE.clear()
    lan = C.loc()['lan']
    done, changes, rows = {}, [], {c: {} for c in CODES}
    p_mt = C.source(MT, stage)[0]; mt = C.rd(p_mt)
    p_en = C.source(C.EN_LAN, stage)[0]; recs = lan.read_lan(p_en); have = {i: n for n, (i, _) in enumerate(recs)}
    pl = plane_class() if ms else None
    for jp, m in ms:
        tmp = tempfile.mkdtemp(prefix='mk_stage_')
        lua, rec = C.mk_script.paths(m)
        if os.path.exists(rec) and os.path.exists(lua) and C.rd(lua).replace('\r', '') != C.mk_script.recipe_text(m, stage):
            raise SystemExit('missionkit: %s is edited but not packed (mk.py script pack %s)' % (lua, jp))
        try:
            b = C.build(m, jp, tmp, stage)
            for rel, kind in b['files'].items():
                if kind == 'copy' or rel.startswith(('lockit/', 'fonts/')): continue
                done[rel] = C.rd_bytes(os.path.join(tmp, 'overlay', rel))
            changes += [(m['tree_id'],) + tuple(c) for c in b['changes'] if c[0] not in ('text', 'lua_text')]
        finally: shutil.rmtree(tmp, ignore_errors=True)
        mt, r = edit_tree(mt, m, pl); changes += [(m['tree_id'], 'missiontree', n, x, y) for n, x, y in r]
        for k, v in records(m).items():
            if k in have: recs[have[k]] = (k, v['en'])
            else: have[k] = len(recs); recs.append((k, v['en']))
            changes.append((m['tree_id'], 'text', k, '', v['en']))
            for c in CODES:
                if v.get(c): rows[c][k] = v[c]
    if ms: done[MT] = mt.encode('latin-1'); done[C.EN_LAN] = lan.lan_bytes(recs); done[MESSAGES] = message_map(released()).encode('latin-1')
    ft, lines = read_tsv(stage); at = {l.split('\t')[0].lower(): i for i, l in enumerate(lines)}
    os.makedirs(os.path.join(stage, INPUT))
    for rel, data in sorted(done.items()):
        q = ov_file(stage, rel); r = os.path.relpath(q, os.path.join(stage, 'overlay')).replace('\\', '/')
        if os.path.exists(q): C.wr(os.path.join(stage, INPUT, r), C.rd_bytes(q))
        g = C.find(C.GAME, rel); bf = os.path.join(stage, 'before', r)
        new = r.lower() in at and lines[at[r.lower()]].split('\t')[2] == 'False'       # a file an earlier layer made: before/ has none, also when the game folder holds an installed copy (24.12, revert left it behind)
        if g and not new and not os.path.exists(bf): C.wr(bf, C.rd_bytes(g))
        C.wr(q, data)
        if r.lower() in at:
            c = lines[at[r.lower()]].split('\t'); c[1] += '+' + LAYER; lines[at[r.lower()]] = '\t'.join(c)
        else: lines.append('%s\t%s\t%s' % (r, LAYER, bool(g)))
    open(ft, 'w', encoding='utf-8', newline='\n').write('\n'.join(lines) + '\n')
    for c in CODES: lan.write_tsv(os.path.join(stage, ROWS, c + '.tsv'), ['id', 'text'], [{'id': k, 'text': t} for k, t in rows[c].items()])
    with open(os.path.join(stage, CHANGES), 'w', encoding='utf-8', newline='\n') as f:
        f.write('mission\twhat\tname\tbefore\tafter\n')
        for c in changes: f.write('\t'.join(re.sub(r'[\t\r\n]', ' ', str(x)) for x in c) + '\n')
    C._CASE.clear()
    print('layer missionkit: %d mission(s) %s, %d files, %d changes (%s)' % (len(ms), ' '.join(m['tree_id'] for _, m in ms), len(done), len(changes), CHANGES))


def layer_files(stage):
    return [l.split('\t') for l in read_tsv(stage)[1][1:] if LAYER in l.split('\t')[1].split('+')]


def revert(stage):
    ft, lines = read_tsv(stage); keep = [lines[0]]
    for l in lines[1:]:
        f = l.split('\t'); parts = f[1].split('+')
        if LAYER not in parts: keep.append(l); continue
        i = os.path.join(stage, INPUT, f[0])
        if os.path.exists(i): shutil.copy2(i, os.path.join(stage, 'overlay', f[0]))
        else: os.remove(os.path.join(stage, 'overlay', f[0]))
        parts.remove(LAYER)
        if parts: keep.append('\t'.join([f[0], '+'.join(parts)] + f[2:]))
        elif os.path.exists(os.path.join(stage, 'before', f[0])): os.remove(os.path.join(stage, 'before', f[0]))
    open(ft, 'w', encoding='utf-8', newline='\n').write('\n'.join(keep) + '\n')
    for d in (INPUT, ROWS): shutil.rmtree(os.path.join(stage, d), ignore_errors=True)
    if os.path.exists(os.path.join(stage, CHANGES)): os.remove(os.path.join(stage, CHANGES))
    C._CASE.clear(); print('layer missionkit reverted')


@contextlib.contextmanager
def earlier(stage):
    """the overlay as the layers before this one left it (only this layer's files are swapped, and put back at the end)"""
    keep = {}
    if os.path.isdir(os.path.join(stage, INPUT)):
        for f in layer_files(stage):
            q, i = os.path.join(stage, 'overlay', f[0]), os.path.join(stage, INPUT, f[0])
            st = os.stat(q); keep[q] = (C.rd_bytes(q), st.st_atime_ns, st.st_mtime_ns)
            if os.path.exists(i): shutil.copy2(i, q)
            else: os.remove(q)
    try: yield
    finally:
        for q, (d, at, mt) in keep.items(): C.wr(q, d); os.utime(q, ns=(at, mt))


# ---------------------------------------------------------------- checks
def load(stage, m, jp):
    C._CASE.clear()
    lan = C.loc()['lan']
    inp = os.path.join(stage, INPUT)
    scn_i = C.find(inp, m['source']['scn']) or C.source(m['source']['scn'], None)[0]
    src = C.rd(scn_i)
    _, changes, intended, added, removed = C.compile_scene(m, src)
    lsrc = C.mk_script.text(m, inp_stage(stage))
    o = dict(m=m, ov=os.path.join(stage, 'overlay'), src=stage, scene=C.rd(ov_file(stage, m['source']['scn'])), src_scene=src, lua=C.rd(ov_file(stage, m['source']['lua'])),
             lua_src=lsrc, intended=intended, added=added, removed=removed, changes=changes)
    o['want_lua'] = C.compile_lua(m, C.rd(os.path.join(HERE, m['mk']['runtime'])), lsrc, C.json_name(jp)) if m['mk'].get('runtime') else lsrc
    o['en'] = dict(lan.read_lan(ov_file(stage, C.EN_LAN)))
    o['rows'] = {c: {r['id']: r['text'] for r in lan.read_tsv(os.path.join(stage, ROWS, c + '.tsv'))} for c in CODES}
    o['mt'] = C.rd(C.find(os.path.join(stage, 'unitsel_input'), MT) or ov_file(stage, MT))        # unitsel runs after this layer: its input is this layer's output
    q = ov_file(stage, MESSAGES); o['messages'] = C.rd(q) if os.path.exists(q) else ''
    o['mt_in'] = C.rd(os.path.join(inp, MT)); o['tsv'] = read_tsv(stage)[1]; o['stage'] = stage
    o['langs'] = {}
    for c, lf, _ in C.langs():
        p = C.find(os.path.join(stage, 'overlay'), 'lockit/%s.lan' % lf)
        if p: o['langs'][c] = {i for i, _ in lan.read_lan(p)}
    return o


def inp_stage(stage):
    """a stage-like folder whose overlay is this layer's input (mk_script reads the script the recipe was made from)"""
    d = os.path.join(stage, INPUT)
    return _Alias(d) if os.path.isdir(d) else stage


class _Alias(str):
    """os.path.join(alias, 'overlay') must give the input folder itself: mk_compile.source() asks for <src>/overlay/<rel>"""


_source = C.source
def source(rel, src):
    if isinstance(src, _Alias):
        p = C.find(str(src), rel)
        return (p, 'src') if p else _source(rel, None)
    return _source(rel, src)
C.source = source


def s_checks(o, all_ms, pl):
    bad, m = [], o['m']
    if o['lua'] != o['want_lua']: bad.append('S1 the staged script is not what the JSON + recipe compile to')
    want = o['mt_in']
    for _, x in all_ms: want, _ = edit_tree(want, x, pl)
    if want != o['mt']: bad.append('S1 missiontree.lua differs from its input + the edits of this layer')
    a, z = entry_span(o['mt'], m['tree_id']); seg = o['mt'][a:z]
    ids, num = [re.findall(r'\d+', re.search(r'\["%s"\]\s*=\s*\{([^}]*)\}' % k, seg).group(1)) for k in ('allunitsid', 'allunitsnum')]
    if len(ids) != len(num): bad.append('S1 allunitsid %d, allunitsnum %d entries' % (len(ids), len(num)))
    fleet = {str(r['class_id']): str(r['count']) for r in m['unit_select']['rows']}
    got = {c: n for c, n in zip(ids, num) if not (pl(int(c)) and c not in fleet)}
    if got != fleet: bad.append('S1 unit rows %s, the fleet is %s' % (sorted(set(got.items()) ^ set(fleet.items()))[:4], 'different'))
    number = C.subtitle_number(m)
    if number and 'LoadMessageMap("mkdlg", %d)' % number not in o['lua']: bad.append('S6 the script does not load its subtitles: LoadMessageMap("mkdlg", %d)' % number)
    if number and o['messages'] != message_map(released()): bad.append('S6 %s is not what the JSON files give' % MESSAGES)
    keys = set(re.findall(r'"((?:FE|%s)\.[\w.]+)"' % C.GROUP, seg)) | set(re.findall(r'"(%s\.\w+)"' % C.GROUP, o['lua']))
    for k in sorted(keys):
        if not o['en'].get(k): bad.append('S1 key %s has no English record' % k)
    for k, v in records(m).items():
        if o['en'].get(k) != v['en']: bad.append('S2 English %s differs from the JSON' % k)
        for c in CODES:
            if not o['rows'][c].get(k): bad.append('S2 %s: no translation row for %s' % (c, k))
            elif c in o['langs'] and o['loc_done'] and k not in o['langs'][c]: bad.append('S2 %s: the language file has no record %s' % (c, k))
    rows = {l.split('\t')[0].lower(): l.split('\t') for l in o['tsv'][1:]}
    for rel in (m['source']['scn'], m['source']['lua'], MT, C.EN_LAN):
        r = rows.get(rel.lower())
        if not r or LAYER not in r[1].split('+'): bad.append('S3 files.tsv: %s not listed for %s' % (rel, LAYER))
        elif r[2] == 'True' and not C.find(os.path.join(o['stage'], 'before'), r[0]): bad.append('S3 before/%s missing' % r[0])
    return bad


def clashes(ms):
    """S5: what two released missions may not share: the menu entry, the scene, the script, the log id, the text keys"""
    bad = []
    for i, (_, a) in enumerate(ms):
        for _, b in ms[i + 1:]:
            who = 'S5 %s and %s' % (a['id'], b['id'])
            for k in ('id', 'tree_id'):
                if a[k].lower() == b[k].lower(): bad.append('%s: same %s %s' % (who, k, a[k]))
            for k in ('scn', 'lua', 'nav'):
                if a['source'][k].lower() == b['source'][k].lower(): bad.append('%s: same %s %s' % (who, k, a['source'][k]))
            for k in ('key_prefix', 'log_id'):
                if a['mk'].get(k) and a['mk'].get(k) == b['mk'].get(k): bad.append('%s: same mk.%s %s' % (who, k, a['mk'][k]))
            for k in sorted(set(records(a)) & set(records(b)))[:3]: bad.append('%s: both write the text %s' % (who, k))
    return bad


def run_checks(stage, plant=False, only=None):
    ms = released(only); rc = 0
    if not ms: print('layer missionkit: no released mission'); return 0
    c = clashes(ms)
    for b in c: print('FAIL', b)
    print('layer missionkit S5 %d missions side by side: %s' % (len(ms), 'FAIL' if c else 'PASS')); rc |= bool(c)
    if plant:
        m = json.loads(json.dumps(ms[0][1])); m.update(id=m['id'] + '_b', tree_id=m['tree_id'] + 'B')          # another menu entry, the same script and scene
        b = clashes(ms + [('', m)]); print('  plant %-20s %s' % ('same_script_twice', ('caught: ' + b[0][:110]) if b else 'MISSED')); rc |= not b
    pl = plane_class()
    import mk_mock
    for jp, m in ms:
        o = load(stage, m, jp)
        o['loc_done'] = any('loc' in l.split('\t')[1].split('+') for l in o['tsv'][1:] if '\t' in l)
        world = C.world_of(o['scene'])
        chk = {'C1': lambda x: C.c1_lua({'mission': x['lua']})[0].get('mission') and ['C1 ' + C.c1_lua({'mission': x['lua']})[0]['mission']] or [], 'C2': C.c2_entities, 'C3': C.c3_mk if m['mk'].get('runtime') else (lambda x: []),
               'C5': C.c5_scene, 'C6': lambda x: C.c6_place(x, world), 'C7': C.c7_unitsel, 'S': lambda x: s_checks(x, ms, pl)}
        bad = [b for f in chk.values() for b in f(o)]
        n = 0
        if mk_mock.lua_vm() and m['mk'].get('runtime'):
            for sc in ('win', 'loss'):
                if sc in ((m['mk'].get('mock') or {}).get('skip') or []): continue
                sc = (mk_mock.mock_of(m).get('plants') or {}).get(sc, sc); b = mk_mock.judge(m, mk_mock.run(m, stage, sc), sc, 1); bad += ['S4 mock %s: %s' % (sc, x) for x in b]; n += 1
        for b in bad[:20]: print('FAIL', b)
        print('layer missionkit %s: C1-C3 C5-C7 S1-S3%s, %d mock runs: %s' % (m['tree_id'], '' if world is not None else ' (land test NOT RUN)', n, 'FAIL' if bad else 'PASS'))
        rc |= bool(bad)
        if plant and not bad:
            P = {'phantom_row': ('S', lambda x: x.__setitem__('mt', re.sub(r'(\["id"\]\s*=\s*"%s".*?\["allunitsid"\]\s*=\s*\{)' % m['tree_id'], r'\1"977",', x['mt'], count=1, flags=re.S))),
                 'other_mission_edited': ('S', lambda x: x.__setitem__('mt', x['mt'].replace('["allunitsnum"] = {"1"', '["allunitsnum"] = {"2"', 1))),
                 'no_english': ('S', lambda x: x.__setitem__('en', {k: v for k, v in x['en'].items() if not k.startswith('FE.mtree_%s_obj_p1' % m['tree_id'].lower())})),
                 'no_vietnamese_row': ('S', lambda x: x.__setitem__('rows', dict(x['rows'], vi={}))),
                 'not_listed': ('S', lambda x: x.__setitem__('tsv', [l.replace('+' + LAYER, '') for l in x['tsv']])),
                 'script_edited': ('S', lambda x: x.__setitem__('lua', x['lua'] + '\n-- edited by hand\n')),
                 'other_message_map': ('S', lambda x: x.__setitem__('lua', re.sub(r'LoadMessageMap\("mkdlg", \d+\)', 'LoadMessageMap("mkdlg", 99)', x['lua']))),
                 'message_map_of_another': ('S', lambda x: x.__setitem__('lua', re.sub(r'(LoadMessageMap\("mkdlg", )(\d+)', lambda y: y.group(1) + str(int(y.group(2)) + 1), x['lua']))),
                 'no_message_map': ('S', lambda x: x.__setitem__('lua', re.sub(r'\tLoadMessageMap\("mkdlg"[^\n]*\n', '', x['lua']))),
                 'lua_syntax': ('C1', lambda x: x.__setitem__('lua', x['lua'] + '\nfunction luaBroken( end\n')),
                 'unit_moved': ('C5', lambda x: x.__setitem__('scene', C.plant_stray(x)))}
            miss = []
            for name, (c, f) in P.items():
                x = dict(o); f(x); b = chk[c](x)
                print('  plant %-20s %s' % (name, ('caught: ' + b[0][:110]) if b else 'MISSED'))
                if not b: miss.append(name)
            print('layer missionkit plants: %d of %d caught' % (len(P) - len(miss), len(P))); rc |= bool(miss)
    return rc


def main(argv):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--stage', required=True); ap.add_argument('--check', action='store_true'); ap.add_argument('--plant', action='store_true')
    ap.add_argument('--revert', action='store_true'); ap.add_argument('--only', help='this mission only, released or not')
    a = ap.parse_args(argv); st = os.path.abspath(a.stage)
    if a.revert: revert(st); return 0
    if not a.check: apply(st, a.only)
    return run_checks(st, a.plant, a.only)


if __name__ == '__main__': sys.exit(main(sys.argv[1:]))
