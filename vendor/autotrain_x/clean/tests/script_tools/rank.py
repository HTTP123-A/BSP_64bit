import pickle,ess as E,re,ast,sys
V,h=pickle.load(open('open.pkl','rb'))
cls={}; sec=''
for l in open('C:/BSP/Battlestation Pacifics/MOD/agents/sub/autocpp_script/obj/auto/script_report.txt',encoding='utf8'):
    if l.startswith('== '): sec=l[3:5]; continue
    m=re.match(r'([0-9A-F]{6}) ',l)
    if m and sec: cls[int(m[1],16)]=sec
L=[]
for v in V:
    f=E.F(v); r=f.get('rates'); r=r if isinstance(r,list) else ast.literal_eval(r or '[]')
    rate=max([x[0] or 0 for x in r],default=0); c=f.get('callers'); c=c if isinstance(c,list) else ast.literal_eval(c or '[]')
    L.append((rate,v,cls.get(v,'big'),int(f.get('n') or 0),len(c),E.N[v][0]))
L.sort(reverse=True)
if __name__=='__main__':
    for r,v,k,n,c,x in L[:int(sys.argv[1])]: print('%9.3f %X %s n%d callers %d %s'%(r,v,k,n,c,x))
    import collections; print(collections.Counter((k,r>0) for r,v,k,n,c,x in L))
