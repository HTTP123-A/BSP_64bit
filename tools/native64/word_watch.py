"""word_watch.py - the log of a test build with the word watch (src/x64/clean/own/shared/word_watch.h), with the names of the functions.
   python -B tools/native64/word_watch.py boot.map FLIGHT1/word_watch.log FLIGHT2/word_watch.log ... > list.tsv
One line for each function that touched a word that moved into a 64-bit owner: kind, type, word, read or write, function, how often, how often the old place was behind, in which flight
(the folder of the log, or its name). The kinds, the worst first:
FAULT = it read the old place while the owner held another value. The game went on with a wrong value here.
same  = it read the old place, and the two were equal each time they were compared: a word written to both places on purpose, or one that did not change in this flight. Look at it.
write = the old place is still written: a missed writer, or the second half of such a double write.
known = explained in tools/native64/word_watch_known.tsv (TYPE OFFSET FUNCTION REASON); a FAULT is never explained away.
"seen" says which types the flights had at all. Exit 1 = there are FAULT lines.
player.py --word-watch builds the program (flags() below); it is never packed for a player."""
import bisect, collections, glob, os, re, struct, sys
ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..')).replace('\\', '/')
RUNTIME = 'src/x64/watch/word_watch.cpp'
STAGED = 'watch/word_watch.cpp'                                         # the run time as player.py compiles it, from its staged tree
KNOWN = ROOT + '/tools/native64/word_watch_known.tsv'

def flags(source):
    """the switches that a watch build adds for one source file (cl)"""
    s = source.replace('\\', '/').lower()
    if not s.endswith('.cpp'): return []
    # (the marks the library puts around vectors and strings belong to the compiler's own run time, which is not linked)
    # (the string instructions of the processor are no loads for the compiler: they become functions of the run time)
    strings = ['/D__%s=word_watch_%s' % (n + k, n + k) for n in ('movs', 'stos') for k in 'bwdq']
    runtime = s == STAGED or s.endswith('/' + STAGED)                     # checked, its checks would call themselves until the stack is gone (W106watch, 21/12)
    # (winnt.h and intrin.h say #pragma intrinsic(__stosw) and so on: after the renaming that names our functions, which are no intrinsics (C4163, 21/12 ww_fix).
    #  The warning is the wanted outcome, a call into the run time, so it is quieted for every unit, whatever it includes and in which order: word_watch_check.py plant 'headers')
    return ['/DBSP_WORD_WATCH', '/D_DISABLE_VECTOR_ANNOTATION', '/D_DISABLE_STRING_ANNOTATION'] + ([] if runtime else ['/fsanitize=kernel-address', '/wd4163'] + strings)

LIBRARY = 'kasan.lib'                                                     # the name that every checked object asks the linker for: our run time alone lies in it (/LIBPATH: its folder)

def link_flags(folder): return ['/LIBPATH:' + folder, '/NODEFAULTLIB:ntoskrnl.lib']    # the checks are made for drivers: their objects ask for the kernel's library, too

ROOM = 0x30000000                                                          # above this the program would take too much of the memory below 4 GB that the game's objects need
def fits(exe):
    """player.py calls this after the link: the checks make the program about three times as large. The game's memory begins behind it by itself (src/x64/runtime/mem.cpp asks Windows what is free)"""
    b = open(exe, 'rb').read(4096); pe = struct.unpack_from('<I', b, 60)[0]; end = struct.unpack_from('<Q', b, pe + 48)[0] + struct.unpack_from('<I', b, pe + 80)[0]
    print('word watch: the program ends at %X, most %X' % (end, ROOM))
    if end > ROOM: sys.exit('word watch: the program is too large')

def symbols(path):
    out = []
    for l in open(path, encoding='utf-8', errors='replace'):
        m = re.match(r'\s*[0-9a-fA-F]{4}:[0-9a-fA-F]{8}\s+(\S+)\s+([0-9a-fA-F]{16})\s+f', l)
        if m: out.append((int(m[2], 16), m[1]))
    return sorted(out)
def plain(symbol):
    """?step@ships@game@@YAX... -> game::ships::step"""
    if symbol[:1] != '?' or symbol[:2] == '??' or '@@' not in symbol: return symbol
    parts = [x for x in symbol[1:].split('@@')[0].split('@') if x]
    return '::'.join('' if x.startswith('?A') else x for x in reversed(parts)).replace('::::', '::').strip(':')
def words():
    """{type: [(offset, bytes, member of the owner)]} from the type tables"""
    out = {}
    for f in glob.glob(ROOT + '/tools/native64/types/*.tsv'):
        p = [l.rstrip('\n').split('\t') for l in open(f, encoding='utf-8')]
        out[next(x[1] for x in p if x[0] == 'type')] = [(int(x[1], 16), int(x[2], 16), x[4]) for x in p if x[0] == 'field' and x[4] != '-']
    return out
def read(log, map_file):
    """-> {type: objects made}, [(read|write, type, offset, bytes, function, count, times behind the owner)]"""
    table = symbols(map_file); starts = [a for a, _ in table]; made = {}; hits = {}; count = {}
    for l in open(log, encoding='utf-8', errors='replace'):
        p = l.split()
        if p[:1] == ['made'] and len(p) == 3: made[p[1]] = int(p[2])
        elif p[:1] == ['count'] and len(p) == 5: count[p[1], p[2]] = int(p[3]), int(p[4])
        elif p[:1] in (['read'], ['write']) and len(p) == 6:
            at = int(p[5], 16); i = bisect.bisect_right(starts, at) - 1
            hits[p[0], p[5]] = (p[0], p[1], p[2], int(p[3]), '%s+%X' % (plain(table[i][1]), at - table[i][0]) if i >= 0 else '?')
    return made, [h + count.get(k, (1, 0)) for k, h in hits.items()]
def explained():
    if not os.path.exists(KNOWN): return set()
    return {tuple(l.rstrip('\n').split('\t')[:3]) for l in open(KNOWN, encoding='utf-8') if l.strip() and l[0] != '#'}
def main(a):
    if len(a) < 2: print(__doc__); return 2
    table, known, total, behind, types = words(), explained(), collections.defaultdict(collections.Counter), collections.Counter(), collections.Counter()
    for log in a[1:]:
        flight = os.path.basename(os.path.dirname(os.path.abspath(log))) if os.path.basename(log).lower() == 'word_watch.log' else os.path.splitext(os.path.basename(log))[0]
        made, hits = read(log, a[0])
        for t, n in made.items(): types[t] += n
        for how, t, offset, size, function, n, old in hits: k = how, t, offset, function.split('+')[0]; total[k][flight] += n; behind[k] += old
    print('kind\ttype\tword\thow\tfunction\tcount\tbehind\tflights')
    faults = equal = 0
    kind_of = lambda k: 'write' if k[0] != 'read' else 'FAULT' if behind[k] else 'known' if k[1:] in known else 'same'
    for (how, t, offset, function), flights in sorted(total.items(), key=lambda x: (('FAULT', 'same', 'write', 'known').index(kind_of(x[0])), x[0][1], int(x[0][2], 16))):
        kind = kind_of((how, t, offset, function)); faults += kind == 'FAULT'; equal += kind == 'same'
        name = next((n for o, b, n in table.get(t, []) if o <= int(offset, 16) < o + b), 'several words' if t in table else '?')
        print('\t'.join([kind, t, '+%s %s' % (offset, name), how, function, str(sum(flights.values())), str(behind[how, t, offset, function]), ', '.join('%s %d' % x for x in sorted(flights.items()))]))
    print('seen in these flights: ' + ', '.join('%s %d' % x for x in sorted(types.items())))
    print('NOT seen, so not proven: ' + (', '.join(sorted(set(table) - set(types))) or 'none'))
    print('word_watch: %d functions read an old word that was behind its owner, %d read one that was always equal, %d functions write one' % (faults, equal, sum(k[0] == 'write' for k in total)))
    return 1 if faults else 0
if __name__ == '__main__': sys.exit(main(sys.argv[1:]))
