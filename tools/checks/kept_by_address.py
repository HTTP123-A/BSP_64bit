"""Every table of ours that is keyed by the address of a game object says in the .tsv what empties it. The heap gives the place of a dead unit, class or
flag to another one, in the next mission often of the same kind: a table that nobody empties hands on what it knew of the dead one (review5 25.12:
armour, shells chosen, a held missile, the wind of a flag). Reset words are looked for in the code, the others are read by hand.
  forgetClasses / forgetUnits   the file has the function and own/mission/mission_end.h calls it
  worldsEnded                   the file compares mission_end::worldsEnded
  read: <why>                   it ends in another way, or an old entry does no harm"""
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
OWN = ROOT / 'src/x64/clean/own'
NOTES = Path(__file__).with_suffix('.tsv')
KEY = r'(?:const\s+void\s*\*|(?:std::)?u(?:32|64|int32_t|int64_t|intptr_t)|(?:const\s+)?[A-Za-z_][\w:]*\s*\*)'
TABLE = re.compile(r'std::(?:unordered_)?(?:map|set)<\s*' + KEY + r'\s*[,>]')
NAME = re.compile(r'>\s*&?\s*(\w+)\s*(?:\[\w*\])?\s*(?:;|=|\{|\()')
WORD = re.compile(r'forgetClasses|forgetUnits|worldsEnded')


def tables(sources):
    found = []
    for name, text in sources.items():
        if 'generated' in name or name.startswith('lane'):
            continue
        for line in text.split('\n'):
            code = line.split('//')[0]
            if not (hit := TABLE.search(code)):
                continue
            called = NAME.search(code, hit.start())
            if not called:
                called = re.search(r'auto\s*&\s*(\w+)\s*=\s*\*new\s+', code[:hit.start()])
            found.append((name, called[1] if called else code.strip()))
    return found


def check(sources, notes):
    bad, said = [], {}
    for line in notes.splitlines():
        if line and line[0] != '#':
            part = line.split('\t')
            if len(part) != 3 or not (part[2].startswith('read: ') or WORD.fullmatch(part[2])):
                bad.append('not a line of the form file, table, what empties it: ' + line)
            else:
                said[part[0], part[1]] = part[2]
    have = tables(sources)
    ends = sources.get('mission/mission_end.h', '')
    for key in sorted(set(have)):
        rule = said.get(key)
        text = '\n'.join(line.split('//')[0] for line in sources[key[0]].split('\n'))
        if rule is None:
            bad.append('%s: %s is keyed by an address and nothing says what empties it at the end of a mission (own/mission/mission_end.h)' % key)
        elif WORD.fullmatch(rule) and rule not in text:
            bad.append('%s: %s should be emptied by %s, which is not in the file' % (*key, rule))
        elif rule.startswith('forget'):
            spaces = '|'.join(map(re.escape, re.findall(r'(?m)^(?:inline )?namespace ([\w:]+)', text)))
            if '"own/%s"' % key[0] not in ends or not re.search(r'(?m)^\s*::(?:%s)::%s\(\);' % (spaces, rule), ends):
                bad.append('%s: %s: mission_end.h does not call its %s' % (*key, rule))
    bad += ['%s: %s is no table any more, its line can go' % key for key in sorted(set(said) - set(have))]
    return bad, len(set(have))


if __name__ == '__main__':
    files = {p.relative_to(OWN).as_posix(): p.read_text(encoding='utf8', errors='replace') for kind in ('*.h', '*.cpp') for p in sorted(OWN.rglob(kind))}
    lines = NOTES.read_text(encoding='utf8')
    faults, count = check(files, lines)
    print('\n'.join(faults + ['kept_by_address: %d tables, %d faults' % (count, len(faults))]))
    if '--selftest' in sys.argv and not faults:
        flags, last, shells = 'fx/flags.cpp', 'mission/mission_end.h', 'weapons/shell_kinds.h'
        plants = {
            'a new table': {flags: files[flags] + '\nstatic std::unordered_map<u32, int> plantedTable;\n'},
            'the reset is gone': {flags: files[flags].replace('worldsEnded', 'worlds')},
            'the call is gone': {last: files[last].replace('::shell_kinds::forgetUnits();', '')},
            'only a remark calls it': {last: files[last].replace('::shell_kinds::forgetUnits();', '// ::shell_kinds::forgetUnits()')},
            'the table is gone': {shells: files[shells].replace(' chosen;', ' other;')}}
        for name, change in plants.items():
            if not any(files[f] != t for f, t in change.items()) or not check({**files, **change}, lines)[0]:
                faults.append('plant not caught: ' + name)
                print(faults[-1])
        print('kept_by_address selftest: %d plants' % len(plants))
    sys.exit(bool(faults))
