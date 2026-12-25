"""rocket_scene.py OUTDIR [--base GAME_SCRIPTS] [--saves] - planes of the AI attack stopped ships (and a building) with rockets: a test package overlay.

Writes OUTDIR/BSP64/user/scripts/missions/usn/usn_5_midway.lua (--saves: OUTDIR/scripts/missions/usn/..., the save folder of the Linux package) =
the game's USN05 script + a hook, after the pattern of make_ref_scene.py. Per job: PLANES planes of one class with a rocket load at a start height
and distance, one stopped target that holds its fire and cannot sink, and the order PilotSetTarget (the game's own; with a rocket load it becomes the
rocket attack, task 7B6A40, whose aim state is 7B5430). One job attacks a building of Midway island.
TEST ONLY, never into assets. Judge: tools/attack/rocket_judge.py on the flight's log."""
import argparse
import os

PLANES = 2
US, JP = 'PARTY_ALLIED', 'PARTY_JAPANESE'
# class and load = scripts/datatables/autoload/vehicleclasses.lua, ["Equipments"]. The game gives the rocket attack (task 7B6A40) only for rockets that
# fall before their motor starts (7B9480: IgnitionDelay > 0 in bulletclasses.lua = the Tiny Tim family, bullets 6 and 1006); a plane with small
# rockets (HVAR, R4M) strafes and lets them go by the way (9FD0E0). The last job is such a plane: its rockets never go through 7B5430
JOBS = [  # party, class, load, start height m, start distance m, name
    (US, 16, 1, 500, 2500, 'TBM Avenger, 1 Tiny Tim'),
    (US, 16, 1, 1200, 3500, 'TBM Avenger, 1 Tiny Tim'),
    (US, 923, 2, 500, 2500, 'Mosquito, 4 Tiny Tim'),
    (US, 923, 2, 1200, 3500, 'Mosquito, 4 Tiny Tim'),
    (US, 926, 4, 800, 3000, 'PBJ Mitchell, 2 Tiny Tim'),
    (US, 929, 1, 500, 3000, 'IL-10, 3 heavy rockets'),
    (US, 929, 1, 1200, 3500, 'IL-10, 3 heavy rockets'),
    (US, 931, 1, 800, 3000, 'IL-4, 3 heavy rockets'),
    (JP, 923, 2, 800, 3000, 'Mosquito, 4 Tiny Tim, Japanese side'),
    (JP, 923, 2, 800, 3000, 'Mosquito, 4 Tiny Tim, at a building'),
    (US, 102, 1, 800, 3000, 'F4U Corsair, 8 HVAR (small rockets)'),
]
LAND = 9                                                # the job that attacks the building
BUILDING = 'Headquarter 01'
SHIP = {US: 87, JP: 37}                                 # the target of a plane of that party: Japanese / US cargo ship
RACE = {US: 2, JP: 1}
SHIP_X, FIRST_Z, LANE = 14840.0, -11000.0, 2450.0       # sea east of Midway; one lane for each job
SHIPS_AT, PLANES_AT, ORDER_AT = 4, 11, 24             # mission seconds (a spawn takes 0.5 s, one after the other)


def script():
    lua = ['', '-- rocket attack scene (TEST ONLY; tools/attack/rocket_scene.py). Overlay of a test package, never into assets.',
           'function luaIntroMovie() luaIntroMovieEnd() end', 'local RKInit = luaInit', 'RK = { tgt = {}, sq = {} }', 'local RKPrecache = luaPrecacheUnits',
           'function luaPrecacheUnits() RKPrecache(); %s end' % '; '.join('PrepareClass(%d)' % c for c in sorted(set(SHIP.values()) | {j[1] for j in JOBS})),
           'function RKG(f, ...) local ok, v = pcall(f, ...) if ok then return v end return nil end',
           '-- party, race, class, load, height, distance, ship class (0: the building), ship party, ship z', 'RK.job = {']
    for i, (party, cls, eq, height, away, name) in enumerate(JOBS):
        land = i == LAND
        lua.append('\t{ %s, %d, %d, %d, %d, %d, %d, %s, %.1f },   -- %d %s' % (party, RACE[party], cls, eq, height, away, 0 if land else SHIP[party], JP if party == US else US, FIRST_Z + LANE * i, i + 1, name))
    lua += ['}',
            'function RKSpawn(id, party, race, x, y, z, lx, lz, cb, nm, eq)',
            '\tlocal m = { ["Type"] = id, ["Name"] = nm, ["Crew"] = 1, ["Race"] = race }; if eq then m.WingCount = 1; m.Equipment = eq end',
            '\tlocal ok, e = pcall(SpawnNew, { ["party"] = party, ["groupMembers"] = { m }, ["area"] = { ["refPos"] = { x = x, y = y, z = z }, ["angleRange"] = { DEG(0), DEG(360) }, ["lookAt"] = { x = lx, y = y, z = lz } }, ["callback"] = cb,',
            '\t\t["excludeRadiusOverride"] = { ["ownHorizontal"] = 60, ["enemyHorizontal"] = 60, ["ownVertical"] = 5, ["enemyVertical"] = 5, ["formationHorizontal"] = 50 } })',
            '\tif not ok then print("RK spawn failed "..nm.." "..tostring(e)) end', 'end',
            'function RKIdx(unit) local u = FindEntity(unit) or unit; local n = RKG(function() return u.Name end) or tostring(unit); local k = string.gsub(n, "^[A-Z]+ ", ""); return tonumber(k), u end',
            'function RKTgtUp(unit) local k, u = RKIdx(unit); if not k then return end RK.tgt[k] = u; pcall(NavigatorStop, u); pcall(UnitSetFireStance, u, 0); pcall(SetInvincible, u, 0.5); print("RK ship "..k.." t "..string.format("%.1f", GameTime())) end',
            'function RKPlaneUp(unit) local k, u = RKIdx(unit); if not k then return end RK.sq[k] = u; pcall(SetInvincible, u, 0.5); local j = RK.job[math.floor(k / 10)]; print("RK plane "..k.." class "..j[3].." load "..j[4].." t "..string.format("%.1f", GameTime())) end',
            'function RKShips() for i, j in ipairs(RK.job) do if j[7] == 0 then local b = FindEntity("%s"); RK.tgt[i] = b; print("RK building "..i.." "..tostring(b ~= nil)) else RKSpawn(j[7], j[8], j[8] == PARTY_JAPANESE and 1 or 2, %.1f, 0, j[9], %.1f, j[9], "RKTgtUp", "RKT "..i) end end end' % (BUILDING, SHIP_X, SHIP_X + 3000),
            'function RKPlanes() for i, j in ipairs(RK.job) do local x, z = %.1f, j[9]; if j[7] == 0 and RK.tgt[i] then local p = GetPosition(RK.tgt[i]); x, z = p.x, p.z end' % SHIP_X,
            '\tfor n = 1, %d do local side = (n - 1.5) * 300; RKSpawn(j[3], j[1], j[2], x - j[6], j[5], z + side, x, z + side, "RKPlaneUp", "RKP "..(i * 10 + n), j[4]) end end end' % PLANES,
            'function RKOrder() for k, u in pairs(RK.sq) do local t = RK.tgt[math.floor(k / 10)]; print("RK order "..k.." t "..string.format("%.1f", GameTime()).." "..tostring(t ~= nil and pcall(PilotSetTarget, u, t))) end end',
            'function RKSchedule() local now = GameTime(); luaDelay(RKShips, math.max(1, %d - now)); luaDelay(RKPlanes, math.max(4, %d - now)); luaDelay(RKOrder, math.max(8, %d - now)) end' % (SHIPS_AT, PLANES_AT, ORDER_AT),
            'function luaInit(this) RKInit(this); print("RK hook loaded, "..table.getn(RK.job).." jobs"); luaDelay(RKSchedule, 1) end']
    return lua


if __name__ == '__main__':
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('out')
    ap.add_argument('--base', default='C:/BSP/BSP_Source/out/game/scripts')
    ap.add_argument('--saves', action='store_true')
    a = ap.parse_args()
    src = open(os.path.join(a.base, 'missions/usn/usn_5_midway.lua'), encoding='latin1').read().rstrip('\n')
    d = os.path.join(a.out, '' if a.saves else 'BSP64/user', 'scripts/missions/usn')
    os.makedirs(d, exist_ok=True)
    with open(os.path.join(d, 'usn_5_midway.lua'), 'w', encoding='latin1', newline='\n') as f:
        f.write(src + '\n' + '\n'.join(script()) + '\n')
    for i, j in enumerate(JOBS):
        print(i + 1, *j, sep='\t')
