# panel_width.py - every line the air group panel can show (own/menu/airgroup_panel.cpp, lines from own/planes/airgroup.cpp) measured in every
# language with the game's own fonts and text tables: a line is ONE line, drawn smaller when it is wider than the panel, and the widest one must
# still fit at the smallest scale (kLeastTextScale of planes/airgroup.h). Offline, no game.
#   python -B tools/airgroup/panel_width.py [--data GAME] [--list] [--plant]     exit 0 = every line fits
#       GAME: a game folder with fonts/ and lockit/ (default C:\BSP\BSP_Source\out\game)
#       --list: the widest line of each kind per language;  --plant: a panel / a scale / a text that breaks the rule must be caught
import os, re, sys
REPO = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, os.path.join(REPO, 'tools', 'loc')); sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import lan, layout, layout_stage, strings
GAME = layout_stage.GAME
PLANES = os.path.join(REPO, 'src', 'x64', 'clean', 'own', 'planes')
LANGUAGES = {'en': ('', 'englishauthentic'), 'vi': ('bsp_vi', 'bsp_vi'), 'ja': ('bsp_ja', 'bsp_ja'), 'th': ('bsp_th', 'bsp_th'), 'zh-TW': ('bsp_zh_tw', 'bsp_zh_tw')}
ARIAL15 = 5.0 / 6.0                                                        # the widgets' font: arial18 at this scale
KEYS = 'F5/F6/F7 preset  F8 launch all'
SLOT, REARM = '%1  %2 x%3  %4   %5', '%1  %2 x%3  %4   rearm %5'

def read(name): return open(os.path.join(PLANES, name), encoding='utf-8').read()

def lines():
    """[(kind, format, [value lists])]: the longest values of each; and what the code shows that is not in this list"""
    inc, cpp, h = read('airgroup_data.inc'), read('airgroup.cpp'), read('airgroup.h')
    planes = {int(a): (role, n) for a, role, n, ok in re.findall(r'AIRGROUP_PLANE\((\d+), (\w+), "([^"]*)", \d+, (\w+)\)', inc) if ok == 'true'}
    loads = [(int(a), t) for a, t in re.findall(r'AIRGROUP_LOADOUT\((\d+), .*?, "([^"]*)"\)', inc)] + [(c, 'guns only') for c, p in planes.items() if p[0] == 'kFighter']
    slots = [(planes[c][1], t) for c, t in loads if c in planes]
    carriers = re.findall(r'AIRGROUP_CARRIER\(\d+, "\w+", "([^"]*)"\)', inc)
    names = ['Balanced', 'Defensive CAP', 'Strike']
    out = [('slot', SLOT, [['4', p, '7', t, s] for p, t in slots for s in ('ready', 'queued', 'airborne', 'lost')]),
           ('slot rearm', REARM, [['4', p, '7', t, '12:48'] for p, t in slots]),
           ('title', '%1 - Preset %2: %3 (setup: changes free)', [[c, '2', n] for c in carriers for n in names]),
           ('title', '%1 - Preset %2: %3', [[c, '2', n] for c in carriers for n in names]),
           ('keys', KEYS, [[]]),
           ('hangar', 'Hangar %1 F / %2 B / %3 T', [['120', '120', '120']]),
           ('outside', 'Outside %1 / %2   crew %3   target %4', [['12', '12', c, t] for c in ('12:48', 'free') for t in ('ship', 'submarine', 'land', 'none')]),
           ('message', 'Preset %1 (%2) on %3', [['2', n, c] for c in carriers for n in names]),
           ('message', 'Preset %1 (%2)', [['2', n] for n in names]),
           ('message', 'Preset %1 (%2): squadrons rearm (hangar stays)', [['2', n] for n in names]),
           ('message', 'Saved as preset %1 of %2', [['2', c] for c in carriers + ['this class']]),
           ('message', 'Slot %1: rearming, ready in %2', [['4', '12:48']])]
    out += [('message', t, [['4']]) for t in ('Launch all: %1 squadrons (no target: CAP only), wrong loadout stays on deck', 'Launch all: %1 squadrons (no target: CAP only)',
                                              'Launch all: %1 squadrons, wrong loadout stays on deck', 'Launch all: %1 squadrons')]
    known = {t for _, t, _ in out}
    shown = set(re.findall(r'playerText\("([^"]*)"', cpp + h)) | set(re.findall(r'lines\[n\+\+\] = "([^"]*)"', cpp))
    wrong = ['the panel shows "%s": not measured here' % t for t in sorted(shown - known)]
    if not slots or not carriers: wrong.append('airgroup_data.inc: no planes or carriers read')
    return out, wrong

def least():
    return float(re.search(r'constexpr float kLeastTextScale = ([\d.]+)f;', read('airgroup.h')).group(1))

def measure(data, change=None):
    """{language: [(pixels, kind, text)] widest first}"""
    out, wrong = lines()
    table = lambda name: dict(lan.read_lan(os.path.join(data, 'lockit', name)))
    english = table('englishauthentic.lan0')
    got = {}
    for language, (folder, name) in LANGUAGES.items():
        font = layout.Font(os.path.join(data, 'fonts', folder, 'arial18.dat'), None, ARIAL15)
        texts = table(name + '.lan')
        look = lambda s: texts.get(strings.literal_id(s)) or english.get(strings.literal_id(s)) or s
        rows = []
        for kind, form, values in out:
            for v in values:
                t = look(form)
                if change: t = change(language, form, t)
                for i, x in enumerate(v): t = t.replace('%%%d' % (i + 1), look(x))
                rows.append((font.width(t), kind, t))
        got[language] = sorted(rows, key=lambda r: -r[0])
    return got, wrong

def check(got, wrong, room, smallest):
    bad = list(wrong)
    for language, rows in got.items():
        over = [r for r in rows if r[0] * smallest > room]
        if over: bad.append('%s: %d lines wider than the panel at %.2f, widest %.0f px (room %.0f): "%s"' % (language, len(over), smallest, over[0][0], room / smallest, over[0][2]))
    return bad

def main():
    data = sys.argv[sys.argv.index('--data') + 1] if '--data' in sys.argv else GAME
    room, smallest = layout_stage.W * 960.0, least()
    got, wrong = measure(data)
    if '--list' in sys.argv:
        for language, rows in got.items():
            for kind in dict.fromkeys(r[1] for r in rows):
                w, _, t = next(r for r in rows if r[1] == kind)
                print('%-6s %-10s %4.0f px  scale %.2f  %s' % (language, kind, w, min(1.0, room / w), t))
    bad = check(got, wrong, room, smallest)
    if bad: print('FAIL panel_width: ' + '\n  '.join(bad)); return 1
    widest = max((rows[0][0], language) for language, rows in got.items())
    print('panel_width: %d lines in %d languages, one line each; widest %.0f px (%s), panel %.0f px, scale %.2f, smallest %.2f'
          % (sum(len(r) for r in got.values()), len(got), widest[0], widest[1], room, min(1.0, room / widest[0]), smallest))
    if '--plant' in sys.argv:
        longer = lambda language, form, t: t + ' (x x x x x x x x x x x x x x x x x x x x x)' if language == 'vi' and form.startswith('Launch all: %1 squadrons (no target: CAP only),') else t
        plants = {'narrow panel': check(got, wrong, room * 0.8, smallest), 'no smaller letters': check(got, wrong, room, 1.0),
                  'a longer translation': check(*measure(data, longer), room, smallest)}
        missed = [n for n, b in plants.items() if not b]
        for n, b in plants.items(): print('plant %-20s -> %s' % (n, 'caught' if b else 'NOT CAUGHT'))
        if missed: return 1
    return 0

if __name__ == '__main__':
    sys.exit(main())
