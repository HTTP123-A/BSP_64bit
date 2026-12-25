import sys,mmodio,struct
for p in sys.argv[1:]:
    m=mmodio.Model(p);res=m.root.one('Resource').kids
    print('==',p.split('/')[-1])
    for it in m.items:
        out=[]
        for r in it['res']:
            c=res[r]
            if c.name=='Note': out.append('N:'+repr(c.data[4:].split(b'\0')[0].decode('cp1252','replace'))[:60])
            elif c.name=='AnimationChannels': out.append('Anim%d'%len(c.data))
            elif c.name=='Aux': out.append('A:'+mmodio._str(c.one('Identifier').data,0)[0])
            elif c.name not in('Mesh',): out.append(c.name)
        print(' ',it['name'],out)
