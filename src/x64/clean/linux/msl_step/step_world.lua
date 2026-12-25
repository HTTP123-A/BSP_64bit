-- MSL2 2b offline test world (Lua 5.2 on Linux, loaded after the real stage smartweapons.lua): fake engine bindings over a
-- small simulated sea battle. Commands only RECORD (REC list); World.apply runs the effects of the Lua run of a tick, so the
-- C++ run and the Lua run of the same tick see the same world. Deterministic (own LCG, seed from the harness).
table.getn = table.getn or function(t) return #t end
unpack = unpack or table.unpack

PARTY_ALLIED, PARTY_JAPANESE = 1, 2
Mission = { ["Party"] = PARTY_ALLIED }
REC = {}
local function rec(kind, e, a, b, c, s)
	if World and World.mute then return end   -- inside luaStandardImpact (recorded as one "impact")
	REC[#REC + 1] = { ["k"] = kind, ["id"] = e and e.ID, ["a"] = a or 0, ["b"] = b or 0, ["c"] = c or 0, ["s"] = s }
end

World = { ["now"] = 0, ["units"] = {}, ["ships"] = {}, ["missiles"] = {}, ["nextId"] = 1, ["seed"] = 1 }
local W = World
function W.rand()
	W.seed = (W.seed * 75) % 65537            -- the VM counts in 24 bits: a larger product goes in a small circle (tools/checks/random_use.py)
	return W.seed / 65537
end
local function rnd(a, b) return a + (b - a) * W.rand() end
-- in game unit.ID is not a Lua number (laptop shadow 08/12): odd seeds use numeric strings
function W.idv(id) if W.strIds then return tostring(id) end return id end

-- ---------------------------------------------------------------- bindings (queries)
function GameTime() return W.now end
function GetPosition(e)
	if type(e) ~= "table" or not e._p then error("GetPosition: bad entity") end
	return { ["x"] = e._p.x, ["y"] = e._p.y, ["z"] = e._p.z }
end
function GetRotation(e)
	if type(e) ~= "table" or not e._h then error("GetRotation: bad entity") end
	return { ["x"] = 0, ["y"] = e._h, ["z"] = 0 }
end
function GetSelectedUnit() return W.selected end
function UnitGetAttackTarget(u)
	if u._attackErr then error("UnitGetAttackTarget: no controller") end
	return u._attack
end
function GetSquadronPlanes(u) return u and u._planes or {} end
function DestroyEffect(e) rec("destroyfx", nil) end
function PilotMoveTo(u, p) rec("moveto", nil, p.x, p.y, p.z) end
STANCE_HOLD_FIRE = 3
function UnitGetFireStance(u) return 0 end
function GetGun(ship, slot) return nil end
function GetPayloads(g) return g and g._payloads or {} end
luaGetReconLevel = luaGetReconLevel or function(g, side) return 3 end
function MissionNarrative(text) rec("narr", nil, 0, 0, 0, text) end
function log(m) end
function GetPlaneEquipment(sq) return 1 end
function GetSquadronPlane(sq, i) local ids = sq and sq._planes; return ids and ids[(i or 0) + 1] and thisTable[ids[(i or 0) + 1]] end
function GetPlayerActWeapon() return "gun" end
function GetGuiName(u) return u.Name end
function SetGuiName(u, n) end
function Log(t) end
function luaGetType(e) return e and e._kind end
thisTable = {}

-- ---------------------------------------------------------------- bindings (commands: recorded only)
function EntityTurnToPosition(u, p, b) rec("turn", u, p.x, p.y, p.z) end
function Kill(u) rec("kill", u) end
function PilotSetTarget(u, t) rec("pilot", t) end
function SquadronSetTravelAlt(u, v, b) rec("talt", nil, v) end
function SquadronSetAttackAlt(u, v, b) rec("aalt", nil, v) end
function SquadronSetTravelSpeed(u, v) rec("tspeed", nil, v); REC[#REC].u = u and u.ID end
function SquadronSetSpeed(u, v) rec("speed", nil, v); REC[#REC].u = u and u.ID end
function Effect(name, p) rec("effect", nil, p.x, p.y, p.z, name) end
function AddDamage(t, v)
	rec("damage", t, v)
	-- a mission script reacting inside the engine call (in game: "trn.nar_enemysunk" when the ship sinks, 08/12): in
	-- control mode the stage recorder must not take it for a command of the tick
	if World.control then MissionNarrative("trn.nar_enemysunk") end
end
function luaSmartLog(text) rec("log", nil, 0, 0, 0, text) end

SmartGuide.native = false
-- 2c: luaStandardImpact (splash over the recon lists) is one opaque command for C++ and Lua alike
local realImpact = luaStandardImpact
function luaStandardImpact(u, hit, plane)
	rec("impact", plane, hit.x, hit.y, hit.z)
	World.mute = true
	local ok, e = pcall(realImpact, u, hit, plane)
	World.mute = false
	if not ok then error(e, 0) end
end
-- 2d: the AAM trace / flight log are opaque for C++ and Lua alike (their own writes are not recorded)
local function opaque(name, kind, fmt)
	local real = _G[name]
	_G[name] = function(...)
		local a = { ... }
		local k, s, x, y, z = fmt(a)
		rec(kind, nil, x, y, z, s)
		World.mute = true
		local ok, e = pcall(real, ...)
		World.mute = false
		if not ok then error(e, 0) end
	end
end
if SmartAamTraceFlight then
	opaque("SmartAamTraceFlight", "aamtrace", function(a) local aim = a[5]; return nil, tostring(a[4]) .. (a[6] and "+" or "-"), aim and aim.x or 0, aim and aim.y or 0, aim and aim.z or 0 end)
	opaque("SmartAamTraceWrite", "aamtw", function(a) return nil, a[2], 0, 0, 0 end)
	opaque("SmartAamFlightLog", "aamlog", function(a) return nil, a[3], 0, 0, 0 end)
end
Mission.SmartAamEnabled = false   -- the AAM trace file stays closed in the diff run (control mode turns it on)

-- ---------------------------------------------------------------- world
local shipKinds = { "battleship", "cruiser", "destroyer", "cargo", "torpedoboat" }
local missileClasses = { 970, 972, 980, 983, 981, 994, 995, 1000, 1001, 1013 }

local function newShip(party)
	local id = W.nextId; W.nextId = id + 1
	local cat = shipKinds[1 + math.floor(W.rand() * #shipKinds)]
	local s = { ["ID"] = W.idv(id), ["Name"] = "ship" .. id, ["Party"] = party, ["Class"] = { ["ID"] = 500 + id, ["Length"] = (W.rand() < 0.2) and nil or rnd(40, 260) },
		["Type"] = "SHIP", ["_kind"] = (W.rand() < 0.1) and "landfort" or "ship", ["_cat"] = cat,
		["_p"] = { ["x"] = rnd(-6000, 6000), ["y"] = rnd(-2, 3), ["z"] = rnd(2000, 12000) }, ["_h"] = rnd(0, 360), ["_v"] = rnd(0, 16) }
	if W.rand() < 0.05 then s.Class = nil end
	W.units[#W.units + 1] = s
	W.ships[#W.ships + 1] = s
	thisTable[id] = s; thisTable[tostring(id)] = s
	return s
end

local function rebuildRecon()
	recon = { [PARTY_ALLIED] = { ["own"] = {}, ["enemy"] = {} }, [PARTY_JAPANESE] = { ["own"] = {}, ["enemy"] = {} } }
	for _, s in ipairs(W.ships) do
		if not s.Dead then
			for _, party in ipairs({ PARTY_ALLIED, PARTY_JAPANESE }) do
				local side = (s.Party == party) and "own" or "enemy"
				local cat = s._kind == "landfort" and "landfort" or s._cat
				recon[party][side][cat] = recon[party][side][cat] or {}
				table.insert(recon[party][side][cat], s)
			end
		end
	end
	for _, g in ipairs(W.squads) do
		if not g.Dead then
			for _, party in ipairs({ PARTY_ALLIED, PARTY_JAPANESE }) do
				local side = (g.Party == party) and "own" or "enemy"
				recon[party][side][g._cat] = recon[party][side][g._cat] or {}
				table.insert(recon[party][side][g._cat], g)
			end
		end
	end
	recon[PARTY_ALLIED].own.kamikaze = {}
	for _, m in ipairs(W.missiles) do
		if not m.Dead then table.insert(recon[PARTY_ALLIED].own.kamikaze, m) end
	end
end

-- 2c: enemy aircraft groups (squadron table + plane tables, GetSquadronPlanes) for the Standard SAMs
local planeCats = { "fighter", "divebomber", "torpedobomber", "levelbomber", "reconplane" }
local planeClasses = { 101, 102, 103, 104, 110, 121, 130, 131 }
local function newSquad()
	local id = W.nextId; W.nextId = id + 1
	local g = { ["ID"] = W.idv(id), ["Name"] = "sq" .. id, ["Party"] = PARTY_JAPANESE, ["Type"] = "PLANESQUADRON",
		["Class"] = { ["ID"] = planeClasses[1 + math.floor(W.rand() * #planeClasses)], ["NumEngines"] = (W.rand() < 0.4) and 2 or 1 },
		["_cat"] = planeCats[1 + math.floor(W.rand() * #planeCats)], ["_planes"] = {},
		["_p"] = { ["x"] = rnd(-4000, 4000), ["y"] = rnd(60, 2500), ["z"] = rnd(-4000, 4000) }, ["_h"] = rnd(0, 360), ["_v"] = rnd(90, 220) }
	thisTable[id] = g; thisTable[tostring(id)] = g
	for i = 1, 1 + math.floor(W.rand() * 3) do
		local pid = W.nextId; W.nextId = pid + 1
		local pl = { ["ID"] = W.idv(pid), ["Name"] = "pl" .. pid, ["Party"] = PARTY_JAPANESE, ["Type"] = "Fighter", ["Class"] = g.Class,
			["_off"] = { ["x"] = rnd(-40, 40), ["y"] = rnd(-15, 15), ["z"] = rnd(-40, 40) }, ["_p"] = { ["x"] = 0, ["y"] = 0, ["z"] = 0 }, ["_h"] = g._h }
		thisTable[pid] = pl; thisTable[tostring(pid)] = pl
		table.insert(g._planes, (W.rand() < 0.5) and pid or tostring(pid))
		W.planes[#W.planes + 1] = pl
	end
	W.squads[#W.squads + 1] = g
	return g
end
local function placePlanes(g)
	for _, id in ipairs(g._planes) do
		local pl = thisTable[id]
		pl._p.x, pl._p.y, pl._p.z, pl._h = g._p.x + pl._off.x, g._p.y + pl._off.y, g._p.z + pl._off.z, g._h
	end
end
-- 2d: AAMs released by own aircraft (the carrier); after the Lua release tick the world gives most of them a lock
local aamClasses = { 1010, 1011, 1029 }
local function newAam()
	local id = W.nextId; W.nextId = id + 1
	local cid = aamClasses[1 + math.floor(W.rand() * #aamClasses)]
	local cp = { ["x"] = rnd(-3000, 3000), ["y"] = rnd(300, 2500), ["z"] = rnd(-3000, 3000) }
	local cidp = W.nextId; W.nextId = cidp + 1
	local carrier = { ["ID"] = W.idv(cidp), ["Name"] = "own" .. cidp, ["Party"] = PARTY_ALLIED, ["Type"] = "Fighter", ["Class"] = { ["ID"] = 1027 },
		["_p"] = cp, ["_h"] = rnd(0, 360), ["_v"] = rnd(150, 250), ["_carrier"] = true }
	thisTable[cidp] = carrier; thisTable[tostring(cidp)] = carrier
	W.carriers[#W.carriers + 1] = carrier
	local m = { ["ID"] = W.idv(id), ["Name"] = "aam" .. id, ["Party"] = PARTY_ALLIED, ["Class"] = { ["ID"] = cid },
		["Type"] = "PLANESQUADRON", ["_aam"] = true, ["_carrierRef"] = carrier,
		["_p"] = { ["x"] = cp.x + rnd(-6, 6), ["y"] = cp.y - rnd(1, 4), ["z"] = cp.z + rnd(-6, 6) }, ["_h"] = carrier._h, ["_pitch"] = rnd(-8, 2),
		["_speed"] = 250, ["_want"] = 285, ["_acc"] = 900, ["_rate"] = 95 }
	W.units[#W.units + 1] = m
	W.missiles[#W.missiles + 1] = m
	thisTable[id] = m; thisTable[tostring(id)] = m
	return m
end
local function newSam()
	local own = {}
	for _, s in ipairs(W.ships) do if not s.Dead and s.Party == PARTY_ALLIED then own[#own + 1] = s end end
	local base = own[1 + math.floor(W.rand() * math.max(#own, 1))]
	local samCls = (W.rand() < 0.6) and 973 or 997
	if W.fcTight and W.launchers then   -- FC test: the SAM comes from a SAM launcher of its class (Standard / 5V55R)
		local l = {}
		for _, s in ipairs(W.launchers) do if not s.Dead and s.Party == PARTY_ALLIED and (s.Class.ID == 969 or s.Class.ID == 977 or s.Class.ID == 982) then l[#l + 1] = s end end
		if #l > 0 then base = l[1 + math.floor(W.rand() * #l)]; samCls = (base.Class.ID == 969) and 973 or 997 end
	end
	local id = W.nextId; W.nextId = id + 1
	local bp = base and base._p or { ["x"] = 0, ["y"] = 0, ["z"] = 0 }
	local m = { ["ID"] = W.idv(id), ["Name"] = "sam" .. id, ["Party"] = PARTY_ALLIED, ["Class"] = { ["ID"] = samCls },
		["Type"] = "PLANESQUADRON", ["_sam"] = true,
		["_p"] = { ["x"] = bp.x + rnd(-60, 60), ["y"] = 12, ["z"] = bp.z + rnd(-60, 60) }, ["_h"] = rnd(0, 360), ["_pitch"] = 70,
		["_speed"] = 150, ["_want"] = 150, ["_acc"] = 500, ["_rate"] = 70 }
	W.units[#W.units + 1] = m
	W.missiles[#W.missiles + 1] = m
	thisTable[id] = m; thisTable[tostring(id)] = m
	return m
end

local function newMissile()
	local id = W.nextId; W.nextId = id + 1
	local cid = missileClasses[1 + math.floor(W.rand() * #missileClasses)]
	local m = { ["ID"] = W.idv(id), ["Name"] = "msl" .. id, ["Party"] = PARTY_ALLIED, ["Class"] = { ["ID"] = cid, ["Length"] = 6 },
		["Type"] = (W.rand() < 0.8) and "PLANESQUADRON" or "Fighter",
		["_p"] = { ["x"] = rnd(-500, 500), ["y"] = rnd(5, 400), ["z"] = rnd(-500, 500) }, ["_h"] = rnd(0, 360), ["_pitch"] = rnd(-5, 40),
		["_speed"] = rnd(60, 250), ["_want"] = 150 }
	W.units[#W.units + 1] = m
	W.missiles[#W.missiles + 1] = m
	thisTable[id] = m; thisTable[tostring(id)] = m
	if W.rand() < 0.15 then
		SmartSubLaunches = SmartSubLaunches or {}
		table.insert(SmartSubLaunches, { ["at"] = W.now, ["x"] = m._p.x, ["z"] = m._p.z, ["vertical"] = (W.rand() < 0.7) and rnd(0.5, 3) or false })
	end
	return m
end

function W.init(seed)
	W.seed = seed
	W.strIds = (seed % 2) == 1
	for i = 1, 8 do newShip(PARTY_JAPANESE) end
	for i = 1, 3 do newShip(PARTY_ALLIED) end
	for i = 1, 4 do newMissile() end
	W.squads, W.planes = {}, {}
	for i = 1, 5 do placePlanes(newSquad()) end
	for i = 1, 3 do newSam() end
	W.carriers = {}
	if SmartAamStepFn then for i = 1, 3 do newAam() end end
	if luaTorpStep then W.torpInit() end
	rebuildRecon()
end

-- one world step; returns the missiles that need the per-tick logic (already launched) and the full flag
function W.tick()
	local dt = (W.rand() < 0.1) and rnd(0.25, 0.6) or rnd(0.03, 0.22)
	W.now = W.now + dt
	-- ships move, some die, some teleport (target jump filter), new ones appear
	for _, s in ipairs(W.ships) do
		if not s.Dead then
			local h = math.rad(s._h)
			s._p.x = s._p.x + math.sin(h) * s._v * dt
			s._p.z = s._p.z + math.cos(h) * s._v * dt
			s._h = s._h + rnd(-2, 2) * dt
			if W.rand() < 0.002 then s.Dead = true end
			if W.rand() < 0.002 then s._p.x = s._p.x + rnd(-800, 800) end
		end
	end
	if W.rand() < 0.01 then newShip((W.rand() < 0.8) and PARTY_JAPANESE or PARTY_ALLIED) end
	-- missiles fly towards the last turn point at the commanded speed
	for _, m in ipairs(W.missiles) do
		if not m.Dead then
			if m._aim then
				local dx, dy, dz = m._aim.x - m._p.x, m._aim.y - m._p.y, m._aim.z - m._p.z
				local want = math.deg(math.atan2(dx, dz))
				local dh = (want - m._h + 540) % 360 - 180
				local rate = (m._rate or 40) * dt
				if dh > rate then dh = rate elseif dh < -rate then dh = -rate end
				m._h = m._h + dh
				local hl = math.sqrt(dx * dx + dz * dz)
				local wp = math.deg(math.atan2(dy, math.max(hl, 1)))
				m._pitch = m._pitch + math.max(-(m._rate or 30) * dt, math.min((m._rate or 30) * dt, wp - m._pitch))
			end
			m._speed = m._speed + math.max(-(m._acc or 60) * dt, math.min((m._acc or 60) * dt, (m._want or m._speed) - m._speed))
			local h, pi = math.rad(m._h), math.rad(m._pitch)
			m._p.x = m._p.x + math.sin(h) * math.cos(pi) * m._speed * dt
			m._p.y = m._p.y + math.sin(pi) * m._speed * dt
			m._p.z = m._p.z + math.cos(h) * math.cos(pi) * m._speed * dt
			if W.rand() < 0.003 then m.Dead = true end
			-- what the engine would answer this tick
			local r = W.rand()
			if r < 0.5 then
				m._attack = m.MslTarget
			elseif r < 0.8 then
				m._attack = W.ships[1 + math.floor(W.rand() * #W.ships)]
			else
				m._attack = nil
			end
			m._attackErr = W.rand() < 0.03
			if W.rand() < 0.02 then m.Type = (m.Type == "PLANESQUADRON") and "Fighter" or "PLANESQUADRON" end
		end
	end
	if W.rand() < 0.02 and #W.missiles < 40 then newMissile() end
	for _, g in ipairs(W.squads) do
		if not g.Dead then
			if W.rand() < 0.05 then g._turn = rnd(-60, 60) end   -- manoeuvres (deg/s)
			g._h = g._h + (g._turn or 0) * dt
			local h = math.rad(g._h)
			g._p.x = g._p.x + math.sin(h) * g._v * dt
			g._p.z = g._p.z + math.cos(h) * g._v * dt
			g._p.y = math.max(30, g._p.y + rnd(-20, 20) * dt)
			placePlanes(g)
			local alive = 0
			for _, id in ipairs(g._planes) do
				local pl = thisTable[id]
				if not pl.Dead and W.rand() < 0.001 then pl.Dead = true end
				if not pl.Dead then alive = alive + 1 end
			end
			if alive == 0 then g.Dead = true end
		end
	end
	if W.rand() < 0.01 and #W.squads < 14 then placePlanes(newSquad()) end
	if W.rand() < 0.03 and #W.missiles < 46 then newSam() end
	if SmartAamStepFn and W.rand() < 0.04 and #W.missiles < 52 then newAam() end
	for _, c in ipairs(W.carriers) do   -- own aircraft keep flying straight (the carrier guard)
		local h = math.rad(c._h)
		c._p.x = c._p.x + math.sin(h) * c._v * dt
		c._p.z = c._p.z + math.cos(h) * c._v * dt
		if W.rand() < 0.002 then c.Dead = true end
	end
	if luaTorpStep then W.torpMove(dt) end
	-- the player's selection: mostly none, sometimes a missile
	if W.rand() < 0.05 then
		local m = W.missiles[1 + math.floor(W.rand() * #W.missiles)]
		W.selected = (W.rand() < 0.5) and m or nil
	end
	rebuildRecon()
	-- launch ticks stay in Lua (same as luaMissileControl); the rest is returned to the harness
	local out = {}
	local full = W.rand() < 0.75
	if W.control then   -- the harness runs the staged luaMissileControl(full) itself
		return out, full
	end
	for _, m in ipairs(W.missiles) do
		local spec = not m.Dead and m.Class and SmartMissile[m.Class.ID]
		if m._aam and not m.Dead then
			local aspec = SmartAamFlights[m.Class.ID]
			if not m.SmartAamShot then
				REC = {}
				local ok, err = pcall(SmartAamStepFn, m, aspec, W.now)
				if not ok then W.initErrors = (W.initErrors or 0) + 1; W.lastInitError = tostring(err) end
				local shot = m.SmartAamShot
				if shot then
					if W.rand() < 0.7 then shot.carrier = m._carrierRef end
					local live = {}
					for _, g in ipairs(W.squads) do if not g.Dead then live[#live + 1] = g end end
					if #live > 0 and W.rand() < 0.8 then
						local g = live[1 + math.floor(W.rand() * #live)]
						local pid = g._planes[1 + math.floor(W.rand() * #g._planes)]
						shot.group, shot.plane, shot.id = g, thisTable[pid], pid
					end
				end
				W.cur = m
				W.apply(REC)
			else
				out[#out + 1] = { ["unit"] = m, ["spec"] = aspec, ["kind"] = "aam" }
			end
		elseif m._sam and not m.Dead then
			if not m.SmBorn then
				REC = {}
				local ok, err = pcall(luaStandardStep, m, {})
				if not ok then W.initErrors = (W.initErrors or 0) + 1; W.lastInitError = tostring(err) end
				W.cur = m
				W.apply(REC)
			else
				out[#out + 1] = { ["unit"] = m, ["kind"] = "sam" }
			end
		elseif spec then
			if not m.MslBorn then
				REC = {}
				local ok, err = pcall(luaMissileStep, m)
				if ok and m.MslBorn then ok, err = pcall(luaMissileBoost, m, spec) end
				if not ok then W.initErrors = (W.initErrors or 0) + 1; W.lastInitError = tostring(err) end
				W.cur = m
				W.apply(REC)
			else
				out[#out + 1] = { ["unit"] = m, ["spec"] = spec }
			end
		end
	end
	if luaTorpStep then W.torpList(out) end
	return out, full
end

-- control mode: the staged luaMissileControl (launch ticks, SmartStep shadow / native, Ultra.*) runs the whole tick
W.ctl = { ["errors"] = 0, ["mslerr"] = 0, ["fuze"] = 0, ["turn"] = 0, ["kill"] = 0, ["lastErr"] = "" }
function W.controlTick(full)
	REC = {}
	local ok, err = pcall(luaMissileControl, full)
	if not ok then W.ctl.errors = W.ctl.errors + 1; W.ctl.lastErr = tostring(err) end
	ok, err = pcall(luaStandardControl)
	if not ok then W.ctl.errors = W.ctl.errors + 1; W.ctl.lastErr = tostring(err) end
	if SmartAamControlFn then
		Mission.SmartAamEnabled = true
		ok, err = pcall(SmartAamControlFn, W.now, recon[luaSmartParty()].own)
		Mission.SmartAamEnabled = false
		if not ok then W.ctl.errors = W.ctl.errors + 1; W.ctl.lastErr = "aam control: " .. tostring(err) end
	end
	if luaTorpControl then
		ok, err = pcall(luaTorpControl)
		if not ok then W.ctl.errors = W.ctl.errors + 1; W.ctl.lastErr = "torp control: " .. tostring(err) end
	end
	for _, c in ipairs(REC) do
		if c.k == "log" and (string.sub(c.s or "", 1, 7) == "TORPERR") then W.ctl.mslerr = W.ctl.mslerr + 1; W.ctl.lastErr = c.s end
		if c.k == "tdepth" then W.ctl.tdepth = (W.ctl.tdepth or 0) + 1 end
		if c.k == "log" and string.find(c.s or "", "^FC .* full") then W.ctl.fcFull = (W.ctl.fcFull or 0) + 1 end
		if c.k == "log" and string.find(c.s or "", "FC no illuminator", 1, true) then W.ctl.fcCoast = (W.ctl.fcCoast or 0) + 1 end
		if c.k == "log" and (string.sub(c.s or "", 1, 6) == "MSLERR" or string.sub(c.s or "", 1, 5) == "SMERR" or string.sub(c.s or "", 1, 6) == "AAMERR") then W.ctl.mslerr = W.ctl.mslerr + 1; W.ctl.lastErr = c.s end
		if c.k == "impact" then W.ctl.impact = (W.ctl.impact or 0) + 1 end
		if c.k == "log" and string.find(c.s or "", "FUZE") then W.ctl.fuze = W.ctl.fuze + 1 end
		if c.k == "turn" then W.ctl.turn = W.ctl.turn + 1 end
		if c.k == "kill" then W.ctl.kill = W.ctl.kill + 1 end
	end
	W.cur = nil
	W.apply(REC)
	REC = {}
end

function W.recBegin() REC = {} end
function W.recTake() local r = REC; REC = {}; return r end

function W.copyUnit(u)
	W.savedSeed = SmartRandSeed   -- luaSmartRand is shared state: the C++ run must not move it for the Lua run
	local c = {}
	for k, v in pairs(u) do c[k] = v end
	if type(u.SmartAamShot) == "table" then   -- 2d: the shot table is written in place
		local s = {}
		for k, v in pairs(u.SmartAamShot) do s[k] = v end
		W.savedShot = s
	else
		W.savedShot = nil
	end
	return c
end
function W.restoreUnit(u, c)
	local keys = {}
	for k in pairs(u) do keys[#keys + 1] = k end
	for _, k in ipairs(keys) do u[k] = nil end
	for k, v in pairs(c) do u[k] = v end
	SmartRandSeed = W.savedSeed
	local shot = u.SmartAamShot
	if W.savedShot and type(shot) == "table" then
		local keys = {}
		for k in pairs(shot) do keys[#keys + 1] = k end
		for _, k in ipairs(keys) do shot[k] = nil end
		for k, v in pairs(W.savedShot) do shot[k] = v end
	end
end
function W.luaTickAam(u, spec)
	local ok, err = pcall(SmartAamStepFn, u, spec, W.now)
	if not ok then W.luaErrors = (W.luaErrors or 0) + 1; W.lastLuaError = tostring(err) end
	return ok
end

-- the Lua run of luaMissileControl for one launched missile
function W.luaTick(u, spec, full)
	local ok, err = true, nil
	if full or not u.MslBorn then ok, err = pcall(luaMissileStep, u) end
	if ok and u.MslBorn then ok, err = pcall(luaMissileBoost, u, spec) end
	if not ok then W.luaErrors = (W.luaErrors or 0) + 1; W.lastLuaError = tostring(err) end
	return ok
end

function W.luaTickSam(u)
	local ok, err = pcall(luaStandardStep, u, {})
	if not ok then W.luaErrors = (W.luaErrors or 0) + 1; W.lastLuaError = tostring(err) end
	return ok
end

local byId = function(id) return id and thisTable[id] end
function W.apply(list)
	for _, c in ipairs(list) do
		if c.k == "turn" then
			local u = byId(c.id) or (c.id == nil and W.cur and W.cur._torp and W.cur) or nil   -- 2e: a torpedo without ID
			if u then u._aim = { ["x"] = c.a, ["y"] = c.b, ["z"] = c.c } end
		elseif c.k == "tdepth" then
			local u = byId(c.id) or (c.id == nil and W.cur and W.cur._torp and W.cur) or nil
			if u then u._depthWant = c.a end
		elseif c.k == "kill" then
			local u = byId(c.id)
			if u then u.Dead = true end
		elseif c.k == "impact" then
			local t = byId(c.id)
			if t and W.rand() < 0.8 then t.Dead = true end
		elseif c.k == "damage" then
			local t = byId(c.id)
			if t and W.rand() < 0.3 then t.Dead = true end
		end
	end
	-- speed commands: the missile named in the record (control mode), else the one of this list (W.cur, set by the harness)
	for _, c in ipairs(list) do
		if c.k == "tspeed" or c.k == "speed" then
			local u = (c.u and byId(c.u)) or W.cur
			if u then u._want = c.a end
		end
	end
end

-- ---------------------------------------------------------------- 2e: smart torpedoes (luaTorpStep with state)
-- launchers of both sides (SmartTorpByClass classes), enemy submarines (SmartSub classes: they release decoys), torpedoes that
-- run to their last turn point and swim depth; some torpedoes have no ID (key = the table itself)
DEG = DEG or function(d) return math.rad(d) end
USA, Japan = USA or 1, Japan or 2
function SpawnNew(t) W.spawns = (W.spawns or 0) + 1 end   -- the decoy unit: never answered (luaDecoySpawned not called)
function GetShipTorpedoes(ship) if ship._torpErr then error("GetShipTorpedoes: no weapon") end return ship._torps or {} end
function TorpedoSetSwimDepth(t, d) rec("tdepth", t, d) end
W.torps = {}
local torpLaunchers = { { 969, "destroyer" }, { 977, "cruiser" }, { 1012, "destroyer" }, { 982, "cruiser" }, { 987, "submarine" }, { 974, "submarine" } }
local subClasses = { 974, 986, 987 }
local function newLauncher(party)
	local id = W.nextId; W.nextId = id + 1
	local pick = torpLaunchers[1 + math.floor(W.rand() * #torpLaunchers)]
	local sub = pick[2] == "submarine"
	local s = { ["ID"] = W.idv(id), ["Name"] = "tl" .. id, ["Party"] = party, ["Class"] = { ["ID"] = pick[1], ["Length"] = rnd(70, 180) },
		["Type"] = "SHIP", ["_kind"] = "ship", ["_cat"] = pick[2], ["_torps"] = {}, ["_launcher"] = true,
		["_p"] = { ["x"] = rnd(-2500, 2500), ["y"] = sub and rnd(-40, -4) or 0, ["z"] = rnd(-1500, 3000) }, ["_h"] = rnd(0, 360), ["_v"] = rnd(0, 12) }
	W.units[#W.units + 1] = s; W.ships[#W.ships + 1] = s
	thisTable[id] = s; thisTable[tostring(id)] = s
	W.launchers[#W.launchers + 1] = s
	return s
end
local function newSub(party)
	local id = W.nextId; W.nextId = id + 1
	local s = { ["ID"] = W.idv(id), ["Name"] = "sub" .. id, ["Party"] = party, ["Class"] = { ["ID"] = subClasses[1 + math.floor(W.rand() * #subClasses)], ["Length"] = rnd(70, 170) },
		["Type"] = "SHIP", ["_kind"] = "ship", ["_cat"] = "submarine",
		["_p"] = { ["x"] = rnd(-2500, 2500), ["y"] = (W.rand() < 0.2) and 0 or rnd(-70, -6), ["z"] = rnd(-500, 4000) }, ["_h"] = rnd(0, 360), ["_v"] = rnd(2, 10) }
	W.units[#W.units + 1] = s; W.ships[#W.ships + 1] = s
	thisTable[id] = s; thisTable[tostring(id)] = s
	return s
end
local function launch(ship)
	local id = W.nextId; W.nextId = id + 1
	local kind = SmartTorpByClass[ship.Class.ID]
	local spd = (SmartTorpKind[kind] or SmartTorpKind.stock).speed
	local t = { ["Name"] = "torp" .. id, ["Party"] = ship.Party, ["_torp"] = true, ["_owner"] = ship, ["_born"] = W.now,
		["_p"] = { ["x"] = ship._p.x + rnd(-8, 8), ["y"] = math.min(ship._p.y, 0) - rnd(1, 3), ["z"] = ship._p.z + rnd(-8, 8) },
		["_h"] = ship._h + rnd(-40, 40), ["_speed"] = spd * rnd(0.85, 1.1), ["_depthWant"] = -2 }
	if W.rand() < 0.8 then t.ID = W.idv(id); thisTable[id] = t; thisTable[tostring(id)] = t end
	table.insert(ship._torps, t)
	W.torps[#W.torps + 1] = t
end
function W.torpInit()
	W.launchers = {}
	for i = 1, 3 do newLauncher(PARTY_ALLIED) end
	for i = 1, 2 do newLauncher(PARTY_JAPANESE) end
	for i = 1, 3 do newSub(PARTY_JAPANESE) end
	newSub(PARTY_ALLIED)
	-- ships close to the launchers: targets in range, own ships on the torpedoes' path
	for _, s in ipairs(W.ships) do
		if not s._launcher and s._cat ~= "submarine" then s._p.z = s._p.z * 0.35 - 400 end
	end
end
function W.torpMove(dt)
	for _, s in ipairs(W.ships) do   -- submarines change depth
		if s._cat == "submarine" and not s.Dead and s._p.y < 0 then s._p.y = math.max(-90, math.min(-1, s._p.y + rnd(-1.5, 1.5) * dt)) end
	end
	for _, t in ipairs(W.torps) do
		if not t.Dead then
			if t._aim then
				local dx, dz = t._aim.x - t._p.x, t._aim.z - t._p.z
				local dh = (math.deg(math.atan2(dx, dz)) - t._h + 540) % 360 - 180
				local r = 28 * dt
				if dh > r then dh = r elseif dh < -r then dh = -r end
				t._h = t._h + dh
			end
			local dy = (t._depthWant or -2) - t._p.y
			t._p.y = math.min(-0.3, t._p.y + math.max(-4 * dt, math.min(4 * dt, dy)))
			local h = math.rad(t._h)
			t._p.x = t._p.x + math.sin(h) * t._speed * dt
			t._p.z = t._p.z + math.cos(h) * t._speed * dt
			if W.now - t._born > 100 or W.rand() < 0.001 then t.Dead = true end
			for _, s in ipairs(W.ships) do
				if not s.Dead and not t.Dead and s ~= t._owner then
					local ex, ey, ez = s._p.x - t._p.x, s._p.y - t._p.y, s._p.z - t._p.z
					if ex * ex + ez * ez < 18 * 18 and math.abs(ey) < 12 then
						t.Dead = true
						if W.rand() < 0.3 then s.Dead = true end
					end
				end
			end
		end
	end
	for _, s in ipairs(W.launchers) do
		if not s.Dead then
			local alive = {}
			for _, t in ipairs(s._torps) do if not t.Dead then alive[#alive + 1] = t end end
			if W.rand() < 0.5 then s._torps = alive end   -- dead ones linger in the list now and then (the step skips them)
			if #alive < 4 and W.rand() < 0.04 then launch(s) end
			s._torpErr = W.rand() < 0.01
			if s._cat == "submarine" then s._p.y = math.max(-60, math.min(-3, s._p.y + rnd(-1, 1) * dt)) end
			-- the ship's own target (luaTorpPick tries it first)
			local r = W.rand()
			if r < 0.05 then
				local cands = {}
				for _, e in ipairs(W.ships) do if not e.Dead and e.Party ~= s.Party then cands[#cands + 1] = e end end
				s._attack = cands[1 + math.floor(W.rand() * math.max(#cands, 1))]
			elseif r < 0.07 then
				s._attack = nil
			end
		end
	end
	if W.rand() < 0.02 then   -- the player sometimes selects an enemy submarine (no automatic decoy for it)
		for _, s in ipairs(W.ships) do if s._cat == "submarine" and s.Party == PARTY_JAPANESE and not s.Dead then W.selectedSub = s break end end
	elseif W.rand() < 0.02 then
		W.selectedSub = nil
	end
	if W.selectedSub then W.selected = W.selectedSub end
	if W.rand() < 0.004 and #W.ships < 40 then newSub(PARTY_JAPANESE) end
end
-- torpedoes with state go to the harness; the launch tick (no state yet) runs in Lua here, like luaTorpShip
function W.torpList(out)
	for _, s in ipairs(W.launchers) do
		local kind = SmartTorpByClass[s.Class.ID]
		if not s.Dead and kind then
			local side = (s.Party ~= luaSmartParty()) and s.Party or nil
			for _, t in ipairs(s._torps) do
				if not t.Dead then
					if not SmartTorp[t.ID or t] then
						REC = {}
						SmartTorpSide = side
						local ok, err = pcall(luaTorpStep, s, t, kind)
						SmartTorpSide = nil
						if not ok then W.initErrors = (W.initErrors or 0) + 1; W.lastInitError = tostring(err) end
						W.cur = t
						W.apply(REC)
					else
						out[#out + 1] = { ["unit"] = t, ["spec"] = s, ["kind"] = "torp", ["tkind"] = kind, ["side"] = side }
					end
				end
			end
		end
	end
end
function W.setSide(side) SmartTorpSide = side end
function W.luaTickTorp(ship, torp, kind)
	local ok, err = pcall(luaTorpStep, ship, torp, kind)
	if not ok then W.luaErrors = (W.luaErrors or 0) + 1; W.lastLuaError = tostring(err) end
	return ok
end
-- everything a torpedo tick may change besides its commands: its state, the shared tracks, the decoys, the submarines'
-- decoy counters, the random seed (copy before the C++ run, put back for the Lua run)
local function shallow(t) if type(t) ~= "table" then return t end local c = {} for k, v in pairs(t) do c[k] = v end return c end
local function refill(t, c) local ks = {} for k in pairs(t) do ks[#ks + 1] = k end for _, k in ipairs(ks) do t[k] = nil end for k, v in pairs(c) do t[k] = v end end
function W.copyTorp(torp)
	local st = SmartTorp[torp.ID or torp]
	local c = { ["seed"] = SmartRandSeed, ["st"] = shallow(st), ["tried"] = st and shallow(st.tried), ["vel"] = {}, ["velRef"] = shallow(SmartVel),
		["decoys"] = shallow(SmartDecoys), ["pending"] = shallow(SmartDecoyPending), ["own"] = shallow(SmartOwnBySide), ["subs"] = {}, ["dcs"] = {} }
	for k, m in pairs(SmartVel) do c.vel[k] = shallow(m) end
	for _, dc in ipairs(SmartDecoys) do c.dcs[dc] = shallow(dc) end
	for _, s in ipairs(W.ships) do
		c.subs[s] = { s.DecoyBack and shallow(s.DecoyBack), s.DecoyUsed, s.DecoyAt, s.DecoyBaseName, s.DecoyBack }
	end
	return c
end
function W.restoreTorp(torp, c)
	SmartRandSeed = c.seed
	local st = SmartTorp[torp.ID or torp]
	if st and c.st then
		refill(st, c.st)
		if c.tried and st.tried then refill(st.tried, c.tried) end
	end
	refill(SmartVel, c.velRef)
	for k, m in pairs(SmartVel) do refill(m, c.vel[k]) end
	refill(SmartDecoys, c.decoys)
	for dc, v in pairs(c.dcs) do refill(dc, v) end
	refill(SmartDecoyPending, c.pending)
	refill(SmartOwnBySide, c.own)
	for s, v in pairs(c.subs) do
		s.DecoyBack = v[5]
		if v[5] then refill(v[5], v[1]) end
		s.DecoyUsed, s.DecoyAt, s.DecoyBaseName = v[2], v[3], v[4]
	end
end
-- what a dry-run must not change (SmartVel, decoys, the state table's tried list)
function W.torpSig(torp)
	local parts = {}
	local keys = {}
	for k in pairs(SmartVel) do keys[#keys + 1] = k end
	table.sort(keys, function(a, b) return tostring(a) < tostring(b) end)
	for _, k in ipairs(keys) do
		local m = SmartVel[k]
		parts[#parts + 1] = string.format("%s:%.17g,%.17g,%.17g,%.17g,%.17g,%.17g", tostring(k), m.x, m.y, m.z, m.vx, m.vz, m.t)
	end
	local st = SmartTorp[torp.ID or torp]
	local n = 0
	if st and st.tried then for _ in pairs(st.tried) do n = n + 1 end end
	parts[#parts + 1] = string.format("decoys %d pending %d tried %d seed %.17g", #SmartDecoys, #SmartDecoyPending, n, SmartRandSeed or 0)
	return table.concat(parts, ";")
end
-- ---------------------------------------------------------------- VLS start (08/12): PutTo moves the SAM onto a cell; the check
-- below recomputes the cell's world point with the Perry-style convention of smartweapons.lua (x += sin(h) * forward)
if SmartVls then
	SmartVls[982] = { ["up"] = 1.2, ["ghost"] = true }   -- ghost device: climb only, no PutTo
	SmartVls[969] = { ["up"] = 1.2, ["lift"] = 0.5, ["cells"] = { { ["x"] = -1.4, ["y"] = 7.5, ["z"] = 42 }, { ["x"] = 1.4, ["y"] = 7.5, ["z"] = 42 }, { ["x"] = 0, ["y"] = 9, ["z"] = -58 } } }
end
function PutTo(u, p, heading)
	W.ctl.putto = (W.ctl.putto or 0) + 1
	local ship = u.SmShip
	local ok = false
	if ship and SmartVls and SmartVls[ship.Class.ID] then
		local h = math.rad(ship._h)
		for _, c in ipairs(SmartVls[ship.Class.ID].cells) do
			local fx, fz = math.sin(h), math.cos(h)   -- forward; starboard = (cos h, -sin h)
			local wx = ship._p.x + fz * c.x + fx * c.z
			local wz = ship._p.z - fx * c.x + fz * c.z
			if math.abs(wx - p.x) < 1e-6 and math.abs(wz - p.z) < 1e-6 and math.abs(ship._p.y + c.y + (SmartVls[ship.Class.ID].lift or 0) - p.y) < 1e-6 and math.abs(heading - (360 - ship._h)) < 1e-9 then ok = true end   -- engine PutTo angle = 360 - bearing (08/12)
		end
	end
	-- 08/12 TUBE_PUT: a missile put on a Mk141 tube muzzle of its ship (SmartTubePut.tubes), heading = 360 - the tube axis bearing
	local mship = u.MslShip
	if not ok and mship and SmartTubePut and SmartTubePut.tubes and SmartTubePut.tubes[mship.Class.ID] then
		local h = math.rad(mship._h)
		local s, c = math.sin(h), math.cos(h)
		for _, t in ipairs(SmartTubePut.tubes[mship.Class.ID]) do
			local wx, wz = mship._p.x + t.x * c + t.z * s, mship._p.z - t.x * s + t.z * c
			local b = math.deg(math.atan2(t.dx * c + t.dz * s, -t.dx * s + t.dz * c))
			if math.abs(wx - p.x) < 1e-6 and math.abs(wz - p.z) < 1e-6 and math.abs(mship._p.y + t.y - p.y) < 1e-6 and math.abs(heading - (360 - b)) < 1e-9 then
				ok = true
				W.ctl.tubeput = (W.ctl.tubeput or 0) + 1
			end
		end
	end
	if not ok then W.ctl.puttoBad = (W.ctl.puttoBad or 0) + 1 end
	u._p = { ["x"] = p.x, ["y"] = p.y, ["z"] = p.z }
	u._h = 360 - heading
end
-- FC (08/12): MSL_FC_TIGHT=1 makes the channel limits small so the launch gate and the terminal coast happen in the test world
if SmartFc and os and os.getenv and os.getenv("MSL_FC_TIGHT") == "1" then
	for _, cls in ipairs({ 969, 977, 978, 982, 985 }) do SmartFc.ships[cls] = { ["terminal"] = 1, ["midcourse"] = 2, ["budget"] = 2 } end
	SmartFc.terminalRange = 4000
	W.fcTight = true
end
