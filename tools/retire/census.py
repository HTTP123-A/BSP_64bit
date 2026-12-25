# census.py REPO OUTDIR ROWS_LIST [OUT] - RETIRE_GUEST.md measurement 1: every exe function -> lifted body lines (out/gen), cut status (K2 dead / G1 guest off),
# the C++ row that runs there (rows_on.py: ROWS_LIST = G64_ROWS_LIST of a flight of this tree, the game's own answer), its file and kind, a subsystem guess, static refs of the compiled lifted body
# into .rdata/.data/.bss. Needs OUT/gen and OUT/k2gen (default REPO/out) of a finished core_c.py gen+k2. Writes OUTDIR/census.tsv. Read only.
import os,re,sys,json,collections,glob
R=sys.argv[1].replace('\\','/'); O=sys.argv[2]; LIST=sys.argv[3]; G=sys.argv[4] if len(sys.argv)>4 else R+'/out'; os.makedirs(O,exist_ok=True)
sys.path.insert(0,R+'/tools/checks'); sys.path.insert(0,R+'/src/x64/clean')
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import rows_on
CLEAN=R+'/src/x64/clean'; OWN=CLEAN+'/own'
# ---- lifted bodies (all) from out/gen, and compiled ones from out/k2gen
FN=re.compile(r'^void f_([0-9A-F]{8})\(Cpu& c\) \{')
def bodies(d):
    out={}
    for p in glob.glob(d+'/g_*.cpp'):
        if p.endswith(('g_table.cpp','g_k2dead.cpp')): continue
        cur=None;n=0
        for l in open(p,encoding='utf-8',errors='replace'):
            m=FN.match(l)
            if m:
                if cur: out[cur]=n
                cur=m[1];n=0
            n+=1
        if cur: out[cur]=n
    return out
allb=bodies(G+'/gen'); live=bodies(G+'/k2gen')
dead=set(l.split()[0] for l in open(R+'/src/x64/k2/dead.txt') if l.strip())
goff=set(l.split('\t')[0] for l in open(R+'/src/x64/k2/guest_off.tsv') if l[:1].isalnum())
casc=set(l.split('\t')[0] for l in open(R+'/src/x64/k2/guest_off_cascade.tsv') if l[:1].isalnum())
# ---- rows with file: what the game says it runs (the first census read the sources for this and missed 4,100 rows)
rows_on.selftest(); rows=rows_on.load(R,LIST)
json.dump({'rows':len(rows),'kinds':collections.Counter(k for _,_,k in rows.values())},open(O+'/rows_summary.json','w'))
# ---- names / subsystem
nm={}
for l in open(R+'/tools/lifter/names/bsp_names.tsv',encoding='utf8',errors='replace'):
    p=l.rstrip('\n').split('\t')
    if len(p)>1 and re.fullmatch('[0-9a-fA-F]{8}',p[0]): nm[p[0].upper()]=p[1]
sub={}
for l in open(R+'/tools/lifter/names/names_by_subsystem.tsv',encoding='utf8',errors='replace'):
    p=l.rstrip('\n').split('\t')
    if len(p)>2 and re.fullmatch('[0-9a-fA-F]{8}',p[0]): sub[p[0].upper()]=p[1]; nm.setdefault(p[0].upper(),p[2])
gsub={}
for t in ('generated.tsv','lanec.tsv'):
    for l in open(OWN+'/'+t,encoding='utf8'):
        p=l.split('\t')
        if len(p)>3: gsub[p[0]]=p[3]
KW=[('menu',r'Screen|Menu|Hud|HUD|Dialog|Widget|Gui|GUI|Button|Lobby|Reward|Briefing|Tutorial|Font|Text(?!ure)|Layout|Tooltip|Cursor'),
    ('network',r'Multi|Net|Session|Socket|Packet|Xlive|XLive|Lobby|Sync(?!h)|Message_'),
    ('save',r'Save|Archive|Profile|Serialize|Checkpoint'),
    ('script',r'Lua|lua_|Script|luaL|luaV|luaH|luaD|luaK|luaO|luaS|luaT|luaY|luaX|luaF|luaG|luaC|luaE|luaU|luaZ|luaB|luaM'),
    ('ai',r'Ai_|AI|Bot|Pilot|Captain|Planner|Commander|Formation|Squad|Task|Order|Party'),
    ('planes',r'Plane|Air|Squadron|Flight|Hangar|Runway|Takeoff|Landing|Carrier|Deck'),
    ('ships',r'Ship|Sub(?:marine)?|Vessel|Hull|Flood|Troop|Landing|Unit|Vehicle'),
    ('weapons',r'Gun|Weapon|Bullet|Torpedo|Bomb|Missile|Rocket|Turret|Shell|Ammo|Projectile|Depth'),
    ('ocean',r'Ocean|Wave|Water|Wake|Sea|Foam'),
    ('effects',r'Effect|Particle|Smoke|Fire|Explosion|Cloud|Rain|Lightning|Tracer|Flare|PostEffect|Splash'),
    ('render',r'Render|Shader|D3D|Texture|Mesh|Draw|Shadow|Material|Light|Camera(?!Input)|Vertex|Index|Sprite|Batch|Frustum|Scene'),
    ('camera and input',r'MovCam|Camera|Input|Mouse|Key|Pad|Joystick|Rumble'),
    ('sound',r'Sound|Audio|Voice|Music|Fmod|FMOD|Sfx'),
    ('mission',r'Mission|Objective|Score|Award|Medal|Achievement|Campaign'),
    ('scene',r'Landscape|Terrain|Foliage|Island|Building|Entity|Resource|Model|Anim|Node|World|Loader|Load'),
    ('physics',r'Physics|Rigid|Collision|Dyn|Mit_|Math|Vec|Mat3|Mat4|Quat'),
    ('platform/crt',r'^_|crt|CRT|std::|Unwind|operator|memcpy|memset|str|malloc|free|alloc|Alloc|Heap|Thread|Mutex|Critical|File|Path|Vfs|VFS|Zip|Pak|Stream')]
MAPSUB={'render':'render','hud_gui':'menu','net':'network','weapon':'weapons','vfs_asset':'platform/crt','input_camera':'camera and input','ai':'ai','flight':'planes',
        'lua_script':'script','model_anim':'scene','ship_sub':'ships','app_core':'platform/crt','water_terrain':'ocean','audio':'sound','effects':'effects'}
MAPG={'scene':'scene','shared':'shared','physics':'physics','menu':'menu','ai':'ai','render':'render','effects':'effects','ships':'ships','planes':'planes','mission':'mission',
      'network':'network','save':'save','script':'script','sound':'sound','weapons':'weapons','ocean':'ocean','camera_and_input':'camera and input','camera':'camera and input','mixed':'shared'}
def subsys(a):
    n=nm.get(a,'')
    if a in gsub and gsub[a] in MAPG and MAPG[gsub[a]]!='shared': return MAPG[gsub[a]]
    for s,rx in KW:
        if n and re.search(rx,n): return s
    if a in sub and sub[a] in MAPSUB: return MAPSUB[sub[a]]
    return 'unassigned'
# ---- static image refs in compiled lifted bodies
SEC=[('rdata',0xCE2000,0xE07B24),('data',0xE08000,0xE18000),('bss',0xE18000,0x109FEDC),('rsrc',0x10A0000,0x122E0C0),('ultra',0x122F000,0x1261000)]
HEX=re.compile(r'\b0x([0-9a-fA-F]{6,8})u?\b')
refs={}
for p in glob.glob(G+'/k2gen/g_*.cpp'):
    if p.endswith(('g_table.cpp','g_k2dead.cpp')): continue
    cur=None
    for l in open(p,encoding='utf-8',errors='replace'):
        m=FN.match(l)
        if m: cur=m[1]; refs[cur]=collections.Counter(); continue
        if cur is None: continue
        for h in HEX.findall(l):
            v=int(h,16)
            for s,lo,hi in SEC:
                if lo<=v<hi: refs[cur][s]+=1; break
# ---- write table
with open(O+'/census.tsv','w',encoding='utf8') as f:
    f.write('addr\tlifted_lines\tstatus\towner_kind\towner_module\towner_file\tsubsystem\trdata\tdata\tbss\tname\n')
    for a in sorted(set(allb)|set(rows)):
        L=allb.get(a,0); fl=''
        if a in rows:
            st='own_on'; mod,fl,k=rows[a]
        elif a in goff or a in casc: st='guest_off'; k='hand'; mod=''
        elif a in dead: st='k2_dead'; k='-'; mod=''
        elif a in live: st='lifted_runs'; k='lifted'; mod=''
        else: st='no_body'; k='-'; mod=''
        r=refs.get(a,{})
        f.write('\t'.join([a,str(L),st,k,mod,fl,subsys(a),str(r.get('rdata',0)),str(r.get('data',0)),str(r.get('bss',0)),nm.get(a,'')])+'\n')
print('bodies',len(allb),'live',len(live),'dead',len(dead),'goff',len(goff),'casc',len(casc),'rows that run',len(rows))
