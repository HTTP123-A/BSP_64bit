r"""flicker_scene.py - TEST ONLY overlay for a flight: ships at rest in a row on the training grounds (TRN9), a script camera that holds still on
them, so a burst of consecutive frames shows only what the renderer changes from frame to frame (shimmer), not motion.
  python -B flicker_scene.py OUT_LUA CLASS,CLASS,... [--gap 140] [--dist 420] [--theta 9] [--rho 70] [--hold 60]
Writes a copy of the stock community_allied.lua (mission TRN9) with a hook at the end, for a flight package's BSP64\user\scripts\missions\
traininggrounds\ (never into assets or out\game). Timeline (mission clock): 6 s the classes are spawned at Replenish, GAP m apart along the line
to NavLookat, all stopped (NavigatorStop) and AirTargets off; 16 s the camera moves (2 s) to the middle ship (distance DIST, elevation THETA,
round the ship RHO degrees) and holds HOLD s. Burst from 24 s: W4060_BURST=24:4:1 (every frame of 4 s).
Ships hold fire and are invincible (no smoke); the movie's black bars (film grain) are switched off 1 s after the camera starts.
Engine log lines: 'FLICKERSCENE spawned <class>', 'FLICKERSCENE cam true', 'FLICKERSCENE bars off true'."""
import argparse, os

BASE = os.environ.get('BSP_GAME', r'C:\BSP\BSP_Source\out\game') + r'\scripts\missions\traininggrounds\community_allied.lua'

HOOK = r'''
-------------------------------------------------------------------
-- FLICKERSCENE hook (shimmer 23.12). TEST ONLY, flight overlay user\scripts. Never into assets.
-------------------------------------------------------------------
FlickerScene = { list = { %(list)s }, gap = %(gap)s, dist = %(dist)s, theta = %(theta)s, rho = %(rho)s, hold = %(hold)s, units = {} }
local FlickerSceneInit = luaUSN_SeaTraining
function luaUSN_SeaTraining(this)
	FlickerSceneInit(this)
	print("FLICKERSCENE hook loaded")
	if type(AirTargets) == "table" then AirTargets.enabled = false end
	luaDelay(luaFlickerSceneSpawn, 6)
	luaDelay(luaFlickerSceneCam, 16)
end

function luaFlickerSceneSpawn()
	local at = GetPosition(Mission.Replenish or Mission.SY)
	local look = GetPosition(Mission.NavLookat)
	local dx, dz = look.x - at.x, look.z - at.z
	local d = math.sqrt(dx * dx + dz * dz); if d < 1 then dx, dz, d = 1, 0, 1 end
	local n = #FlickerScene.list
	for i, cls in ipairs(FlickerScene.list) do
		local s = (i - (n + 1) / 2) * FlickerScene.gap
		local pos = { x = at.x - dz / d * s, y = 0, z = at.z + dx / d * s }      -- abreast: the row runs across the line to NavLookat
		local lk = { x = pos.x + dx / d * 5000, y = 0, z = pos.z + dz / d * 5000 }
		local ok, err = pcall(SpawnNew, {
			["party"] = PARTY_ALLIED,
			["groupMembers"] = { { ["Type"] = cls, ["Name"] = "FLICKER "..cls, ["Crew"] = 1, ["Race"] = USA, ["NumSlots"] = 0, ["MaxInAirPlanes"] = 0, }, },   -- carriers: AirOps_LoadFromScene reads NumSlots with no null check (Essex 256 crashed without it, Linux lane 23.12); other classes ignore the keys
			["area"] = { ["refPos"] = pos, ["angleRange"] = { DEG(0), DEG(0) }, ["lookAt"] = lk },
			["callback"] = "luaFlickerSceneSpawned",
			["excludeRadiusOverride"] = { ["ownHorizontal"] = 20, ["enemyHorizontal"] = 20, ["ownVertical"] = 5, ["enemyVertical"] = 5, ["formationHorizontal"] = 20, },
		})
		print("FLICKERSCENE spawn asked "..cls.." "..tostring(ok).." "..tostring(err))
	end
end

function luaFlickerSceneSpawned(unit)
	local u = FindEntity(unit) or unit
	if type(u) ~= "table" then return end
	pcall(NavigatorStop, u); pcall(UnitHoldFire, u); pcall(SetInvincible, u, true)   -- no gun smoke / damage in the frames
	table.insert(FlickerScene.units, u)
	print("FLICKERSCENE spawned "..tostring(u.Class and u.Class.ID))
end

function luaFlickerSceneCam()
	local U = FlickerScene.units
	if #U == 0 then print("FLICKERSCENE cam: no unit") return end
	for _, u in ipairs(U) do pcall(NavigatorStop, u); pcall(UnitHoldFire, u) end
	local mid = U[math.floor((#U + 1) / 2)]
	for _, u in ipairs(U) do if u.Class and u.Class.ID == FlickerScene.list[math.floor((#FlickerScene.list + 1) / 2)] then mid = u end end
	local P = {
		{ ["postype"] = "cameraandtarget", ["target"] = mid, ["distance"] = FlickerScene.dist, ["theta"] = FlickerScene.theta, ["rho"] = FlickerScene.rho, ["moveTime"] = 2 },
		{ ["postype"] = "cameraandtarget", ["target"] = mid, ["distance"] = FlickerScene.dist, ["theta"] = FlickerScene.theta, ["rho"] = FlickerScene.rho, ["moveTime"] = FlickerScene.hold },
	}
	local ok, err = pcall(luaIngameMovie, P, nil, false)
	print("FLICKERSCENE cam "..tostring(ok).." "..tostring(err).." units "..#U)
	luaDelay(luaFlickerSceneBars, 1)
end

function luaFlickerSceneBars()       -- the movie's black bars bring the film look (grain, scratches): off, it changes every frame
	local ok, err = pcall(BlackBars, false)
	print("FLICKERSCENE bars off "..tostring(ok).." "..tostring(err))
end
'''


def main():
    ap = argparse.ArgumentParser(); ap.add_argument('out'); ap.add_argument('classes')
    for k, v in (('gap', 140), ('dist', 420), ('theta', 9), ('rho', 70), ('hold', 60)): ap.add_argument('--' + k, type=float, default=v)
    a = ap.parse_args(); cl = [int(c) for c in a.classes.split(',')]
    s = open(BASE, encoding='utf-8', errors='surrogateescape').read()
    head = 'function luaPrecacheUnits()'; assert s.count(head) == 1, 'no luaPrecacheUnits in ' + BASE
    import re
    have = {int(x) for x in re.findall(r'(?m)^\s*PrepareClass\((\d+)\)', s)}
    s = s.replace(head, head + ''.join('\n\tPrepareClass(%d)\t\t-- FLICKERSCENE' % c for c in cl if c not in have), 1)
    s = s.rstrip() + '\n' + HOOK % dict(list=', '.join(map(str, cl)), gap=a.gap, dist=a.dist, theta=a.theta, rho=a.rho, hold=a.hold)
    os.makedirs(os.path.dirname(os.path.abspath(a.out)), exist_ok=True)
    open(a.out, 'w', encoding='utf-8', errors='surrogateescape', newline='\r\n').write(s)
    print('FLICKERSCENE overlay', a.out, cl)


if __name__ == '__main__':
    main()
