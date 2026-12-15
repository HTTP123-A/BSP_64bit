"""h.py ADDR.. : ABI line, callers, then dense asm"""
import sys,subprocess,re
from concurrent.futures import ThreadPoolExecutor
from dense import dense
H=r"C:\BSP\Battlestation Pacifics\MOD\agents\sub\fn_tools\ctx.py"
sys.stdout.reconfigure(encoding='utf-8')
sys.path.insert(0,r'C:\BSP\Battlestation Pacifics\MOD\agents\sub\fn_tools')
import io,contextlib
X=type('Text',(io.StringIO,),{'reconfigure':lambda s,**k:None}); A=sys.argv; sys.argv=['ctx.py']
with contextlib.redirect_stdout(X()): import ctx
sys.argv=A
def one(v):
    o=io.StringIO(); sys.argv=['ctx.py',v,'--asm','--full']
    with contextlib.redirect_stdout(o): ctx.main()
    sys.argv=A; return o.getvalue().splitlines()
if 1:
  for v in A[1:]:
    t=one(v)
    n=re.sub(r'\s+name from.*|, \d+ bytes','',t[0]).replace('BSP_',''); print(n)
    for l in t:
        if l.startswith('ABI'): print(re.sub(r'; registers read on entry: .*','',l).replace('stack args','args'))
        if l.startswith('virtual:') : print(l[:75])
    vas=[l[1:7] for l in t if re.match(r'^[ >][0-9A-F]{6} ',l)]
    print('\n'.join(dense(t)))
