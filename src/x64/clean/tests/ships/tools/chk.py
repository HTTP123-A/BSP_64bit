import re,glob
L={l.split()[0].upper() for l in open('list.txt')}
seen={}
for f in glob.glob(r'C:\BSP\Battlestation Pacifics\MOD\agents\sub\ships64\clean\own\ships\*.cpp'):
    for a,n in re.findall(r'^    \{0x([0-9A-F]+), "\w+", "(\w+)"',open(f,encoding='utf8').read(),re.M):
        if a in seen: print('twice',a)
        seen[a]=n
        if a not in L: print('not missing:',a,n)
print(len(seen), len([a for a in seen if a in L]))
