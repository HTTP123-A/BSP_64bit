# switches.py - step 3b: the switch file of the train.
#   base    = the switch file of the last proven build in the tree (boot/trainN_replace.ini, highest N; or the one named in state "base_switches"): what is on there stays on, what is off stays off
#   writers = clean/own/<subject>/switches.tsv:  SWITCH or ADDRESS <tab> on|off <tab> reason [<tab> whole]     "on" = tested, may run; "off" = keep off; whole = only right as one piece (never cut up)
#   new     = a switch nobody has said anything about stays OFF and is named in the report
#   checks  = functions that a static check found wrong are OFF
import glob, os, re
from common import ROOT, TREE, Stop, read, write

WHOLE = {'shared_memory', 'lua64', 'crt_memory', 'physics', 'ocean_field', 'ocean_heights', 'ocean_life'}     # known before switches.tsv existed
TOGETHER = [{'ocean_field', 'ocean_heights', 'ocean_life'}]
ADDRESS = re.compile(r'^[0-9A-F]{8}$')


def parse(text):
    """{key: '0' or '1'} of a replace.ini; the last line of a key counts, like in the program"""
    out = {}
    for line in text.split('\n'):
        m = re.match(r'\s*([^=;\s]+)\s*=\s*(-?\d+)', line)
        if m and line[:1] != ';':
            out[m[1]] = m[2]
    return out


def base_file():
    files = [(int(m[1]), f) for f in glob.glob(TREE + '/boot/train*_replace.ini') for m in [re.search(r'train(\d+)_replace\.ini$', f.replace('\\', '/'))] if m]
    if not files:
        raise Stop('no boot/trainN_replace.ini in the merged tree')
    return max(files)[1]


def declared():
    """{key: (on, reason, whole, file)} of all writers; off wins"""
    out, faults = {}, []
    for f in sorted(glob.glob(TREE + '/clean/own/*/switches.tsv')) + [ROOT + '/autotrain/hold.tsv']:
        short = '/'.join(f.replace('\\', '/').split('/')[-4:])
        for n, line in enumerate(read(f).split('\n'), 1):
            if not line.strip() or line[0] in '#;':
                continue
            c = [x.strip() for x in line.split('\t')]
            if len(c) < 2 or c[1].lower() not in ('on', 'off'):
                faults.append('%s line %d is not SWITCH<tab>on|off<tab>reason' % (short, n))
                continue
            key = c[0].upper().removeprefix('0X').zfill(8) if re.fullmatch(r'(0[xX])?[0-9A-Fa-f]{6,8}', c[0]) else c[0]
            on = c[1].lower() == 'on'
            if key not in out or not on:
                out[key] = (on, c[2] if len(c) > 2 else '', len(c) > 3 and c[3] == 'whole', short)
    return out, faults


def held():
    """{key: reason} of hold.tsv alone: read again when the gate starts, for what arrived after the checks"""
    rows = [l.split('\t') for l in read(ROOT + '/autotrain/hold.tsv').split('\n') if l.strip() and l[0] not in '#;']
    return {(r[0].upper().removeprefix('0X').zfill(8) if re.fullmatch(r'(0[xX])?[0-9A-Fa-f]{6,8}', r[0].strip()) else r[0].strip()): (r[2] if len(r) > 2 else 'kept off by order') for r in rows if len(r) > 1 and r[1].strip().lower() == 'off'}


def with_partners(keys):
    """parts that share their data go off together"""
    out = set(keys)
    for g in TOGETHER:
        if out & g:
            out |= g
    return out


def whole():
    return WHOLE | {k for k, v in declared()[0].items() if v[2]}


def is_on(switches, module, va):
    for key in (va, module, 'all'):
        if key in switches:
            return switches[key] != '0'
    return False


def make(rows, wrong, path, base=None, installed=None):
    """rows = [(address, switch, name)] of everything registered; wrong = {address: reason} of the static checks.
    installed = switch file of the installed build. Writes the file; returns what the report needs"""
    base = base or base_file()
    sw = parse(read(base))
    sw['all'] = '0'
    say, faults = declared()
    modules = {m for _, m, _ in rows}
    known = {va for va, _, _ in rows}
    off, new_on, undeclared = [], [], []
    for key, (on, reason, _, _) in say.items():
        if key not in modules and key not in known:
            faults.append('switch %s of %s has no function' % (key, say[key][3]))
        if not on:
            sw[key] = '0'
            off.append((key, reason or 'writer keeps it off'))
        else:                                                                # the writer knows more than the older file
            sw[key] = '1'
    for m in sorted(modules):
        if m not in sw:
            sw[m] = '0'
            undeclared.append(m)
    for va, reason in wrong.items():
        sw[va] = '0'
        off.append((va, reason))
    for group in TOGETHER:
        if any(sw.get(g) == '0' for g in group):
            for g in group & set(sw):
                sw[g] = '0'
    faults += ['line %s of %s has no function' % (k, os.path.basename(base)) for k in sorted(sw) if sw[k] == '1' and k not in modules and k not in known and k != 'all']
    before = parse(read(installed)) if installed else {}
    new_on = sorted(m for m in modules if sw[m] != '0' and not is_on(before, m, ''))
    text = ['; switch file of the automatic train. 0 = the translated function runs, no new build needed. The strongest line wins: ADDRESS, then part, then all.', '; base: ' + os.path.basename(base), 'all=0']
    text += ['%s=%s' % (k, v) for k, v in sorted(sw.items()) if k != 'all' and not ADDRESS.match(k)]
    text += ['; single functions'] + ['%s=%s%s' % (k, v, ' ; ' + dict(off)[k] if k in dict(off) else '') for k, v in sorted(sw.items()) if ADDRESS.match(k)]
    write(path, '\n'.join(text) + '\n')
    return dict(base=os.path.basename(base), off=off, undeclared=undeclared, new_on=new_on, faults=faults, whole=sorted(whole()))

