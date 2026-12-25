"""make.py - own/lua64/dead_units.inc from what the exe's script functions do with a unit that is gone.
  python -B src/x64/clean/tests/dead_units/make.py           writes own/lua64/dead_units.inc
  python -B src/x64/clean/tests/dead_units/make.py --check   exit 1 when the file is not what the two tables here say
scan.tsv   = every script function of the game and every argument that takes a unit (or a unit or a place), run in the exe's code with such a unit:
             DEAD=1 ./t bindings (tests/writer/script_bindings_test.cpp; Linux, needs the oracle). ALONE = the made-up objects do not carry the living call to
             its end, but the call without the unit read just above address 0.
flown.tsv  = the arguments the scan could not decide, each called once in the game with a unit that was really sunk (USN04, A40, 24.12), and the judgement."""
import os, re, sys
D = os.path.dirname(os.path.abspath(__file__)); INC = os.path.normpath(D + '/../../own/lua64/dead_units.inc')
IN_ROW = {'8CDD60', '8CE510', '8CD440', '8C1B10'}                               # objectives and DisplayUnitHP: a list, or a call that means something without the unit; asked in the function itself

def rows(path, width):
    for l in open(path, encoding='utf-8'):
        if l.startswith('#') or not l.strip(): continue
        p = l.rstrip('\n').split('\t'); assert len(p) == width, (path, l); yield p

def answer(name, living):
    kinds = {a.split(' ; ', 2)[0] + ':' + kind(a) for a in living}
    if kinds == {'2:bool'}: return 'no'
    if name in LISTS: return 'list'
    if kinds == {'2:num'} and name.startswith('Get') or name in NUMBERS: return 'zero'
    return 'nothing'
def kind(a):
    p = a.split(' ; ')
    if len(p) < 3: return ''
    return 'bool' if p[2].startswith('boolean') else 'num' if re.match(r'-?[\d.]+(e[+-]?\d+)?$', p[2]) else 'other'
LISTS = {'GetPayloads', 'FillPathPoints', 'GetFormationPositions', 'GetSquadronPlanes', 'GetGuns'}      # our own versions answer an empty table, too
NUMBERS = {'GetRelativeSpeed', 'UnitGetFireStance', 'GetControlFactor', 'GetRepairLevel'}               # numbers whose living answer the scan did not see, or saw as infinite

def make():
    table = {}
    for a, name, argument, kinds, verdict, living in rows(D + '/scan.tsv', 6):
        if verdict in ('FAULT', 'ALONE') and a not in IN_ROW:
            row = table.setdefault(a, [0, 'nothing', name]); row[0] |= 1 << int(argument) - 1
            if int(argument) == 1: row[1] = answer(name, living.split(' | ') if living else [])
    for a, name, argument, game, verdict, why in rows(D + '/flown.tsv', 6):
        bit = 1 << int(argument) - 1
        if verdict == 'needs': row = table.setdefault(a, [0, 'zero' if name in NUMBERS else 'nothing', name]); row[0] |= bit
        elif verdict == 'does without' and a in table:
            table[a][0] &= ~bit
            if not table[a][0]: del table[a]
        else: assert verdict in ('does without', 'in the function', 'not decided'), verdict
    return '// made by tests/dead_units/make.py: {function, arguments (bit 0 = the first), what the script gets, name}\n' + ''.join(
        '{0x%s, 0x%X, GoneAnswer::%s, "%s"},\n' % (a, bits, what, name) for a, (bits, what, name) in sorted(table.items()))

def main(a):
    text = make()
    if a == ['--check']:
        same = os.path.exists(INC) and open(INC, encoding='utf-8').read() == text
        print('dead_units.inc: %d functions, %s' % (text.count('\n') - 1, 'as the tables say' if same else 'NOT what tests/dead_units/*.tsv say: run make.py')); return 0 if same else 1
    if a: print(__doc__); return 2
    open(INC, 'w', encoding='utf-8', newline='\n').write(text); print(INC, text.count('\n') - 1, 'functions'); return 0
if __name__ == '__main__': sys.exit(main(sys.argv[1:]))
