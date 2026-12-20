"""Ship-model photo tour overlay (17/12, item "Model tau: hinh + vat lieu"). TEST ONLY: writes a copy of community_allied.lua
(mission TRN9) for a train's BSP64\\user\\scripts overlay. Never into assets or out\\game.
The hook spawns the listed classes one after another (every STEP game seconds, first at 3 s) at "Replenish" for PLAYER_1 and
selects each, so the camera follows it; the probe steps take the same shots per ship on a fixed clock.
python make_ship_tour_overlay.py <out_lua> <step_s> <class>,<class>,... [nokill]
  pNNN = plane; tNNN = enemy TARGET ship spawned 1500 m ahead of the current own ship, facing away (stern towards us), both stopped,
  the own ship gets SetFireTarget on it and the target hp is printed every 3 s (A26 stern hits). The player stays in the own ship.
  cam: no player switch, no Kill: each unit is spawned and filmed by a script camera (luaIngameMovie, polar poses around the unit,
  distance from ShipTour.dist); planes get gear down, then PilotBomb on the target (bomb bay). Steps: see HOOK_CAM.
  rawkill: Kill(u, true) of the ship the player still sits in, no HQ step (proof of the hudkill 651800 hardening; crashes builds without it).
  cammast: as cam, ships filmed from higher and farther (masts, A22); a plane after a target makes it a far, unfired target (bomb run).
  camplane: as cam, the plane is also given to the player with input on, so the probe's Shift opens the bomb bay under the script camera.
  camwake (lane B 17/12, ship wake): as cam, the ship runs at full speed along NavLookat (no stop), the movie starts 40 s after the
  spawn: low stern quarter, side, other quarter, then a hard turn to starboard ordered at 19 s of the movie, filmed from the outer side and astern.
  nokill: earlier tour ships are never removed (17/12: Kill(u,true) can crash the HUD, separate fix); the player goes to the HQ first.
"""
import sys

BASE = r"C:\BSP\BSP_Source\out\game\scripts\missions\traininggrounds\community_allied.lua"

HOOK = r'''
-------------------------------------------------------------------
-- SHIPTOUR hook (17/12/2026, ship-model tour). TEST ONLY, train overlay user\scripts. Never into assets.
-------------------------------------------------------------------
ShipTour = { list = { %(list)s }, step = %(step)d, k = 0, planes = { %(planes)s }, targets = { %(targets)s }, nokill = %(nokill)s, rawkill = %(rawkill)s }
local ShipTourInit = luaUSN_SeaTraining
function luaUSN_SeaTraining(this)
	ShipTourInit(this)
	print("SHIPTOUR hook loaded")
	luaDelay(luaShipTourNext, 3)
end

function luaShipTourNext()
	ShipTour.k = ShipTour.k + 1
	local cls = ShipTour.list[ShipTour.k]
	if not cls then print("SHIPTOUR done") return end
	-- the player leaves only a ship that is gone: the last tour ship is removed (Kill(u, true) like the missions do), the mission
	-- puts the player at the HQ (luaNoPlayer) and the new ship is selected from there (as the MSLTEST Burke at the start)
	if ShipTour.targets[ShipTour.k] then
		luaShipTourTarget()
	elseif ShipTour.nokill and type(ShipTour.want) == "table" then
		ShipTour.want = nil
		luaShipTourToHq()
		print("SHIPTOUR nokill: player to HQ, old ship stays")
		luaDelay(luaShipTourSpawn, 3)
	elseif type(ShipTour.want) == "table" and not ShipTour.want.Dead then
		-- 17/12: Kill(u, true) of the Typhoon while the player sat in it = guest fault C0000005 (read 6C8): the player goes to the HQ first
		ShipTour.old = ShipTour.want
		ShipTour.want = nil
		-- as the mission's luaNoPlayer: the HQ role first, else SetSelectedUnit(HQ) does nothing and the sub HUD (screen 47h,
		-- HudUnitView 651800) stays up. The exe's 651800 reads [unit+6C8] with no check, its observer 6502D0 zeroes the unit on
		-- Kill and the HUD mode change is only a request (4CC460, applied by 6840F0): the original game crashes the same way.
		if ShipTour.rawkill then
			-- rawkill: proof of the 651800 hardening (hudkill d53ca2810): Kill the sub the player still sits in, as the A2/A3 crash did
			print("SHIPTOUR rawkill: removing "..ShipTour.old.Class.ID.." with the player in it")
			ShipTour.removeTries = 99
			luaDelay(luaShipTourRemove, 2)
		else
		luaShipTourToHq()
		print("SHIPTOUR player to HQ before removing "..ShipTour.old.Class.ID)
		ShipTour.removeTries = 0
		luaDelay(luaShipTourRemove, 2)
		end
		luaDelay(luaShipTourSpawn, 5)
	else
		luaShipTourSpawn()
	end
	luaDelay(luaShipTourNext, ShipTour.step)
end

function luaShipTourTarget()
	local own = ShipTour.want
	local cls = ShipTour.list[ShipTour.k]
	if type(own) ~= "table" or own.Dead then print("SHIPTOUR target: no own ship") return end
	local p = GetPosition(own)
	local l = GetPosition(Mission.NavLookat)
	local dx, dz = l.x - p.x, l.z - p.z
	local d = math.sqrt(dx * dx + dz * dz)
	if d < 1 then dx, dz, d = 0, 1, 1 end
	local tp = { x = p.x + dx / d * 1500, y = p.y, z = p.z + dz / d * 1500 }
	local far = { x = p.x + dx / d * 5000, y = p.y, z = p.z + dz / d * 5000 }
	pcall(NavigatorStop, own)
	local ok, err = pcall(SpawnNew, {
		["party"] = PARTY_JAPANESE,
		["groupMembers"] = { { ["Type"] = cls, ["Name"] = "TARGET "..cls, ["Crew"] = 1, ["Race"] = JAPAN, }, },
		["area"] = { ["refPos"] = tp, ["angleRange"] = { DEG(0), DEG(0) }, ["lookAt"] = far },
		["callback"] = "luaShipTourTargetSpawned",
		["excludeRadiusOverride"] = { ["ownHorizontal"] = 50, ["enemyHorizontal"] = 50, ["ownVertical"] = 5, ["enemyVertical"] = 5, ["formationHorizontal"] = 50, },
	})
	print("SHIPTOUR target class "..cls.." spawn asked "..tostring(ok).." "..tostring(err))
end

function luaShipTourTargetSpawned(unit)
	local t = FindEntity(unit) or unit
	if type(t) ~= "table" then print("SHIPTOUR target spawn odd") return end
	ShipTour.target = t
	pcall(NavigatorStop, t)
	pcall(UnitHoldFire, t)
	local own = ShipTour.want
	local okF, errF = pcall(SetFireTarget, own, t)
	print("SHIPTOUR target spawned "..t.Class.ID.." fire "..tostring(okF).." "..tostring(errF))
	luaDelay(luaShipTourTargetHp, 3)
end

function luaShipTourTargetHp()
	local t = ShipTour.target
	if type(t) ~= "table" then return end
	if t.Dead then print("SHIPTOUR target hp dead") return end
	local ok, hp = pcall(GetHpPercentage, t)
	print("SHIPTOUR target hp "..tostring(hp))
	pcall(NavigatorStop, t)
	luaDelay(luaShipTourTargetHp, 3)
end

function luaShipTourToHq()
	if not Mission.HQ then return end
	pcall(SetRoleAvailable, Mission.HQ, EROLF_ALL, PLAYER_1)
	pcall(SetSelectedUnit, Mission.HQ)
	pcall(ForceSelectUnit)
end

function luaShipTourRemove()
	local u = ShipTour.old
	if type(u) == "table" and not u.Dead then
		-- never Kill the unit the player still sits in (see luaShipTourNext); the HUD switch lands at the end of a frame
		local okS, sel = pcall(GetSelectedUnit)
		if not ShipTour.rawkill and okS and type(sel) == "table" and sel.Name == u.Name then
			ShipTour.removeTries = (ShipTour.removeTries or 0) + 1
			if ShipTour.removeTries > 5 then print("SHIPTOUR remove SKIPPED "..u.Class.ID.." (player still in it)") ShipTour.old = nil return end
			luaShipTourToHq()
			luaDelay(luaShipTourRemove, 1)
			return
		end
		local okK, errK = pcall(Kill, u, true)
		print("SHIPTOUR removed "..u.Class.ID.." "..tostring(okK).." "..tostring(errK))
	end
	ShipTour.old = nil
end

function luaShipTourSpawn()
	local cls = ShipTour.list[ShipTour.k]
	local at = Mission.Replenish or Mission.SY
	local pos = GetPosition(at)
	local member = { ["Type"] = cls, ["Name"] = "TOUR "..cls, ["Crew"] = 1, ["Race"] = USA, }
	if ShipTour.planes[cls] then
		member = { ["Type"] = cls, ["Name"] = "TOUR "..cls, ["Crew"] = 2, ["Race"] = USA, ["WingCount"] = 1, ["Velocity"] = 300.0, ["Equipment"] = 1, }
		pos.y = 400
	end
	local ok, err = pcall(SpawnNew, {
		["party"] = PARTY_ALLIED,
		["groupMembers"] = { member, },
		["area"] = { ["refPos"] = pos, ["angleRange"] = { DEG(0), DEG(360) }, ["lookAt"] = GetPosition(Mission.NavLookat) },
		["callback"] = "luaShipTourSpawned",
		["excludeRadiusOverride"] = { ["ownHorizontal"] = 400, ["enemyHorizontal"] = 400, ["ownVertical"] = 5, ["enemyVertical"] = 5, ["formationHorizontal"] = 100, },
	})
	print("SHIPTOUR "..ShipTour.k.." class "..cls.." spawn asked "..tostring(ok).." "..tostring(err))
end

function luaShipTourSpawned(unit)
	local u = FindEntity(unit) or unit
	print("SHIPTOUR spawned "..tostring(type(u) == "table" and u.Class and u.Class.ID))
	if type(u) == "table" then
		ShipTour.want = u
		ShipTour.tries = 0
		pcall(SetRoleAvailable, u, EROLF_ALL, PLAYER_1)
		luaDelay(luaShipTourSelect, 1)
	end
end

-- the player is moved into the new ship: direct select first; after 2 failed tries through the HQ, as the mission's own luaNoPlayer does
function luaShipTourSelect()
	local u = ShipTour.want
	if type(u) ~= "table" or u.Dead then return end
	local okS, sel = pcall(GetSelectedUnit)
	if okS and type(sel) == "table" and sel.Name == u.Name then print("SHIPTOUR selected "..u.Class.ID.." after "..ShipTour.tries) return end
	ShipTour.tries = ShipTour.tries + 1
	if ShipTour.tries > 10 then print("SHIPTOUR select FAILED "..u.Class.ID) return end
	if ShipTour.tries > 2 and Mission.HQ then
		pcall(SetSelectedUnit, Mission.HQ)
		pcall(ForceSelectUnit)
	end
	pcall(SetRoleAvailable, u, EROLF_ALL, PLAYER_1)
	pcall(SetSelectedUnit, u)
	pcall(ForceSelectUnit)
	luaDelay(luaShipTourSelect, 1)
end
'''


HOOK_CAM = r'''
-------------------------------------------------------------------
-- SHIPTOUR cam hook (17/12/2026, ship-model close-ups). TEST ONLY, train overlay user\scripts. Never into assets.
-- Unit k is spawned at 13 + STEP*(k-1) s; its movie starts 6 s later: poses of 7 s (2 s blend + 5 s hold), see POSES.
-------------------------------------------------------------------
ShipTour = { list = { %(list)s }, step = %(step)d, k = 0, planes = { %(planes)s }, targets = { %(targets)s },
	wakeL = { [15] = 270, [23] = 115, [969] = 154 },
	nofire = %(nofire)s, dist = { [969] = 55, [978] = 60, [1012] = 55, [992] = 80, [988] = 30, [990] = 9, [991] = 9, [113] = 16 } }
local ShipTourInit = luaUSN_SeaTraining
function luaUSN_SeaTraining(this)
	ShipTourInit(this)
	print("SHIPTOUR cam hook loaded")
	ShipTour.mast = %(mast)s
	ShipTour.selplane = %(selplane)s
	ShipTour.far = %(far)s
	ShipTour.flylog = %(flylog)s
	if %(noair)s and AirTargets then AirTargets.enabled = false; print("SHIPTOUR AirTargets (enemy practice fighters) off") end
	ShipTour.wake = %(wake)s
	luaDelay(luaShipTourNext, 13)
end

function luaShipTourNext()
	ShipTour.k = ShipTour.k + 1
	local cls = ShipTour.list[ShipTour.k]
	if not cls then print("SHIPTOUR done") return end
	if ShipTour.targets[ShipTour.k] then luaShipTourTarget() else luaShipTourSpawn() end
	if not ShipTour.flylog then luaDelay(luaShipTourCam, ShipTour.wake and 40 or 6) end
	luaDelay(luaShipTourNext, ShipTour.step)
end

function luaShipTourPose(u, d, th, rho, hold)
	return { ["postype"] = "cameraandtarget", ["target"] = u, ["distance"] = d, ["theta"] = th, ["rho"] = rho, ["moveTime"] = hold }
end

function luaShipTourCam()
	local k = ShipTour.k
	local cls = ShipTour.list[k]
	local u = ShipTour.targets[k] and ShipTour.target or ShipTour.cur
	if type(u) ~= "table" or u.Dead then print("SHIPTOUR cam: no unit for "..tostring(cls)) return end
	local d = ShipTour.dist[cls] or 50
	local P = {}
	local function add(th, rho, hold) P[#P + 1] = luaShipTourPose(u, d * (hold.f or 1), th, rho, 2); P[#P + 1] = luaShipTourPose(u, d * (hold.f or 1), th, rho, hold.t) end
	if ShipTour.targets[k] then          -- A26: stern and bow of the target while the own ship fires, 12 s each, then wide
		add(8, 0, { t = 10 }); add(8, 180, { t = 10 }); add(15, 150, { t = 8, f = 2 })
	elseif ShipTour.planes[cls] then     -- gear down: below, side, front-below, rear-below; then bomb run
		add(-25, 90, { t = 5 }); add(5, 90, { t = 5 }); add(-20, 30, { t = 5 }); add(-30, 200, { t = 5 })
		add(-35, 120, { t = 5 }); add(-35, 60, { t = 5 }); add(-10, 270, { t = 5 }); add(-35, 160, { t = 5 }); add(-35, 20, { t = 5 }); add(-40, 100, { t = 5 }); add(-40, 80, { t = 5 }); add(-15, 90, { t = 5 }); add(-40, 140, { t = 5 })
		if not ShipTour.selplane then luaDelay(luaShipTourBomb, 30) end
	elseif ShipTour.wake then            -- wake (lane B 17/12): distance in ship lengths; theta = elevation, rho = round the unit (180 = astern)
		local L = ShipTour.wakeL[cls] or 150
		local function addL(th, rho, t, f) P[#P + 1] = luaShipTourPose(u, L * f, th, rho, 2); P[#P + 1] = luaShipTourPose(u, L * f, th, rho, t) end
		addL(5, 150, 5, 1.1)             -- low stern quarter (port)
		addL(6, 90, 4, 0.9)              -- side, bow wave and waterline band
		addL(7, 205, 4, 1.0)             -- low stern quarter (starboard): stern wash, first lengths of trail
		addL(12, 235, 12, 1.4)           -- the hard turn (rudder ordered at the start of this pose), outer side
		addL(30, 180, 6, 2.2)            -- astern, high: the turn's trail
		luaDelay(luaShipTourTurn, 19)
	else                                 -- mast close-ups (A22), stern low (A8/A26)
		if ShipTour.mast then add(40, 90, { t = 5, f = 2 }); add(40, 45, { t = 5, f = 2 }); add(40, 225, { t = 5, f = 2 }); add(15, 90, { t = 5, f = 2.6 })
		else add(12, 90, { t = 5 }); add(28, 45, { t = 5 }); add(28, 225, { t = 5 }); add(6, 180, { t = 5 }) end
	end
	local ok, err = pcall(luaIngameMovie, P, nil, false)
	if ShipTour.selplane and ShipTour.planes[cls] then pcall(EnableInput, true); luaDelay(luaShipTourGearUp, 30) end
	print("SHIPTOUR cam "..tostring(cls).." poses "..(#P / 2).." "..tostring(ok).." "..tostring(err))
end

function luaShipTourLog()      -- flylog: the spawned plane once a second (position, speed, rotation, hp), no camera, no orders
	local u = ShipTour.cur
	ShipTour.lt = (ShipTour.lt or 0) + 1
	if type(u) ~= "table" or u.Dead then print("SHIPTOUR flylog t="..ShipTour.lt.." unit dead/gone") return end
	local function g(f, ...) local ok, v = pcall(f, ...) if ok then return v end return nil end
	local p = g(GetPosition, u); local r = g(GetRotation, u); local sp = g(GetEntitySpeed, u); local hp = g(GetHpPercentage, u)
	local function f3(v) if type(v) ~= "table" then return tostring(v) end return string.format("%%.1f %%.1f %%.1f", v.x or 0, v.y or 0, v.z or 0) end
	print("SHIPTOUR flylog t="..ShipTour.lt.." pos "..f3(p).." rot "..f3(r).." speed "..tostring(sp).." hp "..tostring(hp))
	if ShipTour.lt < 90 then luaDelay(luaShipTourLog, 1) end
end

function luaShipTourGearUp()
	local u = ShipTour.cur
	if type(u) == "table" and not u.Dead then pcall(SetPlaneGears, u, GEARS_AUTO); print("SHIPTOUR plane gear auto (player Shift now)") end
end

function luaShipTourBomb()
	local u = ShipTour.cur
	if type(u) ~= "table" or u.Dead then return end
	if ShipTour.far then local ok, err = pcall(SetPlaneGears, u, GEARS_DOWN); print("SHIPTOUR plane gear down (far) "..tostring(ok).." "..tostring(err)) return end
	if type(ShipTour.target) ~= "table" or ShipTour.target.Dead then   -- no target: gear up for the retracted close-ups
		local ok, err = pcall(SetPlaneGears, u, GEARS_UP); print("SHIPTOUR plane gear up "..tostring(ok).." "..tostring(err)) return
	end
	pcall(SetPlaneGears, u, GEARS_AUTO)
	if type(ShipTour.target) == "table" and not ShipTour.target.Dead then
		local ok, err = pcall(PilotBomb, u, ShipTour.target)
		print("SHIPTOUR plane bomb run "..tostring(ok).." "..tostring(err))
	end
end

function luaShipTourSpawn()
	local cls = ShipTour.list[ShipTour.k]
	local at = Mission.Replenish or Mission.SY
	local pos = GetPosition(at)
	local member = { ["Type"] = cls, ["Name"] = "TOUR "..cls, ["Crew"] = 1, ["Race"] = USA, }
	if ShipTour.planes[cls] then
		member = { ["Type"] = cls, ["Name"] = "TOUR "..cls, ["Crew"] = 2, ["Race"] = USA, ["WingCount"] = 1, ["Velocity"] = 200.0, ["Equipment"] = 1, }
		pos.y = 300
		if type(ShipTour.target) == "table" and not ShipTour.target.Dead then pos = GetPosition(ShipTour.target); pos.x = pos.x + 3000; pos.y = 300 end
	end
	local look = GetPosition(Mission.NavLookat)
	if ShipTour.far and ShipTour.planes[cls] then   -- far from the enemy AA: 6 km behind the spawn point, flying away from NavLookat
		local dx, dz = pos.x - look.x, pos.z - look.z
		local d = math.sqrt(dx * dx + dz * dz)
		if d < 1 then dx, dz, d = 1, 0, 1 end
		pos.x = pos.x + dx / d * 6000; pos.z = pos.z + dz / d * 6000; pos.y = 1500   -- high: SHIPCAM_J 15:44 the gear-down AI dived into the sea in 24 s
		look = GetPosition(at); look.x = pos.x + dx / d * 20000; look.z = pos.z + dz / d * 20000; look.y = 1500
		print("SHIPTOUR far plane spawn "..math.floor(pos.x).." "..math.floor(pos.z))
	end
	local ok, err = pcall(SpawnNew, {
		["party"] = PARTY_ALLIED,
		["groupMembers"] = { member, },
		["area"] = { ["refPos"] = pos, ["angleRange"] = { DEG(0), DEG(360) }, ["lookAt"] = look },
		["callback"] = "luaShipTourSpawned",
		["excludeRadiusOverride"] = { ["ownHorizontal"] = 400, ["enemyHorizontal"] = 400, ["ownVertical"] = 5, ["enemyVertical"] = 5, ["formationHorizontal"] = 100, },
	})
	print("SHIPTOUR "..ShipTour.k.." class "..cls.." spawn asked "..tostring(ok).." "..tostring(err))
end

function luaShipTourSpawned(unit)
	local u = FindEntity(unit) or unit
	print("SHIPTOUR spawned "..tostring(type(u) == "table" and u.Class and u.Class.ID))
	if type(u) ~= "table" then return end
	ShipTour.cur = u
	if ShipTour.planes[u.Class.ID] then
		if ShipTour.selplane then pcall(SetRoleAvailable, u, EROLF_ALL, PLAYER_1); pcall(SetSelectedUnit, u); pcall(ForceSelectUnit); print("SHIPTOUR plane selected for the player (Shift = bay)") end
		local g = ShipTour.far and GEARS_UP or GEARS_DOWN    -- far: gear UP first (the retracted close-ups), lowered at +30 s
		local ok, err = pcall(SetPlaneGears, u, g)
		print("SHIPTOUR plane gear "..(ShipTour.far and "up" or "down").." "..tostring(ok).." "..tostring(err))
		if ShipTour.flylog then luaDelay(luaShipTourLog, 1) end
	elseif ShipTour.wake then
		ShipTour.own = u
		luaShipTourAhead(u, 8000)
	else
		ShipTour.own = u
		pcall(NavigatorStop, u)
	end
end

-- wake: full speed along NavLookat (spawn heading), later a hard turn to starboard (a point 600 m abeam, then 8 km on)
function luaShipTourAhead(u, R)
	local p = GetPosition(u)
	local l = GetPosition(Mission.NavLookat)
	local dx, dz = l.x - p.x, l.z - p.z
	local d = math.sqrt(dx * dx + dz * dz)
	if d < 1 then dx, dz, d = 0, 1, 1 end
	ShipTour.dir = { x = dx / d, z = dz / d }
	pcall(NavigatorSetAvoidLandCollision, u, false)
	pcall(SetShipSpeed, u, GetShipMaxSpeed(u))
	local ok, err = pcall(NavigatorMoveToPos, u, { ["x"] = p.x + dx / d * R, ["y"] = 0, ["z"] = p.z + dz / d * R })
	print("SHIPTOUR wake ahead "..tostring(ok).." "..tostring(err))
end

function luaShipTourTurn()
	local u = ShipTour.cur
	if type(u) ~= "table" or u.Dead or not ShipTour.dir then return end
	local p = GetPosition(u)
	local f = ShipTour.dir
	local r = { x = f.z, z = -f.x }      -- starboard of the heading (x, z), y up
	pcall(SetShipSpeed, u, GetShipMaxSpeed(u))
	local ok, err = pcall(NavigatorMoveToPos, u, { ["x"] = p.x + r.x * 8000 + f.x * 300, ["y"] = 0, ["z"] = p.z + r.z * 8000 + f.z * 300 })
	print("SHIPTOUR wake hard turn "..tostring(ok).." "..tostring(err))
end
function luaShipTourTarget()
	local own = ShipTour.own
	local cls = ShipTour.list[ShipTour.k]
	if type(own) ~= "table" or own.Dead then print("SHIPTOUR target: no own ship") return end
	local p = GetPosition(own)
	local l = GetPosition(Mission.NavLookat)
	local dx, dz = l.x - p.x, l.z - p.z
	local d = math.sqrt(dx * dx + dz * dz)
	if d < 1 then dx, dz, d = 0, 1, 1 end
	local R = ShipTour.nofire and 6000 or 1500   -- nofire: far from the base guns, the plane bombs it (bay)
	local tp = { x = p.x + dx / d * R, y = p.y, z = p.z + dz / d * R }
	local far = { x = p.x + dx / d * (R + 3500), y = p.y, z = p.z + dz / d * 5000 }
	pcall(NavigatorStop, own)
	local ok, err = pcall(SpawnNew, {
		["party"] = PARTY_JAPANESE,
		["groupMembers"] = { { ["Type"] = cls, ["Name"] = "TARGET "..cls, ["Crew"] = 1, ["Race"] = JAPAN, }, },
		["area"] = { ["refPos"] = tp, ["angleRange"] = { DEG(0), DEG(0) }, ["lookAt"] = far },
		["callback"] = "luaShipTourTargetSpawned",
		["excludeRadiusOverride"] = { ["ownHorizontal"] = 50, ["enemyHorizontal"] = 50, ["ownVertical"] = 5, ["enemyVertical"] = 5, ["formationHorizontal"] = 50, },
	})
	print("SHIPTOUR target class "..cls.." spawn asked "..tostring(ok).." "..tostring(err))
end

function luaShipTourTargetSpawned(unit)
	local t = FindEntity(unit) or unit
	if type(t) ~= "table" then print("SHIPTOUR target spawn odd") return end
	ShipTour.target = t
	pcall(NavigatorStop, t)
	pcall(UnitHoldFire, t)
	local own = ShipTour.own
	if ShipTour.nofire then pcall(SetInvincible, t, 0.5); print("SHIPTOUR target spawned "..t.Class.ID.." (no fire, invincible 0.5)"); luaDelay(luaShipTourTargetHp, 3) return end
	local okF, errF = pcall(SetFireTarget, own, t)
	print("SHIPTOUR target spawned "..t.Class.ID.." fire "..tostring(okF).." "..tostring(errF))
	luaDelay(luaShipTourTargetHp, 3)
end

function luaShipTourTargetHp()
	local t = ShipTour.target
	if type(t) ~= "table" then return end
	if t.Dead then print("SHIPTOUR target hp dead") return end
	local ok, hp = pcall(GetHpPercentage, t)
	print("SHIPTOUR target hp "..tostring(hp))
	pcall(NavigatorStop, t)
	luaDelay(luaShipTourTargetHp, 3)
end

function luaShipTourToHq()
	if not Mission.HQ then return end
	pcall(SetRoleAvailable, Mission.HQ, EROLF_ALL, PLAYER_1)
	pcall(SetSelectedUnit, Mission.HQ)
	pcall(ForceSelectUnit)
end

'''


def main(out, step, classes, nokill=False, cam=False, rawkill=False, mast=False, selplane=False, far=False, wake=False, flylog=False, noair=False):
    s = open(BASE, encoding="utf-8", errors="surrogateescape").read()
    head = "function luaPrecacheUnits()"
    assert s.count(head) == 1
    import re
    have = {int(x) for x in re.findall(r"(?m)^\s*PrepareClass\((\d+)\)", s)}
    want = [int(c.lstrip("pt")) for c in classes] + ([994, 995, 996] if {"986", "987"} & set(classes) else [])
    prep = "".join("\n\tPrepareClass(%d)\t\t-- SHIPTOUR" % c for c in want if c not in have)
    print("SHIPTOUR prepare added:", [c for c in want if c not in have])
    s = s.replace(head, head + prep, 1)
    planes = [c[1:] for c in classes if c.startswith("p")]
    nofire = any(c.startswith("p") for c in classes[max([i for i, c in enumerate(classes) if c.startswith("t")] or [len(classes)]):])
    targets = [i + 1 for i, c in enumerate(classes) if c.startswith("t")]
    classes = [c.lstrip("pt") for c in classes]
    s = s.rstrip() + "\n" + (HOOK_CAM if cam else HOOK) % {"list": ", ".join(classes), "step": int(step), "planes": ", ".join("[%s] = true" % c for c in planes),
                                    "targets": ", ".join("[%d] = true" % k for k in targets),
                                    "nofire": "true" if nofire else "false", "mast": "true" if mast else "false", "selplane": "true" if selplane else "false", "far": "true" if far else "false", "flylog": "true" if flylog else "false", "noair": "true" if noair else "false", "wake": "true" if wake else "false", "nokill": "true" if nokill else "false", "rawkill": "true" if rawkill else "false"}
    open(out, "w", encoding="utf-8", errors="surrogateescape", newline="\r\n").write(s)


if __name__ == "__main__":
    mode = sys.argv[4] if len(sys.argv) > 4 else ""
    main(sys.argv[1], sys.argv[2], sys.argv[3].split(","), mode == "nokill", mode.startswith("cam") or mode.startswith("flylog"), mode == "rawkill", mode == "cammast", mode == "camplane", mode in ("camfar", "flylog", "flylognoair"), mode == "camwake", mode in ("flylog", "flylognoair"), mode in ("flylognoair", "camfar"))
