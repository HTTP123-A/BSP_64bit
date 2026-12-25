"""Height of the drawn flight deck where the arresting wires lie, of every carrier class, from the ship's own model ([carrier] wires_visual, own/planes/arrest.h).

  python -B tools/mod/arrest/deck_heights.py write           write src/x64/clean/own/planes/arrest_decks.h
  python -B tools/mod/arrest/deck_heights.py check [--plant] the header against the models: every wire of every class is drawn on the deck (exit 1 = a fault)

Why: planes roll on a flat plane at the height of the model's "runwaycenter" point (air_traffic.cpp isOverRunway), and the drawn deck is up to 0.5 m
higher (Soryu: wires under the planks) or 2 m lower (Akagi 50: wires in the air). Only the picture uses these heights; the catch stays on the plane.
Classes, models, height maps: tools/mod/fire_team/stations.py (same caches, BSP_FT_CACHE, BSP_FT_ROOTS).
Row: the VehicleClass id, then the deck over the runwaycenter point in cm every STEP m along the ship from FROM (runwaycenter = 0); NONE = no deck.
"""
import os, re, sys
sys.dont_write_bytecode = True
HERE = os.path.dirname(os.path.abspath(__file__)); REPO = os.path.dirname(os.path.dirname(os.path.dirname(HERE)))
sys.path.insert(0, os.path.join(HERE, '..', 'fire_team'))
import numpy as np
import stations as S
OUT = os.path.join(REPO, 'src', 'x64', 'clean', 'own', 'planes', 'arrest_decks.h')
CORE = os.path.join(REPO, 'src', 'x64', 'clean', 'own', 'planes', 'arrest_core.h')
FROM, STEP, COUNT, NONE = -148, 2, 72, -32768
FAR_M = 3.0          # a surface this far from the runwaycenter height is not the flight deck (sea, hangar, island)
UNDER_M, OVER_M = 0.12, 0.20   # check: a wire is drawn at most this much too low (its 0.15 m over the deck still shows it) / too high (a coaming beside it)


def runways():
    "{class id: (length, width)} of the class table, as the game reads them"
    text = open(S.root_file('tables', 'autoload/vehicleclasses.lua'), encoding='latin-1').read()
    num = lambda v: float(re.search(r'-?[\d.]+', str(v))[0]) if v is not None else 0.0
    return {i: (num(c.get('RunwayLength')), num(c.get('RunwayWidth'))) for i, c in S.lua_tables.read_tables(text, 'VehicleClass').items() if c.get('RunwayLength') is not None}


def deck_at(s, c, z, half):
    "the deck over the runwaycenter point across a wire at z (nan: none): nine tenths of the wire's length lie on or over it"
    h = np.concatenate([S.at(s, c[0] + np.arange(-half, half + 0.1, 0.25), c[2] + z + dz, 'H') for dz in (-0.25, 0.0, 0.25)]) - c[1]
    h = h[np.isfinite(h) & (np.abs(h) < FAR_M)]
    if len(h) < 0.5 * 3 * (8 * half): return np.nan
    n, e = np.histogram(h, np.arange(-FAR_M, FAR_M + 0.1, 0.1)); k = int(np.argmax(np.convolve(n, np.ones(3), 'same')))      # the level most of it has
    h = h[np.abs(h - (e[k] + 0.05)) < 0.4]
    return float(np.percentile(h, 90))


def layout(length, width):
    "arrest_core.h layoutFor: wires + barrier (z from the runway's middle), half span"
    k = lambda x, lo, hi: min(max(x, lo), hi)
    n = 4 if length < 180 else 5
    z = [-0.5 * length + k(0.09 * length, 14, 30) + k(0.035 * length, 6, 10) * i for i in range(n)]
    return z + [z[-1] + max(15.0, 0.08 * length)], k(0.45 * width, 4, 14)


def carriers():
    R = runways()
    for i, name, model, kind, _ in S.class_rows():
        if kind != 'cv' or i not in R: continue
        s = S.load_ship(model); rc = [a for a in s['aux'] if a[0] == 'runwaycenter'] if s else []
        if rc: yield i, name, s, np.asarray(rc[0][2], float).ravel(), R[i]


def lookup(row, z):
    "arrest_core.h deckAt"
    f = (z - FROM) / STEP; k = min(max(int(np.floor(f)), 0), COUNT - 2); t = min(max(f - k, 0.0), 1.0); a, b = row[k], row[k + 1]
    if a == NONE or b == NONE: return (a if t < 0.5 else b) / 100.0 if (a if t < 0.5 else b) != NONE else None
    return (a + (b - a) * t) / 100.0


def write():
    rows = []
    for i, name, s, c, (length, width) in carriers():
        half = layout(length, width)[1]
        v = [deck_at(s, c, FROM + STEP * k, half) for k in range(COUNT)]
        rows.append('    {%d, {%s}},   // %s' % (i, ', '.join('kNoDeck' if np.isnan(x) else str(int(round(x * 100))) for x in v), name.encode('ascii', 'replace').decode()))
    text = ('// arrest_decks.h - written by tools/mod/arrest/deck_heights.py from the ship models: do not edit, write it again.\n'
            '// The drawn deck over the runwaycenter point, cm, every %d m along the ship from %d m (arrest_core.h deckAt).\n#pragma once\n#include <cstdint>\n\nnamespace arrest {\n'
            'constexpr int kDeckFrom = %d, kDeckStep = %d, kDeckCount = %d;\nconstexpr int16_t kNoDeck = %d;\nstruct DeckRow { int32_t id; int16_t cm[kDeckCount]; };\n'
            'inline constexpr DeckRow kDeckRows[] = {\n%s\n};\n}  // namespace arrest\n') % (STEP, FROM, FROM, STEP, COUNT, NONE, '\n'.join(rows))
    open(OUT, 'w', encoding='utf-8', newline='\n').write(text)
    print('deck_heights: %d classes -> %s' % (len(rows), OUT))


def read():
    text = open(OUT, encoding='utf-8').read()
    return {int(i): [NONE if x.strip() == 'kNoDeck' else int(x) for x in v.split(',')] for i, v in re.findall(r'^    \{(\d+), \{([^}]*)\}\}', text, re.M)}


def faults(rows, ships, say=False):
    bad = []
    for i, name, s, c, (length, width) in ships:
        if i not in rows: bad.append('%d %s: no row' % (i, name)); continue
        zs, half = layout(length, width); shown = []
        for n, z in enumerate(zs):
            real, drawn = deck_at(s, c, z, half), lookup(rows[i], z)
            what = 'barrier' if n == len(zs) - 1 else 'wire %d' % (n + 1)
            shown.append('none' if drawn is None else '%+.2f' % drawn)
            if np.isnan(real) != (drawn is None): bad.append('%d %s: %s %s' % (i, name, what, 'is drawn where no deck is' if np.isnan(real) else 'is not drawn, the deck is there'))
            elif drawn is not None and not -UNDER_M <= drawn - real <= OVER_M: bad.append('%d %s: %s is drawn %+.2f m from the deck' % (i, name, what, drawn - real))
        if say: print('%4d %-28s runway %3.0f x %2.0f m, deck over runwaycenter at the wires and the barrier: %s' % (i, name[:28], length, width, ' '.join(shown)))
    return bad


def main():
    if sys.argv[1:2] == ['write']: write()
    elif sys.argv[1:2] != ['check']: print(__doc__); return 2
    ships = list(carriers()); rows = read()
    bad = faults(rows, ships, True)
    for b in bad: print('FAIL ' + b)
    if len(ships) < 25: print('FAIL only %d carriers read (class table or models missing)' % len(ships)); return 1
    if '--plant' in sys.argv:
        flat = {i: [0 if x != NONE else x for x in v] for i, v in rows.items()}                       # the fault itself: every wire at the runwaycenter height
        gone = {i: v for i, v in rows.items() if i != 53}
        air = {i: [0 if x == NONE else x for x in v] for i, v in rows.items()}
        for what, r, want in (('wires at the runwaycenter height', flat, '53 Soryu'), ('a class without a row', gone, 'no row'), ('wires behind the stern', air, 'where no deck is')):
            f = [b for b in faults(r, ships) if want in b]
            print('plant %-34s %s' % (what, 'caught (%d faults)' % len(f) if f else 'NOT CAUGHT'))
            if not f: bad.append(what)
    print('deck_heights: %d carriers, %s' % (len(ships), 'FAULT' if bad else 'ok'))
    return 1 if bad else 0


if __name__ == '__main__': sys.exit(main())
