# report.py - one page of plain text, and the switch file committed on the branch auto/NAME
import os, re, shutil
from common import TREE, git, read, write


def text(t, end):
    g, L = t.get, []
    add = L.append
    add('AUTOMATIC TRAIN %s: %s' % (t.name, end))
    add('branch auto/%s, boot.exe %s' % (t.name, (g('exe') or '-')[:12]))
    add('IN: ' + ', '.join('%s %s' % (b, c) for b, c, _ in g('taken', [])))
    add('32-bit source read by port.py: %s' % g('source', '-'))
    for b, why in g('left_out', {}).items():
        add('LEFT OUT: %s - %s' % (b, why))
    for n, why in (g('modules_out') or {}).items():
        add('MODULE LEFT OUT, its functions run translated: %s - %s' % (n, why))
    if g('unknown_branches'):
        add('NOT IN branches.tsv: ' + ', '.join(g('unknown_branches')))
    for n in g('merge_notes', [])[:8]:
        add('  merge: ' + n)
    if g('compile'):
        add('BUILD: %d s, %s; link %s s' % (g('compile')['seconds'], g('compile')['stats'], g('link_seconds', '-')))
    c, s = g('checks'), g('switches')
    if c:
        add('CHECKS: %d rows; stack bytes %s; %d functions wrong and off; %d in doubt (off only when never proven); %d argument lines to look at; %d addresses in two subjects; %d rows not registered; results left in eax %s' % (c['rows'], c['stack'], len(c['wrong']), len(c['doubt']), len(c['arguments_new']), sum(n for _, n in c['twice']), len(c['not_registered']), '%d named, %d with a real read' % tuple(c['eax']) if c['eax'] else 'not checked'))
        add('  two subjects at the same address: ' + (', '.join('%s %d' % tuple(x) for x in c['twice'][:8]) or 'none'))
    if s:
        add('NEWLY ON: ' + (', '.join(s['new_on']) or 'nothing'))
        yes = [m for m in s['undeclared'] if s['word'][m][0]]
        add('PROPOSED, still off: the writer says tested, but has not declared them in clean/own/<subject>/switches.tsv: ' + (', '.join(yes) or 'none'))
        add('OFF, not declared and no clear word about a test: ' + (', '.join(m for m in s['undeclared'] if m not in yes) or 'none'))
        for m in s['undeclared']:
            add('  %s: %s' % (m, s['word'][m][1]))
        for key, why in s['off']:
            add('  off: %s - %s' % (key, why))
        for f in s['faults'][:10]:
            add('  switch files: ' + f)
    for key, why in g('off', {}).items():
        add('SWITCHED OFF BY THE GATE: %s - %s' % (key, why))
    for key, r in g('runs', {}).items():
        add('%s %s%s: %s' % ('PASS' if r['ok'] else 'FAIL', key, '' if r['starts'] == 1 else ' at start %d' % r['starts'], r['why'] or '%(mean).1f ms a frame, worst 10 s %(worst).1f ms, %(entities)d units' % r['result']))
    for m, v in g('frame_times', {}).items():
        add('FRAME TIME %s: %s ms, installed build %s' % (m, v[0], ' / '.join('%.1f' % x for x in v[1:]) or 'not measured'))
    if g('compare') is not None:
        for m, v in g('compare').items():
            add('BEHAVIOUR %s: %s' % (m, '; '.join(v) or 'nothing unusual'))
        add('  (units, hit points, shots, positions, losses; the score itself is not in the log and is not compared)')
    if g('storm'):
        add('THREAD STORM: ' + g('storm'))
    for name, r in g('window_tests', {}).items():
        add('%s: %s' % (name, r))
    add('PACKAGE: %s' % (g('package') or 'none'))
    return '\n'.join(L) + '\n'


def tables(t):
    """functions.tsv: ADDRESS switch state reason; frames.tsv: mission, seconds, frame time now, installed build"""
    import switches as S
    rows = [r.split('\t') for r in read(t.path('rows.tsv')).split('\n') if r.count('\t') == 3]
    if not rows or not t.get('switches'):
        return
    sw, gate = S.parse(read(t.path('switches.ini'))), t.get('off', {})
    why = dict(t.get('switches')['off'])
    out = ['address\tswitch\tstate\treason']
    for va, m, name, _ in rows:
        stop = gate.get(va) or gate.get(m)
        on = not stop and S.is_on(sw, m, va)
        out.append('\t'.join((va, m, 'on' if on else 'off', '' if on else 'gate: ' + stop if stop else 'switches or check: ' + why[va] if va in why else 'switches: ' + why[m] if m in why else 'not declared' if m in t.get('switches')['undeclared'] else 'off in the base file')))
    for n, reason in (t.get('modules_out') or {}).items():
        out.append('-\t%s\tnot linked\t%s' % (n, reason.replace('\n', ' ')))
    write(t.path('functions.tsv'), '\n'.join(out) + '\n')
    write(t.path('frames.tsv'), 'mission\tseconds\tnow ms\tinstalled build ms\n' + ''.join('%s\t%s\t%s\t%s\n' % (*k.split('/'), r['result'].get('mean', ''), ' / '.join(str(x) for x in (t.get('frame_times') or {}).get(k.split('/')[0], [''])[1:])) for k, r in (t.get('runs') or {}).items()))


def finish(t, end):
    tables(t)
    write(t.path('REPORT.txt'), text(t, end))
    t.say(end, '- report:', t.path('REPORT.txt'))


def commit(t):
    n = re.search(r'\d+', t.name)
    name = 'boot/train%s_replace.ini' % n[0] if n else 'boot/auto_%s_replace.ini' % t.name
    if t.get('committed') or git('rev-parse', '--abbrev-ref', 'HEAD') != 'auto/' + t.name:
        return
    shutil.copy2(t.path('final.ini'), os.path.join(TREE, name))
    git('add', '-f', name)
    git('commit', '--allow-empty', '-m', 'Automatic train %s: switch file after the gate\n\nCo-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>' % t.name)
    t.set(committed=git('rev-parse', 'HEAD'))
