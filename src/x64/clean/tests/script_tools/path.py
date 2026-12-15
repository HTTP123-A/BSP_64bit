# path.py FILE: shows a class reader with the path of every Lua value instead of temporary variables
import re,sys
P={}; out=[]
def look(x):
    x=x.strip(); return P.get(x,x)
val={}
def sub(s):
    s=re.sub(r'\b(num|int|bool|text|isNil|isUnit|isTable|isString|isInteger|isNumber)\((&s-\d+|v\d+)\)',lambda m:'%s<%s>'%(m[1],look(m[2])),s)
    return re.sub(r'\bv\d+\b(?!\.)',lambda m:val.get(m[0],m[0]),s)
for l in open(sys.argv[1]).read().split('\n'):
    l=re.sub(r'(&s-\d+)\{[^{}]*\}',r'\1',l)
    if re.match(r'\s+~',l): continue
    m=re.match(r"\s+(v\d+) = LuaObject_GetBy(Name|Index|Literal)@\w+\(ecx=([^,]+), (&s-\d+)(?:\{[^}]*\})?, (.*)\)$",l)
    if m:
        b=look(m[3]); k=m[5]; p=b+('.'+k.strip("'") if k.startswith("'") else '[%s]'%sub(k)); P[m[1]]=P[m[4]]=p; continue
    m=re.match(r"\s+(v\d+) = LuaReference_Get(\w+)OrDefault@\w+\(ecx=([^,]+), (.*)\)$",l) 
    if m: val[m[1]]='%s<%s | %s>'%(m[2],look(m[3]),m[4]); continue
    m=re.match(r"\s+(v\d+) = LuaStateOwner_GetGlobals@\w+\(ecx=.*?, (&s-\d+)",l)
    if m: P[m[1]]=P[m[2]]='G'; continue
    m=re.match(r"\s+v\d+ = LuaObject_Assign@\w+\(ecx=(&s-\d+)[^,]*, (v\d+)",l)
    if m: P[m[1]]=P.get(m[2],m[2]); continue
    m=re.match(r"\s+(v\d+) = (LuaObject_\w+)@\w+\(ecx=([^,)]+)(.*)\)$",l)
    if m: val[m[1]]='%s<%s%s>'%(m[2],look(m[3]),re.sub(r'&s-\d+',lambda q:look(q[0]),m[4])) if 'Construct' not in m[2] else m[1]; out.append('   [%s %s <- %s%s]'%(m[1],m[2],look(m[3]),re.sub(r'&s-\d+',lambda q:look(q[0]),m[4]))); continue
    if re.match(r'\s+v\d+ = LIBCRT_unmatched_00bf6713',l): continue
    out.append(sub(re.sub(r'(?<!\w)&s-\d+',lambda q:look(q[0]),l)))
print('\n'.join(out))
