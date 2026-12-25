"""mem_check.py - the checked-memory test build (memguard 23.12): player.py --checked, and the reader of its log.
   python -B tools/native64/mem_check.py boot.map FLIGHT1/memcheck.log [FLIGHT2/memcheck.log ...]   -> one line per bad place, with function names
The compiler (cl /fsanitize=kernel-address) puts a call in front of every load and store of the program, the translated exe (game_core) included;
src/x64/watch/mem_check.cpp answers them: an address below 64 KB (null), in guest pages that are not given out (freed), or where nothing is mapped
(wild) is written to memcheck.log beside the program and to guest64.log, then the access runs as in every other build (a fault stays a fault).
Kinds: null / freed / unmapped / wild; read or write; the code place, its caller and the caller's caller (boot+offset -> names from boot.map).
Same machinery as the word watch (word_watch.py): the same compiler switch, its own run time, its own output folders (out/pchecked, out/core_m_...).
Never packed for a player."""
import os, re, sys
ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..')).replace('\\', '/')
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import word_watch
RUNTIME = 'src/x64/watch/mem_check.cpp'
STAGED = 'watch/mem_check.cpp'                                          # the run time as player.py compiles it, from its staged tree
LIBRARY = word_watch.LIBRARY                                            # the name every checked object asks the linker for (kasan.lib): our run time alone lies in it
link_flags = word_watch.link_flags
fits = word_watch.fits                                                  # the checks make the program about three times as large: it must still end below 0x30000000


def flags(source):
    """the switches a checked build adds for one source file (cl); the run time itself is not checked (it would call itself)"""
    s = source.replace('\\', '/').lower()
    if not s.endswith('.cpp'): return []
    strings = ['/D__%s=mem_check_%s' % (n + k, n + k) for n in ('movs', 'stos') for k in 'bwdq']
    runtime = s == STAGED or s.endswith('/' + STAGED)
    return ['/DBSP_MEM_CHECK', '/D_DISABLE_VECTOR_ANNOTATION', '/D_DISABLE_STRING_ANNOTATION'] + ([] if runtime else ['/fsanitize=kernel-address', '/wd4163'] + strings)


LINE = re.compile(r'MEMCHECK (\w+) (read|write) (\d+) bytes at ([0-9A-Fa-f]+) code (\S+) caller (\S+) (\S+) guest ([0-9A-Fa-f]+)')


def name(table, starts, place):
    """boot+1234 -> function name from the map (other modules stay as they are)"""
    import bisect
    if not place.startswith('boot+'): return place
    rva = int(place[5:], 16)
    i = bisect.bisect_right(starts, rva + table[1]) - 1
    return word_watch.plain(table[0][i][1]) if i >= 0 else place


def load_map(map_file):
    syms = word_watch.symbols(map_file)
    base = 0x140000000
    for l in open(map_file, encoding='utf-8', errors='replace'):
        m = re.search(r'Preferred load address is ([0-9a-fA-F]+)', l)
        if m: base = int(m[1], 16); break
    return (syms, base), [a for a, _ in syms]


def read(log, map_file=None):
    """-> [(kind, rw, bytes, address, code, caller, caller2, guest)] with names when a map is given"""
    table, starts = load_map(map_file) if map_file else (None, None)
    out = []
    for l in open(log, encoding='utf-8', errors='replace'):
        m = LINE.search(l)
        if not m: continue
        kind, rw, n, at, code, c1, c2, guest = m.groups()
        if table: code, c1, c2 = (name(table, starts, x) for x in (code, c1, c2))
        out.append((kind, rw, int(n), int(at, 16), code, c1, c2, guest))
    return out


if __name__ == '__main__':
    if len(sys.argv) < 3: print(__doc__); sys.exit(2)
    rows = []
    for log in sys.argv[2:]:
        for r in read(log, sys.argv[1]): rows.append(r + (os.path.basename(os.path.dirname(os.path.abspath(log))),))
    for kind, rw, n, at, code, c1, c2, guest, flight in rows:
        print('\t'.join((kind, rw, str(n), '%08X' % at, code, c1, c2, guest, flight)))
    sys.exit(1 if rows else 0)
