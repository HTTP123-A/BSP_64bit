# ev_tone.py: in the copy of sound\events, replace every sample by a pure tone (own frequency per sample, same count and rate), so that the gain and the pitch of each sound of an event can be read from a mix.
# measure(wav, tones) -> {tone: (left, right, pitch)}; tones = natural frequency. python ev_tone.py <folder>
import struct,sys,os,glob,wave,math
import numpy as np
T=[300,1100,700,1700,2900,500,900,1300]; AMP=0.2
def tone(bank,i): return 3700 if bank.startswith('passby') else T[i%8]
def make(dir):
    for f in glob.glob(dir+'/*.fsb'):
        d=open(f,'rb').read(); n,hs,ds,ver,fl=struct.unpack_from('<5I',d,4); p=48; heads=b''; data=b''; nm=os.path.basename(f)[:-4]
        for i in range(n):
            sz=struct.unpack_from('<H',d,p)[0]; h=bytearray(d[p:p+sz]); rate=struct.unpack_from('<I',h,52)[0]; t=tone(nm,i); fr=rate; cyc=t*fr/rate
            x=(np.sin(2*np.pi*t*np.arange(fr)/rate)*AMP*32767).astype('<i2').tobytes(); x+=b'\0'*(-len(x)%32)
            struct.pack_into('<6I',h,32,fr,len(x),0,fr-1,0x10|0x20|0x100,rate); struct.pack_into('<H',h,62,1); heads+=bytes(h); data+=x; p+=sz
        heads+=b'\0'*(-(48+len(heads))%32); open(f,'wb').write(d[:4]+struct.pack('<5I',n,len(heads),len(data),ver,fl)+d[24:48]+heads+data)
def measure(f,tones,a=0.5,b=1.0):
    w=wave.open(f,'rb'); r=w.getframerate(); c=w.getnchannels(); raw=w.readframes(w.getnframes()); x=(np.frombuffer(raw,'<i2')/32768. if w.getsampwidth()==2 else np.frombuffer(raw,'<f4')).reshape(-1,c); x=x[int(len(x)*a):int(len(x)*b)]
    n=len(x); win=np.hanning(n); s=np.abs(np.fft.rfft(x*win[:,None],n=8*n,axis=0))*2/win.sum()/AMP; m=s.max(1); out=[]
    lo=20*8*n//r; m2=m.copy(); m2[:lo]=0
    while True:
        k=int(m2.argmax()); 
        if m2[k]<0.002 or len(out)>7: break
        out.append((round(k*r/(8*n),2),round(float(s[k,0]),4),round(float(s[k,-1]),4))); q=8*6+8*n*8//r; m2[max(0,k-q):k+q]=0
    return sorted(out)
if __name__=='__main__': make(sys.argv[1])
