"""make_ref_scene.py OUTDIR [--ref reference_tracks.csv] [--base GAME_SCRIPTS] - the REF_tracks scene again, as a test package overlay.

Writes OUTDIR/BSP64/user/scripts/missions/usn/usn_5_midway.lua = the game's USN05 script + a hook that rebuilds the 12 recorded attack
flights of reference_tracks.csv: per job the same plane class and load, the same start point and height, a stopped target ship at the
recorded ship position, the order (PilotSetTarget, the game's own) at the recorded time (wave 1 about 15 s, wave 2 about 120 s).
TEST ONLY: user\\scripts overlay of a test package (autostart USN05), never into assets. Prints the job list.
With attack_trace=1 in test.ini the exe logs every release test (ATTACK lines in guest64.log); tools/attack/trace.py reads them."""
import argparse
import csv
import os
from pathlib import Path

ap = argparse.ArgumentParser()
ap.add_argument('out')
ap.add_argument('--ref', default=str(Path(__file__).with_name('reference_tracks.csv')))
ap.add_argument('--base', default='C:/BSP/BSP_Source/out/game/scripts')
ap.add_argument('--ship', type=int, default=87, help='target ship class (87 = Japanese cargo ship, unarmed)')
a = ap.parse_args()

first = {}
for r in csv.DictReader(open(a.ref)):
    first.setdefault(int(r['job']), r)
jobs = []
for j in sorted(first):
    r = first[j]
    jobs.append((j, int(r['class']), int(r['eq']), float(r['px']), float(r['py']), float(r['pz']), float(r['sx']), float(r['sz']), float(r['t']), r['plane']))

lua = ['', '-------------------------------------------------------------------',
       '-- REF_tracks scene (TEST ONLY; tools/attack/make_ref_scene.py). Overlay user\\scripts of a test package, never into assets.',
       '-------------------------------------------------------------------',
       'function luaIntroMovie() luaIntroMovieEnd() end', 'local RFInit = luaInit', 'RF = { tgt = {}, sq = {} }',
       '-- every class the scene spawns is precached with the mission (an unprepared class fails in SpawnNew: "attempt to index a nil value", flight ATK_REF1)',
       'local RFPrecache = luaPrecacheUnits',
       'function luaPrecacheUnits() RFPrecache(); %s end' % '; '.join('PrepareClass(%d)' % c for c in sorted({a.ship} | {j[1] for j in jobs})),
       'function RFG(f, ...) local ok, v = pcall(f, ...) if ok then return v end return nil end',
       '-- job, class, equipment, plane x, y, z, ship x, z, order time (s), name',
       'RF.job = {']
for j in jobs:
    lua.append('\t{ %d, %d, %d, %.1f, %.1f, %.1f, %.1f, %.1f, %.2f },   -- %s' % j)
lua += ['}',
        'function RFSpawn(id, party, race, x, y, z, lx, lz, cb, nm, eq)',
        '\tlocal m = { ["Type"] = id, ["Name"] = nm, ["Crew"] = 1, ["Race"] = race }; if eq then m.WingCount = 1; m.Equipment = eq end',
        '\tlocal ok, e = pcall(SpawnNew, { ["party"] = party, ["groupMembers"] = { m }, ["area"] = { ["refPos"] = { x = x, y = y, z = z }, ["angleRange"] = { DEG(0), DEG(360) }, ["lookAt"] = { x = lx, y = y, z = lz } }, ["callback"] = cb,',
        '\t\t["excludeRadiusOverride"] = { ["ownHorizontal"] = 100, ["enemyHorizontal"] = 100, ["ownVertical"] = 5, ["enemyVertical"] = 5, ["formationHorizontal"] = 50 } })',
        '\tif not ok then print("RF spawn failed "..nm.." "..tostring(e)) end',
        'end',
        'function RFIdx(unit) local u = FindEntity(unit) or unit; local n = RFG(function() return u.Name end) or tostring(unit); local k = string.gsub(n, "^[A-Z]+ ", ""); return tonumber(k), u end',
        'function RFTgtUp(unit) local k, u = RFIdx(unit); if k then RF.tgt[k] = u; pcall(NavigatorStop, u); print("RF ship "..k.." t "..string.format("%.1f", GameTime())) end end',
        'function RFPlaneUp(unit) local k, u = RFIdx(unit); if not k then return end RF.sq[k] = u; print("RF plane "..k.." class "..RF.job[k][2].." eq "..RF.job[k][3].." t "..string.format("%.1f", GameTime())) end',
        'function RFOrder(k) local u, t = RF.sq[k], RF.tgt[k]; print("RF order "..k.." t "..string.format("%.1f", GameTime()).." "..tostring(u ~= nil and t ~= nil and pcall(PilotSetTarget, u, t))) end',
        'function RFWave(lo, hi)',
        '\tfor i, j in ipairs(RF.job) do if j[9] >= lo and j[9] < hi then',
        '\t\tRFSpawn(%d, PARTY_JAPANESE, 1, j[7], 0, j[8], j[7] + 3000, j[8], "RFTgtUp", "RFT "..i)' % a.ship,
        '\tend end',
        '\tRF.lo, RF.hi = lo, hi; luaDelay(RFPlanes, 3)',
        'end',
        'function RFPlanes() for i, j in ipairs(RF.job) do if j[9] >= RF.lo and j[9] < RF.hi then RFSpawn(j[2], PARTY_ALLIED, 2, j[4], j[5], j[6], j[7], j[8], "RFPlaneUp", "RFP "..i, j[3]) end end end',
        'function RFSchedule()',
        '\tlocal now = GameTime()',
        '\tluaDelay(function() RFWave(0, 60) end, math.max(1, 10 - now)); luaDelay(function() RFWave(60, 1e9) end, math.max(1, 114 - now))',
        '\tfor i, j in ipairs(RF.job) do local k = i; luaDelay(function() RFOrder(k) end, math.max(2, j[9] - now)) end',
        'end',
        'function luaInit(this) RFInit(this); print("RF hook loaded, "..table.getn(RF.job).." jobs"); luaDelay(RFSchedule, 1) end']
src = open(os.path.join(a.base, 'missions/usn/usn_5_midway.lua'), encoding='latin1').read().rstrip('\n')
d = os.path.join(a.out, 'BSP64/user/scripts/missions/usn')
os.makedirs(d, exist_ok=True)
open(os.path.join(d, 'usn_5_midway.lua'), 'w', encoding='latin1', newline='\n').write(src + '\n' + '\n'.join(lua) + '\n')
for j in jobs:
    print('\t'.join(str(x) for x in j))
