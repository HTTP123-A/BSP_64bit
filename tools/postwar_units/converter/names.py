import sys,mmodio,numpy as np
for p in sys.argv[1:]:
    try: m=mmodio.Model(p)
    except Exception as e: print(p,'ERR',e);continue
    res=m.root.one('Resource').kids
    print('==',p.split('/')[-1],'|',' '.join('%s%s'%(it['name'],'*' if any(res[r].name in('Mesh','MatrixIndexedMesh','SkinedMesh') for r in it['res']) else '') for it in m.items))
