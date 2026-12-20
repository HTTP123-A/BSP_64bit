"""Probe steps for the SHIPTOUR cam hook (make_ship_tour_overlay.py ... cam). python cam_tour_steps.py <step_s> <list>
Prints one step per line. Times: unit n spawned at 13+STEP*(n-1) s, movie 6 s later, poses = (blend 2 s + hold) back to back."""
import sys
step = int(sys.argv[1]); L = sys.argv[2].split(","); mode = sys.argv[3] if len(sys.argv) > 3 else "cam"
out = []
if mode.startswith("flylog"):                     # no shots: let the spawned plane fly 80 s, the Lua hook logs it
    print("until:MISSION played 10.:150\nw:85"); sys.exit(0)
for n, c in enumerate(L, 1):
    cls = c.lstrip("pt"); tag = "%02d_%s%s" % (n, "T" if c[0] == "t" else "", cls)
    if c[0] == "t": holds = [(10, "bow0"), (10, "stern180"), (8, "wide150")]; per = [3, 6, 9]
    elif c[0] == "p" and mode == "camfar": holds = [(5, x) for x in ("up_below", "up_side", "up_front_below", "up_rear_below", "mid_below120", "down_below60", "down_side270", "down_below160", "down_below20", "down_below100", "down_below80", "down_side90", "down_below140")]; per = [3.5, 5.5]
    elif c[0] == "p": holds = [(5, x) for x in ("gear_below", "gear_side", "gear_front_below", "gear_rear_below", "bomb_below120", "bomb_below60", "bomb_side270", "bomb_below160", "bomb_below20", "bomb_below100", "bomb_below80", "bomb_side90", "bomb_below140")]; per = [3.5, 5.5]
    else: holds = [(5, x) for x in ("mast_side90", "mast_q45", "mast_q225", "stern_low180")]; per = [3.5, 5.5]
    burst = mode == "cammast" and c in ("969", "1012")     # A22: 8 shots 0.3 s apart in the first pose (no aliasing)
    t0 = 13 + step * (n - 1) + 6
    M = (t0 // 10) * 10
    out.append("until:MISSION played %d.:150" % M)
    now = M + 0.5
    t = t0
    for h, name in holds:
        pp = [3.0 + 0.3 * q for q in range(8)] if (c[0] not in "tp" and burst and name == "mast_side90") else per
        for k, dt in enumerate(pp):
            at = t + dt
            if at > t + 2 + h + 0.5: continue
            if mode == "camplane" and c[0] == "p" and name.startswith("bomb") and k == 1: continue
            if mode == "camplane" and c[0] == "p" and name.startswith("bomb"):   # player Shift (bomb bay) held 3 s, shot right on release
                out.append("w:%.1f" % max(0.1, at - 3 - now)); out.append("key:16:3000"); out.append("shot:%s_%s_shift%d" % (tag, name, k)); now = at + 0.6; continue
            out.append("w:%.1f" % max(0.0, at - now)); out.append("shot:%s_%s_%d" % (tag, name, k)); now = at + (0.25 if len(pp) > 2 else 0.4)
        t += 2 + h
print("\n".join(out))
