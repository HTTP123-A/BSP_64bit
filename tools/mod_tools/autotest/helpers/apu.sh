# apu.sh PATCH MESSAGE : apply with 3-way; conflict blocks keep both sides (only additions side by side); shows them for review
git apply --3way --index --binary "$1" > /tmp/apu.txt 2>&1 || true; F=$(git diff --name-only --diff-filter=U)
python - $F <<'P'
import sys,re
for p in sys.argv[1:]:
    b=open(p,'rb').read(); n=0
    def f(m):
        global n; n+=1; o,t=m[1],m[2]; print('--',p,'\nOURS:\n'+o.decode('utf8','replace')[:900]+'THEIRS:\n'+t.decode('utf8','replace')[:900]); 
        if p.endswith(('.cpp','.h')) and o.strip() and t.strip(): print('!! CODE CONFLICT, merge by hand:',p); return m[0]
        return o+t
    b=re.sub(rb'<<<<<<< [^\n]*\n(.*?)(?:\|\|\|\|\|\|\| [^\n]*\n.*?)?=======\r?\n(.*?)>>>>>>> [^\n]*\n',f,b,flags=re.S); open(p,'wb').write(b)
P
echo "conflict files: $F"; grep -E "^error" /tmp/apu.txt
