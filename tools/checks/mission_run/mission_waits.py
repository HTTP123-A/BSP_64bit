r"""mission_waits.py - a mission that waits for something the player can make impossible (25.12, task waitfor).

  python -B tools/checks/mission_run/mission_waits.py OVERLAY .. GAME [--only ID,ID] [--part i/n] [--jobs N] [--log DIR] [--kinds one,..] [--multi] [--all] [--selftest]

Found by the owner in USN01: the main attack came only when a bomb hit the convoy leader; the one bomb fell on another ship, the guns stop at the floor of
SetInvincible, and the mission stood still for ever. mission_run.py did not see it: its player hits every target with the weapon the script wants.
Here every mission is first played to a win (by its plan in ends/, or by a stand-in player). Then once more for each step in which something can go wrong,
with bad luck in that step (world.lua, W.luck):
  guns   the bombs, torpedoes and rockets the player has are gone, he has his guns (a listener that wants a bomb hears nothing, a floor stays)
  spent  the player has no weapon at all: only planes or submarines, all empty, no base
  dead   every unit of the player that something waits for (marked unit, triggers, listeners) is lost
  one    one ship or squadron the script calls by name where it marks a unit, measures a way or points a camera is lost, the others live
  none   the player has no unit marked when a script asks for it (his own went down a moment ago): once for the whole mission
  blow   every ship the player hits sinks outright, from full health (a magazine, a salvo of torpedoes): once for the whole mission
  hands  the player commands planes and nothing else and all are lost, what the computer leads for him is left (one strike wave against a base, the fleet comes in the next phase)
The mission must go on or end, won or lost. W1: it stands still. W2: it is won, but a function of the script stopped with an error that does not come
without the loss: what stood behind that line (an objective, a film's end, an attack) never happened. The report says what it was waiting for. known_waits.tsv: looked at and left, each with its reason.
--all shows the known ones too. Exit 1 when there is a new one."""
import argparse, collections, concurrent.futures, fnmatch, os, re, sys, tempfile
import mission_run as X, mission_judge as J, script_slips as S

KNOWN = os.path.join(X.HERE, 'known_waits.tsv')
WAYS = [('win', 1), ('rout', 1), ('rout', 2), ('mixed', 1), ('mixed', 2)]
KINDS = {'guns': 'its bombs and torpedoes gone', 'spent': 'no weapon left', 'dead': 'the needed unit lost', 'one': 'one unit lost', 'none': 'no unit marked', 'blow': 'ships sunk in one blow', 'hands': 'all in his hands lost'}
CALLS = re.compile(r'\b(?:SetSelectedUnit|GetPosition|GetRotation|luaGetDistance|EntityTurnToEntity|PutTo|GetHpPercentage|PilotSetTarget|NavigatorAttackMove)\b|\btarget"\]\s*=')


def named(text):
    """the units a script calls by name in an order that cannot do without them, only code that is called somewhere"""
    lines = S.clean(text).split('\n'); return sorted({n for l, ok in zip(lines, S.live(lines)) if ok and CALLS.search(l) for n in re.findall(r'FindEntity\("([^"]+)"', l)})


def rows(r, k): return [x for a, _, x in r.rows if a == k]


def base(m, names=()):
    """a run that ends as won, with the arguments that made it"""
    plan = os.path.join(J.ENDS, '%s_won.lua' % m.info['id'])
    for s, n, kw in [('plan', 1, {'play': plan})] if os.path.isfile(plan) else [(s, n, {}) for s, n in WAYS]:
        r = m.run(s, 1, n, named=names, **kw)
        if 'won' in r.ends: return r, (s, 1, n), kw
    return None, None, None


def needs(r):
    """[(kind, step, what)] of a run, each once"""
    out = []
    for x in rows(r, 'NEED'): step, kind, what = x.split(' ', 2); out.append((kind, int(step), what))
    return out


def steps(r): return {int(x.split(' ', 1)[0]): x.split(' ', 1)[1] for x in rows(r, 'STEP')}


def errors(r): return [f for f in r.faults if f.startswith('error') and '/ends/' not in f.split(' < ')[0]]
def place(f): return re.sub(r'^error \[[^\]]*\] ', '', f).split(' < ')[0]                          # the same line reached from a think and from a delay is one fault


def judge(m, r, kind, step, what, at, before=frozenset()):
    """None, or the row of a mission that stands still (W1), or is won past an error the loss brought (W2): only when the bad luck did happen"""
    new = [f for f in errors(r) if place(f) not in before]
    if not r.finished or kind in ('dead', 'one') and not rows(r, 'LUCK') or r.ends and not ('won' in r.ends and new): return None
    lost = [x[:-8] for x in rows(r, 'LUCK') if x.endswith(' is lost')]; seen = steps(r); last = max(seen or [0])
    return {'id': m.info['id'], 'rule': 'W2' if r.ends else 'W1', 'kind': kind, 'step': step, 'at': at, 'what': what, 'lost': lost, 'end': '%d %s' % (last, seen.get(last, '')), 'waits': rows(r, 'WAIT'), 'errors': new[:2], 'run': r.name}


def known():
    out = []
    if os.path.isfile(KNOWN):
        for l in open(KNOWN, encoding='utf-8').read().splitlines()[1:]:
            if l.strip(): c = l.split('\t'); out.append((c[0], c[1], c[2], c[3]))
    return out


def reason(f, table):
    """known_waits.tsv: mission, kind, objectives of the step (* allowed), reason"""
    for who, kind, at, why in table:
        if fnmatch.fnmatchcase(f['id'], who) and kind in ('*', f['kind']) and fnmatch.fnmatchcase(f['at'], at): return why


def show(f):
    out = ['%-8s %s step %d (%s): %s [%s]' % (f['id'], f['rule'], f['step'], f['at'], KINDS[f['kind']], ', '.join(f['lost'][:5]) or f['what'])]
    if f['end'].split(' ')[0] != str(f['step']): out.append('    came as far as step ' + f['end'])
    for w in f['waits'][:6]: out.append('    waits: ' + w[:230])
    for e in f['errors']: out.append('    ' + e[:230])
    return '\n'.join(out)


def play(m, log=None, kinds=tuple(KINDS)):
    """(faults, runs, note) of one mission"""
    names = named(m.text); r, way, kw = base(m, names)
    if not r: return [], 0, 'no run that wins'
    at = steps(r); todo = []; seen = set()
    for kind, step, what in needs(r):
        key = (kind, step, kind == 'one' and what) if kind not in ('none', 'blow') else kind
        if key not in seen and kind in kinds: seen.add(key); todo.append((kind, step, what))
    out = []; before = {place(f) for f in errors(r)}; told = set(); n = 1
    for kind, step, what in todo:
        if kind == 'one' and what in told: continue                                                # won without it, or found already: a later loss shows nothing new
        x = m.run(*way, luck=(kind, step, what)[:3 if kind == 'one' else 2], **kw); f = judge(m, x, kind, step, what, at.get(step, ''), before); n += 1
        if kind == 'one' and (f or 'won' in x.ends): told.add(what)
        if not x.finished: f = {'id': m.info['id'], 'rule': 'W1', 'kind': kind, 'step': step, 'at': at.get(step, ''), 'what': 'the run did not finish: %s' % x.code, 'lost': [], 'end': '0', 'waits': [], 'errors': [], 'run': x.name}
        if f: out.append(f)
        if log: open(os.path.join(log, x.name + '.log'), 'w', encoding='utf-8').write(x.out)
    return out, n, ''


def main():
    a = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter); a.add_argument('dirs', nargs='*'); a.add_argument('--only'); a.add_argument('--part'); a.add_argument('--jobs', type=int, default=3)
    a.add_argument('--log'); a.add_argument('--kinds', default=','.join(KINDS)); a.add_argument('--multi', action='store_true'); a.add_argument('--all', action='store_true'); a.add_argument('--selftest', action='store_true'); o = a.parse_args()
    if o.selftest: import mission_selftest; return mission_selftest.waits()
    game = X.Game(o.dirs[:-1], o.dirs[-1]); infos = game.multi() if o.multi else game.missions(); infos = [i for i in infos if not i['id'].startswith('TRN')]
    if o.only: infos = [i for i in infos if i['id'] in o.only.split(',')]
    if o.part: i, n = map(int, o.part.split('/')); infos = infos[i::n]
    folder = o.log or tempfile.mkdtemp(prefix='mission_waits_'); os.makedirs(folder, exist_ok=True); X.vm(); table = known(); new = runs = left = 0
    def one(i):
        m = X.Mission(game, i, folder); return (i, *(play(m, o.log and folder, o.kinds.split(',')) if m.ok else ([], 0, 'SKIP ' + m.why)))
    with concurrent.futures.ThreadPoolExecutor(o.jobs) as pool:
        for i, found, n, note in pool.map(one, infos):
            runs += n
            if note: print('%-8s %s' % (i['id'], note), flush=True)
            for f in found:
                why = reason(f, table); left += bool(why); new += not why
                if not why or o.all: print(show(f) + ('\n    known: ' + why if why else ''), flush=True)
    print('mission_waits: %s (%d missions, %d runs, %d new, %d known)' % ('FAIL' if new else 'PASS', len(infos), runs, new, left)); return 1 if new else 0


if __name__ == '__main__': sys.exit(main())
