import sys
L=sys.stdin.read().replace('\r','').split('\n'); out=[]; i=0; exe=None
txt='\n'.join(L); import re
for m in re.finditer(r'(DIFF[^\n]*)\n      exe  (.*?)\n      ours (.*?)(?=\n(?:DIFF|equal|NOCASE|\d+ tests|code|      exe))',txt,re.S):
    a,b=m[2],m[3]; k=next((k for k,(x,y) in enumerate(zip(a,b)) if x!=y),min(len(a),len(b))); print(m[1]); print('   exe  ..',a[max(0,k-260):k+160].replace('\n','|')); print('   ours ..',b[max(0,k-60):k+160].replace('\n','|'))
for l in L:
    if l.startswith(('equal','NOCASE','code','BUILD','clean/')) or ' tests,' in l or 'error' in l: print(l[:300])
