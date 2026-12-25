import sys,os,glb,numpy as np,shutil
src,out=sys.argv[1],sys.argv[2];os.makedirs(out,exist_ok=True);o,J=glb.load(src);tex=sys.argv[3] if len(sys.argv)>3 else None
f=open(out+'/m.obj','w');f.write('mtllib m.mtl\n');open(out+'/m.mtl','w').write('newmtl a\n'+('map_Kd %s\n'%os.path.basename(tex) if tex else ''))
if tex: shutil.copy(tex,out)
vo=1
for k,d in o.items():
    g=glb.to_game(d)
    for q in g['P']: f.write('v %.5f %.5f %.5f\n'%(q[0],q[1],-q[2]))
    for q in g['UV']: f.write('vt %.6f %.6f\n'%(q[0],1-q[1]))
    f.write('usemtl a\n')
    for t in g['T']+vo: f.write('f %d/%d %d/%d %d/%d\n'%(t[0],t[0],t[1],t[1],t[2],t[2]))
    vo+=len(g['P'])
