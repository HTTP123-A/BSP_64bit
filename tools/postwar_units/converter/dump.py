import sys,struct,mmodio,numpy as np
for p in sys.argv[1:]:
    m=mmodio.Model(p);res=m.root.one('Resource').kids
    print('==',p,'ver',m.version,'res',len(res),[c.name for c in res][:0])
    for i,it in enumerate(m.items):
        rs=[]
        for r in it['res']:
            c=res[r];s=c.name
            if c.name in('Mesh','MatrixIndexedMesh','SkinedMesh'):
                st,idx,subs,lods,wm=mmodio.mesh_parts(c)
                s+='[%dst %s v=%s sub=%d lods=%d tex=%s]'%(len(st),'/'.join(mmodio._str(v.data,4)[0] for v,_ in st),'/'.join(str(struct.unpack_from('<I',v.data,0)[0]) for v,_ in st),len(subs),len(lods),sorted({t for s_ in subs for _,t in s_['tex']})[:3])
            elif c.name=='Aux':
                s+='('+mmodio._str(c.one('Identifier').data,0)[0]+')'
            rs.append(s)
        print(i,it['parent'],it['name'],np.round(it['m'][3,:3],2),rs)
