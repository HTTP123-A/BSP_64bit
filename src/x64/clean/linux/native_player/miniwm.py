# miniwm.py [LOG] - a very small window manager for a test display (EWMH enough for SDL2): maps, gives focus, full screen, _NET_ACTIVE_WINDOW. LOG: at "INPUT mark pad" in LOG the focus goes to another window (the player's Alt+Tab)
import ctypes as C, os, sys, time
X=C.CDLL('libX11.so.6'); U=C.c_ulong; I=C.c_int; P=C.c_void_p
X.XOpenDisplay.restype=P; d=None
for _ in range(100):
    d=X.XOpenDisplay(None)
    if d: break
    time.sleep(.1)
d=P(d); X.XDefaultRootWindow.restype=U; X.XInternAtom.restype=U; X.XCreateSimpleWindow.restype=U; R=U(X.XDefaultRootWindow(d))
H=C.CFUNCTYPE(I,P,P)(lambda a,b:0); X.XSetErrorHandler(H)
A=lambda s:X.XInternAtom(d,s.encode(),0)
t0=time.time(); say=lambda *a:print('%.1f'%(time.time()-t0),*a,flush=True)
class Attr(C.Structure): _fields_=[('x',I),('y',I),('w',I),('h',I),('b',I),('depth',I),('visual',P),('root',U),('klass',I),('bg',I),('wg',I),('bs',I),('bp',U),('bpx',U),('su',I),('cm',U),('mi',I),('map_state',I),('pad',C.c_long*16)]
root=Attr(); X.XGetWindowAttributes(d,R,C.byref(root)); SW,SH=root.w,root.h
def prop(w,name,typ,vals): a=(U*max(len(vals),1))(*vals); X.XChangeProperty(d,U(w),U(A(name)),U(typ),32,0,a,len(vals))
chk=X.XCreateSimpleWindow(d,R,-10,-10,1,1,0,U(0),U(0)); other=X.XCreateSimpleWindow(d,R,0,0,50,50,0,U(0),U(0))
X.XSelectInput(d,R,C.c_long((1<<20)|(1<<19)))
for w in (R.value,chk): prop(w,'_NET_SUPPORTING_WM_CHECK',33,[chk])
X.XChangeProperty(d,U(chk),U(A('_NET_WM_NAME')),U(A('UTF8_STRING')),8,0,b'miniwm',6)
prop(R.value,'_NET_SUPPORTED',4,[A(s) for s in ('_NET_SUPPORTING_WM_CHECK','_NET_WM_NAME','_NET_WM_STATE','_NET_WM_STATE_FULLSCREEN','_NET_ACTIVE_WINDOW','_NET_FRAME_EXTENTS')])
MON=[(0,0,720,1152),(720,193,1280,720)]; full={}; cur=0
def mon(a): cx,cy=a.x+a.w//2,a.y+a.h//2; return next((m for m in MON if m[0]<=cx<m[0]+m[2] and m[1]<=cy<m[1]+m[3]),MON[0])
def focus(w):
    global cur
    X.XSetInputFocus(d,U(w),2,U(0)); prop(R.value,'_NET_ACTIVE_WINDOW',33,[w]); cur=w; say('focus','%x'%w)
def setfull(w,on):
    a=Attr(); X.XGetWindowAttributes(d,U(w),C.byref(a))
    if on and w not in full: full[w]=(a.x,a.y,a.w,a.h); X.XMoveResizeWindow(d,U(w),*mon(a)); say('MONITOR',mon(a))
    elif not on and w in full: X.XMoveResizeWindow(d,U(w),*full.pop(w))
    prop(w,'_NET_WM_STATE',4,[A('_NET_WM_STATE_FULLSCREEN')] if w in full else []); say('full','%x'%w,on)
S=A('_NET_WM_STATE'); F=A('_NET_WM_STATE_FULLSCREEN'); ACT=A('_NET_ACTIVE_WINDOW'); WS=A('WM_STATE')
class Changes(C.Structure): _fields_=[('x',I),('y',I),('w',I),('h',I),('b',I),('sib',U),('mode',I)]
X.XMapWindow(d,U(other)); X.XSync(d,0); drop=sys.argv[1] if len(sys.argv)>1 else ''; gone=False; last=0; say('ready',SW,SH)
e=(C.c_long*24)()
while True:
    while X.XPending(d):
        X.XNextEvent(d,e); t=C.cast(e,C.POINTER(I))[0]
        if t==20:                                  # MapRequest: parent [4], window [5]
            w=C.cast(e,C.POINTER(U))[5]; ty=U();fm=I();n=U();rest=U();pp=C.POINTER(U)()
            X.XGetWindowProperty(d,U(w),U(S),C.c_long(0),C.c_long(20),0,U(4),C.byref(ty),C.byref(fm),C.byref(n),C.byref(rest),C.byref(pp))
            want=[pp[i] for i in range(n.value)] if n.value else []
            if os.environ.get('PLACE')=='side': X.XMoveWindow(d,U(w),10,20)
            prop(w,'WM_STATE',WS,[1,0]); prop(w,'_NET_FRAME_EXTENTS',6,[0,0,0,0]); X.XMapWindow(d,U(w)); say('map','%x'%w)
            if F in want: setfull(w,True)
            focus(w)
        elif t==23:                                # ConfigureRequest
            q=C.cast(e,C.POINTER(U)); w=q[5]; i=C.cast(e,C.POINTER(I)); mask=q[11]; k=12*2
            c=Changes(i[k],i[k+1],i[k+2],i[k+3],i[k+4],0,0)
            c=Changes(i[12],i[13],i[14],i[15],i[16],q[9],i[20]); 
            if w in full: a=Attr(); X.XGetWindowAttributes(d,U(w),C.byref(a)); c.x,c.y,c.w,c.h=mon(a)
            X.XConfigureWindow(d,U(w),I(mask&0x1f),C.byref(c)); say('configure','%x'%w,c.x,c.y,c.w,c.h)
        elif t==33:                                # ClientMessage: window [4], type [5], data from [7]
            q=C.cast(e,C.POINTER(U)); w,ty=q[4],q[5]
            if ty==S and F in (q[8],q[9]): setfull(w, q[7]==1 or (q[7]==2 and w not in full))
            elif ty==ACT and not gone: X.XRaiseWindow(d,U(w)); focus(w)
        elif t==18 and C.cast(e,C.POINTER(U))[5]==cur: say('unmapped')
    if drop and not gone and time.time()-last>.3:
        last=time.time()
        if os.path.exists(drop) and b'INPUT mark fire' in open(drop,'rb').read(): time.sleep(2.2); gone=True; focus(other)
    X.XSync(d,0); time.sleep(.01)
