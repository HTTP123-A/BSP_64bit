"""switches.py [RESULT]: writes own/planes/switches.tsv for the automatic train from the result of linux.sh (obj/lin.txt = its output):
a module is on when all its functions are equal; functions whose cases reached under 80 % of the branch sides, or that are not equal, are off one by one."""
import os,re,glob,sys,collections
C=os.path.abspath(os.path.dirname(os.path.abspath(__file__))+'/../..'); t=open(sys.argv[1] if sys.argv[1:] else C+'/obj/lin.txt',encoding='latin1').read()
end=re.search(r'(\d+) tests, (\d+) not equal, (\d+) without',t); assert end,'the test did not come to its end'
bad={}
for a,r in re.findall(r'^([0-9A-F]{8}) \S+ \|branches (\S+) WEAK',t,re.M): bad[a]='equal, but only %s branch sides reached'%r
for w,a in re.findall(r'^(DIFF|NOCASE)\s+([0-9A-F]{8})',t,re.M): bad[a]='not equal' if w=='DIFF' else 'untested'
rows=collections.defaultdict(list); tested=set(re.findall(r'0x([0-9A-F]{6})',open(C+'/tests/writer/planes_test.cpp',encoding='utf-8').read()))
for f in sorted(glob.glob(C+'/own/planes/*.cpp')):
    for a,m in re.findall(r'\{0x([0-9A-F]{6}), "(planes_\w+)"',open(f,encoding='utf-8').read()):
        rows[m].append('00'+a)
        if a not in tested: bad['00'+a]='untested'
out=''; n=0
for m,L in rows.items():
    good=[a for a in L if a not in bad]; n+=len(good); out+='%s\ton\tequal to the exe, %d of %d functions\n'%(m,len(good),len(L))+''.join('%s\toff\t%s\n'%(a,bad[a]) for a in L if a in bad)
open(C+'/own/planes/switches.tsv','w',encoding='utf-8',newline='\n').write(out); print(n,'on,',sum(map(len,rows.values()))-n,'off')
