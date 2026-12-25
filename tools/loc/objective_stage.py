"""objective_stage.py - stage data layer "objrows": the pages that show objectives get room for a text of more than one line (25.12).

  python -B tools/loc/objective_stage.py --src STAGE --out STAGE --in-place     a step of build_release.py, after mislogic, before loc
  python -B tools/loc/objective_stage.py --src STAGE --out NEW                  only the changed files, NEW/overlay
  python -B tools/loc/objective_stage.py --out STAGE --check [--plant]          only the checks of the files; the texts: text_checks.py K14
  python -B tools/loc/objective_stage.py --selftest                             no stage: the step on files made from the edits, all plants (check pool)
STAGE = the folder with overlay/ (and files.tsv, if the build keeps one). BSP_GAME = the clean game under it, as newmis and brief.

What it changes (the code is in src/x64/clean/own/menu/objective_pages.h and src/game/ui/gui/menu_parts/command_bar.h):
  interface/fe_scoring.lua    primary_Text of obj_template_Group breaks (Multiline) before the word "Completed"; the rows below follow in the code
  interface/fe_briefing.lua   the list of objectives: 375 px wide (was 300), begins 44 px higher (just below the frame of the title), and the
                              distance between two rows no longer hangs on how often the maker's text "adfasshdl..." breaks
  interface/fe_helpline.lua   + objective_helpline_Text: help line of the list of objectives, 400 px wide, below the last row (was 230 px, and a
                              hint of three or four lines grew upwards over the rows)
The pause menu needs no change of its file: gui_pause_objectives.lua says how wide the two lists are, the code breaks the rows there.
A file that is not as expected stops the step. A second run changes nothing.
Checks: R1 every edit is in, exactly once   R2 nothing else in the file changed (undoing the edits gives the input)   R3 files.tsv lists the layer
"""
import argparse, os, sys

GAME = os.environ.get('BSP_GAME') or r'C:\BSP\BSP_Source\out\game'
LAYER = 'objrows'
MARK = '-- objrows'
HELPLINE = '''    GuiScreen["objective_helpline_Text"] = { -- objrows: command_bar.h shows it instead of content_helpline_Text on the list of objectives
\t    ["Pos"] = { 0.088541, 0.685417, -500.000000 },
\t    ["Size"] = { 0.416667, 0.131250 },
\t    ["Color"] = { 0.772549, 0.690196, 0.525490, 1.000000 },
\t    ["geOrder"] = 11,
\t    ["Font"] = "Arial15",
\t    ["DefaultText"] = "",
\t    ["Align"] = "Left",
\t    ["VerticalAlign"] = "Bottom",
\t    ["WideScreenAlign"] = "Left",
\t    ["DefaultShadow"] = 0,
\t    ["ShaderName"] = "GuiFontBilinear.mshd",
\t}
'''
MAKERS = 'adfasshdlifhhfiluahsdifuhalsidhflaishdfliahslidfhlaisdhfliahsdilfhalisdhfliashdlfiuahsldfiuhasoiufdhlashdflauhflsuhflashflhf'
# file -> [(where it begins: the first occurrence after this text, old, new)]; new = old + a mark, or tells itself apart
EDITS = {
    'interface/fe_scoring.lua': [
        ('["obj_template_Group"] = {|["primary_Text"] = {', '["Multiline"] = false,', '["Multiline"] = true, -- objrows'),
    ],
    'interface/fe_briefing.lua': [
        ('GuiScreen["New_Group"] = {', '["Pos"] = { 0.284375+0.020833, 0.522223, -33.000000 },', '["Pos"] = { 0.284375+0.020833, 0.522223-0.061111, -33.000000 }, -- objrows'),
        ('["dest_2_Text"] = {', '["Pos"] = { 0.033333, 0.136111, -33.000000 },', '["Pos"] = { 0.033333, 0.081805, -33.000000 }, -- objrows: one line + 6.9 px below dest_Text'),
        ('["dest_2_Text"] = {', '["Size"] = { 0.312500, 0.083333 },', '["Size"] = { 0.390625, 0.083333 }, -- objrows'),
        ('["dest_Text"] = {', '["Size"] = { 0.312500, 0.083333 },', '["Size"] = { 0.390625, 0.083333 }, -- objrows'),
        ('["dest_Text"] = {', '["DefaultText"] = "%s",' % MAKERS, '["DefaultText"] = "1", -- objrows: one line, its height is taken off the distance between the rows'),
        ('["num_2_Text"] = {', '["Pos"] = { 0.017708, 0.136111, -33.000000 },', '["Pos"] = { 0.017708, 0.081805, -33.000000 }, -- objrows'),
    ],
    'interface/fe_helpline.lua': [
        ('GuiScreen["content_helpline2_Text"] = {', None, HELPLINE),            # None: added at the end
    ],
}


def rd(p): return open(p, 'rb').read().decode('latin-1')


def wr(p, t):
    """never through a link: the clean game is linked into some work folders"""
    os.makedirs(os.path.dirname(p), exist_ok=True)
    with open(p + '.new', 'wb') as f:
        f.write(t.encode('latin-1'))
    os.replace(p + '.new', p)


def stop(m): sys.exit('objective_stage: ' + m)


def place(text, after, rel):
    at = 0
    for part in after.split('|'):
        k = text.find(part, at)
        if k < 0:
            stop('%s: %s not found, the file is not the one this step knows' % (rel, part))
        at = k + len(part)
    return at


def block_end(text, at):
    """the } that closes the block whose { stands before at"""
    depth = 1
    for i in range(at, len(text)):
        depth += (text[i] == '{') - (text[i] == '}')
        if not depth:
            return i
    return len(text)


def apply(rel, text, back=False):
    """the file with the edits in (back: out again); an edit that is there already is left alone"""
    nl = '\r\n' if '\r\n' in text else '\n'
    for after, old, new in EDITS[rel]:
        new = new.replace('\n', nl)
        at = place(text, after, rel)
        if old is None:
            has = text.count(new)
            if has > 1 or not has and 'objective_helpline_Text' in text:
                stop('%s: another objective_helpline_Text is there' % rel)
            if back:
                text = text.replace(new, '', 1)
            elif not has:
                gap = '' if text.endswith(('\n', '\r')) else nl
                text += gap + new
            continue
        end = block_end(text, at)
        a, b = text.find(old, at, end), text.find(new, at, end)
        if (a < 0) == (b < 0):
            stop('%s: in %s neither %r nor the edit' % (rel, after, old[:70]))
        src, to = (new, old) if back else (old, new)
        k = b if back else a
        if k >= 0:
            text = text[:k] + to + text[k + len(src):]
    return text


def find(root, rel):
    """the file of a stage or a game folder, whatever the case of its name (Linux)"""
    p = root
    for part in rel.split('/'):
        got = [f for f in (os.listdir(p) if os.path.isdir(p) else []) if f.lower() == part.lower()]
        if not got:
            return None
        p = os.path.join(p, got[0])
    return p


def source(stage, rel):
    p = find(os.path.join(stage, 'overlay'), rel) or find(GAME, rel)
    if not p:
        stop('%s: neither in %s nor in %s (BSP_GAME)' % (rel, stage, GAME))
    return p


def list_files(stage, rels):
    """files.tsv of the stage: path <tab> layers <tab> note"""
    p = os.path.join(stage, 'files.tsv')
    if not os.path.exists(p):
        return
    lines = open(p, encoding='utf-8').read().rstrip('\n').split('\n')
    rows = {l.split('\t')[0].replace('\\', '/').lower(): l for l in lines[1:] if l}
    for rel in rels:
        cells = rows.get(rel.lower(), '%s\t\tobjectives of more than one line' % rel).split('\t')
        layers = [x for x in cells[1].split('+') if x]
        if LAYER not in layers:
            cells[1] = '+'.join(layers + [LAYER])
        rows[rel.lower()] = '\t'.join(cells)
    with open(p, 'w', encoding='utf-8', newline='\n') as f:
        f.write('\n'.join([lines[0]] + sorted(rows.values(), key=str.lower)) + '\n')


def make(src, out, in_place):
    if not in_place and os.path.isdir(os.path.join(out, 'overlay')) and os.path.realpath(src) == os.path.realpath(out):
        stop('--src and --out are the same folder: say --in-place')
    new = {rel: apply(rel, rd(source(src, rel))) for rel in EDITS}                  # all or nothing
    n = 0
    for rel, text in new.items():
        p = find(os.path.join(out, 'overlay'), rel) or os.path.join(out, 'overlay', *rel.split('/'))
        if not os.path.exists(p) or rd(p) != text:
            wr(p, text)
            n += 1
    list_files(out, EDITS)
    print('objrows: %d files, %d written -> %s' % (len(new), n, os.path.join(out, 'overlay', 'interface')))


def load(stage):
    files = {rel: rd(p) for rel in EDITS for p in [find(os.path.join(stage, 'overlay'), rel)] if p}
    t = os.path.join(stage, 'files.tsv')
    return {'files': files, 'game': {rel: rd(find(GAME, rel)) for rel in EDITS if find(GAME, rel)}, 'tsv': open(t, encoding='utf-8').read() if os.path.exists(t) else None}


def checks(o):
    bad = []
    for rel, edits in EDITS.items():
        text = o['files'].get(rel)
        if text is None:
            bad.append('R1 %s is not in the overlay' % rel)
            continue
        nl = '\r\n' if '\r\n' in text else '\n'
        for _, _, new in edits:
            if new.replace('\n', nl) not in text:
                bad.append('R1 %s: %s is missing' % (rel, new.strip().split('\n')[0][:90]))
        if sum(new.count(MARK) for _, _, new in edits) != text.count(MARK):
            bad.append('R1 %s: %d marks, not %d' % (rel, text.count(MARK), sum(new.count(MARK) for _, _, new in edits)))
        if not bad and rel in o['game'] and apply(rel, text, back=True).rstrip() != o['game'][rel].rstrip():
            bad.append('R2 %s: without the edits it is not the file of the game (another layer writes it: name that layer here)' % rel)
        if o['tsv'] is not None and not any(l.split('\t')[0].replace('\\', '/').lower() == rel.lower() and LAYER in l.split('\t')[1].split('+') for l in o['tsv'].split('\n')[1:] if '\t' in l):
            bad.append('R3 files.tsv does not list %s for %s' % (LAYER, rel))
    return bad


def run_checks(stage, plant):
    o = load(stage)
    bad = checks(o)
    for b in bad:
        print('FAIL', b)
    if bad:
        return 1
    print('checks: objrows R1 edits, R2 nothing else, R3 files.tsv: PASS')
    if not plant:
        return 0
    s, b, h = EDITS
    def with_(rel, f): return dict(o, files=dict(o['files'], **{rel: f(o['files'][rel])}))
    plants = {'edit_lost': with_(s, lambda t: apply(s, t, back=True)), 'file_lost': dict(o, files={k: v for k, v in o['files'].items() if k != h}),
              'other_line': with_(b, lambda t: t.replace('"Arial16"', '"Arial18"', 1)), 'twice': with_(h, lambda t: t + HELPLINE)}
    if o['tsv'] is not None:
        plants['not_listed'] = dict(o, tsv=o['tsv'].replace(LAYER, 'x'))
    missed = [n for n, p in plants.items() if not checks(p)]
    for n in plants:
        print('  plant %-12s %s' % (n, 'NOT CAUGHT' if n in missed else 'caught'))
    unknown = o['files'][s].replace('["Multiline"] = true, -- objrows', '["Multiline"] = maybe,')    # a file the step does not know stops it
    try:
        apply(s, unknown)
        missed.append('unknown_file')
    except SystemExit:
        pass
    print('  plant %-12s %s' % ('unknown_file', 'NOT CAUGHT' if 'unknown_file' in missed else 'caught'))
    return 1 if missed else 0


def sample(rel):
    """an interface file with nothing but the lines that the edits look for"""
    out, last = ['GuiScreen = {}'], None
    for after, old, _ in EDITS[rel]:
        if after != last:
            out += ['}' * out[-1].count('{')] if last else []
            out.append('\n'.join(after.split('|')))
            last = after
        out.append('  %s' % (old or '["Font"] = "Arial15",'))
    return '\n'.join(out) + '\n["Font"] = "Arial16",\n}\n'


def selftest():
    """the step on a small stage of its own: applied, applied again, checked, planted"""
    global GAME
    import tempfile
    with tempfile.TemporaryDirectory() as d:
        GAME, stage = os.path.join(d, 'game'), os.path.join(d, 'stage')
        for rel in EDITS:
            wr(os.path.join(GAME, *rel.split('/')), sample(rel))
        os.makedirs(os.path.join(stage, 'overlay'))
        with open(os.path.join(stage, 'files.tsv'), 'w', encoding='utf-8') as f:
            f.write('path\tlayers\tnote\ninterface/fe_briefing.lua\tbrief\tx\n')
        make(stage, stage, True)
        once = {rel: rd(os.path.join(stage, 'overlay', *rel.split('/'))) for rel in EDITS}
        make(stage, stage, True)
        if any(rd(os.path.join(stage, 'overlay', *rel.split('/'))) != t for rel, t in once.items()):
            print('FAIL a second run changes a file')
            return 1
        return run_checks(stage, True)


def main():
    if '--selftest' in sys.argv:
        return selftest()
    ap = argparse.ArgumentParser()
    ap.add_argument('--src')
    ap.add_argument('--out', required=True)
    ap.add_argument('--in-place', action='store_true')
    ap.add_argument('--check', action='store_true')
    ap.add_argument('--plant', action='store_true')
    a = ap.parse_args()
    if not a.check:
        make(a.src or a.out, a.out, a.in_place)
    return run_checks(a.out, a.plant)


if __name__ == '__main__':
    sys.exit(main())
