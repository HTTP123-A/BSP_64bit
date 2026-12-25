"""Offline B20.11 single-player objective inventory. Run with python -B."""
import csv, os, re, sys
from pathlib import Path
from collections import Counter
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent / 'loc'))
import lan, strings

ov = Path(os.getenv('BSP_OVERLAY', r'D:\BSP_work\b2011\data_B2011\overlay'))
stock = Path(os.getenv('BSP_GAME', r'C:\BSP\BSP_Source\out\game_clean_b207'))
def read(path):
    p = ov / path
    return (p if p.exists() else stock / path).read_text('latin1')

def clean(s):
    return re.sub(r'"(?:\\.|[^"\\])*"|--\[\[.*?\]\]|--[^\n]*',
                  lambda m: m[0] if m[0][0]=='"' else '\n'*m[0].count('\n'), s, flags=re.S)

def blocks(s, key):
    for m in re.finditer(r'\["('+key+r')"\]\s*=\s*\{', s):
        depth = 1
        for b in re.finditer(r'"(?:\\.|[^"\\])*"|[{}]', s[m.end():]):
            depth += (b[0]=='{') - (b[0]=='}')
            if not depth:
                yield m[1], s[m.end():m.end()+b.start()]
                break

langs = ['vi','ja','zh-TW','th']
tables = {}
for code in ['en']+langs:
    base = 'englishauthentic' if code=='en' else 'bsp_'+code.lower().replace('-','_')
    t = tables[code] = {}
    for ext in (['', '0','1'] if code=='en' else ['']):
        p = ov/'lockit'/(base+'.lan'+ext)
        if p.exists():
            t.update(lan.read_lan(p))
    if code=='th':
        clusters = {int(r['code'],16):r['cluster'] for r in
                    lan.read_tsv(ov.parent/'loc_report/thai_clusters.tsv')}
        tables[code] = {k:v.translate(clusters).replace(chr(8203),'') for k,v in t.items()}

issues = []
tree = clean(read('scripts/datatables/missiontree.lua')).split('MissionTree["multiMissionInfos"]')[0]
rows = []
missions = {}
for group in re.split(r'\["groupName"\]\s*=\s*"([^"]+)"',tree)[1:]:
    if '["id"]' not in group:
        name = group
        continue
    parts = re.split(r'\["id"\]\s*=\s*"([^"]+)"',group)
    for mid, body in zip(parts[1::2],parts[2::2]):
        scene = re.search(r'\["sceneFile"\]\s*=\s*(.*?)"([^"]+)"',body)
        path = ('universe/Scenes/missions/' if scene[1] else '')+scene[2]
        try:
            stage = re.search(r'StageScript\s*=\s*S\s*"([^"]*)"',read(path))[1]
            script = 'scripts/missions/'+re.sub(r'\\+', '/',stage)+'.lua'
            lua = clean(read(script))
        except Exception as e:
            issues.append((mid,str(e)))
            script, lua = '', ''
        if mid in missions:
            raise ValueError('duplicate menu ID '+mid)
        missions[mid] = (name,script)
        lua = lua.replace('Mission.SecondaryObjectives = {', '["secondary"] = {')
        # LOMP03 appends slot 2 at detection, despite the misleading table name.
        lua = re.sub(r'Mission\.I186Objective\s*=\s*\{(\s*)\[1\]', r'["secondary"] = {\g<1>[2]', lua)
        lines = lua.splitlines()
        failures = [(i+1,x) for i,x in enumerate(lines) if 'luaObj_Failed' in x]
        completions = [(i+1,x) for i,x in enumerate(lines) if 'luaObj_Completed' in x]
        def record(kind,num,where,raw):
            key = raw.lstrip('.') if strings.KEY.match(raw) else strings.literal_id(raw)
            texts = {c:t.get(key,raw if c=='en' else '') for c,t in tables.items()}
            if where != 'hud':
                num = {('USN11','secondary'): [2,4,5], ('JM03','secondary'): [2],
                       ('JM06','secondary'): [2], ('USN19','secondary'): [7]}.get(
                           (mid,kind),list(range(1,num+1)))[num-1]
            index = str(num)+r'\b'
            if mid=='USN19' and kind=='secondary':
                index = rf'Mission\.SecondaryStatus\[{num}\]'
            calls = [str(i) for i,line in completions if re.search(
                rf'luaObj_Completed\s*\(\s*"{kind}"\s*,\s*{index}',line)]
            failed = [str(i) for i,line in failures if re.search(
                rf'luaObj_Failed\s*\(\s*"{kind}"\s*,\s*{index}',line)]
            guards = [' '.join(x.strip() for x in lines[max(0,int(n)-4):int(n)] if x.strip())
                      for n in calls+failed]
            rows.append(dict(group=name,mission=mid,kind=kind,num=num,where=where,key=key,
                             **texts,script=script,completed=','.join(calls),failed=','.join(failed),evidence=' / '.join(guards) if where=='hud' else ''))
        for field,block in blocks(body,'secondaryObjectives|hiddenObjectives|hiddenHints'):
            for i,raw in enumerate(re.findall(r'"([^"]*)"',block),1):
                if raw.strip():
                    record('secondary' if field.startswith('s') else 'hidden',i,
                           'hint' if field.endswith('Hints') else 'briefing',raw)
        for kind,block in blocks(lua,'secondary|hidden'):
            for i,entry in re.findall(r'\[(\d+)\]\s*=\s*\{([^{}]*(?:\{[^{}]*\}[^{}]*)*)\}',block):
                text = re.search(r'\["Text"\]\s*=\s*(?:"([^"]*)"|NMT\.(\w+))',entry)
                if text:
                    raw = text[1] if text[1] is not None else re.search(r'\b'+text[2]+r'\s*=\s*"([^"]+)"',lua)[1]
                    if raw.strip():
                        record(kind,int(i),'hud',raw)

        refs = set((r['kind'],r['num']) for r in rows if r['mission']==mid and r['where']=='hud')
        for k,n in re.findall(r'luaObj_(?:Add|Completed)\s*\(\s*"(secondary|hidden)"\s*,\s*(\d+)', lua):
            if (k,int(n)) not in refs:
                issues.append((mid,'unmapped '+k+' '+n))
def identity(r):
    return (r['mission'],r['kind'],r['num'])

# IJN06 and IJN10 define the same slots in two alternative objective tables.
rows = list({(identity(r),r['where'],r['key']):r for r in rows}.values())

def check(records):
    errors = set()
    available = {(identity(r),r['where']) for r in records}
    for r in records:
        item = identity(r)
        for c in ['en']+langs:
            if not r[c].strip() or r[c]==r['key'] or re.search('[\ue000-\uf8ff]',r[c]):
                errors.add((item,'missing '+c))
        if (item,'hud') not in available:
            errors.add((item,'missing HUD'))
        if r['kind']=='hidden' and (item,'hint') not in available:
            errors.add((item,'missing hint'))
    for r in rows:
        if (identity(r),r['where']) not in available:
            errors.add((identity(r),'missing '+r['where']))
    return errors

errors = check(rows)
if '--plant' in sys.argv:
    for c in ['en']+langs:
        planted = [dict(rows[0],**{c:''})]+rows[1:]
        if (identity(rows[0]),'missing '+c) not in check(planted)-errors:
            raise SystemExit('missed '+c+' plant')
    hint = next(r for r in rows if r['where']=='hint')
    if (identity(hint),'missing hint') not in check([r for r in rows if r is not hint])-errors:
        raise SystemExit('missed deleted hint')
    hud = next(r for r in rows if r['where']=='hud')
    if (identity(hud),'missing hud') not in check([r for r in rows if r is not hud])-errors:
        raise SystemExit('missed deleted HUD')
    print('Caught 5 missing texts, 1 deleted HUD and 1 deleted hint')

review = {
    ('PRCP05','hidden',1): 'Result text used as order. Fortresses empty before luaUS09MusashiKilled_WIN.',
    ('WW2DMST','secondary',1): 'Hood down and Prince of Wales dead or gone (distance >14000 or retreat time >=360 s).',
    ('WW2RPLT','secondary',1): 'Spee.Dead before escape. Running triggers the chase, not a secondary failure.',
    ('WW2SAVO','secondary',1): 'Any friendly cruiser death fails. Otherwise awarded on victory.',
    ('WW2SAVO','secondary',2): 'At least five heavy cruisers sunk before the end.',
    ('WW2TASS','secondary',1): 'At least one US cruiser sunk.',
    ('WW2TASS','secondary',2): 'Fails at two destroyer losses. Otherwise awarded on victory.',
    ('PW02','secondary',1): 'Four ammo ships sunk. Fails if three reach safety.',
    ('PW02','secondary',2): 'Black Swan death fails. Otherwise awarded on victory.',
    ('IJN01','secondary',1): 'No live entries left in Mission.B17s.',
    ('IJN28','hidden',1): 'Mission.AirStrike empty after dead aircraft removed.',
    ('EMPFL','hidden',1): 'Mission.UKCV empty.',
    ('ESMP09','hidden',1): 'Yamato kill listener still active at victory. Sinking fails the objective.',
    ('LOMP06','hidden',2): 'Mission.Cargos empty after removing dead ships.',
    ('USN19','hidden',1): 'Yamato killed while Mission.Beached is false.',
    ('JM03','secondary',2): 'Mismatch: player torpedo hit sets CleveObjOk. Sinking is unnecessary.',
    ('JM14','hidden',1): 'Broken: CheckHiddenObjective adds primary 4 when ConEscorts empty before convoy cleared.',
    ('USNRM01','hidden',1): 'Dormant: only failure paths, no activation or award.',
    ('LOMP03','secondary',2): 'Mismatch: kill listener targets I-168, not I-186.',
    ('USN10','secondary',2): 'Mismatch: dead or strictly below 75%.',
    ('ESMP01','secondary',1): 'Mismatch: 45% also counts.',
    ('WW2DMST','secondary',2): 'Mismatch: fails only below 80%.',
    ('USN19','secondary',1): 'All Ohka carrier aircraft removed from Mission.Ohka.',
    ('USN19','secondary',2): 'All scouts removed from Mission.Recon.',
    ('USN19','secondary',3): 'All destroyers removed from Mission.DD.',
    ('USN19','secondary',4): 'All submarines removed from Mission.Subs.',
    ('USN19','secondary',5): 'Mission.Liz empty and no escape.',
    ('USN19','secondary',6): 'Within 800 of AndromedaPoint or alive at Yamato phase transition.',
}
with (HERE/'objective_conditions.tsv').open() as f:
    for note in csv.DictReader(f,delimiter='\t'):
        slot = note['slot']
        item = (note['mission'], {'s':'secondary','h':'hidden'}[slot[0]], int(slot[1:]))
        if item not in {identity(r) for r in rows}:
            raise ValueError(item)
        review[item] = note['condition']
with (ov.parent/'objectives_text_changes.tsv').open(encoding='utf-8-sig') as f:
    ledger = list(csv.DictReader(f, delimiter='\t', quoting=csv.QUOTE_NONE))
hints = {identity(r) for r in rows if r['where']=='hint'}
# A HUD line and its briefing can share evidence despite different wording.
basis_by_slot = {}
for r in rows:
    for x in ledger:
        if x['mission']==r['mission'] and x['new']==r['en']:
            basis_by_slot.setdefault(identity(r),[]).append(x['basis'])
for r in rows:
    item = identity(r)
    en = r['en']
    r['what'] = 'clue' if r['where']=='hint' else ('yes' if re.search(
        r'(?i)\b(sink|kill|destroy|defend|protect|hold|keep|shoot|down|escort|capture|repel|torpedo|blow|survive|lose|save|prevent|damage|cripple|eliminate|take out|avoid|stop|hit|disable|rescue|must|leave|let|spot|get|win|meet|finish|allow|force|escape|ensure|knock|slip|reach|send|neutralize|neutralise|intercept|cripple)\b',en) else 'review')
    r['where_when'] = 'explicit' if re.search(
        r'(?i)\b(before|after|until|near|at|within|during|while|when|first|last|minutes?|seconds?|wave|north|south|east|west|island|harbou?r|bay|shore|battle|mission|off|around|by)\b',en) else 'implicit or absent'
    r['hint'] = ('yes' if item in hints else 'MISSING') if r['kind']=='hidden' else '-'
    basis = basis_by_slot.get(item,[])
    r['logic'] = review.get(item, ' / '.join(dict.fromkeys(basis)) or (
        'Inspect completion context' if r['completed'] else 'No award found'))
    if r['where']=='hud' and not r['completed']:
        issues.append((r['mission'],r['logic']))
inventory = []
for mid,(name,script) in missions.items():
    count = Counter(r['kind'] for r in rows if r['mission']==mid and r['where']=='hud')
    inventory.append(dict(group=name,mission=mid,script=script,secondary=count['secondary'],hidden=count['hidden']))
print(len(missions),Counter(r['where'] for r in rows))
print('coverage',sorted(errors))
print('logic',issues)
if '--write' in sys.argv:
    for file,data in [('objectives_audit',rows),('objectives_menu',inventory)]:
        lan.write_tsv(HERE/(file+'.tsv'),list(data[0]),data)
if errors or issues:
    sys.exit(1)
