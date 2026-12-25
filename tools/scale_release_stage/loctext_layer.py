"""loctext_layer.py - stage layer loctext (24.12, branch locleft): the texts that the scripts put together around a value ("HARPOON: 45 KM - READY",
"Carriers remaining: 3") go through luaLocText(format, values), so that the C++ lookup (own/menu/localization_resolve_key.cpp) finds the format in the
table of the language and puts the values in. Two test messages of the authors ("Trash", "hello new mission") are taken out (24.12, locreview). Tool: tools/loc/loctext_patch.py of the repository (env BSP_REPO).
  apply()            copy of every script it edits -> loctext_input\\, patch in place (a script that only the game has comes into the overlay), files.tsv +loctext
  run_checks(plant)  T1 output = patch(input), every edit there; T2 files.tsv; plants: edit_undone, stale, not_listed, message_back
Goes with the C++ of locleft: without src/shared/player_text.h in the exe the player would see the raw parts.
Register (build_release.py STEPS, after the last writer of smartweapons.lua and of the mission scripts): ('loctext', 'loctext_layer'); NEW += 'loctext';
MUST_AFTER += ('loctext', 'samfx'), ('loctext', 'newmis'), ('loctext', 'unitsel'), ('loctext', 'mission'), ('loctext', 'objectives_text'),
('loc', 'loctext').
"""
import os, shutil, sys

HERE = os.path.dirname(os.path.abspath(__file__))
STAGE = os.environ.get('BSP_STAGE_OUT') or HERE
GAME = os.environ.get('BSP_GAME') or r'C:\BSP\BSP_Source\out\game'
REPO = os.environ.get('BSP_REPO') or os.path.dirname(os.path.dirname(HERE))
INPUT = os.path.join(STAGE, 'loctext_input')
LAYER = 'loctext'
if not os.path.isfile(os.path.join(REPO, 'tools', 'loc', 'loctext_patch.py')):
    sys.exit('loctext_layer: no tools/loc/loctext_patch.py in %s (branch locleft)' % REPO)
sys.path.insert(0, os.path.join(REPO, 'tools', 'loc'))
import loctext_patch as K


def apply():
    if os.path.exists(INPUT):
        sys.exit('loctext_layer: the stage has layer loctext already')
    if not os.path.isfile(os.path.join(STAGE, 'files.tsv')):
        sys.exit('loctext_layer: no files.tsv in %s' % STAGE)
    for rel in K.EDITS:
        to = os.path.join(INPUT, rel)
        os.makedirs(os.path.dirname(to), exist_ok=True)
        shutil.copy2(K.find(STAGE, GAME, rel), to)
    K.apply(STAGE, GAME)


def faults(out, src, rows):
    bad = []
    owners = {r.split('\t')[0].lower(): r.split('\t')[1].split('+') for r in rows if '\t' in r}
    for rel in K.EDITS:
        if out[rel] != K.patch(rel, src[rel]):
            bad.append('T1 %s is not loctext_patch(input): stale, or edited after this layer' % rel)
        bad += ['T1 ' + p for p in K.problems(rel, out[rel])]
        if LAYER not in owners.get(rel, []):
            bad.append('T2 files.tsv: %s not listed for %s' % (rel, LAYER))
    return bad


def run_checks(plant):
    out = {rel: K.read(K.find(STAGE, STAGE, rel)) for rel in K.EDITS}
    src = {rel: K.read(os.path.join(INPUT, rel)) for rel in K.EDITS}
    rows = open(os.path.join(STAGE, 'files.tsv'), encoding='utf-8').read().split('\n')
    bad = faults(out, src, rows)
    for b in bad:
        print('FAIL', b)
    if bad:
        return 1
    print('layer loctext checks: T1 %d edits of %d scripts (luaLocText, messages taken out), T2 files.tsv: PASS' % (sum(map(len, K.EDITS.values())), len(K.EDITS)))
    if plant:
        old, new = K.EDITS[K.SW][0]
        plants = {'edit_undone': (dict(out, **{K.SW: out[K.SW].replace(new, old)}), src, rows), 'stale': (dict(out, **{K.SW: src[K.SW]}), src, rows),
                  'not_listed': (out, src, [r for r in rows if not r.lower().startswith(K.SW)]),
                  'message_back': (dict(out, **{K.PRCP11: out[K.PRCP11].replace(K.REMOVED, K.EDITS[K.PRCP11][0][0])}), src, rows)}
        missed = [n for n, a in plants.items() if not faults(*a)]
        for n in plants:
            print('  plant %-12s %s' % (n, 'NOT CAUGHT' if n in missed else 'caught'))
        if missed:
            return 1
    return 0


if __name__ == '__main__':
    if '--check' not in sys.argv:
        apply()
    sys.exit(run_checks('--plant' in sys.argv))
