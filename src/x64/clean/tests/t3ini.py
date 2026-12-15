# boot/train3_replace.ini = boot/train2_replace.ini + what is new in the TRAIN3 library; boot/train3_safe.ini = exactly what TRAIN2a has on. Run in clean
import re
s0=open('../boot/train2_replace.ini',encoding='latin1').read().replace('\r','')
off=lambda *a:''.join('%08X=0\n'%x for x in a)
PLANES='squadron orders state control flight steering base traffic'.split(); OCEAN='spectrum settings coverage field heights under_water life environment coast sky'.split(); RENDER='pools lights geometry materials targets batches states service queue layouts fields'.split()
def make(new):
    s=s0.replace('TRAIN2 (14/12 evening)','TRAIN3'+('' if new else ', safe: exactly the parts of TRAIN2a')); n=int(new)
    for k in('physics_creation=0\n','physics_fragments=0\n'): s=s.replace(k,'')
    s=s.replace('; physics: world step, contacts, solver, shapes, rays; not all tested\n','; physics: engine, worlds, contacts, solver, pieces of a broken unit. One part: the whole or nothing\n').replace('physics=0\n','physics=0\nconvex_file=0\n',1)
    if new:
        for k,o in(('physics_trace',()),('shared_geometry',(0x85CDB0,0x85DAD0)),('shared_observers',(0x6949D0,)),('shared_tick_order',())): assert k+'=0\n' in s,k; s=s.replace(k+'=0\n',k+'=1\n'+off(*o))
    m='; places of the boot program'; assert m in s
    s=s.replace(m,'; ---- new in TRAIN3 (new: equal to the exe in their own tests, never run in a mission)\n; AI of ships: steering, path, neighbours, submarines, captains, gun fight (106 functions); ai_targets: targets of squadrons (18). If a battle stops: first ai_ships off, then ai_targets\nai_ships=%d\nai_targets=%d\n'%(n,n)+(off(0x9E9BC0,0x9F7010,0x9F7480) if new else '')+'; planes: squadrons, orders, state, input, flight model, hangar and landing\n'+''.join('planes_%s=%d\n'%(x,n) for x in PLANES)+'; sea (ocean_heights belongs to ocean_field and ocean_life: the three together) and drawing\n'+''.join('ocean_%s=%d\n'%(x,n) for x in OCEAN)+''.join('render_%s=%d\n'%(x,n) for x in RENDER)+'; ships and buildings: repair, damage, leaks, helm, failures, sinking, submarines, landing, sight\n'+''.join('ship_%s=%d\n'%(x,n) for x in 'repair damage leaks helm failures life submarine families unit_basics turning mother_ship landing buildings sight'.split())+'; scripts: screens, setup\nscript_screens=%d\nscript_setup=%d\n; medals of a mission; the saved files stay off until their writer has read real saves\nmission_achievements=%d\nmission_checkpoint=0\nmission_storage=0\nmission_storage_files=0\n'%(n,n,n)+'; a test: arguments of all our calls into the game against the exe (lines "argcheck WRONG / DOUBTFUL"), slow\nargcheck=0\n'+m)
    return s
for f,n in(('train3_replace',True),('train3_safe',False)): open('../boot/%s.ini'%f,'w',encoding='latin1',newline='\n').write(make(n))
