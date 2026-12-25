-- mock_engine.lua - runs a compiled missionkit script without the game (tools/missionkit/mk_mock.py starts it with the game's own Lua VM).
-- What is real: the compiled mission script and the game's shared Lua (scripts/global: luamw_init, timetable, commandhelpers).
-- What is mocked: the engine's native functions (MOCK.natives = the exe's binding names). A global function that is neither defined by
-- the scripts nor one of the binding names is an ERROR (a typed wrong name), a native without a mock here returns nil and is counted.
-- Movement: every ship sails its last order (path / position / target / stop / formation) at its class speed; no guns, no damage: the
-- scenario kills and captures, so this checks the LOGIC (stages, waves, objectives, win, loss), never the balance.
-- Missions with pace / checkpoint / effects (MOCK.pace): a recon list that knows only what is near enough (MOCK.pace.recon), SetTimeCompression /
-- GetTimeCompression (MOCK.timecomp), SaveCheckpoint (prints the table and the world as one CPSAVE line) / LoadCheckpoint (MOCK.resume = such a line:
-- a fresh start after it, the world is compared with the saved one: CPCHECK), and a watch over the clock of quiet stages with its own list of contacts.
-- Missions with a landing (MOCK.landing = { range, hit, gun_range, harm }): landing craft that run in and land or are hit, columns of vehicles, hidden forts,
-- SpawnNew, and a player made of numbers (scenario.bot): see the block "landing".
-- Data: MOCK = { units, bases, paths, natives, classes, objectives, player, scenario, seed, difficulty, tmax, script, libs }

math.randomseed = nil
os.execute = function(cmd) MOCK_LOG("BLOCKED os.execute " .. tostring(cmd)) end    -- luaMissionCompletedNew calls an outside program
io.popen = nil

local T, NEXT, SEED = 0, 1000, MOCK.seed or 1
local ents, byname, scripts, listeners, later, counts, errs, dead_calls = {}, {}, {}, {}, {}, {}, 0, {}
local stdprint = print
function MOCK_LOG(s) stdprint(string.format("%7.1f %s", T, s)) end
print = function(...)
	local t = {}
	for i = 1, select("#", ...) do t[i] = tostring((select(i, ...))) end
	MOCK_LOG(table.concat(t, " "))
end
local seen_err = {}
local function fail(where, e)                                     -- each different error once, with its trace; all are counted
	errs = errs + 1; local k = where .. tostring(e)
	if not seen_err[k] then seen_err[k] = true; MOCK_LOG("MOCK ERROR " .. where .. ": " .. tostring(e)) end
end
local function guard(where, f, ...)
	local a = { ... }
	local n = select("#", ...)
	local ok, r = xpcall(function() return f(unpack(a, 1, n)) end, debug.traceback)
	if not ok then fail(where, r); return nil end
	return r
end
-- Wichmann-Hill: every product stays below 2^24, the game's Lua counts in 32-bit floats
local R1, R2, R3 = 100 + SEED * 7, 200 + SEED * 11, 300 + SEED * 13
local function rnd()
	R1, R2, R3 = math.mod(171 * R1, 30269), math.mod(172 * R2, 30307), math.mod(170 * R3, 30323)
	return math.mod(R1 / 30269 + R2 / 30307 + R3 / 30323, 1)
end

function random(a, b, c)
	if c ~= nil then return end                                                              -- as the engine: three arguments give nothing (ESMP02: random(1,2,3))
	if a == nil then return math.floor(rnd() * 32767) end           -- as the engine: a whole number 0..32766, never 0..1 (flight O3: "bearing 30 km 566500")
	if b == nil then a, b = 0, a end
	return a + math.floor(rnd() * (b - a + 1))
end
log = function(s) fail("log", s) end
thisTable, recon = {}, {}
CLASSES = setmetatable({}, { __index = function(_, id) return MOCK.classes[id] end })
VehicleClass = CLASSES

local function new_ent(d, name)
	NEXT = NEXT + 1
	local e = { ID = tostring(NEXT), Name = name or d.name, Party = d.party, Dead = false, Class = MOCK.classes[d.class] or { Type = d.type, ID = d.class, HP = MOCK.pace and 100000 or nil }, ClassID = d.class }
	local s = { e = e, d = d, x = d.x, z = d.z, y = d.plane and 300 or 0, hp = 1, speed = d.speed or 8, order = nil, h = d.hdg or 0, tp = 8, role = d.role or 9, wing = d.plane and (d.wing or 3) or nil }
	ents[e.ID] = s; thisTable[e.ID] = e; byname[e.Name] = e
	if d.base then s.slots = {}; s.nslots = 3 end
	if d.type == "MotherShip" then s.slots = {}; s.nslots = 4 end
	return e
end
local function st(u, fn)
	if type(u) ~= "table" or not u.ID then return nil end
	local s = ents[u.ID]
	if s and u.Dead and fn then dead_calls[fn] = (dead_calls[fn] or 0) + 1 end
	return s
end
local HIDDEN = {}
DEADNAMES = {}
local KNOWN                                                    -- MOCK.pace: is that unit on the recon list of the other side
for _, d in ipairs(MOCK.units) do if d.hidden then HIDDEN[d.name] = d else new_ent(d) end end
for _, d in ipairs(MOCK.bases) do d.base = true; if d.hidden then HIDDEN[d.name] = d else new_ent(d) end end
for _, d in ipairs(MOCK.points or {}) do d.base = true; d.type = "NavPoint"; d.party = 2; new_ent(d) end
local PATHS = {}
for _, p in ipairs(MOCK.paths) do NEXT = NEXT + 1; local e = { ID = tostring(NEXT), Name = p.name, Dead = false }; PATHS[e.ID] = p.points; byname[p.name] = e; thisTable[e.ID] = e end

local function kill(u, why)
	if not u or u.Dead then return end
	local s = ents[u.ID]
	if s and s.x then u.LastPosition = { x = s.x, y = s.y or 0, z = s.z } end      -- the game keeps it in the table of a unit that is gone
	u.Dead = true; if s then s.hp = 0 end               -- no ship: a script object the mission removes
	if byname[u.Name] == u then byname[u.Name] = nil end
	if s then DEADNAMES[u.Name] = true end
	for _, sc in pairs(scripts) do if sc.this == u then sc.think = nil end end
	MOCK_LOG("KILL " .. u.Name .. " (" .. why .. ")")
end
local function rebuild_recon()
	for p = 0, 2 do
		local own = {}
		for _, k in ipairs({ "battleship", "cruiser", "destroyer", "mothership", "submarine", "torpedoboat", "cargo", "landingship", "fighter", "divebomber",
			"levelbomber", "torpedobomber", "reconplane", "kamikaze", "airfield", "commandbuilding", "shipyard", "landfort", "coastgun", "vehicle", "landvehicle" }) do own[k] = {} end
		recon[p] = { own = own, enemy = {} }
	end
	for _, s in pairs(ents) do
		if not s.e.Dead and s.e.Party and s.e.Party <= 2 then
			local k = string.lower(s.d.type or "")
			local o = recon[s.e.Party].own
			o[k] = o[k] or {}; o[k][s.e.ID] = s.e
		end
	end
	for p = 0, 1 do recon[p].enemy = recon[1 - p].own end
	if KNOWN then for p = 0, 1 do
		local e = {}
		for k, us in pairs(recon[1 - p].own) do e[k] = {}; for id, u in pairs(us) do if KNOWN(u, p) then e[k][id] = u end end end
		recon[p].enemy = e
	end end
end

-- ---------------------------------------------------------------- natives with a meaning
local N = {}
function N.GameTime() return T end
function N.GetDifficulty() return MOCK.difficulty or 1 end
function N.SetParty(this, p) if this and this.ID and ents[this.ID] then this.Party = p end; return p end
function N.FindEntity(n) return byname[n] end
function N.GenerateObject(n, newname)
	local d = HIDDEN[n]
	if not d then fail("GenerateObject", "no hidden entity " .. tostring(n)); return nil end
	return new_ent(d, newname or n)
end
function N.TrulyDead(u) return u.Dead and true or false end      -- here a unit that dies is gone at once: the earliest the game can do it
function N.GetPosition(u)
	if u.x and u.z then return { x = u.x, y = u.y or 0, z = u.z } end
	if u.ID and u.Dead then return nil end                           -- as the game: a unit that is gone has no place (own/lua64/dead_units.inc)
	local s = st(u, "GetPosition")
	if not s then fail("GetPosition", "not an entity: " .. tostring(u.Name)); return nil end
	return { x = s.x, y = s.y, z = s.z }
end
local function xz(u) if u.ID then local s = ents[u.ID]; return s and s.x, s and s.z else return u.x, u.z end end
function N.GetDistance(a, b)
	local x, z = xz(a); local X, Z = xz(b)
	if not x or not X then return 1e9 end
	return math.sqrt((x - X) ^ 2 + (z - Z) ^ 2)
end
N.GetDistance3D = N.GetDistance
function N.GetProperty(u, k)
	local s = st(u, "GetProperty"); if not s then return nil end
	if k == "slots" then
		local o = {}
		for i = 1, s.nslots or 0 do local q = s.slots[i]; if q and ents[q] and ents[q].e.Dead then s.slots[i] = nil end; o[i] = { squadron = s.slots[i] } end
		return o
	end
	if k == "NumSlots" then return s.nslots or 0 end
	return 0
end
function N.SetAirBaseSlotCount(u, n) local s = st(u); if s then s.nslots = n end end
function N.IsReadyToSendPlanes(u) local s = st(u); return s and s.slots ~= nil and T - (s.lastlaunch or -999) > 60 end
function N.LaunchSquadron(u, cls, n)
	local s = st(u); s.lastlaunch = T
	for i = 1, s.nslots do if not s.slots[i] then
		local e = new_ent({ name = u.Name .. "_sq" .. NEXT, class = cls, type = (MOCK.classes[cls] or {}).Type, party = u.Party, x = s.x, z = s.z, speed = 38, plane = true, role = s.role })
		s.slots[i] = e.ID; ents[e.ID].die = T + 900; return i
	end end
	fail("LaunchSquadron", "no free slot on " .. u.Name)
end
function N.PilotSetTarget(u, t) local s = st(u, "PilotSetTarget"); if s then s.order = { to = t } end end
function N.Kill(u, quiet) if quiet and type(u) == "table" and ents[u.ID] then ents[u.ID].taken = true end; if type(u) ~= "table" or not u.ID then return fail("Kill", "not a unit") end; kill(u, "script") end
function N.StartLanding2(u)                                    -- within 1000 m of a base of the other side: it is taken 60 s later (the men are not modelled)
	local s = st(u, "StartLanding2"); local b, d
	for _, x in pairs(ents) do if x.d.base and x.d.type == "CommandBuilding" and x.e.Party ~= u.Party then local y = N.GetDistance(u, x.e); if not d or y < d then b, d = x.e, y end end end
	if not b or d > 1000 then return -1 end
	s.order = nil
	if not b.landing then b.landing = true; table.insert(later, { T + 60, "landing", function() b.Party = u.Party; MOCK_LOG("CAPTURE " .. b.Name) end, {} }) end
	return 1
end
function N.GetHpPercentage(u) local s = st(u); return s and s.hp or 0 end
function N.SetInvincible(u, v) local s = st(u, "SetInvincible"); if s then s.floor = v == true and 1 or type(v) == "number" and v or nil end end   -- true: no damage, a number: the hull does not fall below it
function N.GetShipMaxSpeed(u) local s = st(u); return s and s.speed or 0 end
-- dunkirk: speeds. SetShipSpeed holds until the next one; what she makes good is measured by sail()
function N.SetShipSpeed(u, v) local s = st(u, "SetShipSpeed"); if s and type(v) == "number" then s.cruise = v end end
function N.GetEntitySpeed(u) local s = st(u, "GetEntitySpeed"); return s and s.v or 0 end
-- dunkirk: squadrons. They fly like ships do; within 350 m of the target the bombs fall (s.load empty). wing = 3 planes, KILLPLANE shoots one down
-- one bomb for each plane; MOCK.drop_gap: they drop that many s apart (0 = together), and every rack is loaded again 60 s after its drop
function N.GetPayloads(u)
	local s, o = st(u, "GetPayloads"), {}
	for i = 1, s and s.d.equip and s.wing or 0 do
		local at = s.dropped and s.dropped + (i - 1) * (MOCK.drop_gap or 0)
		if not at or T < at or (MOCK.drop_gap and T >= at + 60) then table.insert(o, 1) end
	end
	return o
end
function N.GetSquadronPlanes(u) local s = st(u); local o = {}; for i = 1, s and s.wing or 0 do o[i] = { ID = u.ID .. "_" .. i, Name = u.Name .. "_" .. i, Dead = false, Party = u.Party, Class = u.Class } end; return o end
-- the border: each edge has three zones (N and S from west to east, E and W from north to south), their sides are the same on every map (engine: 004E6C00)
-- until the script changes them; squadrons leave by the nearest one of their own side
local ZONES = { N = { 0, 1, 0 }, E = { 1, 0, 1 }, S = { 0, 1, 0 }, W = { 1, 0, 1 } }
local function zone_at(x, z)
	local B = MOCK.border; local over = { N = z - B[2], S = -B[2] - z, E = x - B[1], W = -B[1] - x }; local e
	for _, k in ipairs({ "N", "S", "E", "W" }) do if not e or over[k] > over[e] then e = k end end
	local r = (e == "N" or e == "S") and (x + B[1]) / (2 * B[1]) or (B[2] - z) / (2 * B[2])
	return e, math.max(1, math.min(3, math.floor(r * 3) + 1)), over[e]
end
function N.SetBorderZoneParty(p, side) local x, z = xz(p); local e, i = zone_at(x, z); ZONES[e][i] = side end
function N.PilotRetreat(u)
	local s, B = st(u, "PilotRetreat"), MOCK.border; if not s then return end
	local best, bd, name
	for _, e in ipairs({ "N", "E", "S", "W" }) do for i = 1, 3 do if ZONES[e][i] == u.Party then
		local x, z
		if e == "N" or e == "S" then x, z = math.max((2 * i - 5) / 3 * B[1], math.min((2 * i - 3) / 3 * B[1], s.x)), e == "N" and B[2] + 3000 or -B[2] - 3000	-- the engine: the middle of the zone, and on
		else x, z = e == "E" and B[1] + 3000 or -B[1] - 3000, math.max((3 - 2 * i) / 3 * B[2], math.min((5 - 2 * i) / 3 * B[2], s.z)) end
		local d = math.sqrt((x - s.x) ^ 2 + (z - s.z) ^ 2)
		if not bd or d < bd then best, bd, name = { x = x, y = 0, z = z }, d, e .. i end
	end end end
	if best then s.order = { to = best, leave = true }; MOCK_LOG("RETREAT " .. u.Name .. " side " .. u.Party .. " to " .. name) else fail("PilotRetreat", "no zone of side " .. tostring(u.Party)) end
end
function N.PilotMoveTo(u, t) local s = st(u, "PilotMoveTo"); if s then s.order = { to = t } end end
function N.PilotMoveOnPath(u, p, fm, sm) return N.NavigatorMoveOnPath(u, p, fm, sm) end
function N.IsInBorderZone(u)                                      -- the side of the zone, nil inside the map (the last 500 m count as outside: nothing sails or flies over the edge here)
	local s = st(u, "IsInBorderZone"); if not s then return nil end
	local e, i, over = zone_at(s.x, s.z); if over > (s.d.plane and 0 or -500) then return ZONES[e][i] end
end
-- the engine takes a plane away 1000 m outside the map, one that leaves by PilotRetreat after 20 s outside at the latest: Dead with KillReason "exitzone", no kill for anybody. The
-- planes of a squadron go one after the other, so its number shrinks before it is gone
local function leave_map(s, dt)
	if not s.d.plane then return end
	local _, _, over = zone_at(s.x, s.z)
	if over <= 0 then s.out = nil; return end
	s.out = (s.out or 0) + dt
	if (s.wing or 1) > 1 and s.out >= 5 and math.mod(s.out, 5) == 0 then s.wing = s.wing - 1; MOCK_LOG("LEFT one plane of " .. s.e.Name .. ", " .. s.wing .. " still here") end
	if over > 1000 or (s.order and s.order.leave and s.out >= 20) then
		local u = s.e; u.Dead, u.KillReason, s.hp = true, "exitzone", 0
		if byname[u.Name] == u then byname[u.Name] = nil end
		MOCK_LOG("LEFT " .. u.Name .. " is outside the map (exitzone)")
		for _, l in pairs(listeners) do if l.kind == "exitzone" then for _, x in pairs(l.t.entity or {}) do if x == u then guard("listener " .. l.id, _G[l.t.callback], u) end end end end
	end
end
function N.SquadronSetTravelAlt(u, y) local s = st(u, "SquadronSetTravelAlt"); if s then s.y = y end end
function KILLPLANE(u, why) local s = ents[u.ID]; if s and not u.Dead then s.wing = (s.wing or 1) - 1; if s.wing <= 0 then kill(u, why) end end end
function N.SetShipMaxSpeed(u, v) local s = st(u, "SetShipMaxSpeed"); if s and type(v) == "number" then s.speed = v end end
-- whom the player holds, as the engine: the unit he steers, also with the map open; nil only when that unit is lost and he has not taken another. SetSelectedUnit
-- does nothing, and says nothing, unless the unit lives, is of the player's side and may be taken by a player (role 9 = PLAYER_ANY: the scene's "Any Player", also what a
-- unit without that line gets; "AI control" = 8; SetRoleAvailable changes it at once)
function N.GetSelectedUnit() return SELECTED and not SELECTED.Dead and SELECTED or nil end
function N.SetRoleAvailable(u, what, who) local s = st(u, "SetRoleAvailable"); if s and type(who) == "number" then s.role = who end end
local function usable(s) return s and not s.e.Dead and not s.d.base and s.e.Party == MOCK.player and s.role == 9 end
function N.IsUnitSelectable(u) return usable(type(u) == "table" and u.ID and ents[u.ID]) and true or false end
function N.SetSelectedUnit(u)
	if type(u) ~= "table" or u.Dead then return fail("SetSelectedUnit", "nil or dead unit") end
	if not usable(ents[u.ID]) then MOCK_LOG("SELECT " .. tostring(u.Name) .. " has no effect: not a unit the player may take (role " .. tostring(ents[u.ID] and ents[u.ID].role) .. ")"); return end
	if SELECTED ~= u then MOCK_LOG("SELECT " .. u.Name) end
	SELECTED = u
end
local MAP = false                                                  -- the scenario map_open opens it
function N.IsGUIActive(name) return MAP and name == "GUI_map" end
-- M7, the player holds a living unit: watched in every run from the start of the stages to the end of the mission, in seconds of REAL time (a quiet stage may run faster)
local HOLD = { gap = 0, none = 0 }
local function hold_watch(dt, factor)
	if not rawget(_G, "MKR") or not MKR.started or MKR.ended or MOCK.result then return end
	local any = nil
	for _, s in pairs(ents) do if usable(s) and (not any or s.e.Name < any.e.Name) then any = s end end
	if any and HOLD.had_none and not N.GetSelectedUnit() then SELECTED = any.e; MOCK_LOG("SELECT " .. any.e.Name .. " by the engine: the first unit there is again") end
	HOLD.had_none = not any
	if N.GetSelectedUnit() then HOLD.gap, HOLD.none = 0, 0; return end
	if any then HOLD.gap = HOLD.gap + dt / factor; if HOLD.gap > 2 and not HOLD.said then HOLD.said = true; fail("M7", "the player holds no unit for more than 2 s, but may take " .. any.e.Name) end
	else HOLD.none = HOLD.none + dt / factor; if HOLD.none > 5 and not HOLD.over then HOLD.over = true; fail("M7", "no unit is left the player may take, and the mission goes on") end end
end
function N.JoinFormation(u, l)
	if type(l) ~= "table" or l.Dead then return fail("JoinFormation", "leader nil or dead") end
	local s = st(u, "JoinFormation"); s.order = { form = l, dx = s.x - ents[l.ID].x, dz = s.z - ents[l.ID].z }
	if math.abs(s.order.dx) + math.abs(s.order.dz) > 6000 then MOCK_LOG("WARN " .. u.Name .. " joins " .. l.Name .. " from far away") end
end
function N.LeaveFormation(u) local s = st(u); if s then s.order = nil end end
function N.IsInFormation(u) local s = st(u); return s and s.order and s.order.form and true or false end
function N.NavigatorStop(u) local s = st(u, "NavigatorStop"); s.order = nil; s.halted = true end
function N.NavigatorMoveToPos(u, p) st(u, "NavigatorMoveToPos").order = { to = p } end
function N.NavigatorAttackMove(u, t) if type(t) ~= "table" then return fail("NavigatorAttackMove", "no target") end; st(u, "NavigatorAttackMove").order = { to = t, stop = 2500 } end
function N.NavigatorMoveToRange(u, t) if type(t) ~= "table" then return fail("NavigatorMoveToRange", "no target") end; st(u, "NavigatorMoveToRange").order = { to = t, stop = 150 } end
function N.NavigatorMoveOnPath(u, p, fm, sm)
	local pts = PATHS[p.ID]
	if not pts then return fail("NavigatorMoveOnPath", tostring(p.Name) .. " is not a path") end
	local s = st(u, "NavigatorMoveOnPath"); local best, bd = 1, 1e18
	for i, q in ipairs(pts) do local d = (q[1] - s.x) ^ 2 + (q[2] - s.z) ^ 2; if d < bd then best, bd = i, d end end
	s.order = { path = pts, i = best, circle = fm == PATH_FM_CIRCLE }
end
function N.FillPathPoints(p) local o = {}; for i, q in ipairs(PATHS[p.ID] or {}) do o[i] = { x = q[1], y = 0, z = q[2] } end; return o end
function N.AddDamage(u, n) local s = st(u, "AddDamage"); if s then s.hp = math.max(0.05, s.hp - n / 100000) end end
function N.CreateScript(fn, ...)
	NEXT = NEXT + 1
	local this = { ID = tostring(NEXT), Name = "script_" .. NEXT, Dead = false }
	thisTable[this.ID] = this
	scripts[this.ID] = { this = this, t = T }
	local f = _G[fn]
	if type(f) ~= "function" then fail("CreateScript", "no function " .. tostring(fn)); return this end
	guard("script " .. fn, f, this, ...)
	return this
end
function N.SetThink(this, fn) local s = scripts[this.ID]; if s then s.think = fn; if s.t < T then s.t = T end elseif this.ID then scripts[this.ID] = { this = this, t = T, think = fn } end end
function N.ClearThink(this) local s = scripts[this.ID]; if s then s.think = nil end end
function N.SetWait(this, d) local s = scripts[this.ID]; if s then s.t = T + d end end
function N.DeleteScript(this) this.Dead = true; scripts[this.ID] = nil end
local function run_later(dt, where, f, ...) table.insert(later, { T + dt, where, f, { ... } }) end
local function by_name(cb, where) if cb == nil or cb == "" then return end
	local f = type(cb) == "function" and cb or _G[cb]
	if type(f) ~= "function" then return fail(where, "callback " .. tostring(cb) .. " does not exist") end; return f end
-- the dark screen has one waiting function, as in the game (features/fade_watch.cpp): a new Blackout throws the one of before away, and what it should have done never happens
local fade
function N.Blackout(on, cb, t)
	local f = by_name(cb, "Blackout")
	if fade and fade.f ~= f then fail("Blackout", "replaces a waiting one: " .. tostring(fade.name) .. " is never called") end
	if fade then fade.f = nil end
	fade = nil
	if not f then return end
	local mine = { f = f, name = cb }
	fade = mine
	run_later(type(t) == "number" and t or 1, "Blackout cb", function() if mine.f then fade = nil; mine.f() end end)
end
function N.MissionNarrative(text, cb) MOCK_LOG("NARRATIVE " .. tostring(text)); local f = by_name(cb, "MissionNarrative"); if f then run_later(5, "narrative cb", f) end end
function N.StartDialog(id, tab)
	local dt = 0
	for _, r in ipairs((tab or {}).sequence or {}) do
		if r.type == "pause" then dt = dt + (r.time or 0)
		elseif r.type == "callback" then local f = by_name(r.callback, "StartDialog " .. tostring(id)); if f then run_later(dt, "dialog cb " .. id, f) end
		elseif r.message then dt = dt + 4
		else fail("StartDialog", "row of " .. tostring(id) .. " has no message") end
	end
	MOCK_LOG("DIALOG " .. tostring(id))
end
do                                                               -- the names of the inputs, from the game's own table
	local f = io.open(MOCK.libs .. "/scripts/datatables/Inputs.lua")
	if f then for l in f:lines() do local _, _, k, v = string.find(l, "^(IC_[%w_]+)%s*=%s*(%d+)"); if k then _G[k] = tonumber(v) end end; f:close() end
end
function N.AddListener(kind, id, t)
	if kind == "input" and IC_ENDMOVIEPLAY and type(t.inputID) == "table" and t.inputID[1] == nil then fail("AddListener", id .. ": no such input") end
	listeners[kind .. "/" .. id] = { kind = kind, id = id, t = t }; if not _G[t.callback] then fail("AddListener", "callback " .. tostring(t.callback)) end
end
function N.RemoveListener(kind, id) listeners[kind .. "/" .. id] = nil end
function N.HackPressInput(input, value)
	if type(input) ~= "number" then return fail("HackPressInput", "no input number") end
	MOCK_LOG("PRESS " .. input .. " by script: no listener hears it")       -- as the engine: the press is set after the listeners of this frame were asked, and is old in the next
end
function N.IsListenerActive(kind, id) return listeners[kind .. "/" .. id] ~= nil end
function N.Objectives_Add(party, pl, id, text, level) OBJ = OBJ or {}; if OBJ[id] then fail("Objectives_Add", id .. " twice") end; OBJ[id] = "active"; MOCK_LOG("OBJ add " .. tostring(level) .. " " .. tostring(id) .. " " .. tostring(text)) end
function N.Objectives_Completed(party, pl, id) if not (OBJ or {})[id] then fail("Objectives_Completed", tostring(id) .. " not added") end; OBJ[id] = "completed"; MOCK_LOG("OBJ completed " .. tostring(id)) end
function N.Objectives_Failed(party, pl, id) if not (OBJ or {})[id] then fail("Objectives_Failed", tostring(id) .. " not added") end; OBJ[id] = "failed"; MOCK_LOG("OBJ failed " .. tostring(id)) end
function N.Scoring_SetMissionCompleted(v) MOCK.result = MOCK.result or (v and "won" or "lost"); MOCK_LOG("ENGINE mission " .. (v and "completed" or "failed")) end
function N.EndScene() MOCK.ended = true end
function N.GetMeasure() return "globals.kilometer" end
function N.GetActDialogIDs() return {} end
function N.GetCameraState() return { Position = { x = 0, y = 300, z = 0 }, Target = { x = 0, y = 0, z = 1000 }, Rotation = { x = 0, y = 0, z = 0 } } end
function N.GetRotation(u) return { x = 0, y = 0, z = 0 } end
function N.GetClosestBorderZone(p) return { x = p.x < 0 and -50000 or 50000, y = 0, z = p.z } end
function N.IsClassChanged() return false end
function N.DoFile(p) local f = MOCK.libs .. "/" .. string.gsub(p, "\\", "/"); local c = loadfile(f) or loadfile(string.gsub(f, "Scripts/", "scripts/")); if not c then return fail("DoFile", "cannot load " .. p) end; return c() end
local function around(u, dist, who, plane)
	local s = st(u); local o = {}
	for _, e in pairs(ents) do
		if not e.e.Dead and e ~= s and not e.d.base and (e.d.plane or false) == plane and N.GetDistance(u, e.e) <= dist
			and (who ~= "enemy" or e.e.Party ~= u.Party) and (who ~= "own" or e.e.Party == u.Party) then table.insert(o, e.e) end
	end
	return o
end
function N.GetShipsAround(u, d, w) return around(u, d, w, false) end
function N.GetPlanesAround(u, d, w) return around(u, d, w, true) end

local DT = 0.5
local cpstate = {}
if MOCK.pace then
	local KIND = { MotherShip = "ship", BattleShip = "ship", Cruiser = "ship", Destroyer = "ship", TorpedoBoat = "ship", Cargo = "ship", LandingShip = "ship", Submarine = "sub",
		Fighter = "plane", DiveBomber = "plane", TorpedoBomber = "plane", LevelBomber = "plane", SmallReconPlane = "plane", LargeReconPlane = "plane", Kamikaze = "plane" }
	local function kind(s) return KIND[s.e.Class.Type] end
	local function near(s, party, range, scout)                   -- the first unit of `party` (ship, sub, plane) within range of s; scout = the range of its planes and submarines
		for _, o in pairs(ents) do
			local r = scout and kind(o) ~= "ship" and scout or range
			if o.e.Party == party and not o.e.Dead and kind(o) and (o.x - s.x) ^ 2 + (o.z - s.z) ^ 2 <= r * r then return o end
		end
	end
	function KNOWN(u, party)
		local s = ents[u.ID]; local k = kind(s)
		return not k or near(s, party, MOCK.pace.recon[k]) ~= nil
	end
	function N.ForceRecon() rebuild_recon() end
	function N.GetAvailablePowerups() return {} end
	-- as the engine: the third argument turns the other way round than GetRotation (campaign: 360 - rot.y)
	function N.PutTo(u, p, h) local s = st(u, "PutTo"); if not s or type(p) ~= "table" or not p.x then return fail("PutTo", "no unit or no place") end
		s.x, s.y, s.z = p.x, p.y or 0, p.z; if h then s.h = math.mod(720 - h, 360) end end
	function N.GetRotation(u) local s = st(u); return { x = 0, y = s and s.h or 0, z = 0 } end
	function N.GetFormationLeader(u)
		local s = st(u); if not s then return nil end
		if s.order and s.order.form then return s.order.form end
		for _, o in pairs(ents) do if o.order and o.order.form == u and not o.e.Dead then return u end end
	end
	function N.GetSubmarineDepthLevel(u) local s = st(u); return s and s.depth or 0 end
	function N.SetSubmarineDepthLevel(u, n) local s = st(u, "SetSubmarineDepthLevel"); if s then s.depth = n end end
	function N.ShipSetTorpedoStock(u, n) local s = st(u, "ShipSetTorpedoStock"); if s then s.tp = n end end
	function N.GetCatapultStock(u) local s = st(u); return s and s.cat or 0 end
	function N.SetCatapultStock(u, n) local s = st(u); if s then s.cat = n end end
	local prop = N.GetProperty
	function N.GetProperty(u, k)
		if k == "reconlevel" then return { [0] = KNOWN(u, 0) and 2 or 0, [1] = KNOWN(u, 1) and 2 or 0 } end		-- luaGetReconLevel: 0 unknown .. 2 seen, by side
		if k == "TorpedoStock" then local s = st(u); return s and s.tp or 0 end
		if k == "Stock" then return {} end
		return prop(u, k)
	end
	function N.AddDamage(u, n) local s = st(u, "AddDamage"); if s then if n >= 1e6 then kill(u, "AddDamage") else s.hp = math.max(0.05, s.hp - n / ((u.Class.HP or 100000) * (s.d.hull or 1))) end end end
	-- ---- the clock
	local TC, set_at = 1, 0
	if MOCK.timecomp then
		function N.SetTimeCompression(f)
			f = math.max(1, math.min(8, f)); if MOCK.data and MOCK.data.tc_refuse then f = 1 end
			if f == 1 and TC > 1 then cpstate.slowed = T end
			if f ~= TC then MOCK_LOG(string.format("TIMECOMP x%g (script)", f)) end
			TC = f; set_at = T; return f
		end
		function N.GetTimeCompression() return TC end
		function cpstate.factor() return TC end
	end
	-- the watch: its own list of contacts, compared with what the runtime makes of the clock
	local W = { calm = 0, hp = {} }
	function cpstate.watch()
		if not MOCK.timecomp or not rawget(_G, "MKR") or not MKR.started or MKR.ended then return end
		for _, t in ipairs(MOCK.data and MOCK.data.tc_reset or {}) do if T == t and TC > 1 then TC = 1; W.calm = T; MOCK_LOG("TIMECOMP x1 (movie)") end end
		local quiet, any = nil, false
		for i, x in ipairs(MKR.stages) do if x.status == "run" then
			local d = MOCK.pace.stages[i]; if any and not quiet then quiet = nil elseif d.quiet then quiet = d.quiet; quiet.n = i else quiet = nil end; any = true
			if not d.quiet then quiet = nil; break end
		end end
		if not quiet then
			if TC > 1 then W.late = W.late or T; if T - W.late > 6 then fail("pace", "clock at x" .. TC .. " outside a quiet stage") end else W.late = nil end
			W.n = nil; cpstate.slowed = nil; return
		end
		if W.n ~= quiet.n then W.n = quiet.n; W.calm = T; W.since = nil; W.hp = {} end
		local me, seen = MOCK.player, nil
		for _, s in pairs(ents) do
			local k = kind(s)
			if k and not s.e.Dead and s.e.Party == 1 - me and ((KNOWN(s.e, me) and near(s, me, quiet.contact_range, quiet.scout_range)) or (k ~= "sub" and near(s, me, quiet.safety or 2500))) then seen = s.e.Name; break end
		end
		for id, s in pairs(ents) do if s.e.Party == me and kind(s) and kind(s) ~= "plane" then
			local hp = s.e.Dead and (s.taken and W.hp[id] or 0) or s.hp       -- Kill(u, true): the script took her away, that is no hit
			if W.hp[id] and hp < W.hp[id] - 0.001 then W.hit = T; W.hit_who = s.e.Name end
			W.hp[id] = hp
		end end
		if not seen and MK.hooks and MK.hooks.busy and _G[MK.hooks.busy](quiet.n) then seen = "the hook busy" end
		if seen then W.since = W.since or T; W.seen = T else W.since = nil end
		if seen or W.hit == T then W.calm = T end
		if TC > 1 then
			local from = W.since or (W.hit and W.hit > set_at and W.hit) or nil
			if from and T - math.max(from, set_at) > TC + 1 then
				fail("pace", "contact (" .. tostring(seen or "hit " .. tostring(W.hit_who)) .. ") for more than a second of real time at x" .. TC)
			end
		else
			if cpstate.slowed and T - math.max(W.seen or -99, W.hit or -99) > 12 then fail("pace", "the clock slowed down without a contact (an unseen submarine gives herself away?)") end
			if T - math.max(W.calm, set_at) > quiet.calm_s + 12 and not (MOCK.data and MOCK.data.tc_refuse) then fail("pace", "calm for " .. quiet.calm_s .. " s and more, still x1") end
		end
		cpstate.slowed = nil
	end
	-- ---- checkpoints
	local function lit(v, depth)
		local t = type(v)
		if t == "number" then if v ~= v or v > 1e30 or v < -1e30 then fail("SaveCheckpoint", "not a finite number"); return "0" end; return string.format("%.9g", v) end
		if t == "boolean" then return tostring(v) end
		if t == "string" then return (string.gsub(string.format("%q", v), "\\\n", "\\n")) end
		if t ~= "table" then fail("SaveCheckpoint", "a " .. t .. " in the table: the engine leaves it out"); return "nil" end
		if depth > 12 or v.Class then fail("SaveCheckpoint", "a unit or a table in itself: the engine would copy for ever"); return "nil" end
		local o = {}
		for k, x in pairs(v) do
			if type(k) == "string" then table.insert(o, "[" .. lit(k, 0) .. "]=" .. lit(x, depth + 1))
			elseif type(k) == "number" and math.floor(k) == k then table.insert(o, "[" .. k .. "]=" .. lit(x, depth + 1))
			else fail("SaveCheckpoint", "key " .. tostring(k)) end
		end
		return "{" .. table.concat(o, ",") .. "}"
	end
	local function world()
		local o = { units = {}, dead = {} }
		for _, s in pairs(ents) do
			if not s.e.Dead and not s.d.plane and s.d.type ~= "NavPoint" then
				table.insert(o.units, { n = s.e.Name, p = s.e.Party, x = s.x, z = s.z, h = s.h or 0, hp = s.hp, tp = s.tp, d = s.depth, l = s.order and s.order.form and s.order.form.Name, b = s.d.base or false })
			end
		end
		for n, _ in pairs(DEADNAMES) do table.insert(o.dead, n) end
		return o
	end
	function N.SaveCheckpoint(t) MOCK_LOG("CPSAVE " .. t.CheckPoint.Num[1] .. " { data = " .. lit(t, 0) .. ", world = " .. lit(world(), 0) .. " }"); return true end
	local function copy(v) if type(v) ~= "table" then return v end; local o = {}; for k, x in pairs(v) do o[k] = copy(x) end; return o end
	function N.LoadCheckpoint() if not MOCK.resume then return nil end; cpstate.loaded = true; return copy(MOCK.resume.data) end
	function cpstate.check()                                       -- in the step of the load, before anything sails on
		if not cpstate.loaded or cpstate.checked or not rawget(_G, "MKR") or not MKR.started then return end
		cpstate.checked = true
		local bad, have = {}, {}
		for _, s in pairs(ents) do if not s.e.Dead and not s.d.plane then have[s.e.Name] = s end end
		for _, r in ipairs(MOCK.resume.world.units) do
			local s = have[r.n]
			if not s then table.insert(bad, r.n .. " is missing")
			else
				if s.e.Party ~= r.p then table.insert(bad, r.n .. " side " .. tostring(s.e.Party)) end
				if math.abs(s.hp - r.hp) > 0.01 then table.insert(bad, string.format("%s hull %.2f want %.2f", r.n, s.hp, r.hp)) end
				if not r.b then
					local d = math.sqrt((s.x - r.x) ^ 2 + (s.z - r.z) ^ 2)
					if d > 2 then table.insert(bad, string.format("%s %.0f m away", r.n, d)) end
					local a = math.mod(math.abs((s.h or 0) - r.h), 360); if a > 2 and a < 358 then table.insert(bad, string.format("%s heading %.0f want %.0f", r.n, s.h, r.h)) end
					if s.tp ~= r.tp or (s.depth or 0) ~= (r.d or 0) then table.insert(bad, r.n .. " torpedoes or depth") end
					if r.l and not (s.order and s.order.form and s.order.form.Name == r.l) then table.insert(bad, r.n .. " not behind " .. r.l) end
				end
			end
		end
		for _, n in ipairs(MOCK.resume.world.dead) do if have[n] then table.insert(bad, n .. " was dead and is back") end end
		table.sort(bad)
		MOCK_LOG(table.getn(bad) == 0 and "CPCHECK ok " .. table.getn(MOCK.resume.world.units) .. " units" or "CPCHECK DIFF " .. table.concat(bad, "; "))
	end
end

-- ---------------------------------------------------------------- landing: craft, columns, hidden forts, SpawnNew, and the bot
-- An ESTIMATE of the fight, no simulation of guns: hit = the chance of the engine's [assault] rule that one living gun in reach takes a craft on its run (once per gun and
-- craft); harm = hull share per minute an enemy unit that is near its target takes from it, by type. The bot's times are given, with a scatter of a fifth by the seed.
local LAND = MOCK.landing
if LAND then
	local triggers, muted, bot = {}, {}, MOCK.data and MOCK.data.bot or {}
	local function some(t) return t * (0.8 + 0.4 * rnd()) end
	for _, h in ipairs(MOCK.data and SEED > 1 and MOCK.data.hits or {}) do h.from = some(h.from or 0) end
	local make = new_ent
	new_ent = function(d, name)
		local e = make(d, name)
		if d.convoy then
			e.Members = {}
			for i = 1, d.convoy do
				local m = make({ name = d.name .. "." .. i, class = d.class, type = "LandVehicle", party = d.party, x = d.x, z = d.z, base = true, speed = 0 })
				e.Members[i] = m; ents[m.ID].slots = nil; ents[m.ID].of = e
			end
			ents[e.ID].speed = 0
			for _, q in ipairs(MOCK.paths) do if q.name == d.road then
				ents[e.ID].road, q.points.long = q.points, 0
				for i = 2, table.getn(q.points) do q.points.long = q.points.long + math.sqrt((q.points[i][1] - q.points[i - 1][1]) ^ 2 + (q.points[i][2] - q.points[i - 1][2]) ^ 2) end
			end end
		end
		ents[e.ID].came = T
		return e
	end
	function N.LandConvoyStart(c) local s = st(c, "LandConvoyStart"); if not s.road then return fail("LandConvoyStart", c.Name .. " has no road") end; s.driving = true end
	function N.LandConvoySetSpeed(c, v) local s = st(c, "LandConvoySetSpeed"); if s and type(v) == "number" and v > 0 then s.speed = v else fail("LandConvoySetSpeed", tostring(v)) end end
	function N.LandConvoyStop(c) local s = st(c, "LandConvoyStop"); if s then
		s.driving = nil
		if s.road then MOCK_LOG(string.format("CONVOY %s stops, its head %.0f m before the end of the road", c.Name, s.road.long - (s.along or 0) - (table.getn(c.Members) - 1) * (s.d.gap or 25))) end
	end end
	function N.StartLanding2(u)
		local s, b, d = st(u, "StartLanding2"), nil, nil
		for _, x in pairs(ents) do if x.d.type == "CommandBuilding" and x.e.Party ~= u.Party then local y = N.GetDistance(u, x.e); if not d or y < d then b, d = x.e, y end end end
		if not b then return -5 end
		if s.run then return -8 end
		if MOCK.data and MOCK.data.bot and MOCK.data.bot.stuck == "sea" then return -4 end
		if d > LAND.range then return -7 end
		s.run = b; s.order = { to = b, stop = LAND.sand or 850 }
		return 1
	end
	function N.ArtilleryEnable(u, on) if type(on) ~= "boolean" then fail("ArtilleryEnable", "no boolean") end; if u and u.ID then muted[u.ID] = not on end end
	function N.PilotMoveTo(u, to) if type(to) ~= "table" then return fail("PilotMoveTo", "no place") end; local s = st(u, "PilotMoveTo"); if s then s.order = { to = to } end end
	function N.SquadronForceRelease(u) st(u, "SquadronForceRelease") end
	function N.AddProximityTrigger(u, name, fn, to, range)
		if type(_G[fn]) ~= "function" or type(to) ~= "table" then return fail("AddProximityTrigger", tostring(fn)) end
		table.insert(triggers, { u = u, fn = fn, to = to, range = range })
	end
	function N.SpawnNew(t)
		if type(_G[t.callback]) ~= "function" then return fail("SpawnNew", "callback " .. tostring(t.callback)) end
		local o, p = {}, t.area.refPos
		for i, g in ipairs(t.groupMembers) do
			local c = MOCK.classes[g.Type]
			if not c then return fail("SpawnNew", "class " .. tostring(g.Type)) end
			o[i] = new_ent({ name = g.Name, class = g.Type, type = c.Type, party = t.party, x = p.x, z = p.z, speed = 60, plane = true })
		end
		table.insert(later, { T + 1, "SpawnNew", _G[t.callback], o })
	end
	-- losses of this step
	local base_kill = kill
	kill = function(u, why)
		if bot.ruins and why ~= "script" and u and not u.Dead and ents[u.ID] and (ents[u.ID].d.type == "LandFort" or ents[u.ID].of) then ents[u.ID].hp = 0; return end	-- 0 % hull, but not Dead
		if u and not u.Dead and u.Members then for _, m in ipairs(u.Members) do base_kill(m, why) end end
		base_kill(u, why)
		local s = u and ents[u.ID]
		if s and s.of then local all = true; for _, m in ipairs(s.of.Members) do if not m.Dead then all = false end end; if all then base_kill(s.of, why) end end
	end
	function N.Kill(u, quiet)														-- again, for the kill of this block (columns and ruins); quiet = the script takes her away
		if type(u) ~= "table" or not u.ID then return fail("Kill", "not a unit") end
		if quiet and ents[u.ID] then ents[u.ID].taken = true end
		kill(u, "script")
	end
	local HARM = LAND.harm or {}
	local function guns(s)
		local n = 0
		for _, g in pairs(ents) do
			if g.d.base and g.d.type == "LandFort" and not g.e.Dead and g.e.Party ~= s.e.Party and not muted[g.e.ID] and (g.x - s.x) ^ 2 + (g.z - s.z) ^ 2 <= LAND.gun_range ^ 2 and string.find(g.e.Name, LAND.guns) then n = n + 1 end
		end
		return n
	end
	-- a convoy's road is a ring: row i stands (i - 1) gaps ahead of the convoy, and what passes the end of the road is at its start again (LandConvoy_PlaceMembers, units/land.cpp)
	local function on_road(pts, d)
		for i = 2, table.getn(pts) do
			local a, b = pts[i - 1], pts[i]
			local l = math.sqrt((b[1] - a[1]) ^ 2 + (b[2] - a[2]) ^ 2)
			if d <= l then return a[1] + (b[1] - a[1]) * d / l, a[2] + (b[2] - a[2]) * d / l end
			d = d - l
		end
		return pts[table.getn(pts)][1], pts[table.getn(pts)][2]
	end
	local function drive(s)
		local n = table.getn(s.e.Members)
		if s.driving then s.along = (s.along or 0) + s.speed * DT end
		if not s.road then return end
		for i, m in ipairs(s.e.Members) do
			local at, q = (s.along or 0) + (i - 1) * (s.d.gap or 25), ents[m.ID]
			if at > s.road.long and not s.round then s.round = true; MOCK_LOG(string.format("CONVOY %s: row %d is past the end of the road (%.0f m) and starts again inland", s.e.Name, i, s.road.long)) end
			q.x, q.z = on_road(s.road, math.mod(at, s.road.long))
			if i == n then s.x, s.z = q.x, q.z end
		end
	end
	function LAND.step()
		local craft, tick = {}, math.mod(T, 5) == 0
		for _, s in pairs(ents) do if not s.e.Dead then
			if s.run and not s.e.LandingFinished then table.insert(craft, s) end
			if s.d.convoy then drive(s) end
			local k = s.d.plane and s.e.Class.Type or s.e.Class and s.e.Class.Type
			if tick and s.e.Party ~= MOCK.player and HARM[k] and s.order and s.order.to and s.order.to.ID and not s.order.to.Dead and N.GetDistance(s.e, s.order.to) < 2600 then
				LAND.hurt(s.order.to, HARM[k] / 12 * (0.5 + rnd()), 0, "harm " .. s.e.Name)
			end
		end end
		table.sort(craft, function(a, b) return a.e.Name < b.e.Name end)
		for _, s in ipairs(craft) do
			local d = N.GetDistance(s.e, s.run)
			if not s.shot and d <= 1200 then s.shot = true; local n = guns(s); if rnd() > (1 - (bot.hit or LAND.hit)) ^ n then kill(s.e, "shore guns " .. n) end end
			if not s.e.Dead and bot.stuck ~= "sand" and d <= (LAND.sand or 850) + 15 then s.e.LandingFinished = true end
		end
		for i, t in pairs(triggers) do if t.u.Dead then triggers[i] = nil elseif N.GetDistance(t.u, t.to) < t.range then triggers[i] = nil; guard("trigger " .. t.fn, _G[t.fn], t.u) end end
	end
	-- the bot: what a player gets done, as times. columns, raiders, planes, night, lane = seconds after the unit came until it is destroyed (nil = never), enter = presses Enter
	-- so many seconds after a listener for a key is there, hit = another chance per gun, stuck = "sea": no craft gets a landing place, "sand": none gets its ramp down, sink = seconds at which the player's own unit is lost, drop = the squadrons' bombs leave at that second, ruins = a gun position that is shot to pieces stands on at 0 % hull and is not Dead, visit = places the player's plane looks at in turn
	function LAND.bot()
		local kinds = { { "^Raider", bot.raiders }, { "^Counter", bot.planes or bot.raiders }, { "^Night", bot.night }, { "^SBoot", bot.night }, { "^UBoot", bot.night and bot.night * 1.5 }, { "^Lane", bot.lane }, { "^Column_%d$", bot.columns } }
		for _, s in pairs(ents) do if not s.e.Dead and s.came and s.e.Party ~= MOCK.player then
			for _, k in ipairs(kinds) do if k[2] and string.find(s.e.Name, k[1]) then
				s.fate = s.fate or some(k[2])
				local skip = s.d.convoy and s.e.Name == "Column_" .. tostring(bot.skip_column)
				if not skip and T - s.came >= s.fate then kill(s.e, "bot") end
			end end
		end end
		for key, l in pairs(listeners) do
			if l.kind == "input" and bot.enter then l.since = l.since or T; if T - l.since >= bot.enter then l.since = T; guard("key " .. key, _G[l.t.callback], 3, 1) end end
			if l.kind == "ammoType" and T >= (bot.drop or 80) then for _, u in pairs(l.t.entity) do if not u.Dead and listeners[key] then guard("ammo " .. key, _G[l.t.callback], u) end end end
		end
		local me = N.GetSelectedUnit()
		for i, at in pairs(bot.sink or {}) do if T >= at and me then bot.sink[i] = nil; MOCK_LOG("LOST the player's unit " .. me.Name); kill(me, "bot sink"); return end end
		if me and ents[me.ID].d.plane and bot.visit then
			local s = ents[me.ID]; s.seen = s.seen or 1
			local to = byname[bot.visit[s.seen]]
			if to then s.speed = 90; s.order = { to = to }; if N.GetDistance(me, to) < 300 then s.seen = s.seen + 1 end end
		end
	end
end

local NAT = {}
for _, n in ipairs(MOCK.natives) do NAT[n] = true end
for n, f in pairs(N) do _G[n] = f end
setmetatable(_G, { __index = function(_, k)
	if NAT[k] then return function() counts[k] = (counts[k] or 0) + 1 end end
	return nil
end })

-- ---------------------------------------------------------------- the shared Lua, then the mission
local function load_real(p) local c, e = loadfile(p); if not c then error("cannot load " .. p .. ": " .. tostring(e)) end; c() end
for _, f in ipairs({ "fundamentals.lua", "global/luamw_init.lua", "global/timetable.lua", "global/commandhelpers.lua" }) do load_real(MOCK.libs .. "/scripts/" .. f) end
_ERRORMESSAGE = nil
os.execute = function(cmd) MOCK_LOG("BLOCKED os.execute " .. tostring(cmd)) end
for n, f in pairs(N) do _G[n] = f end                   -- the libs must not replace a native
VehicleClass = CLASSES
for id, s in pairs(ents) do thisTable[id] = s.e end      -- luamw_init starts with an empty thisTable: in the game the units come after the libs
for _, e in pairs(byname) do thisTable[e.ID] = e end
if not luaSetName then luaSetName = function() end end
rebuild_recon()
local c, e = loadfile(MOCK.script)
if not c then stdprint("MOCK SYNTAX " .. tostring(e)); os.exit(3) end
guard("script load", c)
for _, f in ipairs({ "luaPrecacheUnits", "luaEngineMovieInit", "luaStageInit" }) do if rawget(_G, f) then guard(f, _G[f]) end end

-- ---------------------------------------------------------------- the world and the scenario
local function sail(s, dt)
	local o = s.order
	s.v = 0
	if o then s.halted = true end
	if not o and MOCK.drift and s.d.hidden and not s.halted and not s.d.plane and not s.d.base then     -- MOCK.drift: a ship that comes in under way holds her course until somebody orders her
		s.v = MOCK.drift; s.x, s.z = s.x + math.sin(math.rad(s.h)) * s.v * dt, s.z + math.cos(math.rad(s.h)) * s.v * dt; return
	end
	if not o or s.d.base then return end
	local tx, tz
	if o.form then
		if o.form.Dead then s.order = nil; return end
		local l = ents[o.form.ID]; tx, tz = l.x + o.dx, l.z + o.dz
	elseif o.path then tx, tz = o.path[o.i][1], o.path[o.i][2]
	else
		if o.to.Dead then s.order = nil; return end
		tx, tz = xz(o.to)
	end
	if not tx then return end
	local dx, dz = tx - s.x, tz - s.z
	local v = s.cruise and math.min(s.cruise, s.speed) or s.speed
	local d, step = math.sqrt(dx * dx + dz * dz), v * dt
	if o.stop and d <= o.stop then return end
	if s.d.plane and o.to and d < 350 and s.d.equip and s.d.party ~= o.to.Party then s.dropped = s.dropped or T end
	s.v = math.min(d, step) / dt
	if d > 1 then s.h = math.mod(math.deg(math.atan2(dx, dz)) + 360, 360) end
	if d <= step then
		s.x, s.z = tx, tz
		if o.path then if o.i < table.getn(o.path) then o.i = o.i + 1 elseif o.circle then o.i = 1 else s.order = nil end elseif not o.form then s.order = nil end
	else s.x, s.z = s.x + dx / d * step, s.z + dz / d * step end
end

local ME = MOCK.player
local seen, cap = {}, {}
local function alive(party, f) local o = {}; for _, s in pairs(ents) do if s.e.Party == party and not s.e.Dead and f(s) then table.insert(o, s) end end; table.sort(o, function(a, b) return a.e.Name < b.e.Name end); return o end
local is_ship = function(s) return not s.d.base and not s.d.plane end
local function targets(kind, level) local o = {}; for _, x in ipairs(MOCK.objectives) do if x.kind == kind and (not level or x.level == level) then for _, n in ipairs(x.targets) do table.insert(o, n) end end end; return o end
local PROTECT, CAPTURE, DESTROY = targets("protect"), targets("capture"), targets("destroy", "primary")
local KILLSEC = targets("destroy", "secondary")

local function capture_step()                                  -- as a player: the first transport alive goes to the nearest base still held
	local tr
	for _, n in ipairs(PROTECT) do local u = byname[n]; if u and not u.Dead then tr = tr or u end end
	if not tr or T < (MOCK.capture_from or 1200) then return end
	local best, bd
	for _, n in ipairs(CAPTURE) do local b = byname[n]; if b and b.Party ~= ME then local d = N.GetDistance(tr, b); if not bd or d < bd then best, bd = b, d end end end
	if not best then return end
	if bd > 1500 then ents[tr.ID].order = { to = best } ; cap.t = nil
	else cap.t = cap.t or T; if T - cap.t > 60 then best.Party = ME; cap.t = nil; MOCK_LOG("CAPTURE " .. best.Name) end end
end
local S = {}
function S.idle() end
function S.win()
	capture_step()
	for _, n in ipairs(DESTROY) do local u = byname[n]; if u and not u.Dead then u.mk_seen = u.mk_seen or T; if T - u.mk_seen > 300 then kill(u, "scenario win") end end end
	if T > 700 then for _, n in ipairs(KILLSEC) do kill(byname[n], "scenario win") end end
	for _, s in ipairs(alive(1 - ME, is_ship)) do s.seen = s.seen or T; if T - s.seen > 1500 and rnd() < 0.002 then kill(s.e, "battle") end end
end
function S.loss()
	if T > 700 and T - (S.last or 0) > 60 then S.last = T; for _, n in ipairs(PROTECT) do local u = byname[n]; if u and not u.Dead then kill(u, "scenario loss"); break end end
		if table.getn(PROTECT) == 0 then local s = alive(ME, is_ship)[1]; if s then kill(s.e, "scenario loss") end end end   -- nothing to protect: the own ships go
end
function S.loss_fleet()                                        -- every base taken, then the whole fleet is lost before the last objective
	capture_step()
	local left = 0; for _, n in ipairs(CAPTURE) do if byname[n] and byname[n].Party ~= ME then left = left + 1 end end
	if left == 0 then for _, s in ipairs(alive(ME, is_ship)) do kill(s.e, "scenario loss_fleet"); return end end
end
function S.random()                                            -- ships of both sides die at random, bases are taken when a transport gets there
	capture_step()
	for p = 0, 1 do for _, s in ipairs(alive(p, is_ship)) do if rnd() < 0.00012 * (p == ME and 1 or 2) then kill(s.e, "random") end end end
	for _, s in pairs(ents) do if s.d.base and s.d.type ~= "CommandBuilding" and s.d.type ~= "NavPoint" and not s.e.Dead and rnd() < 0.0001 then kill(s.e, "random") end end
end
-- a scenario of the JSON (mk.mock.scenarios): hits = { { unit, from, per_min, floor } } (hull fraction lost per minute from second `from` on, down to
-- floor; 0 = she sinks), go = { { unit, at, to = name | { x, z }, stop } } (the order is given again every 30 s, as a player would)
local function hurt(u, x, floor, why)
	if not u or u.Dead then return end
	local e = ents[u.ID]; local low = math.max(floor or 0, e.floor or 0)
	if e.hp <= low then return end
	e.hp = math.max(low, e.hp - x)
	if e.hp <= 0 then kill(u, why) end
end
if LAND then LAND.hurt = hurt end
local function data_step(d)
	local T = MOCK.pace and rawget(_G, "MK_Time") and MKR.started and MK_Time() or T      -- after a checkpoint load the events go on where the save was
	for _, h in ipairs(d.hits or {}) do if T >= (h.from or 0) then hurt(byname[h.unit], (h.per_min or 0.1) / 120, h.floor, "scenario " .. MOCK.scenario) end end
	if not LAND and d.sink then                                -- seconds at which the player's unit is lost; what lies before a loaded checkpoint is over
		for i, at in pairs(d.sink) do
			local me = N.GetSelectedUnit()
			if MOCK.resume and not d.sunk0 and at < T then d.sink[i] = nil
			elseif T >= at and me then d.sink[i] = nil; MOCK_LOG("LOST the player's unit " .. me.Name); kill(me, "scenario sink"); break end
		end
		d.sunk0 = true
	end
	for _, g in ipairs(d.go or {}) do
		local u = byname[g.unit]
		if u and not u.Dead and T >= (g.at or 0) and T - (g.last or -99) >= 30 then
			g.last = T
			local to = type(g.to) == "string" and byname[g.to] or type(g.to) == "table" and { x = g.to[1], y = 0, z = g.to[2] } or nil
			if to then ents[u.ID].order = { to = to, stop = g.stop } end
		end
	end
end
-- the player's own unit is lost, for every mission: at 60 s (after a checkpoint: 60 s after it), the next one he holds 30 s later; then every one until the mission ends
local function lose_mine(why) local u = N.GetSelectedUnit(); if u then MOCK_LOG("LOST the player's unit " .. u.Name); kill(u, why); return true end end
function S.second_loss()
	if T == 60 or T == 90 then lose_mine("scenario second_loss") end
	if T >= 150 then MOCK.ended = true end
end
function S.units_lost()
	if T >= 60 and T - (S.lost or 0) >= 8 and lose_mine("scenario units_lost") then S.lost = T end
	if T >= 1200 then MOCK.ended = true end
end
-- the map is opened five times for 20 s. The unit the player steers stays his: nothing may be done about it
function S.map_open()
	local open = T >= 60 and math.mod(T, 40) < 20
	if open and not MAP then S.held = N.GetSelectedUnit(); MOCK_LOG("MAP open, the player holds " .. tostring(S.held and S.held.Name)) end
	MAP = open
	if S.held and not S.held.Dead and N.GetSelectedUnit() ~= S.held then fail("M7", "the map was opened and the player lost his living unit " .. S.held.Name); S.held = nil end
	if T >= 260 then MOCK.ended = true end
end
if MOCK.random_damage then                                     -- a duel of a few ships: hits instead of sudden deaths, and the player's ships go anywhere
	function S.random()
		capture_step()
		for p = 0, 1 do for _, s in ipairs(alive(p, is_ship)) do
			s.luck = s.luck or rnd() * 0.012
			if T > 100 and rnd() < s.luck then local x = 0.01 + rnd() * 0.12; MOCK_LOG(string.format("HIT %s %.2f (random)", s.e.Name, x)); hurt(s.e, x, 0, "random") end
			if p == ME and T - (s.went or -999) > 240 then
				s.went = T; local a = {}
				for _, y in pairs(ents) do if y ~= s and not y.e.Dead and not y.d.plane then table.insert(a, y) end end
				table.sort(a, function(x, y) return x.e.Name < y.e.Name end)
				local g = a[1 + math.floor(rnd() * table.getn(a))]
				if g then s.order = { to = g.e, stop = 1000 + rnd() * 8000 } end
				if rnd() < 0.3 then SELECTED = s.e end
			end
		end end
	end
end
if MOCK.data then S[MOCK.scenario] = function() data_step(MOCK.data) end end
local step = S[MOCK.scenario] or error("no scenario " .. tostring(MOCK.scenario))

local function recon_listeners()
	for key, l in pairs(listeners) do
		if l.kind == "recon" then
			for _, u in pairs(l.t.entity or {}) do
				if type(u) == "table" and u.ID and not u.Dead and listeners[key] then
					for _, s in ipairs(alive(ME, is_ship)) do
						if N.GetDistance(u, s.e) < 9000 then MOCK_LOG("RECON " .. l.id .. " by " .. s.e.Name); guard("listener " .. l.id, _G[l.t.callback], u, 1, 2, ME); break end
					end
				end
			end
		end
	end
end

local stop = nil
local tmax = MOCK.tmax or 3600
while T < tmax and not MOCK.ended do
	T = T + DT
	local due = {}
	for i = table.getn(later), 1, -1 do if later[i][1] <= T then table.insert(due, table.remove(later, i)) end end
	for _, l in ipairs(due) do guard(l[2], l[3], unpack(l[4])) end
	local run = {}
	for id, s in pairs(scripts) do if s.think and s.t <= T then table.insert(run, s) end end
	table.sort(run, function(a, b) return tonumber(a.this.ID) < tonumber(b.this.ID) end)
	for _, s in ipairs(run) do if s.think and not s.this.Dead then
		local f = type(s.think) == "function" and s.think or _G[s.think]
		if type(f) ~= "function" then fail("SetThink", "no function " .. tostring(s.think)); s.think = nil else guard("think " .. tostring(s.think), f, s.this, nil) end
	end end
	if cpstate.check then cpstate.check(); cpstate.watch() end
	hold_watch(DT, cpstate.factor and cpstate.factor() or 1)
	if LAND then LAND.step(); LAND.bot() end
	for _, s in pairs(ents) do if not s.e.Dead then sail(s, DT); leave_map(s, DT); if s.die and T > s.die then s.e.Dead = true end end end
	if math.mod(T, 5) == 0 then rebuild_recon(); recon_listeners() elseif MOCK.pace and math.mod(T, 1) == 0 then rebuild_recon() end
	if not MOCK.result then step() end
	if MOCK.result and not stop then stop = T + 120; tmax = math.min(tmax, stop) end
end
for k, v in pairs(OBJ or {}) do MOCK_LOG("OBJSTATE " .. k .. " " .. v) end
local un = {}
for k, v in pairs(counts) do table.insert(un, k .. ":" .. v) end
table.sort(un); MOCK_LOG("NATIVES without a mock (returned nil): " .. table.concat(un, " "))
local dc = {}
for k, v in pairs(dead_calls) do table.insert(dc, k .. ":" .. v) end
table.sort(dc); MOCK_LOG("DEADCALLS " .. table.concat(dc, " "))
MOCK_LOG("MOCK END result " .. tostring(MOCK.result or "none") .. " errors " .. errs)
