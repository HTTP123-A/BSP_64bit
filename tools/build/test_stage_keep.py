# test_stage_keep.py - the stage step (player.mirror_keep: robocopy /MIR TREE -> out/player/tree_...) keeps the build outputs of the staged tree
# (obj, clean/obj, clean/gen_src, clean/wrap, game_core, clean/clean.lib, proto/env64.txt) even when the SOURCE tree has a folder of the same name
# (22/12: an ignored src/x64/clean/obj and src/x64/obj made every build compile all 3,231 module units again: "why recompiled: 3231 new").
# Plant: the old call (dst paths only in /XD) loses the kept objects. Also: a source file change still reaches the staged tree, a removed source is purged.
# Scratch folder only, no cl run.   python -B tools/build/test_stage_keep.py   (exit 0 = ok)
import os, subprocess, sys, tempfile
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
sys.argv = ['player.py', 'link', '--experiment']
import player
bad = []
def w(p, t='x'):
    os.makedirs(os.path.dirname(p), exist_ok=True); open(p, 'w').write(t)
def setup():
    d = tempfile.mkdtemp().replace('\\', '/'); s, t = d + '/src', d + '/tree'
    w(s + '/clean/a.cpp', 'new'); w(s + '/clean/gone_later.cpp'); w(s + '/clean/obj/t/leftover.txt'); w(s + '/obj/locks/l.txt'); w(s + '/proto/env64.txt', 'src'); w(s + '/clean/clean.lib', 'src')   # source-side leftovers of checks
    w(t + '/clean/a.cpp', 'old'); w(t + '/clean/stale.cpp'); w(t + '/clean/obj/actuator.obj'); w(t + '/clean/obj/actuator.obj.key')
    w(t + '/obj/rt/u.obj'); w(t + '/obj/renderer/r.obj'); w(t + '/clean/clean.lib'); w(t + '/proto/env64.txt'); w(t + '/game_core/game_core.lib')
    return s, t
def check(t, label, expect_kept):
    for f in ('clean/obj/actuator.obj', 'clean/obj/actuator.obj.key', 'obj/rt/u.obj', 'obj/renderer/r.obj', 'clean/clean.lib', 'proto/env64.txt', 'game_core/game_core.lib'):
        if os.path.exists(t + '/' + f) != expect_kept: bad.append('%s: %s %s' % (label, f, 'lost' if expect_kept else 'kept'))

s, t = setup(); player.mirror_keep(s, t); check(t, 'mirror_keep', True)
if open(t + '/clean/a.cpp').read() != 'new': bad.append('mirror_keep: changed source not staged')
if os.path.exists(t + '/clean/stale.cpp'): bad.append('mirror_keep: removed source not purged')
if os.path.exists(t + '/clean/obj/t/leftover.txt'): bad.append('mirror_keep: source-side clean/obj copied into the staged tree')

# plant: the pre-22/12 call (only the staged tree's paths named) loses the objects when the source has the same folders
s, t = setup()
keep = [t + '/' + x for x in player.KEEP_DIRS + player.KEEP_FILES]
player.robocopy(s, t, '/XD', *[k.replace('/', '\\') for k in keep[:-2]], '/XF', *[k.replace('/', '\\') for k in keep[-2:]])
lost = not os.path.exists(t + '/clean/obj/actuator.obj')
if not lost: bad.append('plant: the old dst-only /XD call kept the objects (the test no longer shows the bug)')

print('\n'.join(bad) or 'test_stage_keep: ok (kept objects survive staging; plant: old call loses them)'); sys.exit(1 if bad else 0)
