# tex_census.py : what the texture loader (d3dx.cpp) really meets: headers of all loose textures of the game folder -> counts and the odd ones
import os,sys,struct,collections
B=sys.argv[1] if len(sys.argv)>1 else r'C:\BSP\BSP_Source\out\game'
C=collections.Counter(); odd=collections.defaultdict(list); p2=lambda n:n&(n-1)==0
for r,d,fs in os.walk(B):
    if any(x in r.lower() for x in('reshade','_ultra_tools','\\_hybrid')): continue
    for f in fs:
        e=f.lower().rsplit('.',1)[-1]
        if e not in('dds','tga','png','bmp','jpg'): continue
        p=os.path.join(r,f); h=open(p,'rb').read(128); n=os.path.getsize(p); C['ext '+e]+=1; rel=p[len(B)+1:]
        if h[:4]!=b'DDS ':
            if e=='dds': odd['dds without magic'].append(rel)
            if e=='tga': C['tga type %d bpp %d desc %02X'%(h[2],h[16],h[17])]+=1; w,hh=struct.unpack('<HH',h[12:16]); 
            else: continue
            if not(p2(w) and p2(hh)): odd['np2 tga'].append('%s %dx%d'%(rel,w,hh))
            continue
        fl,hh,w,pi,dp,mi=struct.unpack('<6I',h[8:32]); pf,fc,bpp,R,G,Bm,A=struct.unpack('<I4s5I',h[80:108]); c1,c2=struct.unpack('<2I',h[108:116])
        kind='cube' if c2&0x200 else 'vol' if c2&0x200000 else '2d'; fmt=fc.decode('latin1') if pf&4 else 'pf%X bpp%d %X/%X/%X/%X'%(pf,bpp,R,G,Bm,A)
        C['dds %s %s'%(kind,fmt)]+=1; full=max(w,hh,dp if kind=='vol' else 1).bit_length(); m=mi if mi else 1
        if not(p2(w) and p2(hh)): odd['np2 '+kind+' '+fmt].append('%s %dx%d mips %d'%(rel,w,hh,m))
        if kind!='2d' and m<full: odd['short chain '+kind+' '+fmt].append('%s %dx%d mips %d of %d'%(rel,w,hh,m,full))
        if kind=='2d' and m>full: odd['too many mips'].append(rel)
        if kind=='2d' and 1<m<full: C['2d part of a chain']+=1
        blk={'DXT1':8}.get(fmt,16) if pf&4 and fmt[:3]=='DXT' else 0
        if blk and kind!='vol':
            t=0
            for k in range(m): t+=max(1,((w>>k) or 1)+3>>2)*max(1,((hh>>k) or 1)+3>>2)*blk
            if t*(6 if kind=='cube' else 1)+128!=n: odd['size differs'].append('%s file %d need %d (%dx%d mips %d %s)'%(rel,n,t*(6 if kind=='cube' else 1)+128,w,hh,m,fmt))
for k,v in sorted(C.items()): print(v,k)
for k,v in odd.items(): print('\n==',k,len(v)); print('\n'.join(v[:6]))
