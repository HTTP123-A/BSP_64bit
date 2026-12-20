"""After the user's session with D93612A7: A/B ms, frame times, errors. Waits for the end of a session that reached a mission."""
import re,time,sys
L=r'C:\BSP\BSP_Source\out\game\bsp_ultra.log'
def last():
    try: t=open(L,errors='replace').read()
    except OSError: return ''
    i=t.rfind('bsp_ultra loaded md5 D93612A7'); return t[t.rfind('\n',0,i)+1:] if i>=0 else ''
end=time.time()+7000
while time.time()<end:
    g=last()
    if 'hook_calls' in g[-4000:] and len(re.findall('A/B ms',g))>=3 or (len(re.findall('A/B ms',g))>=0 and time.time()-__import__('os').path.getmtime(L)>60) or 'CRASH ' in g: break
    time.sleep(15)
print(time.strftime('%H:%M:%S'),'session',g[:16],'bytes',len(g)); ls=g.splitlines()
for l in [l for l in ls if re.search(r'CRASH|heapcheck_bad=[1-9]|REFUSED',l)][:6]: print(l[:300])
v=[float(m[1]) for l in ls if (m:=re.search(r'r4: last 600 frames: ([\d.]+) ms',l))]; s=sorted(v)
if s: print('frames: n',len(s),'mean %.2f p50 %.2f p90 %.2f max %.2f'%(sum(s)/len(s),s[len(s)//2],s[int(len(s)*.9)],s[-1]))
for l in [l for l in ls if 'A/B ms' in l][-2:]: print(l[:700])
for l in [l for l in ls if re.search(r'(?:frame_packet (shadow|drsh|scne|refl) \(exit|BSPCHECK (fp_shadow|driven|vfs_link|vfs_direct|pt)|particles64|ocean snap A/B|ocean snap 10s|world_mirror)',l)]: print(l[:330])
