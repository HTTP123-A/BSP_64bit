import re,sys
def t(l): h,m,s=l[1:13].split(':'); return int(h)*3600+int(m)*60+float(s)
for f in sys.argv[1:]:
    s=None; o=[]; name=''
    for l in open(f,errors='replace'):
        if '] auto: start mission' in l: s=t(l); name=l.split('start mission ')[1].split()[0]
        elif s and '] auto: game state' in l and '-> 13' in l: o.append(f'{name} {t(l)-s:.1f}s'); s=None
    print(f,o)
