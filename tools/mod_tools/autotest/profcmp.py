# python profcmp.py A B : unpack two profiles (64 KB raw deflate blocks, the text is a Lua table) and compare them line by line (read only)
import sys,zlib,difflib,re
def un(f):
    b=open(f,'rb').read(); out=b''; t=b
    while t:
        for o in range(0,16):
            try:
                d=zlib.decompressobj(-15); x=d.decompress(t[o:])
                if d.eof and len(x)>8 and all(c in b'\t\n\r' or 32<=c<127 or c>127 for c in x[:200]): break
            except zlib.error: pass
        else: print('  rest not unpacked:',len(t),t[:12].hex(' ')); break
        out+=x; t=d.unused_data
    print(f[-60:],'packed',len(b),'unpacked',len(out)); return out.decode('latin1')
a=un(sys.argv[1]); b=un(sys.argv[2]) if len(sys.argv)>2 else a
A,B=a.splitlines(),b.splitlines(); print('lines',len(A),len(B),'IDENTICAL' if a==b else 'DIFFERENT')
if len(sys.argv)<3: print('braces',a.count('{'),a.count('}')); print('top keys',re.findall(r'(?m)^\t\["(\w+)"\]',a)[:60])
if a!=b:
    if sorted(A)==sorted(B): print('same lines, other order')
    d=[l for l in difflib.unified_diff(A,B,lineterm='',n=0) if not l.startswith(('---','+++'))]; print('changed lines',len(d)); print('\n'.join(d[:60]))
