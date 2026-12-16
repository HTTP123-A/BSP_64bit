# exe_rows.py - for tools that read the rows of our C++ ({0x44C270, "module", "name", GAME_MEMBER(F)}): the key of a row is either a number or a name
# of the game's address, EXE_ROW(fn::menu::DialogCommandSetPanel_Write) (tools/build/name_generated.py writes them; the names come from src/game/exe/exe.tsv
# through clean/own/exe/addresses.h, which this reads, so it also works in a staged copy of src/x64).
#   import exe_rows; A = exe_rows.names(C)            # {'fn::menu::X': 0x44C270, ...}   C = the clean folder
#   exe_rows.KEY                                       # regex: (?:0x0*HEX u? | EXE_ROW(NAME)) with groups 'hex' / 'name'
#   exe_rows.value(m, A)                               # the address of a KEY match
#   exe_rows.key_of(a, A)                              # regex for the key of address a (number or any of its names)
import os, re
KEY = r'(?:0x0*(?P<hex>[0-9A-Fa-f]+)u?\b|EXE_ROW\(\s*(?P<name>[\w:]+)\s*\))'
_cache = {}
def names(clean):
    p = os.path.join(clean, 'own', 'exe', 'addresses.h')
    if p in _cache: return _cache[p]
    out = {}; stack = []
    for line in open(p, encoding='utf-8'):
        m = re.match(r'\s*namespace\s+([\w:]+)\s*\{', line)
        if m: stack.append(m[1]); continue
        if re.match(r'\s*\}\s*//\s*namespace', line): stack.pop(); continue
        m = re.match(r'\s*inline constexpr uint32_t (\w+) = 0x([0-9A-Fa-f]+);', line)
        if m: out['::'.join([s for s in stack if s != 'game::exe'] + [m[1]])] = int(m[2], 16)
    _cache[p] = out; return out
def value(m, A):
    return int(m.group('hex'), 16) if m.group('hex') else A[m.group('name')]
_back = {}
def key_of(a, A):
    if id(A) not in _back:
        r = {}
        for n, v in A.items(): r.setdefault(v, []).append(n)
        _back[id(A)] = r
    alts = [r'0x0*(?:%X|%x)u?\b' % (a, a)] + [r'EXE_ROW\(\s*' + re.escape(n) + r'\s*\)' for n in _back[id(A)].get(a, [])]
    return '(?:' + '|'.join(alts) + ')'
def numbers(text, A):
    """the text with every EXE_ROW(name) written back as its number (for tools that only read 0x... keys)"""
    return re.sub(r'EXE_ROW\(\s*([\w:]+)\s*\)', lambda m: '0x%X' % A[m[1]], text)
