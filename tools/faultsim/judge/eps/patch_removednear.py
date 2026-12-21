# patch_removednear.py SRC_DIR (after patch_freshlive.py), 21.12: a stop of a REMOVED function (own/shared/removed.h, note "our owner code: removed: <VA> <name> ...")
# was printed with "(near X)", X = the last exe block the C++ run passed. For a removed callee that is whatever ran last before the call: in 7C2AF0 a library
# function (C0E0FA, C0E212, C0E290, C0E2C6 by seed and count), so the MOD_CHANGES judge column (exact match, weigh.deliberate) could never be complete.
# The note already names the stopped function by its address, so the near-part says nothing more there: a removed stop is printed without it. Every other
# stop keeps "(near X)". The match stays exact; only the text of a removed stop is shorter.
# Plant (gate/test_rules.py, _rc54): the recipe line and the patched condition.
import sys
d = sys.argv[1]
p = d + '/cmp.cpp'; t = open(p).read()
a = 'if (cpp && e.status == OTHER && !e.note.empty()) return fmt("stops: %s (near %X)", e.note.c_str(), e.at);'
assert t.count(a) == 1, 'patch_removednear: %d x how()' % t.count(a)
t = t.replace(a, 'if (cpp && e.status == OTHER && !e.note.empty()) return e.note.rfind("our owner code: removed: ", 0) == 0 ? fmt("stops: %s", e.note.c_str()) /* patch_removednear */ : fmt("stops: %s (near %X)", e.note.c_str(), e.at);')
open(p, 'w').write(t); print('patch_removednear: ok')
