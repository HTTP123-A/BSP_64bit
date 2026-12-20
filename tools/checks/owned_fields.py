# owned_fields.py - check (20.12, B10.99 stopped when the sea was drawn): a word that moved out of an exe-layout shell into its 64-bit owner has no user left in the exe's code
# outside the rows of its type table. The machine code is read (tools/native64/fieldscan.py), so a forgotten user is found whatever the C++ calls it.
#   python -B tools/checks/owned_fields.py [--selftest]      exit 1 = a user that is neither a row nor explained. player.py runs --selftest.
# tools/native64/owned_users.tsv: "code TYPE FROM TO" = where code of the class lies (every type with a shell needs one); "other TYPE OFFSET VA REASON" = a hit there that is no user.
import glob, os, sys
R = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..')).replace('\\', '/')
sys.path.insert(0, R + '/tools/native64'); import fieldscan
EXE = next((p for p in (os.environ.get('BSP_GAME_EXE'), R + '/assets/ref/bsp_hybrid.exe', 'C:/BSP/BSP_Source/assets/ref/bsp_hybrid.exe') if p and os.path.isfile(p)), None)
def lines(p): return [l.rstrip('\r\n').split('\t') for l in open(p, encoding='utf-8') if l.strip() and l[0] != '#']
def tables(): return {os.path.basename(p)[:-4]: lines(p) for p in sorted(glob.glob(R + '/tools/native64/types/*.tsv'))}
def check(types, notes):
    bad = []; used = set(); n = 0
    for name, t in types.items():
        shell = [r for r in t if r[0] == 'shell']
        if not shell: continue
        code = [(int(r[2], 16), int(r[3], 16)) for r in notes if r[0] == 'code' and r[1] == name]
        if not code: bad.append('%s: no "code" line in owned_users.tsv' % name); continue
        words = {o for r in t if r[0] == 'field' and not r[5].startswith('ignore') for o in range(int(r[1], 16), int(r[1], 16) + int(r[2], 16), 4)}
        rows = {int(r[1], 16) for r in t if r[0] == 'row'}; other = {(int(r[2], 16), int(r[3], 16)): r[4] for r in notes if r[0] == 'other' and r[1] == name}
        for off, va, rw, reg, fn in hits(tuple(sorted(words)), int(shell[0][2], 16)):
            if not any(a <= va < b for a, b in code): continue
            n += 1
            if va in rows: continue
            if other.get((off, va), '').strip(): used.add((name, off, va)); continue
            bad.append('%s: +%X is in the owner, but %08X %s still uses it in the shell (%s, %s)' % (name, off, va, fn, rw, reg))
        bad += ['%s: owned_users.tsv explains +%X %08X, which is no hit' % (name, o, v) for o, v in other if (name, o, v) not in used]
    return bad, n
memo = {}
def hits(words, size):
    if (words, size) not in memo: memo[words, size] = fieldscan.users(EXE, R + '/tools/lifter/names/bsp_names.tsv', size, set(words))
    return memo[words, size]
if not EXE: sys.exit('owned_fields: no exe (BSP_GAME_EXE or assets/ref/bsp_hybrid.exe)')
T, N = tables(), lines(R + '/tools/native64/owned_users.tsv'); bad, n = check(T, N)
print('\n'.join(bad)); print('owned_fields: %d hits in the code of %d types, %d wrong' % (n, sum(any(r[0] == 'shell' for r in t) for t in T.values()), len(bad)))
if '--selftest' in sys.argv and not bad:
    plants = {'the drawing row forgotten': ({**T, 'OceanLife': [r for r in T['OceanLife'] if r[:2] != ['row', 'B9F0A0']]}, N, '00B9F0A0'), 'no code line': (T, [r for r in N if r[0] != 'code'], 'no "code" line'), 'an explanation too many': (T, N + [['other', 'OceanLife', '498', 'B98000', 'planted']], 'which is no hit')}
    for k, (t, m, want) in plants.items():
        b, _ = check(t, m)
        if not any(want in x for x in b): bad.append('plant not caught: ' + k); print(bad[-1])
    if not bad: print('owned_fields selftest: ok (%d plants caught)' % len(plants))
sys.exit(1 if bad else 0)
