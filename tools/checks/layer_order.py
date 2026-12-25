"""layer_order.py - the script layers of the data stage in the order that works: no layer takes away a line that a later one looks for.

  python -B tools/checks/layer_order.py [--plant] [DATA]      exit 0 ok, 1 fault, 2 plant missed

Why (t4pre 24.12): sweepdata and lua_fix repair the same line in six mission scripts (escort501, competitive14, bsm_09, jm05, jm06, usn_1_pearl).
Git joined the two branches without a word; with lua_fix first, sweepdata finds its line changed and stops the data stage.
ORDER is the order for build_release.py STEPS. Each line that a layer looks for (its EDITS) goes through every layer before it and must come out
unchanged. DATA (a folder with scripts/, optional): every layer in ORDER on the whole scripts, none may stop (this sees the sixth script, jm06: there lua_fix
looks for more of the line than sweepdata). Plants: lua_fix before sweepdata; the glued line "Carriers remaining: ".. in script_fix.tsv, which loctext
also changes (texts6 and t4pre both had it). mistext: only its script_fix.tsv, its mission_own.tsv names texts and not lines. Other layers of the stage that write no mission script line by line are not in the list."""
import os, re, sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path[:0] = [os.path.join(ROOT, 'tools', d) for d in ('scale_release_stage', 'loc')]
import escort_layer, lan, loctext_patch, lua_fix_layer, mislogic_layer, nightbal_layer, waitfor_layer
import sweep_edits
ORDER = ('nightbal', 'sweepdata', 'mistext', 'loctext', 'lua_fix', 'mislogic', 'waitfor', 'escort')
SCRIPT_FIX = {}
for _r in lan.read_tsv(os.path.join(ROOT, 'data', 'loc', 'script_fix.tsv')): SCRIPT_FIX.setdefault(_r['script'], []).append((_r['old'], _r['new']))
EDITS = {'nightbal': {r.lower(): [e[0] for e in v] for r, v in nightbal_layer.EDITS.items()},
         'sweepdata': {r.lower(): [e[1] for e in v] for r, v in sweep_edits.EDITS.items()},
         'mistext': {r.lower(): [e[0] for e in v] for r, v in SCRIPT_FIX.items()},
         'loctext': {r.lower(): [e[0] for e in v] for r, v in loctext_patch.EDITS.items()}, 'lua_fix': {}, 'mislogic': {}, 'waitfor': {}, 'escort': {r.lower(): [e[0] for e in v] for r, v in escort_layer.SCRIPTS.items()}}   # lua_fix leaves a line it does not find
PAIRS = {'nightbal': {r.lower(): [e[:2] for e in v] for r, v in nightbal_layer.EDITS.items()},
         'sweepdata': {r.lower(): [e[1:3] for e in v] for r, v in sweep_edits.EDITS.items()},
         'mistext': {r.lower(): v for r, v in SCRIPT_FIX.items()}, 'loctext': {r.lower(): [e[:2] for e in v] for r, v in loctext_patch.EDITS.items()}, 'mislogic': {}, 'waitfor': {}, 'escort': {r.lower(): v for r, v in escort_layer.SCRIPTS.items()}}


BLOCKS = {}                                                            # mislogic: {script: its blocks}; its old text is what the layers before it leave: only DATA tells whether it fits
for _b in mislogic_layer.blocks(mislogic_layer.rd(mislogic_layer.EDITS)):
    BLOCKS.setdefault(_b[1], []).append(_b)
LATER = {}                                                             # waitfor: the same kind of layer, straight after mislogic
for _b in mislogic_layer.blocks(mislogic_layer.rd(waitfor_layer.M.EDITS)): LATER.setdefault(_b[1], []).append(_b)
OWN = [(r['mission'], '"%s"' % r['old']) for r in lan.read_tsv(os.path.join(ROOT, 'data', 'loc', 'mission_own.tsv')) if not r['slot'].startswith(('brief', 'hint', 'menu'))]


def flat(t): return re.sub(r'\s+', ' ', t).strip()


def through(layer, rel, text):
    """the text after this layer, as far as whole lines of it are concerned"""
    if layer == 'lua_fix': return flat(lua_fix_layer.fix(rel, text))
    text = flat(text)
    for old, new in PAIRS[layer].get(rel, ()):
        if flat(old) in text: text = text.replace(flat(old), flat(new))
    return text


def faults(order):
    out = []
    for i, late in enumerate(order):
        for rel, lines in EDITS[late].items():
            for early in order[:i]:
                out += ['%s: %s looks for %r, %s has changed it before' % (rel, late, flat(old)[:90], early) for old in lines if flat(old) not in through(early, rel, old + '\n')]
    return out


def own_texts():
    """mistext writes the text of one mission anew (mission_own.tsv): mislogic must not look for the old one"""
    return ['%s: mislogic looks for %s of %s, mistext has changed it before' % (rel, old, ident) for rel, bs in [*BLOCKS.items(), *LATER.items()] for b in bs for ident, old in OWN if ident == b[0] and any(old in p[2] for p in b[2])]


def on_data(data, order):
    """every layer in this order on the scripts of a data folder"""
    import sweep_layer
    spell = {'nightbal': {r.lower(): r for r in nightbal_layer.EDITS}, 'sweepdata': {r.lower(): r for r in sweep_edits.EDITS}, 'mistext': {r.lower(): r for r in SCRIPT_FIX}, 'loctext': {r.lower(): r for r in loctext_patch.EDITS}, 'mislogic': {r: r for r in BLOCKS}, 'waitfor': {r: r for r in LATER}, 'escort': {r.lower(): r for r in escort_layer.SCRIPTS}}
    out, seen = [], set()
    for d, _, fs in os.walk(os.path.join(data, 'scripts')):
        for f in fs:
            at = os.path.join(d, f); rel = os.path.relpath(at, data).replace(os.sep, '/').lower()
            if not any(rel in s for s in spell.values()): continue
            text = open(at, 'rb').read().decode('latin-1'); seen.add(rel)
            for layer in order:
                try:
                    if layer == 'lua_fix': text = lua_fix_layer.fix(rel, text)
                    elif rel in spell[layer]:
                        name = spell[layer][rel]
                        if layer == 'nightbal': text = nightbal_layer.edit(name, text)
                        elif layer == 'sweepdata': text = sweep_layer.edited(name, text)[0]
                        elif layer == 'escort': text = escort_layer.edit(name, text, {})
                        elif layer in ('mislogic', 'waitfor'): text = mislogic_layer.edited(text, (BLOCKS if layer == 'mislogic' else LATER)[rel], rel)
                        else:
                            for old, new in (SCRIPT_FIX if layer == 'mistext' else loctext_patch.EDITS)[name]:
                                if old not in text: raise ValueError('no %r' % old[:80])
                                text = text.replace(old, new)
                except (ValueError, SystemExit) as e: out.append('%s: %s stops: %s' % (rel, layer, str(e)[:200])); break
    if not seen: out.append('%s: no script of the layers there' % data)
    return out


def main(a):
    data = [x for x in a if not x.startswith('--')]
    bad = faults(ORDER) + own_texts() + (on_data(data[0], ORDER) if data else [])
    for b in bad: print('LAYER ORDER ' + b)
    if '--plant' in a:
        wrong = ('nightbal', 'lua_fix', 'sweepdata', 'mistext', 'loctext', 'mislogic', 'waitfor', 'escort'); got = faults(wrong) + (on_data(data[0], wrong) if data else [])
        r = next(r for r, bs in BLOCKS.items() if bs[0][0] == 'IJN04'); BLOCKS[r].append(('IJN04', r, [('', 1, '"Reach the nav point!"', '"x"')], [], [])); own = own_texts(); BLOCKS[r].pop()
        if not own: print('layer_order: PLANT MISSED (mislogic looks for a text of mission_own.tsv)'); return 2
        print('LAYER ORDER PLANT CAUGHT (mislogic looks for a text that mistext has changed)')
        if len({g.split(':')[0] for g in got}) < (6 if data else 5): print('layer_order: PLANT MISSED (lua_fix before sweepdata): %s' % got); return 2
        print('LAYER ORDER PLANT CAUGHT (lua_fix before sweepdata: %d lines of %d scripts)' % (len(got), len({g.split(':')[0] for g in got})))
        rel, glued = 'scripts/missions/cotp-ijn/jm16.lua', '"Carriers remaining: "..'
        PAIRS['mistext'][rel] = [(glued, '"Carriers remaining: |."..')]; got = faults(ORDER); del PAIRS['mistext'][rel]
        if not any(g.startswith(rel + ': loctext') for g in got): print('layer_order: PLANT MISSED (a glued line in script_fix.tsv)'); return 2
        print('LAYER ORDER PLANT CAUGHT (a glued line in script_fix.tsv, which loctext looks for)')
    if not bad: print('LAYER ORDER OK %s: %d lines of %d scripts' % (' > '.join(ORDER), sum(len(v) for d in EDITS.values() for v in d.values()), len({r for d in EDITS.values() for r in d})))
    return 1 if bad else 0


if __name__ == '__main__': sys.exit(main(sys.argv[1:]))
