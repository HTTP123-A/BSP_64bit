"""Rebuild the MatrixIndexedMesh of a craft from stock streams + new streams. Hierarchy, Aux, Notes, GeomMesh, ConvexObject and all other chunks keep their bytes."""
import struct,copy,numpy as np,mmodio
_s=lambda x:struct.pack("<I",len(x))+x.encode("cp1252")
FMT="pssn4nubn4ussn2ussn2ccif41.mvfm"
def stream(P,N,UV,B,UV1=None,col=None,fmt=FMT):
    n=len(P);ms,dt=mmodio.stream_layout(fmt);raw=np.zeros(n,dt);cv=np.zeros((len(ms),2,4),"<f4");cv[:,0]=1
    q=lambda a,s,o:np.clip(np.round((a-o)/s*32767),-32767,32767).astype("<i2");iu=0
    for i,m in enumerate(ms):
        e="e%d"%i;k=m[1]
        if k=="p":
            lo,hi=P.min(0),P.max(0);c=(lo+hi)/2;h=np.maximum((hi-lo)/2,1e-3)*1.0005;cv[i,0]=[*h,0];cv[i,1]=[*c,1];raw[e]=np.c_[q(P,h,c),np.zeros(n,"<i2")]
        elif k=="n":
            Nn=N/np.maximum(np.linalg.norm(N,axis=1,keepdims=True),1e-9);cv[i,0]=[2,2,2,0];cv[i,1]=[-1,-1,-1,1];raw[e]=np.c_[np.round((Nn+1)/2*255),np.zeros(n)].astype("u1")
        elif k=="u":
            U=UV if iu==0 or UV1 is None else UV1;iu+=1;lo,hi=U.min(0),U.max(0);c=(lo+hi)/2;h=np.maximum((hi-lo)/2,1e-3)*1.0005;cv[i,0]=[*h,1,1];cv[i,1]=[*c,0,0];raw[e]=q(U,h,c)
        elif k=="c": raw[e]=255 if col is None else col
        elif k=="i": raw[e]=np.asarray(B,float).reshape(-1,1)
    return mmodio.Chunk("VertexStream",data=struct.pack("<I",n)+_s(fmt)+raw.tobytes()),mmodio.Chunk("CompressedVertexFormatData",data=cv.tobytes())
def substream(vc,used):
    """keep only the used vertices of a stock stream; returns chunk and remap"""
    cnt=struct.unpack_from("<I",vc.data,0)[0];fmt,o=mmodio._str(vc.data,4);_,dt=mmodio.stream_layout(fmt);raw=np.frombuffer(vc.data[o:],dt,count=cnt);u=np.unique(used);rm=np.full(cnt,-1);rm[u]=np.arange(len(u))
    return mmodio.Chunk(vc.name,data=struct.pack("<I",len(u))+_s(fmt)+raw[u].tobytes()),rm
def sphere(P): lo,hi=P.min(0),P.max(0);c=(lo+hi)/2;return np.r_[c,np.linalg.norm(P-c,axis=1).max()].astype("<f4").tobytes()
def subset(tmpl,shader,tex,sid,T,i0,P):
    kids=[mmodio.Chunk("Texture",data=_s(t)+struct.pack("<I",i)) for i,t in enumerate(tex)];out=[];done=False
    for k in tmpl.kids:
        n=k.name.lower()
        if n=="texture":
            if not done:out+=kids;done=True
        elif n=="vertexstreamindex":out.append(mmodio.Chunk(k.name,data=struct.pack("<I",sid)))
        elif n=="boundingsphere":out.append(mmodio.Chunk(k.name,data=sphere(P)))
        else:out.append(k)
    if not any(k.name.lower()=="vertexstreamindex" for k in out):out.append(mmodio.Chunk("VertexStreamIndex",data=struct.pack("<I",sid)))
    u=np.unique(T);return mmodio.Chunk("Subset",head=struct.pack("<5I",5,int(u[0]),int(u[-1]-u[0]+1),i0,len(T))+_s(shader),kids=out)
def rebuild(mesh,streams,subs,lodranges):
    """streams [(vs,cv)], subs [(tmpl,shader,tex,sid,T,P)] , lodranges [(from,to,first,last)]"""
    idx=[];ss=[];i0=0
    for tmpl,sh,tex,sid,T,P in subs:
        T=np.asarray(T,int).reshape(-1,3);ss.append(subset(tmpl,sh,tex,sid,T,i0,P));idx.append(T.ravel());i0+=T.size
    I=np.concatenate(idx);assert I.max()<65536
    kids=[];seen=set()
    for k in mesh.kids:
        n=k.name.lower()
        if n in("vertexstream","compressedvertexformatdata"):
            if "v" not in seen:
                seen.add("v")
                for v,c in streams:kids+=[v]+([c] if c else [])
        elif n=="indices":kids.append(mmodio.Chunk(k.name,data=struct.pack("<II",len(I),101)+I.astype("<u2").tobytes()))
        elif n=="subset":
            if "s" not in seen:seen.add("s");kids+=ss
        elif n=="lodphases":kids.append(mmodio.Chunk(k.name,data=struct.pack("<I",len(lodranges))+b"".join(struct.pack("<ffII",*r) for r in lodranges)))
        else:kids.append(k)
    return mmodio.Chunk(mesh.name,head=mesh.head,kids=kids)
