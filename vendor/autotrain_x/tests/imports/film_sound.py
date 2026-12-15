# film_sound.py <film>: what the mixer puts out for a film against the samples binkw32.dll decodes (48000 Hz films: sample by sample)
import os,sys,subprocess,struct,numpy as np
H=os.path.normpath(os.path.dirname(os.path.abspath(__file__))+'/../..'); F=sys.argv[1]; D=H+r'\obj\at64\evrun'; os.makedirs(D,exist_ok=True)
p=subprocess.Popen([H+r'\obj\bink64\bink_ref.exe',F,'0','300'],stdout=subprocess.PIPE,creationflags=0x40); w,h,n,t,r0,r1=struct.unpack('<6I',p.stdout.read(24)); sz=(w+15)//16*16*((h+15)//16*16)*3//2; pcm=b''
for i in range(n):
    p.stdout.read(sz); p.stdout.read(4)
    for j in range(t): k=struct.unpack('<I',p.stdout.read(4))[0]; b=p.stdout.read(k); pcm+=b if j==0 else b''
ref=np.frombuffer(pcm,'<i2').reshape(-1,2)/32768
r=subprocess.run([H+r'\obj\at64\evplay64.exe',r'C:\BSP\BSP_Source\out\ref\bsp.exe'],cwd=D,env=dict(os.environ,G64_FILM=F,G64_EVDIR=D),capture_output=True,text=True,errors='replace',creationflags=0x40); print('\n'.join(l for l in r.stdout.splitlines() if 't film' in l or 'after' in l or 'Bink' in l or 'failed' in l or 'films' in l))
x=np.fromfile(D+r'\film.raw','<f4').reshape(-1,2); nz=np.flatnonzero(np.abs(x).max(1)>0); print('recorded %.2f s, first sound at %.3f s'%(len(x)/48000,nz[0]/48000 if len(nz) else -1))
def where(seg):   # best place of seg in ref
    m=ref.mean(1); s=seg.mean(1); N=1<<int(np.ceil(np.log2(len(m)+len(s)))); c=np.fft.irfft(np.fft.rfft(m,N)*np.conj(np.fft.rfft(s,N)),N)[:len(m)]; c=c/np.sqrt(np.maximum((lambda q: q[len(s):len(s)+len(m)]-q[:len(m)])(np.concatenate([[0],np.cumsum(np.concatenate([m*m,np.zeros(len(s))]))])),1e-6)); k=int(c.argmax()); q=ref[k:k+len(seg)]; e=seg[:len(q)]-q; return k,float(np.sqrt((e**2).mean())),float(np.sqrt((q**2).mean()))
for a in (0.5,1.5,2.4,3.0,3.5,4.15): s=x[int(a*48000):int((a+0.25)*48000)]; k,e,g=where(s); print('output at %.2f s = film at %.4f s, rms error %.6f, signal %.4f'%(a,k/48000,e,g))
