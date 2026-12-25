"""Minimal GLB reader: nodes -> world-space mesh arrays (glTF frame). Game frame: x -> -x (and winding flip)."""
import json,struct,numpy as np
CT={5120:'i1',5121:'u1',5122:'<i2',5123:'<u2',5125:'<u4',5126:'<f4'};NC={'SCALAR':1,'VEC2':2,'VEC3':3,'VEC4':4}
def q2m(q):
    x,y,z,w=q;return np.array([[1-2*(y*y+z*z),2*(x*y-z*w),2*(x*z+y*w)],[2*(x*y+z*w),1-2*(x*x+z*z),2*(y*z-x*w)],[2*(x*z-y*w),2*(y*z+x*w),1-2*(x*x+y*y)]])
def load(path):
    b=open(path,'rb').read();jl=struct.unpack_from('<I',b,12)[0];J=json.loads(b[20:20+jl]);o=20+jl;bl=struct.unpack_from('<I',b,o)[0];B=b[o+8:o+8+bl]
    def acc(i):
        a=J['accessors'][i];bv=J['bufferViews'][a['bufferView']];n=NC[a['type']];dt=np.dtype(CT[a['componentType']])
        off=bv.get('byteOffset',0)+a.get('byteOffset',0);st=bv.get('byteStride',dt.itemsize*n)
        arr=np.ndarray((a['count'],n),dt,B,off,(st,dt.itemsize)).astype('f8')
        if a.get('normalized'): arr/= {np.dtype('u1'):255,np.dtype('<u2'):65535}.get(dt,1)
        return arr
    def local(nd):
        if 'matrix' in nd: return np.array(nd['matrix']).reshape(4,4).T
        M=np.eye(4);s=np.array(nd.get('scale',[1,1,1]));M[:3,:3]=q2m(nd.get('rotation',[0,0,0,1]))*s;M[:3,3]=nd.get('translation',[0,0,0]);return M
    out={};mats=J.get('materials',[])
    def walk(i,P):
        nd=J['nodes'][i];W=P@local(nd)
        if 'mesh' in nd:
            Ps,Ns,Us,Ts,o=[],[],[],[],0
            for pr in J['meshes'][nd['mesh']]['primitives']:
                at=pr['attributes'];p=acc(at['POSITION']);n=acc(at['NORMAL']) if 'NORMAL' in at else np.zeros_like(p);u=acc(at['TEXCOORD_0']) if 'TEXCOORD_0' in at else np.zeros((len(p),2))
                t=acc(pr['indices']).astype(int).reshape(-1,3) if 'indices' in pr else np.arange(len(p)).reshape(-1,3)
                Ps.append(p);Ns.append(n);Us.append(u);Ts.append(t+o);o+=len(p)
            p=np.vstack(Ps);n=np.vstack(Ns)
            p=(np.c_[p,np.ones(len(p))]@W.T)[:,:3];n=n@np.linalg.inv(W[:3,:3]);n/=np.maximum(np.linalg.norm(n,axis=1,keepdims=True),1e-9)
            out[nd.get('name','n%d'%i)]=dict(P=p,N=n,UV=np.vstack(Us),T=np.vstack(Ts),origin=W[:3,3].copy(),W=W)
        for c in nd.get('children',[]): walk(c,W)
    for i in J['scenes'][J.get('scene',0)]['nodes']: walk(i,np.eye(4))
    return out,J
def to_game(d):
    """glTF (+Y up, +Z nose, right-handed) -> game (left-handed, x right): mirror x, flip winding."""
    P=d['P'].copy();P[:,0]*=-1;N=d['N'].copy();N[:,0]*=-1;T=d['T'][:,[0,2,1]];UV=d['UV'].copy()
    o=d['origin'].copy();o[0]*=-1
    return dict(P=P,N=N,UV=UV,T=T,origin=o)
