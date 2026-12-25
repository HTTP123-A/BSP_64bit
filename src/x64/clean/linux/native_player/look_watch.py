#!/usr/bin/env python3
# look_watch.py - a fast mouse look from outside the game (owner, L20.13d, 25.12: looking left, then right, flickered as if the window lost the focus and the Ubuntu dock came up).
# A second X program: finds the game's window, moves the mouse with XTEST (fast left / right / up / down, also with a button or Shift held) and counts what a player must never see:
#   focus    FocusOut of the window (also for a moment, when a program takes the keyboard and gives it back) or another _NET_ACTIVE_WINDOW      full   _NET_WM_STATE changed, the window moved or sized
#   out      the pointer outside the window                                                 edge   the pointer on the window's border: there the desktop listens (dock, hot corner, the next monitor)
#   grab     another program could take the mouse (asked between two sweeps)
#   stuck    (--away) another window got the keyboard, as with Alt+Tab, and the pointer was still held; back in the game it must be held again (edge / out / free)
#   lostkey  (--away) the game heard Win go down and never up (the desktop kept it): the mouse must be held again within 1.5 s
#   look_watch.py [--secs 20] [--wait 60] [--still] [--allow edge,grab]   prints "LOOK PASS|FAIL focus 0 full 0 out 0 edge 0 grab 0 ..."; --still = watch only (no motion), for menus
import argparse, ctypes as C, sys, time
a = argparse.ArgumentParser(); a.add_argument('--secs', type=float, default=20); a.add_argument('--wait', type=float, default=60); a.add_argument('--still', action='store_true'); a.add_argument('--allow', default=''); a.add_argument('--verbose', action='store_true'); a.add_argument('--holds', default='0123'); a.add_argument('--noask', action='store_true'); a.add_argument('--away', action='store_true')
o = a.parse_args(); X = C.CDLL('libX11.so.6'); T = C.CDLL('libXtst.so.6'); U = C.c_ulong; I = C.c_int; P = C.c_void_p; X.XOpenDisplay.restype = P
d = P(X.XOpenDisplay(None)); X.XDefaultRootWindow.restype = X.XInternAtom.restype = U; R = X.XDefaultRootWindow(d); A = lambda s: X.XInternAtom(d, s.encode(), 0)
H = C.CFUNCTYPE(I, P, P)(lambda *_: 0); X.XSetErrorHandler(H); t0 = time.time()
def say(*w): print('%8.3f' % (time.time() - t0), *w, flush=True)
def prop(w, name):
    ty, fm, n, rest, pp = U(), I(), U(), U(), C.POINTER(U)()
    if X.XGetWindowProperty(d, U(w), U(A(name)), C.c_long(0), C.c_long(64), 0, U(0), C.byref(ty), C.byref(fm), C.byref(n), C.byref(rest), C.byref(pp)) or fm.value != 32: return []
    v = [pp[i] for i in range(n.value)]; X.XFree(pp); return v
def rect(w):
    r, x, y, ww, h, b, dp, cx, cy, ch = U(), I(), I(), C.c_uint(), C.c_uint(), C.c_uint(), C.c_uint(), I(), I(), U()
    if not X.XGetGeometry(d, U(w), C.byref(r), C.byref(x), C.byref(y), C.byref(ww), C.byref(h), C.byref(b), C.byref(dp)): return None
    X.XTranslateCoordinates(d, U(w), U(R), 0, 0, C.byref(cx), C.byref(cy), C.byref(ch)); return cx.value, cy.value, ww.value, h.value
def kids(w):
    r, p, k, n = U(), U(), C.POINTER(U)(), C.c_uint()
    if not X.XQueryTree(d, U(w), C.byref(r), C.byref(p), C.byref(k), C.byref(n)): return []
    v = [k[i] for i in range(n.value)]; 
    if n.value: X.XFree(k)
    return v
def find():                                                                # the window with the keyboard: SDL's own (it carries _NET_WM_PID or WM_CLASS) and big
    v = prop(R, '_NET_ACTIVE_WINDOW'); w = v[0] if v else 0
    if not w: f, rv = U(), I(); X.XGetInputFocus(d, C.byref(f), C.byref(rv)); w = f.value
    q = rect(w) if w > 1 and w != R else None; return w if q and q[2] >= 640 else 0
def pointer():
    r, c, x, y, q, z, m = U(), U(), I(), I(), I(), I(), C.c_uint(); X.XQueryPointer(d, U(R), C.byref(r), C.byref(c), C.byref(x), C.byref(y), C.byref(q), C.byref(z), C.byref(m)); return x.value, y.value
W = 0; end = time.time() + o.wait
while not W and time.time() < end: W = find(); time.sleep(.1)
if not W: print('LOOK FAIL no window'); sys.exit(2)
time.sleep(.5); W = find() or W; G = rect(W); st = prop(W, '_NET_WM_STATE'); say('window %x at %s state %s' % (W, G, len(st)))
X.XSelectInput(d, U(R), C.c_long(1 << 22)); X.XSelectInput(d, U(W), C.c_long((1 << 22) | (1 << 21) | (1 << 17)))
n = dict(focus=0, full=0, out=0, edge=0, grab=0, stuck=0, lostkey=0); seen = {}; moves = 0; ev = (C.c_long * 24)(); MODE = ('normal', 'grab', 'ungrab', 'whilegrabbed'); far = 0
def hit(k, what):
    n[k] += 1
    if seen.get(k, 0) < 12 or o.verbose: seen[k] = seen.get(k, 0) + 1; say(k.upper(), what)
def events():
    global st, G
    while X.XPending(d):
        X.XNextEvent(d, ev); i = C.cast(ev, C.POINTER(I)); u = C.cast(ev, C.POINTER(U)); t = i[0]
        if t in (9, 10): mode, det = i[10], i[11]; (hit if t == 10 and det != 5 else lambda *_: None)('focus', 'FocusOut mode %s detail %d' % (MODE[mode & 3], det)); o.verbose and say('focus event', t, mode, det)
        elif t == 28 and u[4] == W and u[5] == A('_NET_WM_STATE'):
            v = prop(W, '_NET_WM_STATE')
            if set(v) != set(st): st = v; hit('full', 'state now %d atoms' % len(v))
        elif t == 28 and u[4] == R and u[5] == A('_NET_ACTIVE_WINDOW'):
            v = prop(R, '_NET_ACTIVE_WINDOW')
            if v and v[0] != W: hit('focus', 'active window %x' % v[0])
        elif t == 22:
            q = rect(W)
            if q and q != G: hit('full', 'place %s, was %s' % (q, G)); G = q
def look(dx, dy, steps, ms):
    global moves, far
    for _ in range(steps):
        T.XTestFakeRelativeMotionEvent(d, dx, dy, U(0)); X.XSync(d, 0); moves += 1; time.sleep(ms / 1000)
        x, y = pointer(); l, t, r, b = x - G[0], y - G[1], G[0] + G[2] - 1 - x, G[1] + G[3] - 1 - y; m = min(l, t, r, b); far = max(far, abs(x - G[0] - G[2] // 2), abs(y - G[1] - G[3] // 2))
        if m < 0: hit('out', 'pointer %d,%d' % (x, y))
        elif m < 2: hit('edge', 'pointer %d,%d' % (x, y))
        events()
def grabbed():                                                             # AlreadyGrabbed (1) = the game holds the mouse
    r = X.XGrabPointer(d, U(R), 0, 0, 1, 1, U(0), U(0), U(0))
    if r == 0: X.XUngrabPointer(d, U(0)); X.XSync(d, 0); hit('grab', 'the mouse is free')
    return r
KEY = X.XKeysymToKeycode; KEY.argtypes = [P, U]; shift = KEY(d, 0xFFE1) & 255
stop = time.time() + o.secs; k = 0
while time.time() < stop:
    if o.still: time.sleep(.02); events(); continue
    hold = int(o.holds[k % len(o.holds)]); k += 1                                                   # nothing, left button, right button, Shift
    if hold in (1, 2): T.XTestFakeButtonEvent(d, 1 if hold == 1 else 3, 1, U(0))
    if hold == 3: T.XTestFakeKeyEvent(d, shift, 1, U(0))
    for dx, dy, s, ms in ((-120, 3, 40, 2), (130, -2, 40, 2), (-900, 0, 6, 8), (900, 0, 6, 8), (-60, 90, 40, 2), (60, -90, 40, 2), (-300, 300, 20, 4), (300, -300, 20, 4)): look(dx, dy, s, ms)
    o.noask or grabbed()
    for dx, dy, s, ms in ((-700, 0, 6, 8), (-100, -200, 16, 8), (400, 200, 12, 8)): look(dx, dy, s, ms)   # left and up: on the owner's desktop the hot corner of the monitor at the left is there
    if hold in (1, 2): T.XTestFakeButtonEvent(d, 1 if hold == 1 else 3, 0, U(0))
    if hold == 3: T.XTestFakeKeyEvent(d, shift, 0, U(0))
    X.XSync(d, 0); time.sleep(.1); events(); o.noask or grabbed()
events()
if o.away and not o.still:                                                 # give the keyboard to a window of ours, then back
    X.XCreateSimpleWindow.restype = U; other = X.XCreateSimpleWindow(d, U(R), 0, 0, 60, 60, 0, U(0), U(0)); X.XMapWindow(d, U(other)); X.XSync(d, 0); time.sleep(1)
    keep = dict(n); X.XSetInputFocus(d, U(other), 2, U(0)); X.XSync(d, 0); time.sleep(1.5); p0 = pointer(); far0 = far
    for _ in range(20): T.XTestFakeRelativeMotionEvent(d, 15 if p0[0] < G[0] + G[2] // 2 else -15, 8, U(0)); X.XSync(d, 0); time.sleep(.01)
    p1 = pointer(); say('away: pointer %s -> %s' % (p0, p1)); X.XSetInputFocus(d, U(W), 2, U(0)); X.XSync(d, 0); time.sleep(1.5); events(); n.update(keep); far = far0
    if abs(p1[0] - p0[0]) < 250: hit('stuck', 'the pointer does not move while another window has the keyboard')
    look(-120, 5, 20, 4); look(120, -5, 20, 4)
    k_ = (C.c_long * 24)(); i = C.cast(k_, C.POINTER(I)); i[0] = 2; k_[4] = W; k_[5] = R; k_[7] = int(time.time() * 1000) & 0x7fffffff; i[21] = KEY(d, 0xFFEB) & 255; i[22] = 1      # XKeyEvent: window 4, root 5, time 7, keycode, same_screen
    def runs():                                                            # does the pointer run free? Asked by moving it: taking the mouse makes the server send the keys that are down, and SDL would mend the fault itself
        q = pointer(); way = 20 if q[0] < G[0] + G[2] // 2 else -20
        for _ in range(8): T.XTestFakeRelativeMotionEvent(d, way, 0, U(0)); X.XSync(d, 0); time.sleep(.01)
        return abs(pointer()[0] - q[0]) > 100
    X.XSendEvent(d, U(W), 0, C.c_long(1), k_); X.XSync(d, 0); time.sleep(.1); free = runs(); time.sleep(1.4); r = not runs(); say('lost key-up: the mouse was let go %d, then %s' % (free, 'held again' if r else 'still free'))
    if not free: hit('lostkey', 'the key-down did not reach the game: nothing was tested')
    elif not r: hit('lostkey', 'the mouse stays free')
    look(-120, 5, 20, 4); look(120, -5, 20, 4)
allow = o.allow.split(','); bad = [q for q in n if n[q] and q not in allow]
print('LOOK %s %s; %d moves, %d sweeps, pointer at most %d from the middle%s' % ('FAIL' if bad else 'PASS', ' '.join('%s %d' % q for q in n.items()), moves, k, far, ''.join('; ' + b for b in bad))); sys.exit(1 if bad else 0)
