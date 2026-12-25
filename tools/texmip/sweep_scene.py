r"""sweep_scene.py OUT_LUA BASE_LUA ID:LENGTH,... [--speed 8] [--dists 2,5] [--shot 22] [--fps 60] [--theta 12] [--rho 62] [--pan 3] [--gap 700] [--side 1500] [--minlen 24]
TEST ONLY overlay for sweep_fly.sh / sweep_judge.py: up to about 20 ship classes in ONE flight on the training grounds (TRN9; BASE_LUA = the stock
community_allied.lua). At 5 s the ships are spawned in line ahead, GAP m apart, SIDE m beside the mission's own ships, and sail straight on at SPEED m/s (they hold fire, are invincible; submarines are
ordered to the surface). From 20 s the camera cuts from ship to ship: each class at every distance of DISTS (x class length, a length of at least MINLEN m),
SHOT pictures long, turning PAN degrees a second round the ship, which stays in the middle. One extra shot of the first ship before and of the last ship after
(their pictures are not judged). Log lines: 'SWEEP asked ID', 'SWEEP spawned ID', 'SWEEP order ID:DIST ...' (only classes that are there). Printed:
'BURST from secs shots'. No class is named here: the list comes from the command line."""
import argparse, re
HOOK = r'''
SweepScene = { list = { %(list)s }, units = {} }
local SweepSceneInit = luaUSN_SeaTraining
function luaUSN_SeaTraining(this)
	SweepSceneInit(this); print("SWEEP hook loaded")
	if type(AirTargets) == "table" then AirTargets.enabled = false end
	luaDelay(luaSweepSpawn, 5); luaDelay(luaSweepSurface, 9); luaDelay(luaSweepCam, 20)
end
function luaSweepSpawn()
	local at = GetPosition(Mission.Replenish or Mission.SY); local look = GetPosition(Mission.NavLookat)
	local dx, dz = look.x - at.x, look.z - at.z; local d = math.sqrt(dx * dx + dz * dz); if d < 1 then dx, dz, d = 1, 0, 1 end; dx = dx / d; dz = dz / d
	SweepScene.dx = dx; SweepScene.dz = dz; local n = #SweepScene.list
	for i, e in ipairs(SweepScene.list) do
		local s = (i - (n + 1) / 2) * %(gap)s; local pos = { x = at.x + dx * s - dz * %(side)s, y = 0, z = at.z + dz * s + dx * %(side)s }      -- in line ahead: none stands behind another in the picture
		local ok, err = pcall(SpawnNew, { ["party"] = PARTY_ALLIED,
			["groupMembers"] = { { ["Type"] = e[1], ["Name"] = "SWEEP "..i, ["Crew"] = 1, ["Race"] = USA, ["NumSlots"] = 0, ["MaxInAirPlanes"] = 0, }, },
			["area"] = { ["refPos"] = pos, ["angleRange"] = { DEG(0), DEG(0) }, ["lookAt"] = { x = pos.x + dx * 5000, y = 0, z = pos.z + dz * 5000 } },
			["callback"] = "luaSweepSpawned", ["id"] = 7000 + i,
			["excludeRadiusOverride"] = { ["ownHorizontal"] = 20, ["enemyHorizontal"] = 20, ["ownVertical"] = 5, ["enemyVertical"] = 5, ["formationHorizontal"] = 20, }, })
		print("SWEEP asked "..e[1].." "..tostring(ok))
	end
end
function luaSweepSpawned(unit)
	local u = FindEntity(unit) or unit; if type(u) ~= "table" then return end
	pcall(UnitHoldFire, u); pcall(SetInvincible, u, true); local p = GetPosition(u); local id = u.Class and u.Class.ID
	pcall(SetShipMaxSpeed, u, %(speed)s); pcall(NavigatorMoveToPos, u, { x = p.x + SweepScene.dx * 20000, y = 0, z = p.z + SweepScene.dz * 20000 }); pcall(SetShipSpeed, u, %(speed)s)
	for k, e in ipairs(SweepScene.list) do if e[1] == id and not SweepScene.units[k] then SweepScene.units[k] = u; break end end
	print("SWEEP spawned "..tostring(id))
end
function luaSweepSurface()
	for k, e in ipairs(SweepScene.list) do local u = SweepScene.units[k]; if u and not u.Dead then pcall(SetSubmarineDepthLevel, u, 0) end end
end
function luaSweepCam()
	local P, order = {}, ""
	local function shot(e, u, f)
		local r, D = %(rho)s, f * math.max(e[2], %(minlen)s)
		P[#P + 1] = { ["postype"] = "cameraandtarget", ["target"] = u, ["distance"] = D, ["theta"] = %(theta)s, ["rho"] = r, ["moveTime"] = 0 }
		P[#P + 1] = { ["postype"] = "cameraandtarget", ["target"] = u, ["distance"] = D, ["theta"] = %(theta)s, ["rho"] = r + %(turn)s, ["moveTime"] = %(secs)s }
	end
	local first, last, dists = true, nil, { %(dists)s }
	for i, e in ipairs(SweepScene.list) do local u = SweepScene.units[i]
		if u and not u.Dead then
			if first then shot(e, u, dists[#dists]); first = false end
			for _, f in ipairs(dists) do shot(e, u, f); order = order.." "..e[1]..":"..f end
			last = { e, u }
			local p = GetPosition(u); print("SWEEP at "..e[1].." "..tostring(p.x).." "..tostring(p.y).." "..tostring(p.z))
		end
	end
	if last then shot(last[1], last[2], dists[1]); P[#P]["rho"] = P[#P - 1]["rho"]; P[#P]["moveTime"] = 5 end      -- held past the end of the burst: no cut after it
	local ok, err = pcall(luaIngameMovie, P, nil, false); pcall(BlackBars, false)
	print("SWEEP cam "..tostring(ok).." "..tostring(err)); print("SWEEP order"..order)
	luaDelay(luaSweepBars, 0.2)
end
function luaSweepBars() pcall(BlackBars, false); print("SWEEP bars off") end
'''
ap = argparse.ArgumentParser(); ap.add_argument('out'); ap.add_argument('base'); ap.add_argument('classes')
for k, v in (('speed', 8), ('shot', 22), ('fps', 60), ('theta', 12), ('rho', 62), ('pan', 3), ('gap', 700), ('side', 1500), ('minlen', 24)): ap.add_argument('--' + k, type=float, default=v)
ap.add_argument('--dists', default='2,5'); a = ap.parse_args()
cl = [(int(x.split(':')[0]), float(x.split(':')[1])) for x in a.classes.split(',')]; assert len({c for c, _ in cl}) == len(cl), 'a class twice in one flight'
s = open(a.base, encoding='utf-8', errors='surrogateescape').read(); head = 'function luaPrecacheUnits()'; assert s.count(head) == 1
have = {int(x) for x in re.findall(r'(?m)^\s*PrepareClass\((\d+)\)', s)}; secs = a.shot / a.fps
s = s.replace(head, head + ''.join('\n\tPrepareClass(%d)' % c for c, _ in cl if c not in have), 1)
s = s.rstrip() + '\n' + HOOK % dict(list=', '.join('{ %d, %g }' % c for c in cl), dists=a.dists, speed=a.speed, secs='%.6f' % secs, turn='%.4f' % (a.pan * secs), theta=a.theta, rho=a.rho, gap=a.gap, side=a.side, minlen=a.minlen)
open(a.out, 'w', encoding='utf-8', errors='surrogateescape', newline='\r\n').write(s)
n = len(cl) * len(a.dists.split(',')); print('BURST 19.8 %.2f %d' % ((n + 2) * secs + 1.6, n))
