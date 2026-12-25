"""duel.py - gunnery duels of like ships of both nations, to measure what a shell really does (data layer jpguns).
  python -B duel.py make OUT KIND [BASE]     a flight variant (scene + script in place of WW2DMST); BASE = folder whose files go in first (the changed tables)
  python -B duel.py read DIR ..              the flights of fly.py: damage per hit, hits, hull lost, who won
One flight = four duels in the corners of the map, 34 km apart (guns reach 13 km): the Japanese ship west of the other one in two, east in two (both directions).
Ships lie still, broadside on, at DIST; no torpedoes, no repair, no aircraft, same crew. Every hit is read from the engine's log ("damage model:")."""
import collections, os, re, shutil, sys
HERE = os.path.dirname(os.path.abspath(__file__)); REPO = os.path.dirname(os.path.dirname(HERE)); BASE = 'D:/BSP_work/ultra_t3data/quick_overlay'
#        Japanese (enum, class, tonnes seen in the log)  the other one             metres
KINDS = {'CA': (('Takao', 69), ('Northampton', 19), 5000), 'CB': (('Takao', 69), ('Baltimore', 295), 5000), 'B41': (('Nagato', 254), ('PACK3_Colorado', 259), 6000),
         'B36': (('Kongo', 60), ('NewYork', 13), 5000), 'B46': (('Yamato', 59), ('Iowa', 15), 7000)}
LUA = r'''--SceneFile="universe\Scenes\missions\newmis\ww2_denmark_strait.scn"
function luaPrecacheUnits() end
function luaStageInit() CreateScript("luaDuelInit") end
function luaDuelInit(this)
	Mission = this
	this.Name = "Duel" this.Party = SetParty(this, PARTY_JAPANESE)
	SetDayTime(12) SetWeather("Clear")
	DoFile("scripts/datatables/Scoring.lua")
	this.Objectives = { ["primary"] = {}, ["secondary"] = {}, ["hidden"] = {} }
	this.Pairs = {}
	for i = 1, 4 do this.Pairs[i] = { FindEntity("J" .. i), FindEntity("A" .. i) } end
	this.Start = GameTime()
	SetThink(this, "luaDuel_think")
end
function luaDuel_think(this)
	if BAL then BAL.own = { "nobody" } BAL.pilots = false end
	local t, s, live = GameTime() - this.Start, "", 0
	for i, p in ipairs(this.Pairs) do
		for k, u in ipairs(p) do
			if not u.Dead then
				if not u.Ready then u.Ready = true RepairEnable(u, false) TorpedoEnable(u, false) NavigatorStop(u) SetInvincible(u, false) end
				local foe = p[3 - k]
				if not foe.Dead then ArtilleryEnable(u, true) SetFireTarget(u, foe) else UnitHoldFire(u) end
			end
			s = s .. string.format(" %s%d=%.3f", k == 1 and "J" or "A", i, u.Dead and 0 or GetHpPercentage(u))
		end
		if not p[1].Dead and not p[2].Dead then live = live + 1 end
	end
	if t >= (this.Next or 0) then this.Next = t + 20 print(string.format("DUEL t %d%s", t, s)) end
	if live == 0 and not this.Over then this.Over = true print("DUEL end" .. s) print(string.format("BAL WW2DMST won t=%d", t)) end
	SetWait(this, 2)
end
'''


def make(out, kind, base=None):
    sys.path[:0] = [os.path.join(REPO, 'tools', 'newmis')]
    import layer as L, missions as MS
    (j, jid), (a, aid), dist = KINDS[kind]; m = dict(next(x for x in MS.MISSIONS if x['id'] == 'WW2DMST')); us = []
    MS.CLASSES[j], MS.CLASSES[a] = (jid, 'DestroyerGen', 'Japan\\SEA\\Takao-class'), (aid, 'DestroyerGen', 'USA\\SEA\\Northampton-class')
    for i, (x, z, west) in enumerate(((-17000, -17000, 1), (17000, 17000, 1), (17000, -17000, 0), (-17000, 17000, 0)), 1):
        d = -dist / 2 if west else dist / 2
        us += [MS.U('J%d' % i, j, x + d, z, 0, MS.JAPANESE, 'Japan', 'J%d' % i, player=i == 1, speed=0.0), MS.U('A%d' % i, a, x - d, z, 0, MS.ALLIED, 'USA', 'A%d' % i, speed=0.0)]
    m['units'] = us
    if os.path.isdir(out): shutil.rmtree(out)
    if base: shutil.copytree(base, out)
    for rel, text in ((L.scn_rel(m), L.scene_text(m, open(L.stage_file(BASE, 'universe/scenes/' + m['template'] + '.scn'), 'rb').read().decode('latin1'))), (L.lua_rel(m), LUA)):
        p = os.path.join(out, rel); os.makedirs(os.path.dirname(p), exist_ok=True); open(p, 'wb').write(text.encode('latin1'))
    open(os.path.join(out, 'flight.ini'), 'w', newline='\n').write('[damage_model]\nlog_hits=1000000\n')


HIT = re.compile(r'damage model: (\d+) t (.+?) part .*? mount (\w+), (\w+) (\d+) mm v \S+ fall \S+ side \S+ plate \S+ -> (\w+) x([\d.]+), hull ([\d.]+) -> ([\d.]+) \(armour ([\d.]+)\)')
def read(dirs):
    for d in dirs:
        got = collections.defaultdict(list); how = collections.defaultdict(collections.Counter); end = []
        for r in sorted(os.listdir(d)):
            p = os.path.join(d, r)
            for l in open(p + '/hits.txt', encoding='latin-1') if os.path.exists(p + '/hits.txt') else ():
                m = HIT.search(l)
                if m and int(m[5]) >= 200: k = (m[2], m[4], m[5]); got[k].append(max(0.0, float(m[9]) - float(m[10]))); how[k][m[6]] += 1
            t = open(p + '/out.txt', encoding='latin-1').read(); s = re.findall(r'DUEL (?:end|t \d+)( [^\n]*)', t)
            if s: v = {a: float(b) for a, b in re.findall(r'(\w\d)=([\d.]+)', s[-1])}; end += [(v['J%d' % i], v['A%d' % i]) for i in range(1, 5) if 'J%d' % i in v]
        print(os.path.basename(d), '- duels', len(end), 'Japan won', sum(j > a for j, a in end), 'lost', sum(j < a for j, a in end), '| hull left J %.2f A %.2f' % (sum(j for j, _ in end) / max(1, len(end)), sum(a for _, a in end) / max(1, len(end))))
        for k in sorted(got): print('   on %-14s %s %s mm: %5d hits, %6.1f a hit, all %8.0f  %s' % (*k, len(got[k]), sum(got[k]) / len(got[k]), sum(got[k]), dict(how[k].most_common(4))))


if __name__ == '__main__':
    if sys.argv[1] == 'make': make(*sys.argv[2:])
    else: read(sys.argv[2:])
