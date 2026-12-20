# python verdicts.py : ends at the first new verdict line of the A61 plans or a new 4888BE45 line of DX11 (state in verdicts_seen.txt). Ends 18:50
import time,re,os
P=r'C:\BSP\Battlestation Pacifics\MOD\pipeline'; S='verdicts_seen.txt'
def cur():
    o=[]
    for n in('A61M','A61N','A61NL','A61S','A61SL','A61RAW','A61T','A61H','A62L','A62RAW','A62T','A61RAWS','A63','A61TL','A61W','A63','A63W','A64L','A65','A66A','A66B','A66M','A66C','A66S','A63C','A67G','A67P','A67S','A68G','A68M','A68S','A68X','A69D','A68J','A69J','A70J','A70L','A70S','A71J','A71L','A71S','A71I','A71X','A72C','A72J','A72X','A73E','A73X'):
        f=rf'{P}\reports\AUTOTEST_{n}.md'
        if os.path.exists(f): o+=[n+' '+l.rstrip()[:230] for l in open(f,encoding='utf-8',errors='replace') if re.search(r'CLEAN|STOPPED|start-up False|LIMIT',l)]
    return o+['OK '+l.rstrip()[:600] for l in open(P+r'\MAIN_DLL_OK.txt',errors='replace') if '4888BE45' in l]
if not os.path.exists(S): open(S,'w',encoding='utf-8').write('\n'.join(cur()))
while time.strftime('%H%M')<'1850':
    seen=open(S,encoding='utf-8').read().splitlines(); new=[l for l in cur() if l not in seen]
    if new: open(S,'a',encoding='utf-8').write('\n'+'\n'.join(new)); print(time.strftime('%H:%M:%S')); print('\n'.join(new)); break
    time.sleep(10)
