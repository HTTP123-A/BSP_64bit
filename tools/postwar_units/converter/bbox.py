import sys,mmodio,numpy as np
for p in sys.argv[1:]:
    m=mmodio.Model(p);res=m.root.one('Resource').kids;lo=np.full(3,1e9);hi=-lo
    for it in m.items:
        for r in it['res']:
            c=res[r]
            if c.name in('Mesh','MatrixIndexedMesh'):
                st,idx,subs,lods,wm=mmodio.mesh_parts(c);_,a,_,_=mmodio.decode_stream(*st[0]);P=mmodio.xf(a['p'][:,:3],it['w'])[:,:3];lo=np.minimum(lo,P.min(0));hi=np.maximum(hi,P.max(0))
    print(p.split('/')[-1],'L %.1f B %.1f H %.1f'%(hi[2]-lo[2],hi[0]-lo[0],hi[1]-lo[1]),'ylo %.2f'%lo[1])
