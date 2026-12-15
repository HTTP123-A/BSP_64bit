# ev_cmp.py: the event player against the game's own FMOD DLLs, with pure tones in place of the engine sounds. First run.py builds c_evplay (run.py evplay), ev_ref.exe: proto/cc.py 32 + link.
import os,sys,subprocess,numpy as np
H=os.path.normpath(os.path.dirname(os.path.abspath(__file__))+'/../..'); sys.path.insert(0,H+'/tests/imports'); import ev_tone
D=H+r'\obj\at32\events'; A='planes/planes/engines/'; Z=A+'zeroengine/zero'; K=A+'kikkaengine/kikka'; W=A+'warhawkengine/warhawk'; Q=A+'us_quadengine/us_quad'; L=A+'us_lightingengine/us_lighting'
C=[(150,1,Z,'rpm=%g load=1'%r) for r in(0,0.2,0.3,0.5,0.9,1.1,5,-1)]+[(150,1,Z,'rpm=0.9 load=%g'%l) for l in(0,0.15,0.3,0.4,0.5,0.55,0.8)]+[(150,z,Z,'rpm=0.9 load=1') for z in(40,60,100,200,-10)]
C+=[(150,10,Z,'rpm=0.9 load=1 x=%g'%x) for x in(10,-10,5)]+[(150,1,Z,'rpm=0.9 load=1 pitch=0.1'),(150,1,Z,'rpm=0.9 load=1 pitch=-0.5'),(150,1,Z,'rpm=0.9 load=1 volume=0.5'),(150,1,Z,'rpm=0 load=1 @60 rpm=1.0')]
C+=[(150,1,K,'rpm=%g load=1'%r) for r in(0,0.3,0.6,0.9,1.1)]+[(150,100,K,'rpm=0.9 load=0.3')]+[(150,1,W,'rpm=%g load=%g'%(r,l)) for r,l in((0.1,1),(0.3,1),(0.5,0.4),(1,0),(0.15,0))]
for e in(Q,L): C+=[(150,1,e,'rpm=%g load=%g'%(r,l)) for r,l in((0.2,1),(0.2,0.1),(0.9,0.45))]
C+=[(150,1,A+'us_shootingstarengine/us_shootingstar','rpm=0.5 load=1')] if 0 else []
R=H+r'\obj\at64\evrun'; os.makedirs(R,exist_ok=True); ref=[]; lines=[]
for i,(u,z,e,a) in enumerate(C):
    r=subprocess.run([H+r'\obj\at32\ev_ref.exe','r%d.wav'%i,str(u),str(z),e,*a.split()],cwd=D,capture_output=True,creationflags=0x08000040); ref.append(ev_tone.measure(D+r'\r%d.wav'%i,None)); lines.append('%s\\o%d.raw|%d|%g|%s|%s'%(D,i,u,z,e,a))
r=subprocess.run([H+r'\obj\at64\evplay64.exe',r'C:\BSP\BSP_Source\out\ref\bsp.exe'],cwd=R,env=dict(os.environ,G64_EV='\n'.join(lines),G64_EVDIR=D),capture_output=True,text=True,errors='replace',creationflags=0x08000040); print(r.stdout.split('=====BEGIN')[-1][-1500:],r.returncode)
import wave; bad=0
for i,(u,z,e,a) in enumerate(C):
    x=np.fromfile(D+r'\o%d.raw'%i,'<f4').reshape(-1,2); w=wave.open(D+r'\o%d.wav'%i,'wb'); w.setnchannels(2); w.setsampwidth(2); w.setframerate(48000); w.writeframes((np.clip(x,-1,1)*32767).astype('<i2').tobytes()); w.close()
    m=ev_tone.measure(D+r'\o%d.wav'%i,None); t=[]
    for f,l,rr in [q for q in ref[i] if max(q[1:])>0.01]:
        k=min(m,key=lambda q:abs(q[0]-f)) if m else (0,0,0); ok=abs(k[0]-f)<2+f*0.002 and max(abs(k[1]-l),abs(k[2]-rr))<0.03*max(l,rr)+0.002; bad+=not ok; t.append(('' if ok else 'BAD ')+'%g %.4f %.4f / %g %.4f %.4f'%(f,l,rr,*k))
    extra=[q for q in m if max(q[1:])>0.02 and not any(abs(q[0]-f[0])<3+f[0]*0.003 for f in ref[i])]; bad+=len(extra); print(e.split('/')[-1],z,a,'|',' ; '.join(t),('EXTRA',extra) if extra else '')
print('deviations:',bad)
