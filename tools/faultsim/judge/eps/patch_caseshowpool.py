# patch_caseshowpool.py SRC_DIR (after patch_caseshow.py: o4fs56), 21.12 (Codex request): the case show printed the header of a pool object (kind 0) but not its start
# words ("obj   pool ..." with no "in      +" lines), so a worker could not see what a made-up pool block held when the case began. Kind 0 now prints its start words like
# this / argument / global objects (the offsets the function uses, or every word up to +3FC with ORA_CASE_SHOW_ALL=1); kind 7 (container) stays a header only.
# Output only: no verdict changes (case_show_ runs after compare()).
import sys
d = sys.argv[1]
p = d + '/cmp.cpp'; t = open(p).read()
a = '        if (o.kind == 0 || o.kind == 7) continue; if (all) {'
assert t.count(a) == 1, 'cmp.cpp: anchor for the case show object loop (patch_caseshow.py first)'
t = t.replace(a, '        if (o.kind == 7) continue; if (all) {   /* patch_caseshowpool: pool objects (kind 0) print their start words */')
open(p, 'w').write(t); print('patched caseshowpool', d)
