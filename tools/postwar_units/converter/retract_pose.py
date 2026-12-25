"""python -B retract_pose.py in.mmod out.mmod [all] : copy of the model with every gear item (+ gear doors) set to the END pose of its
AnimationChannels (gear retracted, doors closed), for renders (sheet_retracted.sh); all = flaps and hook too (= in flight, sheet_gear.sh). Animation evaluation = gear_check.py."""
import sys, numpy as np, mmodio, gear_check as gc

ALL = 'all' in sys.argv[3:]
m = mmodio.Model(sys.argv[1]); an = gc.anim_items(m); cv, err = gc.fit_convention(m, an); n = 0
for i, ch in an.items():
    nm = m.items[i]['name'].lower()
    if not ALL and 'gear' not in nm and 'door' not in nm: continue
    M = gc.pose(m, i, ch, gc.end_time(ch), cv); m.items[i]['chunk'].one('Matrix').data = np.asarray(M, '<f4').tobytes(); n += 1
mmodio.save(sys.argv[2], m.root); print('retracted', n, 'items, euler fit err %.4f' % err)
