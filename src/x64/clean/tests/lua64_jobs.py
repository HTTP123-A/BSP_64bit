# writes the inputs of the suites of MOD\migrate\lua\vm64\tools\vmdiff.py as job files for lua64test.   lua64_jobs.py OUTDIR N SEED
import sys,struct,os; os.environ.setdefault('BSP_GAME',r'C:\BSP\BSP_Source\out\game')
from pathlib import Path
sys.path.insert(0,r'C:\BSP\Battlestation Pacifics\MOD\migrate\lua\vm64\tools'); import vmdiff as v
out=Path(sys.argv[1]); out.mkdir(parents=True,exist_ok=True); N=int(sys.argv[2]); SEED=int(sys.argv[3])
# %d of numbers above 2^31 left out: the translation's ftol2 gives the low 32 bits, the exe (SSE2 branch of 0xBF7420) 80000000h
# numbers above 1e300 left out: there the translation (no 80-bit exponent) is the one that differs from the exe, see vmdiff.py
class Job:
    def __init__(s): s.b=bytearray()
    def add(s,k,name,data): s.b+=k+struct.pack('<I',len(name))+name+struct.pack('<I',len(data))+data
    def set_numbers(s,name,vals): vals=[x for x in vals if not 1e300<abs(x)<float('inf')]; s.add(b'N',name.encode(),struct.pack('<%dd'%len(vals),*vals))
    def set_string(s,name,data): s.add(b'S',name.encode(),bytes(data))
    def run(s,chunk,name='=driver'): s.add(b'C',name.encode(),bytes(chunk))
    def seed(s,x): s.add(b'R',b'',struct.pack('<Q',x&(2**64-1)))
S={'arith':lambda:v.suite_numbers(v.LUA_ARITH.replace(b'math.abs(a) < 1e12',b'math.abs(a) < 2147483648'),N,SEED),'libm':lambda:v.suite_numbers(v.LUA_LIBM.replace(b'  __cap(math.sinh(s % 30)',b'  if s-s==0 and math.abs(s) > 1e-300 and math.abs(s % 30) > 1e-300 then __cap(math.sinh(s % 30)').replace(b'math.tanh(s % 30))',b'math.tanh(s % 30)) end'),N,SEED),'fold':lambda:v.suite_numbers(v.LUA_FOLD,N,SEED),'fmt':lambda:v.suite_numbers(v.LUA_FMT,N,SEED),'strconv':lambda:v.suite_strconv(N,SEED),'strtod':lambda:v.suite_strconv(N,SEED,v.dec_pool),
   'compile':lambda:v.suite_scripts(v.LUA_COMPILE)[:2],'exec':lambda:v.suite_scripts(v.LUA_EXEC)[:2],'sys_ch':lambda:v.suite_sys('ch',SEED,200),'sys_sw':lambda:v.suite_sys('sw',SEED,200),'sys_auto':lambda:v.suite_sys('auto',SEED,200)}
EXTRA=rb'''
-- what the suites leave out: coroutines, errors with and without handlers, metamethods, garbage collection, patterns, sort, weak tables, newproxy, gc metamethods, addresses
local cap=__cap
cap(tostring({}),tostring(print),tostring(coroutine.create(function() end)),tostring(newproxy(true)))
local co=coroutine.wrap(function(a,b) local c=coroutine.yield(a+b) local d,e=coroutine.yield(c*2) return d..e end) cap(co(1,2),co(10),co("x","y")) cap(pcall(co))
local c2=coroutine.create(function() error({7}) end) local ok,e=coroutine.resume(c2) cap(ok,type(e),e[1],coroutine.status(c2))
local c3=coroutine.create(function() local x=nil; return x.y end) cap(coroutine.resume(c3)) cap(coroutine.resume(coroutine.running and c3))
cap(pcall(function() local t=setmetatable({},{__index=function(t,k) error("idx "..k,2) end}) return t.foo end))
cap(xpcall(function() return nil+1 end,function(m) return "H:"..m end)) cap(xpcall(function() return ("x")() end,debug.traceback)) cap(xpcall(function() error("a") end,function() error("b") end))
local function deep(n) return n==0 and 0 or 1+deep(n-1) end cap(deep(15000)) cap(pcall(function() local function f() return 1+f() end return f() end))
cap(pcall(string.rep)) cap(pcall(("x").bad)) cap(pcall(string.format,"%d","q")) cap(pcall(setmetatable,1,2)) cap(pcall(table.concat,{1,{},3}))
local mt={__add=function(a,b) return "add" end,__concat=function() return "cat" end,__eq=function() return true end,__lt=function() return true end,__le=function() return false end,__call=function(self,...) return select("#",...) end,__unm=function() return "unm" end,__len=function() return 99 end,__newindex=function(t,k,v) rawset(t,k,v*2) end,__tostring=function() return "TS" end}
local o,p=setmetatable({},mt),setmetatable({},mt) o.z=21 cap(o+1,1+o,o.."x",o==p,o<p,o<=p,o(1,2,3),-o,#o,o.z,tostring(o))
cap(("hello world from Lua"):find("o w"),("key = value"):match("^(%w+)%s*=%s*(%w+)$"),("abc"):gsub("%w","%0%0"),("THE (quick) fox"):find("%((%a+)%)"),("x^2"):gsub("%^","**"),("  trim "):match("^%s*(.-)%s*$"),("f(a(b)c)d"):match("%b()"))
for k,v in string.gmatch("a=1, b=2, c=3","(%w+)=(%w+)") do cap(k,v) end cap(("abc"):gsub("b",{b="X"}),("abc"):gsub(".",function(c) if c=="b" then return false end return c:upper() end))
local t={} for i=1,200 do t[i]=(i*7919)%1009 end table.sort(t) cap(unpack(t)) table.sort(t,function(a,b) return a>b end) cap(unpack(t)) cap(pcall(table.sort,{3,1,2,5,4,9,8},function() return true end))
local w=setmetatable({},{__mode="k"}) for i=1,50 do w[{}]=i end collectgarbage() local n=0 for k in pairs(w) do n=n+1 end cap(n,collectgarbage("count"))
local log={} for i=1,20 do local u=newproxy(true) getmetatable(u).__gc=function() log[#log+1]=i end end collectgarbage() cap(unpack(log))
for r=1,30 do local big={} for i=1,400 do big[i]={i,tostring(i),function() return i end} end cap(r,collectgarbage("count"),gcinfo()) end
cap(collectgarbage("step",10),collectgarbage("setpause",150),collectgarbage("setstepmul",300),collectgarbage("stop"),collectgarbage("restart"))
local keys={} for i=1,60 do keys[{}]=i keys[function() end]=-i end local s="" for k,v in pairs(keys) do s=s..v.."," end cap(s)
cap(pcall(loadstring,"x = = 1")) cap(loadstring("return ...","=n")(1,2,3)) local f=loadstring(string.dump(function(a) return a*3 end)) cap(f(14)) cap(loadstring("goto = 1; for"),loadstring("a='\n'")) local parts={"return ","1","+2"} local i=0 cap(load(function() i=i+1 return parts[i] end)())
local d=debug.getinfo(1,"nSlu") cap(d.short_src,d.currentline,d.what,d.nups) local function up() return d,keys end cap(debug.getupvalue(up,1),(debug.getlocal(1,1))) cap(debug.traceback("tb"))
cap(math.max(1,2,3),math.min(4,2),math.fmod(7,3),math.modf(-3.7),math.floor(-0.5),("%5.2f|%-8s|%q|%i|%x|%c"):format(3.14159,"ab",'a"\n\\b',42,255,65))
cap(type(io.write),select(-1,1,2,3),pcall(select,0),next({}),rawequal(o,o),type(getfenv(1)),unpack({1,2,3},2))
'''
def extra(): return (lambda be: None),[('=extra',EXTRA),('=extra2',EXTRA)]
S['extra']=extra
for name in ([a for a in sys.argv[4:] if not a.endswith(".lua")] if sys.argv[4:] else S):
    j=Job(); setup,ch=S[name](); setup(j)
    for n,c in ch: j.run(c,n)
    (out/(name+'.job')).write_bytes(j.b); print(name,len(j.b))
for p in [a for a in sys.argv[4:] if a.endswith('.lua')]:   # one chunk per line of a file
    j=Job(); [j.run(l.encode(),'=l%d'%i) for i,l in enumerate(open(p).read().split('\n')) if l]; (out/(Path(p).stem+'.job')).write_bytes(j.b)
