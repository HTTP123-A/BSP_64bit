-- world.lua - a small stand-in for the game around one mission script (tools/checks/mission_run/mission_run.py starts it in lua_vm).
-- Real: the mission script, scripts/global (luamw_init, timetable, commandhelpers), shipnames.lua, the units and places of the scene.
-- Mocked: the engine. What its functions do is taken from src/x64/clean/own/script (units, orders, mission, spawning, devices.cpp):
--   a nil where a function wants a unit is a Lua error (GetByName of nil); a unit that is gone is not: the function does nothing and gives nothing;
--   a Lua error ends the function it is in and nothing else: a think comes again and stops at the same line, a one-shot step is lost;
--   a dead unit keeps its table, with Dead = true, KillReason and LastPosition; a unit that crosses the border dies too (KillReason "exitzone");
--   a callback is a NAME for the engine (Blackout, Countdown, SetThink, AddListener, SpawnNew ...): a function value there is no text and nothing is called.
-- No guns, no damage: a scenario (W.scenario) kills, sails and takes bases like a player who wins, who loses, or who does nothing. So a run shows the LOGIC
-- (steps, objectives, ends), not the balance.
-- W = { units, points, paths, classes, natives, files, script, scripts, player, difficulty, seed, scenario, tmax, border = { x, z }, save, multi, mode, luck, named }
local T, DT, NEXT = 0, 0.5, 5000
local out = print
local function row(...) out(table.concat({ ... }, "\t")) end
local function say(kind, text) row(kind, string.format("%.1f", T), (string.gsub(tostring(text), "[\r\n\t]+", " "))) end
local budget = vm_budget or function() end

-- ---------------------------------------------------------------- chance: Wichmann-Hill, every product below 2^24 (the VM counts with 24 bits)
local R1, R2, R3 = 100 + W.seed * 7, 200 + W.seed * 11, 300 + W.seed * 13
local function rnd()
	R1, R2, R3 = math.mod(171 * R1, 30269), math.mod(172 * R2, 30307), math.mod(170 * R3, 30323)
	return math.mod(R1 / 30269 + R2 / 30307 + R3 / 30323, 1)
end
math.random = nil                                                               -- the game has neither (tools/checks/random_use.py)
math.randomseed = nil
os.execute = function() end
os.time = function() return 1000 end
os.date = function() return "" end

-- ---------------------------------------------------------------- faults and calls into the scripts
local seen, errors, sites = {}, 0, {}                                          -- sites: how often a place failed
local function fault(kind, text)
	errors = errors + 1
	local k = kind .. string.gsub(text, "%d+%.%d+", "#")
	if not seen[k] then seen[k] = true; say("FAULT", kind .. " " .. text) end
end
local made = {}
local function flood(name)                                                      -- a function that makes a unit and then stops with an error is called again at every step
	local m = made[name]; if not m or T - m.from > 10 then m = { from = T, n = 0 }; made[name] = m end
	if m.last ~= T then m.last = T; m.n = m.n + 1 end                              -- a wave comes in one step
	if m.n == 11 and not m.told then m.told = true; fault("flood", tostring(name) .. " made in more than 10 steps within 10 s") end
end
local build_recon, dirty_recon, depth, again = nil, nil, 0, {}
local function guard(where, f, ...)
	local a, n = { ... }, select("#", ...)
	budget(20000)
	if depth == 0 and dirty_recon and dirty_recon() then build_recon() end
	depth = depth + 1
	local ok, r = xpcall(function() return f(unpack(a, 1, n)) end, (again[where] or 0) < 40 and debug.traceback or tostring)
	depth = depth - 1
	if depth == 0 then budget(0) end
	if not ok then
		local site = string.gsub(string.gsub(tostring(r), "%s.*", ""), ":$", ""); sites[site] = (sites[site] or 0) + 1
		if again[where] == nil or again[where] < 40 then again[where] = (again[where] or 0) + 1; fault("error", "[" .. where .. "] " .. tostring(r)) else errors = errors + 1 end
		return nil
	end
	return r
end
local function named(cb, where)                                               -- the engine takes a text
	if cb == nil or cb == "" then return nil end
	if type(cb) ~= "string" then fault("callback", where .. ": a " .. type(cb) .. " where the engine wants the name of a function") return nil end
	local f = _G[cb]
	if type(f) ~= "function" then fault("callback", where .. ": no function " .. cb) return nil end
	return f
end
local later = {}
local function after(dt, where, f, ...) table.insert(later, { T + dt, where, f, { ... }, select("#", ...) }) end

-- ---------------------------------------------------------------- units
thisTable, recon = {}, {}
local S, byname, hidden, paths, order = {}, {}, {}, {}, {}                     -- S: by table; order: as they came
local SHIP = { MotherShip = 1, BattleShip = 1, Cruiser = 1, Cargo = 1, Destroyer = 1, TorpedoBoat = 1, LandingShip = 1, Submarine = 1 }
local PLANE = { Fighter = 1, DiveBomber = 1, TorpedoBomber = 1, LevelBomber = 1, SmallReconPlane = 1, LargeReconPlane = 1, Kamikaze = 1 }
local BASE = { AirField = 1, CommandBuilding = 1, Shipyard = 1, LandFort = 1, LandVehicle = 1 }
local function category(kind) return (kind == "SmallReconPlane" or kind == "LargeReconPlane") and "reconplane" or string.lower(kind) end   -- 84C990: both recon planes are one list
local CLASS = {}
local function class_of(id, kind)
	local c = W.classes[id]
	if c then return c end
	CLASS[kind] = CLASS[kind] or { ID = id or -1, Type = kind, Name = kind, MaxSpeed = 0, HP = 1000, Length = 60, Width = 40, Height = 10 }
	return CLASS[kind]
end
local function class_table() VehicleClass = setmetatable({}, { __index = function(_, id) return W.classes[id] end }) end      -- the engine reads autoload/ after luamw_init, which empties it
local listeners, triggers, scripts = {}, {}, {}
local points = function() end
local fire                                                                    -- the listeners, below
local dirty = false
local function refresh_recon() dirty = true end                                  -- built when a script is called next
dirty_recon = function() return dirty end
build_recon = function()
	dirty = false
	for p = 0, 2 do
		recon[p] = recon[p] or {}
		for _, who in ipairs({ "own", "enemy", "neutral" }) do
			recon[p][who] = {}
			for k in pairs(SHIP) do recon[p][who][category(k)] = {} end
			for k in pairs(PLANE) do recon[p][who][category(k)] = {} end
			for k in pairs(BASE) do recon[p][who][category(k)] = {} end
		end
	end
	for _, s in ipairs(order) do
		if not s.e.Dead and s.kind then
			local t = category(s.kind)
			for p = 0, 2 do
				if s.e.Party == p then recon[p].own[t][s.e.ID] = s.e
				elseif p < 2 and (s.level[p] or 0) > 0 then recon[p][s.e.Party == 2 and "neutral" or "enemy"][t][s.e.ID] = s.e end
			end
		end
	end
end
local function add(d, name)
	NEXT = NEXT + 1
	local id = tostring(NEXT)
	local e = { ID = id, Name = name or d.name, Party = d.party, Race = d.race, Dead = false, Ptr = NEXT, reconlevel = { [0] = 0, [1] = 0, [2] = 0 } }
	local s = { e = e, d = d, x = d.x, y = d.y or 0, z = d.z, hp = 1, floor = 0, born = T, level = { [0] = 0, [1] = 0, [2] = 0 }, forced = {}, props = {}, ammo = 1, command = "none" }
	if d.kind == "unit" then
		e.Class = class_of(d.class, d.type)
		if d.type == "LandVehicle" then e.Members = {} end                                   -- a land convoy has a list of its vehicles (742C10)
		s.kind = e.Class.Type
		if not (SHIP[s.kind] or PLANE[s.kind] or BASE[s.kind]) then s.kind = nil end
		e.ClassID = e.Class.ID
		s.speed = PLANE[s.kind] and 90 or SHIP[s.kind] and (tonumber(e.Class.MaxSpeed) or 15) or 0
		if s.speed > 300 then s.speed = 15 end
		if s.kind == "AirField" or s.kind == "MotherShip" then s.slots, s.nslots = {}, d.slots or 4 end
		if s.kind == "AirField" or s.kind == "MotherShip" or s.kind == "Shipyard" then s.stock = d.stock or {} end
		if PLANE[s.kind] then s.wing = d.wing or 3; if s.y < 50 then s.y = 300 end end
	end
	S[id] = s; thisTable[id] = e; if d.kind == "unit" then table.insert(order, s) end
	if not byname[string.lower(e.Name)] or byname[string.lower(e.Name)].Dead then byname[string.lower(e.Name)] = e end
	return e
end
local function unit(u, fn)                                                    -- nil: an error, gone: nil, else its state
	if type(u) ~= "table" then error(fn .. ": a unit was wanted, got " .. type(u), 3) end
	local s = S[u.ID or ""]
	if not s or s.gone then return nil end
	return s
end
local function place(u, fn)                                                   -- a unit or a place
	if type(u) ~= "table" then error(fn .. ": a unit or a place was wanted, got " .. type(u), 3) end
	if u.ID then local s = S[u.ID]; if not s or s.gone then return nil end return s.x, s.z, s.y end
	if u.x == nil and u.z == nil then return 0, 0, 0 end
	return u.x or 0, u.z or 0, u.y or 0
end
local stats, moves = { killed = {}, left = {} }, 0
local function gone(s)                                                         -- the unit leaves the memory: the table keeps the last place
	local e = s.e
	if s.gone then return end
	e.LastPosition = { x = s.x, y = s.y, z = s.z }; e.Ptr = 0; s.gone = true; scripts[e.ID] = nil
end
local function die(s, why, attacker)                                           -- Dead at once; a ship is there while it goes down
	local e = s.e
	if e.Dead then return end
	if s.kind == "CommandBuilding" then                                          -- never dies (CommandBuilding_Die 6F1F80 is empty): without health it turns neutral (6F3270)
		if why ~= "script" and e.Party ~= 2 then s.hp = 0; e.Party = 2; say("NEUTRAL", e.Name); refresh_recon() end
		return
	end
	e.Dead = true; e.KillReason = why; s.hp = 0
	if byname[string.lower(e.Name)] == e then
		byname[string.lower(e.Name)] = nil
		for _, o in ipairs(order) do if not o.e.Dead and string.lower(o.e.Name) == string.lower(e.Name) then byname[string.lower(e.Name)] = o.e break end end
	end
	if s.kind then
		if not PLANE[s.kind] then moves = moves + 1 end
		if why == "exitzone" then stats.left[e.ID] = T elseif why ~= "script" then stats.killed[e.ID] = T end
		say(why == "exitzone" and "EXIT" or "KILL", e.Name .. " (" .. s.kind .. ", side " .. tostring(e.Party) .. ") " .. why)
	end
	if SHIP[s.kind] and why == "enemy" then later[table.getn(later) + 1] = { T + 25, "sunk", gone, { s }, 1 } else gone(s) end
	if attacker and why == "enemy" then points(attacker.Party, 100) end
	fire("kill", e, function(l) return l.entity end, e, attacker, attacker and attacker.Party == W.player and 0 or 8)
end
local function alive(want) local o = {}; for _, s in ipairs(order) do if s.kind and not s.e.Dead and want(s) then table.insert(o, s) end end return o end

for _, d in ipairs(W.units) do if d.hidden then hidden[string.lower(d.name)] = hidden[string.lower(d.name)] or d elseif d.generate ~= false then add(d) end end
for _, d in ipairs(W.points) do d.kind = "point"; d.party = d.party or 2; if d.hidden then hidden[string.lower(d.name)] = hidden[string.lower(d.name)] or d else add(d) end end
for _, d in ipairs(W.paths) do
	if d.points[1] then d.x, d.z = d.points[1][1], d.points[1][2] else d.x, d.z = 0, 0 end
	d.kind = "path"; d.party = 2; local e = add(d); paths[e.ID] = d.points
end

-- ---------------------------------------------------------------- the engine's functions
local N, used = {}, {}
local function noted(what) if not used[what] then used[what] = true; say("NOTE", what) end end
function N.random(a, b, c) if c ~= nil then return end if a == nil then a, b = 0, 32766 elseif b == nil then a, b = 0, a end return a + math.floor(rnd() * (b - a + 1)) end   -- as own/script/world.cpp
function N.log() end
function N.GameTime() return T end
function N.GetDifficulty() return W.multi and 2 or W.difficulty end
function N.FindEntity(n)
	if type(n) ~= "string" then error("FindEntity: a name was wanted, got " .. type(n), 2) end
	local e = byname[string.lower(n)]
	if not e then noted("no unit \"" .. n .. "\"") end
	return e
end
N.FindEntityByID = function(i) return thisTable[tostring(i)] end
function N.TrulyDead(u) if type(u) ~= "table" then error("TrulyDead: a unit was wanted, got " .. type(u), 2) end return u.Ptr == nil or u.Ptr == 0 end
function N.GenerateObject(n, a, b)
	local d = hidden[string.lower(tostring(n))]
	if not d then
		for _, x in ipairs(W.units) do if string.lower(x.name) == string.lower(tostring(n)) then d = x end end                -- the record of a visible unit makes a second one, too
	end
	if not d then fault("generate", "GenerateObject: the scene has no \"" .. tostring(n) .. "\"") return nil end
	flood(d.name)
	local e = add(d, type(a) == "string" and a or nil)
	local at = type(a) == "table" and a or type(b) == "table" and b or nil
	if at then S[e.ID].x, S[e.ID].z, S[e.ID].y = at.x or 0, at.z or 0, at.y or 0 end
	refresh_recon(); fire("generate", nil, nil, e)
	return e
end
function N.Spawn(n, _, c) local e = N.GenerateObject(n); if e and type(c) == "table" then local x, z = place(c, "Spawn"); if x then S[e.ID].x, S[e.ID].z = x + 500, z + 500 end end return e end
local requests = {}
function N.SpawnNew(t)
	if type(t) ~= "table" then error("SpawnNew: a table was wanted", 2) end
	local area = t.area or {}
	if area.refPos == nil then error("SpawnNew: no refPos", 2) end
	if type(t.groupMembers) ~= "table" then fault("spawn", "SpawnNew without groupMembers") return end
	if not area.angleRange then error("SpawnNew: no angleRange", 2) end
	local px, pz, py = place(area.refPos, "SpawnNew"); flood("SpawnNew " .. tostring(t.callback))
	table.insert(requests, { t = t, at = T + 1, x = px or 0, z = pz or 0, y = py or 0, id = t.id })
end
local function spawn_step()
	for i = table.getn(requests), 1, -1 do
		local r = requests[i]
		if T >= r.at then
			table.remove(requests, i)
			local made, a = {}, (r.t.area.angleRange[1] or 0)
			local dist = r.t.area.distRange and r.t.area.distRange[1] or 200
			for _, m in ipairs(r.t.groupMembers) do
				if m.Type == nil or not W.classes[m.Type] then fault("spawn", "SpawnNew: no class " .. tostring(m.Type) .. " (" .. tostring(m.Name) .. ")")
				else
					local e = add({ name = m.Name or "unnamed", kind = "unit", class = m.Type, type = "Cargo", party = m.Party or r.t.party or 0, race = m.Race, wing = m.WingCount,
						x = r.x + math.cos(a) * dist, z = r.z + math.sin(a) * dist, y = r.y })
					S[e.ID].y = PLANE[S[e.ID].kind] and math.max(r.y, 300) or 0
					table.insert(made, e)
				end
			end
			refresh_recon()
			for _, e in ipairs(made) do fire("generate", nil, nil, e) end
			local f = named(r.t.callback, "SpawnNew")
			if f then guard("spawned " .. r.t.callback, f, unpack(made)) end
		end
	end
end
function N.SpawnNewIDIsRequested(id) for _, r in ipairs(requests) do if r.id == id then return true end end return false end
function N.SpawnNewIDRemove(id) for i = table.getn(requests), 1, -1 do if requests[i].id == id then table.remove(requests, i) end end end
function N.PrepareClass(id) if id == nil then error("PrepareClass: a number was wanted, got nil", 2) end if not W.classes[id] then fault("class", "PrepareClass(" .. tostring(id) .. "): no such class") end end
function N.SetParty(u, p) local s = unit(u, "SetParty"); if s and p ~= nil then u.Party = p; refresh_recon() elseif u.ID and not s then u.Party = p end return p end
function N.GetPosition(u)
	local s = unit(u, "GetPosition")
	if not s then return nil end                                               -- 8A7B00 through luaGetPositionGuarded (lua_slot_patches.cpp): gone = nil
	return { x = s.x, y = s.y, z = s.z }
end
function N.GetRotation(u) return unit(u, "GetRotation") and { x = 0, y = 0, z = 0 } or nil end
function N.GetDirection(u) return unit(u, "GetDirection") and { x = 0, y = 0, z = 1 } or nil end
function N.GetDistance(a, b) local x, z = place(a, "GetDistance"); local X, Z = place(b, "GetDistance"); if not x or not X then return 0 end return math.sqrt((x - X) ^ 2 + (z - Z) ^ 2) end
function N.PutTo(u, p) local s = unit(u, "PutTo"); if type(p) ~= "table" then error("PutTo: a place was wanted, got " .. type(p), 2) end local x, z, y = place(p, "PutTo"); if s and x then s.x, s.z, s.y = x, z, y or s.y end end
N.PutFormationTo = N.PutTo
function N.PutRelTo(u, to, p) local s = unit(u, "PutRelTo"); local x, z = place(to, "PutRelTo"); if s and x and type(p) == "table" then s.x, s.z = x + (p.x or 0), z + (p.z or 0) end end
function N.EntityTurnToEntity(u, o) unit(u, "EntityTurnToEntity"); unit(o, "EntityTurnToEntity") end
function N.GetEntitySpeed(u) local s = unit(u, "GetEntitySpeed"); return s and s.to and s.speed or 0 end
N.GetShipSpeed = N.GetEntitySpeed
function N.GetShipMaxSpeed(u) local s = unit(u, "GetShipMaxSpeed"); return s and s.speed end
function N.SetShipMaxSpeed(u, v) local s = unit(u, "SetShipMaxSpeed"); if s and type(v) == "number" then s.speed = v end end
function N.SetShipSpeed(u) unit(u, "SetShipSpeed") end
function N.GetGuiName(u) local s = unit(u, "GetGuiName"); return s and (s.gui or u.Name) end
function N.SetGuiName(u, n) local s = unit(u, "SetGuiName"); if s then s.gui = n end end
function N.GetHpPercentage(u) local s = unit(u, "GetHpPercentage"); return s and s.hp end
function N.SetHP(u, v) local s = unit(u, "SetHP"); if s and type(v) == "number" then s.hp = v / (tonumber(u.Class and u.Class.HP) or 1000); if s.hp > 1 then s.hp = 1 end end end
function N.OverrideHP(u, v) local s = unit(u, "OverrideHP"); if s and type(v) == "number" then s.maxhp = v end end
function N.AddDamage(u, v) local s = unit(u, "AddDamage"); if s and type(v) == "number" then s.hp = s.hp - v / (s.maxhp or math.max(1000, tonumber(u.Class and u.Class.HP) or 1000)); if s.hp <= s.floor then s.hp = s.floor end if s.hp <= 0 then die(s, "damage") end end end
function N.SetInvincible(u, v) local s = unit(u, "SetInvincible"); if s then s.floor = v == true and 1 or type(v) == "number" and v or 0 end end
function N.IsInvincible(u) local s = unit(u, "IsInvincible"); return s ~= nil and s.floor > 0 end
function N.Kill(u) local s = unit(u, "Kill"); if s then die(s, "script") end end
N.DeleteScript, N.BreakShip, N.ExplodeToParts, N.Sink = N.Kill, N.Kill, N.Kill, N.Kill
function N.SetDeadMeat(u) unit(u, "SetDeadMeat") end
local forced, asked = nil, {}                                                  -- W.luck "none": when a line of the script asks for the first time (and 30 s on) nothing is marked, but for what the script itself marked in the same step
local function nothing_marked() local _, k = pcall(function() error("", 5) end); k = tostring(k); asked[k] = asked[k] or T; return forced ~= T and T - asked[k] < 30 end
function N.GetSelectedUnit() if W.luck and W.luck.kind == "none" and nothing_marked() then return nil end return selected and not selected.Dead and selected or nil end
function N.SetSelectedUnit(u) unit(u, "SetSelectedUnit"); if not u.Dead then selected = u end end
local first_own                                                                -- set below, where the player is
function N.ForceSelectUnit(u) forced = T; if u ~= nil then N.SetSelectedUnit(u) elseif not selected or selected.Dead then selected = first_own() end end        -- without a unit: the marked one, is it gone the next of the player's list (6485A0)
function N.IsPlayerControlled(u) return u == selected end
function N.IsUnitSelectable(u) return unit(u, "IsUnitSelectable") ~= nil end
function N.SetForcedReconLevel(u, l, p) local s = unit(u, "SetForcedReconLevel"); if s and p then s.forced[p] = l end end
function N.ClearForcedReconLevel(u, p) local s = unit(u, "ClearForcedReconLevel"); if s then if p then s.forced[p] = nil else s.forced = {} end end end
function N.ForceRecon() refresh_recon() end
-- orders
local function go(s, to, stop, cmd, fn)
	local x = place(to, fn)
	if s then s.to, s.stop, s.path, s.command = x and to or nil, stop, nil, cmd; if s.lead and not s.lead.Dead and s.lead ~= s.e then s.to = nil end end
end
for n, a in pairs({ NavigatorAttackMove = { 2500, "attackmove" }, NavigatorMoveToRange = { 60, "moveto" }, NavigatorMoveToPos = { 60, "moveto" }, PilotMoveTo = { 60, "moveto" }, PilotMoveToRange = { 60, "moveto" },
	PilotMove = { 60, "moveto" }, PilotSetTarget = { 100, "attack" }, UnitSetTarget = { 1000, "attack" }, SetFireTarget = { false, "fire" }, PilotCloseToShip = { 100, "moveto" } }) do
	N[n] = function(u, t) local s = unit(u, n); if a[1] then go(s, t, a[1], a[2], n) else place(t, n) end end
end
function N.NavigatorStop(u) local s = unit(u, "NavigatorStop"); if s then s.to, s.path, s.command = nil, nil, "stop" end end
N.PilotStop = N.NavigatorStop
function N.NavigatorCruise(u) unit(u, "NavigatorCruise") end
function N.NavigatorMoveOnPath(u, p, mode)
	local s = unit(u, "NavigatorMoveOnPath")
	if type(p) ~= "table" then error("NavigatorMoveOnPath: a path was wanted, got " .. type(p), 2) end
	local pts = paths[p.ID]
	if not pts then fault("path", "NavigatorMoveOnPath: " .. tostring(p.Name) .. " is no path") return end
	if not s then return end
	local best, bd = 1, 1e18
	for i, q in ipairs(pts) do local d = (q[1] - s.x) ^ 2 + (q[2] - s.z) ^ 2; if d < bd then best, bd = i, d end end
	s.path, s.at, s.circle, s.to, s.command = pts, best, mode ~= nil and mode == rawget(_G, "PATH_FM_CIRCLE"), nil, "moveonpath"
end
N.PilotMoveOnPath = N.NavigatorMoveOnPath
function N.FillPathPoints(p) if type(p) ~= "table" then error("FillPathPoints: a path was wanted, got " .. type(p), 2) end local o = {}; for i, q in ipairs(paths[p.ID] or {}) do o[i] = { x = q[1], y = 0, z = q[2] } end return o end
local function border(x, z) if math.abs(x) / W.border.x > math.abs(z) / W.border.z then return { x = x < 0 and -W.border.x / 2 or W.border.x / 2, y = 0, z = z } end return { x = x, y = 0, z = z < 0 and -W.border.z / 2 or W.border.z / 2 } end
function N.GetClosestBorderZone(p) local x, z = place(p, "GetClosestBorderZone"); return border(x or 0, z or 0) end
N.GetBorderZone = N.GetClosestBorderZone
function N.IsInBorderZone(u) local s = unit(u, "IsInBorderZone"); return s ~= nil and (math.abs(s.x) > W.border.x / 2 - 500 or math.abs(s.z) > W.border.z / 2 - 500) end
function N.PilotRetreat(u) local s = unit(u, "PilotRetreat"); if s then local b = border(s.x, s.z); s.to, s.stop, s.path, s.leaves, s.command = { x = b.x * 1.1, z = b.z * 1.1 }, 10, nil, true, "retreat" end end
function N.PilotLand(u, b) local s = unit(u, "PilotLand"); go(s, b, 50, "land", "PilotLand"); if s then s.lands = true end end
function N.JoinFormation(u, l) local s, t = unit(u, "JoinFormation"), unit(l, "JoinFormation"); if s and t and s ~= t then s.lead = t.lead and not t.lead.Dead and t.lead or l; t.lead = s.lead; s.dx, s.dz = s.x - t.x, s.z - t.z; if s.dx ^ 2 + s.dz ^ 2 > 4e6 then s.dx, s.dz = 300, 300 end elseif s then s.lead = s.lead or u end end
function N.LeaveFormation(u) local s = unit(u, "LeaveFormation"); if s then s.lead = nil end end
function N.DisbandFormation(u) local s = unit(u, "DisbandFormation"); if s then for _, o in ipairs(order) do if o.lead == (s.lead or u) then o.lead = nil end end end end
local function leader(s) if not s then return nil end if s.lead and s.lead.Dead then local old, new = s.lead, nil; for _, o in ipairs(order) do if o.lead == old and not o.e.Dead then new = new or o.e; o.lead = new end end
	local was, now = S[old.ID], new and S[new.ID]; if was and now and not (now.to or now.path) then for _, k in ipairs({ "to", "stop", "path", "at", "circle", "command" }) do now[k] = was[k] end end end   -- the game hands the leadership over with the course (UnitGroup_HandOverLeadership 77BD70)
	return s.lead end
function N.IsInFormation(u) return leader(unit(u, "IsInFormation")) ~= nil end
function N.GetFormationLeader(u) return leader(unit(u, "GetFormationLeader")) end
function N.IsFormationLeader(u) return leader(unit(u, "IsFormationLeader")) == u end
function N.IsFormationFollower(u) local l = leader(unit(u, "IsFormationFollower")); return l ~= nil and l ~= u end
function N.UnitGetAttackTarget(u) local s = unit(u, "UnitGetAttackTarget"); if s and (s.command == "attack" or s.command == "attackmove") and s.to and s.to.ID and not s.to.Dead then return s.to end end
N.GetPrimaryTarget, N.GetFireTarget = N.UnitGetAttackTarget, N.UnitGetAttackTarget
function N.SetSubmarineDepthLevel(u, l) local s = unit(u, "SetSubmarineDepthLevel"); if s then s.depth = l end end
function N.GetSubmarineDepthLevel(u) local s = unit(u, "GetSubmarineDepthLevel"); return s and (s.depth or 0) end
function N.GetSubmarineOnSurface(u) local s = unit(u, "GetSubmarineOnSurface"); return s ~= nil and (s.depth or 0) == 0 end
-- properties, bases
function N.GetProperty(u, k)
	local s = unit(u, "GetProperty"); if not s then return nil end
	k = string.lower(tostring(k))
	if k == "slots" then
		if not s.slots then return nil end
		local o = {}
		for i = 1, s.nslots do local q = s.slots[i] and S[s.slots[i]]; if q and q.e.Dead then s.slots[i] = nil end; o[i] = { squadron = s.slots[i] and tonumber(s.slots[i]) or nil, planes = {} } end
		return o
	end
	if k == "numslots" then return s.nslots or 0 end
	if k == "stock" or k == "planes" then local o = {}; for i, x in ipairs(s.stock or {}) do o[i] = { classid = x.classid, count = x.count } end return o end
	if k == "unitcommand" then return s.command end
	if k == "ammotype" then return s.ammo end
	if k == "torpedostock" then return s.torpedoes or 8 end
	if k == "reconlevel" then return u.reconlevel end
	if k == "wingcount" then return s.wing or 1 end
	if k == "state" then return s.lands and 1 or 0 end
	return s.props[k]
end
function N.SetAirBaseSlotCount(u, n) local s = unit(u, "SetAirBaseSlotCount"); if s then s.nslots = n end end
function N.IsReadyToSendPlanes(u) local s = unit(u, "IsReadyToSendPlanes"); if not s or not s.slots then return false end N.GetProperty(u, "slots"); for i = 1, s.nslots do if not s.slots[i] then return T - (s.sent or -99) > 20 end end return false end
function N.LaunchSquadron(u, c, n)
	local s = unit(u, "LaunchSquadron"); if not s or not s.slots then return nil end
	if not W.classes[c or -1] then fault("class", "LaunchSquadron: no class " .. tostring(c)) return nil end
	N.GetProperty(u, "slots")
	for i = 1, s.nslots do if not s.slots[i] then
		local e = add({ name = u.Name .. "_sq" .. NEXT, kind = "unit", class = c, party = u.Party, wing = n, x = s.x, z = s.z, y = 300 })
		s.slots[i] = e.ID; s.sent = T; S[e.ID].home = u; refresh_recon(); fire("generate", nil, nil, e)
		return i
	end end
end
function N.LaunchAirBaseSlot(u, i) local s = unit(u, "LaunchAirBaseSlot"); if s and s.stock and s.stock[1] then return N.LaunchSquadron(u, s.stock[1].classid, 3) end end
function N.AddAirBaseStock(u, c, n) local s = unit(u, "AddAirBaseStock"); if s then s.stock = s.stock or {}; if type(c) == "table" then c, n = c.classid or c[1], c.count or c[2] end table.insert(s.stock, { classid = c, count = n or 0 }) end end
N.AddShipyardStock = N.AddAirBaseStock
function N.AddAirBasePlanes(u) unit(u, "AddAirBasePlanes") end
function N.RemoveAllAirBasePlanes(u) local s = unit(u, "RemoveAllAirBasePlanes"); if s then s.stock = {} end end
function N.GetSquadTorpedoes(u) unit(u, "GetSquadTorpedoes") return {} end      -- a table, also when it is empty
function N.GetSquadronPlanes(u) return unit(u, "GetSquadronPlanes") and { u } or {} end
function N.GetSquadronPlane(u) return unit(u, "GetSquadronPlane") and u or nil end
function N.GetCatapultStock() return 0 end
function N.GetNumCatapulted() return 0 end
function N.GetLastCatapulted() return nil end
function N.GetPayloads(u) return {} end
function N.GetCapturePercentage() return 0 end
function N.GetCommandBuildingLevel() return 0 end
function N.GetGun(u) return unit(u, "GetGun") and { ID = "gun", Dead = false, Name = "gun", Ptr = 1 } or nil end
function N.StartLanding2(u)                                                    -- within 1500 m of a base of the other side: taken 60 s later
	local s = unit(u, "StartLanding2"); if not s then return -1 end
	local b, bd
	for _, x in ipairs(order) do if x.kind == "CommandBuilding" and not x.e.Dead and x.e.Party ~= u.Party then local d = (x.x - s.x) ^ 2 + (x.z - s.z) ^ 2; if not bd or d < bd then b, bd = x, d end end end
	if not b or bd > 1500 ^ 2 then return -1 end
	s.to, s.path = nil, nil
	if not b.landing then local p = u.Party; b.landing = true; after(60, "landing", function() b.landing = nil; b.e.Party = p; say("CAPTURE", b.e.Name .. " by side " .. p); refresh_recon() end) end
	return 1
end
-- scripts of their own
function N.CreateScript(fn, ...)
	NEXT = NEXT + 1
	local this = { ID = tostring(NEXT), Name = "script" .. NEXT, Dead = false, Ptr = NEXT, Party = 2 }
	thisTable[this.ID] = this
	S[this.ID] = { e = this, d = {}, x = 0, y = 0, z = 0, hp = 1, floor = 0, level = {}, forced = {}, props = {} }
	scripts[this.ID] = { this = this, t = T }
	local f = named(fn, "CreateScript")
	if f then guard("script " .. fn, f, this, ...) end
	return this
end
function N.SetThink(u, fn) local s = unit(u, "SetThink"); if not s then return end
	if fn ~= nil and type(fn) ~= "string" then fault("callback", "SetThink: a " .. type(fn) .. " where the engine wants the name of a function") return end
	if fn and type(_G[fn]) ~= "function" then fault("callback", "SetThink: no function " .. fn) end
	scripts[u.ID] = scripts[u.ID] or { this = u, t = T }; scripts[u.ID].think = fn end
function N.SetWait(u, d) unit(u, "SetWait"); local s = scripts[u.ID]; if s and type(d) == "number" then s.t = T + math.max(DT, d) end end
N.SetThinkDelay = N.SetWait
function N.ClearThink(u) unit(u, "ClearThink"); if scripts[u.ID] then scripts[u.ID].think = nil end end
-- films, texts, clocks
local clock, dark, film = nil, false, { cameras = 0, till = 0 }
function N.Blackout(on, cb, t) dark = on == true; local f = named(cb, "Blackout"); if f then after(type(t) == "number" and t or 1, "blackout " .. cb, f) end end
function N.MissionNarrative(text, cb) say("TEXT", text); local f = named(cb, "MissionNarrative"); if f then after(5, "text " .. cb, f) end end
N.MissionNarrativeUrgent, N.MissionNarrativeEnqueue, N.MissionNarrativeOverride = N.MissionNarrative, N.MissionNarrative, N.MissionNarrative
function N.PlayBinkMovie(_, cb) local f = named(cb, "PlayBinkMovie"); if f then after(5, "film " .. cb, f) end end
function N.SetSkipMovie(cb) film.skip = cb ~= "" and cb or nil; named(cb, "SetSkipMovie") end
function N.Countdown(text, _, seconds, cb, ...)
	named(cb, "Countdown"); clock = { t = T + (tonumber(seconds) or 0), cb = cb, args = { ... } }; say("CLOCK", tostring(text) .. " " .. tostring(seconds) .. " s -> " .. tostring(cb))
end
function N.CountdownCancel() local left = clock and clock.t - T or 0; clock = nil; return left end
function N.CountdownTimeLeft() return clock and math.max(0, clock.t - T) or 0 end
local dialogs = {}
function N.StartDialog(id, t)
	if type(t) ~= "table" then error("StartDialog: a table was wanted, got " .. type(t), 2) end
	local dt = 0
	for _, r in ipairs(t.sequence or {}) do
		if r.type == "pause" then dt = dt + (r.time or 0)
		elseif r.type == "callback" then
			local f = named(r.callback, "dialog " .. tostring(id))
			if f then after(dt, "dialog " .. r.callback, function(...) if dialogs[id] then f(...) end end, unpack(r.parameters or {})) end
		elseif r.message then dt = dt + 4 end
	end
	dialogs[id] = T + dt; after(dt + 0.1, "dialog end", function() dialogs[id] = nil end)
end
function N.KillDialog(id) dialogs[id] = nil end
N.BreakDialog = N.KillDialog
function N.GetActDialogIDs() local o = {}; for k in pairs(dialogs) do table.insert(o, k) end return o end
function N.GetCameraState() return { Position = { x = 0, y = 300, z = 0 }, Target = { x = 0, y = 0, z = 1000 }, Rotation = { x = 0, y = 0, z = 0 } } end
function N.MovCamNew_AddPosition(t)
	if type(t) ~= "table" then error("MovCamNew_AddPosition: a table was wanted, got " .. type(t), 2) end
	film.cameras = film.cameras + 1; film.till = math.max(film.till, T + (tonumber(t.starttime) or 0) + (tonumber(t.blendtime) or 0))
	local f = named(t.finishscript, "MovCamNew_AddPosition"); if f then after((t.starttime or 0) + (t.blendtime or 0), "film " .. t.finishscript, f) end
end
-- objectives, listeners, triggers
OBJ = {}
local function own_objective(id) for level, l in pairs(Mission and Mission.Objectives or {}) do for num, o in pairs(l) do if o.ID == id then return level .. " " .. tostring(num) end end end return tostring(id) end
function N.Objectives_Add(party, pl, id, text, level) if type(id) ~= "string" then error("Objectives_Add: a name was wanted", 2) end OBJ[id] = "active"; say("OBJ", "add " .. own_objective(id) .. " | " .. tostring(text)) end
function N.Objectives_Completed(party, pl, id) OBJ[id] = "completed"; say("OBJ", "completed " .. own_objective(id)) end
function N.Objectives_Failed(party, pl, id) OBJ[id] = "failed"; say("OBJ", "failed " .. own_objective(id)) end
function N.Objectives_AddUnit(_, _, _, u) place(u, "Objectives_AddUnit") end
function N.Objectives_RemoveUnit(_, _, _, u) place(u, "Objectives_RemoveUnit") end
function N.AddListener(kind, id, t)
	if type(t) ~= "table" then error("AddListener: a table was wanted", 2) end
	named(t.callback, "AddListener " .. tostring(kind))
	if t.callback == nil then fault("callback", "AddListener " .. tostring(kind) .. " " .. tostring(id) .. " without a function") end
	listeners[kind .. "/" .. tostring(id)] = { kind = kind, id = id, t = t, born = T }
	if kind == "recon" and T > 0 and type(t.newLevel) == "table" then              -- it hears a CHANGE of the level only (own/ships/reports.cpp LevelChange): who is in sight already is not told
		for _, u in pairs(type(t.entity) == "table" and (t.entity.ID and { t.entity } or t.entity) or {}) do for _, p in pairs(t.party or {}) do for _, l in pairs(t.newLevel) do
			if type(u) == "table" and not u.Dead and S[u.ID] and S[u.ID].level[p] == l and u.Party ~= p then say("DEAF", tostring(t.callback) .. " | " .. tostring(u.Name) .. " is in sight already") end
		end end end
	end
end
function N.SetRoleAvailable(u, role, who) local s = type(u) == "table" and u.ID and S[u.ID]; if s and (role == EROLF_ALL or role == EROLF_ALLBUTCAPTAIN) then s.ai = who == PLAYER_AI end end
function N.RemoveListener(kind, id) listeners[tostring(kind) .. "/" .. tostring(id)] = nil end
function N.IsListenerActive(kind, id) return listeners[tostring(kind) .. "/" .. tostring(id)] ~= nil end
local function inside(list, e) if type(list) ~= "table" then return true end if list.ID then return list == e end local any = false; for _, u in pairs(list) do any = true; if u == e then return true end end return not any end
function fire(kind, e, list, ...)
	local go_ = {}
	for k, l in pairs(listeners) do if l.kind == kind and (not list or inside(list(l.t), e)) then table.insert(go_, k) end end
	table.sort(go_)
	for _, k in ipairs(go_) do local l = listeners[k]; if l and type(l.t.callback) == "string" and type(_G[l.t.callback]) == "function" then guard("listener " .. l.t.callback, _G[l.t.callback], ...) end end
end
function N.AddProximityTrigger(u, id, fn, to, dist)                             -- fires once, with the unit and the name of the trigger (74FDD0)
	local s = unit(u, "AddProximityTrigger"); place(to, "AddProximityTrigger"); named(fn, "AddProximityTrigger")
	if s then table.insert(triggers, { u = u, fn = fn, name = id, to = to, d = tonumber(dist) or 0 }) end
end
N.AddLineOfSightTrigger = N.AddProximityTrigger                                -- no hills here
function N.AddSquadOrdnanceDroppedTrigger(u, id, fn)
	local s = unit(u, "AddSquadOrdnanceDroppedTrigger"); named(fn, "AddSquadOrdnanceDroppedTrigger")
	if s then table.insert(triggers, { u = u, fn = fn, name = id, drop = true }) end
end
function N.RemoveTrigger(u, name) unit(u, "RemoveTrigger"); for i = table.getn(triggers), 1, -1 do if triggers[i].u == u and triggers[i].name == name then table.remove(triggers, i) end end end
-- the end
local results, ended, refused = {}, false, 0
function N.Scoring_SetMissionCompleted(a, b)
	local won = a; if W.multi and b ~= nil then won = b end
	if W.multi and b == nil then P.seats[0] = true return end                    -- one argument: the engine takes it for the seat (scoring.cpp PlayerThen), and "completed" is then true
	if W.multi then P.seats[a] = b end
	if W.multi then                                                            -- (player, won); the players 0-3 are the allied side
		if b == true and not results[1] then results[1] = (a < 4 and 0 or 1) == W.player and "won" or "lost"; say("END", results[1]) end
		if b == false then refused = refused + 1; if refused == 8 and not results[1] then results[1] = "draw"; say("END", "draw") end end
		return
	end
	table.insert(results, won and "won" or "lost"); say("END", won and "won" or "lost")
	if won then
		for level, l in pairs(Mission and Mission.Objectives or {}) do if level == "primary" then for num, o in pairs(l) do if o.Active and o.Success == nil then say("OPEN", level .. " " .. tostring(num) .. " | " .. tostring(o.Text)) end end end end
	end
end
function N.EndScene() ended = true end
local score = { [0] = 0, 0, 0, 0, 0, 0, 0, 0 }                                 -- what the players shot: one of each side does it all
function N.Scoring_GetTotalMissionScore(p) return score[p] or 0 end
-- the shop of a duel: both sides buy two units as soon as it is open
points = function(side, n) local p = side == 0 and 0 or 4; score[p] = score[p] + n end
local DUEL = { battleship = { 13, 61 }, cruiser = { 19, 67 }, lightcruiser = { 18, 71 }, destroyer = { 23, 73 }, torpedoboat = { 27, 77 }, submarine = { 31, 93 }, fighter = { 101, 150 } }
local function buy()
	local c = DUEL[string.gsub(LobbySettings.UnitType, ".*_", "")]
	for side = 0, 1 do for i = 1, 2 do add({ name = "bought" .. side .. i, kind = "unit", class = c[side + 1], type = "Destroyer", party = side, x = side * 3000 + i * 300, y = 0, z = 0 }) end end
	refresh_recon()
end
function N.PermitSupportmanager() if W.mode == "Duel" then after(8, "shop", buy) end end
N.TraingingGroundEndScene = N.EndScene
for _, n in ipairs({ "Scoring_GetTotalMissionScore", "Scoring_GetPlayerShotDown", "Scoring_GetRealPlayTime", "GetCrewLevel", "GetSkillLevel", "GetAirBasePlaneLimit", "GetSquadFlyTime", "GetSubmarineAirSupply" }) do N[n] = N[n] or function() return 0 end end
function N.Scoring_IsUnlocked() return false end
function N.IsClassChanged() return false end
function N.GetSimplifiedReconMultiplier() return 1 end
function N.GetMeasure() return "globals.kilometer" end
function N.GetRoleAvailable(u) local s = unit(u, "GetRoleAvailable"); if not s then return nil end local p = u.Party == 1 and 4 or 0; return { p, p, p, p, p } end
N.GetRoleOwner = N.GetRoleAvailable
function N.SetCommandBuildingOwnerPlayer(u, p) local s = unit(u, "SetCommandBuildingOwnerPlayer"); if s and type(p) == "number" then u.Party = p < 4 and 0 or p < 8 and 1 or 2; refresh_recon() end end
function N.IsGUIActive() return false end
function N.Multi_GetPlayers() local o = {}; for i = 0, 7 do o[i] = i < 4 and 0 or 1 end return o end
function N.GetPlayerDetails() local o = {}; for i = 0, 7 do o[i] = { party = i < 4 and 0 or 1, ai = false, playerindex = i, playerslot = i, playerName = "P" .. i, ailevel = 1 } end return o end
function N.GetValidPlayerInSlot() return true end
function N.SaveCheckpoint(t) return true end
function N.LoadCheckpoint() return nil end
function N.GetAvailablePowerups() return {} end
function N.luaSetName() end
function N.DoFile(p)
	local key = string.lower((string.gsub(tostring(p), "[\\/]+", "/")))
	local at = W.files[key]
	if not at then fault("file", "DoFile: no file " .. tostring(p)) return nil end
	local f, e = loadfile(at)
	if not f then fault("syntax", tostring(e)) return nil end
	return f()
end
N.DoFileOutsideMPAK = N.DoFile
-- every other name the exe binds: with a unit as its first argument in the C++ (W.takes_unit) a nil is an error, the rest does nothing
local NATIVE = {}
for _, n in ipairs(W.natives) do NATIVE[n] = true end
local TAKES = {}
for _, n in ipairs(W.takes_unit) do TAKES[n] = true end
local unmocked = {}
local function stub(n)
	local want = TAKES[n]
	return function(u) unmocked[n] = (unmocked[n] or 0) + 1; if want then unit(u, n) end end
end
local function install() for n in pairs(NATIVE) do if not N[n] then N[n] = stub(n) end end for n, f in pairs(N) do rawset(_G, n, f) end end
install()
local unknown, gone_globals = {}, {}
setmetatable(_G, { __index = function(_, k)
	if gone_globals[k] then local n = gone_globals[k]; gone_globals[k] = nil; fault("save", "the script reads " .. tostring(k) .. ", a global it made itself (" .. n .. "): a load loses it") end
	if type(k) == "string" and string.find(k, "^[A-Z][A-Z0-9]*_[A-Z0-9_]+$") and not unknown[k] then unknown[k] = true; noted("constant " .. k .. " is not set") end
	return nil
end })

-- ---------------------------------------------------------------- the scripts
local function read(p) local f, e = loadfile(p); if not f then say("FAULT", "syntax " .. tostring(e)); os.exit(1) end return f end
local function load_scripts()
	install()                                                                  -- first: commandhelpers.lua wraps the orders (SAFE ORDERS: a dead or missing unit is skipped)
	for _, p in ipairs(W.scripts) do guard("load " .. p, read(p)) end
	class_table()
	if N.DoFile then guard("autoload reconclasses", N.DoFile, "scripts/datatables/autoload/reconclasses.lua") end
	luaSmartBoot = nil                                                         -- the missiles' own Lua: not part of a mission's course
	W.unitlib = nil
	guard("load script", read(W.script))
end
local units_of_world = {}
for k, v in pairs(thisTable) do units_of_world[k] = v end
load_scripts()
for k, v in pairs(units_of_world) do thisTable[k] = v end
-- how often each function of the mission ran
local ran, mine = {}, {}
local function count_functions()
	for _, n in ipairs(W.functions) do
		local f = rawget(_G, n)
		if type(f) == "function" and not mine[f] then
			ran[n] = ran[n] or 0
			local w = function(...) ran[n] = ran[n] + 1; return f(...) end
			mine[w] = true; rawset(_G, n, w)
		end
	end
end
count_functions()
MultiScore = MultiScore or {}                                                  -- the engine makes it and sends it to the others (77F090), and saves it
local fresh = {}
for k in pairs(_G) do fresh[k] = true end
if W.multi then
	local size = { IslandCapture1v1 = "small", IslandCapture2v2 = "medium", IslandCapture3v3 = "large", IslandCapture4v4 = "huge" }
	LobbySettings = { GameMode = "globals.gamemode_" .. string.gsub(string.lower(W.mode), "%dv%d", ""), Map = W.map, TimeLimit = "globals.15m", TimeLimit_IC = "globals.1h", PointLimit = "1000", RoundLimit = "3",
		UnitType = "globals.unitcat_battleship", MapSize = "FE.multi_" .. (size[W.mode] or "small"), ReloadPayload = "globals.on", Difficulty = 1 }
	for k, v in pairs(W.lobby or {}) do LobbySettings[k] = v end
end
refresh_recon()

-- a save and a load, as mission/script_state.cpp does it: thisTable, Mission, MissionGlobals and MessageSender are kept, everything else comes from the
-- script files again; a function is kept by the name of the global variable that holds it: one without a name is gone, so are the globals the script made
local bridges = {}                                                             -- what a plan put in the place of a function (a gap of this stub): no part of the game, a load leaves it
local function save_and_load()
	say("SAVE", "save and load")
	local names, lost = {}, {}
	for k, v in pairs(_G) do if type(v) == "function" and type(k) == "string" then names[v] = k end end
	local marks, done = {}, {}
	local function walk(t, path)
		if done[t] then return end
		done[t] = true
		for k, v in pairs(t) do
			if type(v) == "function" then
				table.insert(marks, { t, k, names[v] })
				if not names[v] then table.insert(lost, path .. "." .. tostring(k)) end
			elseif type(v) == "table" then walk(v, path .. "." .. tostring(k)) end
		end
	end
	walk(thisTable, "thisTable")
	for _, n in ipairs({ "Mission", "MissionGlobals", "MessageSender" }) do if type(rawget(_G, n)) == "table" then walk(rawget(_G, n), n) end end
	for _, p in ipairs(lost) do say("LOST", "function " .. p) end
	local keep = { thisTable = thisTable, Mission = Mission, MissionGlobals = MissionGlobals, MessageSender = MessageSender, recon = recon, OBJ = OBJ, selected = selected, LobbySettings = LobbySettings, MultiScore = MultiScore, P = rawget(_G, "P") }
	for k, v in pairs(_G) do
		if not fresh[k] and keep[k] == nil then
			if type(k) == "string" then gone_globals[k] = type(v) end
			if type(v) ~= "function" and used["reads " .. tostring(k)] == nil then used["reads " .. tostring(k)] = true; say("LOST", "global " .. tostring(k)) end
			rawset(_G, k, nil)
		end
	end
	mine = {}
	load_scripts(); count_functions()
	for k, v in pairs(keep) do rawset(_G, k, v) end
	for k, v in pairs(bridges) do rawset(_G, k, v) end
	for _, m in ipairs(marks) do m[1][m[2]] = m[3] and rawget(_G, m[3]) or nil end
	for k in pairs(gone_globals) do if rawget(_G, k) ~= nil then gone_globals[k] = nil end end
end

-- ---------------------------------------------------------------- the world goes on
local FAST = W.fast or 6                                                       -- everything sails faster than in the game, so a run needs fewer steps
local function outside(x, z) return math.abs(x) > W.border.x / 2 or math.abs(z) > W.border.z / 2 end
local function bound_out(s)                                                    -- 811F50: a ship leaves only when its order or its path ends outside (or the player steers it out: not played here)
	if s.leaves then return true end
	local l = s.lead and S[s.lead.ID] or s
	if l ~= s and l.e.KillReason == "exitzone" then return true end
	if l.path then local q = l.path[table.getn(l.path)]; return outside(q[1], q[2]) end
	if l.to and not l.to.ID then return outside(l.to.x or 0, l.to.z or 0) end
	if l.to and S[l.to.ID] and not S[l.to.ID].kind then return outside(S[l.to.ID].x, S[l.to.ID].z) end
	return false
end
local function sail(s)
	if s.lead and s.lead.Dead then leader(s) end
	if s.lead and s.lead ~= s.e and not s.lead.Dead then
		local l = S[s.lead.ID]
		if l and not l.gone and not s.path then s.x, s.z = l.x + s.dx, l.z + s.dz end
	end
	local tx, tz, stop = nil, nil, s.stop or 60
	if s.path then tx, tz, stop = s.path[s.at][1], s.path[s.at][2], 0
	elseif s.to then
		if s.to.ID and s.to.Dead then s.to = nil; s.command = "none" return end
		tx, tz = place(s.to, "sail")
	end
	if tx then
		local dx, dz, step = tx - s.x, tz - s.z, (s.speed or 0) * DT * FAST
		local d = math.sqrt(dx * dx + dz * dz)
		if d <= math.max(step, stop) then
			if s.path then
				s.x, s.z = tx, tz
				if s.at < table.getn(s.path) then s.at = s.at + 1 elseif s.circle then s.at = 1
				else s.path = nil; s.command = "none"; fire("command", s.e, function(l) return l.command and l.command[1] == "moveonpath" and l.entity or { false } end, s.e, nil, "moveonpath", "finish") end
			else
				if s.command == "attack" and PLANE[s.kind] then if s.ammo ~= 0 then s.dropped = T end s.ammo = 0 end
				if s.lands then die(s, "landed") return end
				if s.leaves then s.x, s.z = tx, tz else s.to = nil; if s.command ~= "attackmove" and s.command ~= "attack" then s.command = "none" end end
			end
		else s.x, s.z = s.x + dx / d * step, s.z + dz / d * step end
	end
	if (math.abs(s.x) > W.border.x / 2 + 20 or math.abs(s.z) > W.border.z / 2 + 20) and s.speed and s.speed > 0 and bound_out(s) then
		fire("exitzone", s.e, function(l) return l.entity end, s.e, false)
		if not s.e.Dead then die(s, "exitzone") end
	end
end
local function look()
	local eyes = { [0] = {}, [1] = {} }                                        -- the squares of 9 km a side looks from: enough to know who is seen
	for _, s in ipairs(order) do if s.kind and not s.e.Dead and eyes[s.e.Party] then
		local k = math.floor(s.x / 9000) * 1000 + math.floor(s.z / 9000); local c = eyes[s.e.Party][k]
		if not c then c = {}; eyes[s.e.Party][k] = c end
		if table.getn(c) < 6 then table.insert(c, s) end
	end end
	for _, s in ipairs(order) do
		if s.kind and not s.e.Dead then
			for p = 0, 1 do
				if s.e.Party ~= p then
					local l, i, j = 0, math.floor(s.x / 9000), math.floor(s.z / 9000)
					for a = i - 1, i + 1 do for b = j - 1, j + 1 do for _, o in ipairs(eyes[p][a * 1000 + b] or {}) do if (o.x - s.x) ^ 2 + (o.z - s.z) ^ 2 < 8.1e7 then l = 2 break end end end end
					if s.forced[p] then l = s.forced[p] end
					local old = s.level[p]
					if l ~= old then
						s.level[p] = l; s.e.reconlevel[p] = l
						fire("recon", s.e, function(t)
							local function has(list, v) if type(list) ~= "table" or next(list) == nil then return true end for _, x in pairs(list) do if x == v then return true end end return false end
							if not has(t.oldLevel, old) or not has(t.newLevel, l) or not has(t.party, p) then return { false } end
							return t.entity
						end, s.e, old, l, p)
					end
				else s.level[p] = 2 end
			end
		end
	end
	refresh_recon()
end

-- ---------------------------------------------------------------- the player
local ME = W.player
-- a listener for hits hears the weapons and the attackers it names, nothing else. The names are those of the engine's own table (0xE08E58); PLANEGUN, BOMBPLATFORM are devices: never heard
local function names(list, v) if type(list) ~= "table" or next(list) == nil then return true end for _, x in pairs(list) do if x == v then return true end end return false end
local luck, spent = W.luck, nil                                                -- luck: below; spent: "guns" (bombs, torpedoes, rockets are gone), "nothing" (no weapon at all)
local DROPPED = { BOMB = 1, TORPEDO = 1, ROCKET = 1, DEPTHCHARGE = 1, KAMIKAZE = 1 }
local function wanted(s, attacker)                                             -- the weapon and the attacker a listener waits for: a player who does what he is told uses them
	local found = {}
	for k, l in pairs(listeners) do if l.kind == "hit" and inside(l.t.target, s.e) then table.insert(found, k) end end
	table.sort(found)
	for _, k in ipairs(found) do
		local l, by, any = listeners[k].t, attacker, true                                       -- any: whoever it was (a neutral ship is hit by nobody in particular)
		if type(l.attacker) == "table" and next(l.attacker) ~= nil and not names(l.attacker, attacker) then by, any = nil, false; for _, u in pairs(l.attacker) do if type(u) == "table" and u.ID and not u.Dead and attacker and u.Party == attacker.Party then by = by or u end end end
		local with = type(l.attackType) == "table" and next(l.attackType) ~= nil and l.attackType or { "HEAVYARTILLERY" }
		for _, w in pairs(with) do if (by or any) and not (spent and by and by.Party == W.player and DROPPED[w]) then return w, by end end
	end
end
local function each(list, f) if type(list) == "table" then if list.ID then f(list) else for _, u in pairs(list) do if type(u) == "table" then f(u) end end end end end
local lost_hands                                                               -- luck "hands": since when the player has lost all he commands
local function in_hand(s) return s.kind and not s.e.Dead and s.e.Party == ME and not s.ai end
local function idle_hands() if not lost_hands then return false end for _, o in ipairs(order) do if in_hand(o) and (SHIP[o.kind] or PLANE[o.kind] or o.kind == "AirField" or o.kind == "Shipyard") then return false end end return true end
local BOMBER = { DiveBomber = 1, TorpedoBomber = 1, LevelBomber = 1, Kamikaze = 1 }
local function foes_drop(l) for _, o in ipairs(order) do if o.kind and BOMBER[o.kind] and not o.e.Dead and o.e.Party == 1 - ME and (o.ammo ~= 0 or (o.dropped or 0) >= (l.born or 0)) then return true end end end
local function hit(s, attacker, weapon)
	if not weapon then local w, by = wanted(s, attacker); weapon, attacker = w or "HEAVYARTILLERY", by or attacker end
	if spent and DROPPED[weapon] and s.e.Party == ME then for _, l in pairs(listeners) do if l.kind == "hit" and inside(l.t.target, s.e) and names(l.t.attackType, weapon) and not foes_drop(l) then weapon = "HEAVYARTILLERY" end end end      -- a ship of his own he is to scuttle: with what? (a foe's bomb dropped since it is waited for counts)
	fire("hit", s.e, function(l) return names(l.attackType, weapon) and names(l.attacker, attacker) and l.target or { false } end, s.e, nil, attacker, weapon, attacker and attacker.Party == ME and 0 or 8, 100, 0, 0)
end
local function anyone(p) for _, s in ipairs(order) do if s.kind and not s.e.Dead and s.e.Party == p and (SHIP[s.kind] or PLANE[s.kind]) then return s.e end end end
function first_own() return anyone(ME) end
local function strike(s, p)                                                    -- a hit, then the end; what is invincible keeps its rest
	local a = anyone(p)
	if p == ME and luck then                                                 -- nothing left to do it with (a base sends planes)
		local any = a
		for _, o in ipairs(order) do any = any or o.kind and not o.e.Dead and o.e.Party == ME end
		if spent == "nothing" or not any or idle_hands() then return false end
	end
	hit(s, a)
	if s.e.Dead then return true end
	if s.floor > 0 then s.hp = math.min(s.hp, s.floor); s.struck = (s.struck or 0) + 1; return false end
	s.hp = s.hp - ((s.kind == "CommandBuilding" or luck and luck.kind == "blow" and p == ME) and 1 or 0.51)
	if s.hp > 0 then return true end
	if s.kind == "CommandBuilding" then s.hp = 1; s.e.Party = p; say("CAPTURE", s.e.Name .. " by side " .. p); refresh_recon()
	else die(s, "enemy", a) end
	return true
end
local function goals(level)
	local o = {}
	for _, obj in pairs(Mission and Mission.Objectives and Mission.Objectives[level] or {}) do if obj.Active and obj.Success == nil then for _, t in pairs(obj.Target or {}) do table.insert(o, t) end end end
	return o
end
local function travel()                                                        -- the player's ships go where the objectives are, else to the nearest enemy
	local ships = alive(function(s) return s.e.Party == ME and SHIP[s.kind] and s.floor < 1 end)
	local where
	for _, level in ipairs({ "primary", "marker2", "marker1", "marker3", "secondary" }) do for _, t in ipairs(goals(level)) do if type(t) == "table" and not (t.ID and (t.Dead or t.Party == ME and S[t.ID] and S[t.ID].kind)) then where = where or t end end end
	if not where then local e = alive(function(s) return s.e.Party == 1 - ME end)[1]; where = e and e.e end
	if where and ships[1] then local x, z = place(where, "travel"); if x then for i, s in ipairs(ships) do if i <= 3 then local dx, dz = x - s.x, z - s.z; local d = math.sqrt(dx * dx + dz * dz); local step = math.min(d, 1500); if d > 150 then s.x, s.z = s.x + dx / d * step, s.z + dz / d * step end end end end end
	if not selected or selected.Dead then local s = ships[1] or alive(function(x) return x.e.Party == ME end)[1]; selected = s and s.e end
end
local function kill_one(list, p) for _, s in ipairs(list) do if not s.e.Dead and strike(s, p) then return true end end end
local scenarios = {}
function scenarios.idle() end
local moved, stage = 0, ""                                                    -- when the mission last took a step (an objective came, went or ended)
local function patience()                                                      -- s without a step
	local now = {}
	for level, l in pairs(Mission and Mission.Objectives or {}) do for num, o in pairs(l) do table.insert(now, level .. tostring(num) .. tostring(o.Active) .. tostring(o.Success)) end end
	table.sort(now); now = table.concat(now)
	if W.scenario ~= "win" then now = now .. moves end
	if now ~= stage then stage, moved = now, T end
	return T - moved
end
function scenarios.win()                                                       -- the targets of the main objectives first, one step every 10 s; whoever is left when the mission stands still
	if T < 60 or math.mod(T, 10) ~= 0 then return end
	local wait = patience()
	travel()
	local list = {}
	for _, level in ipairs({ "primary", "secondary" }) do for _, t in ipairs(goals(level)) do if type(t) == "table" and t.ID and S[t.ID] and S[t.ID].kind and not t.Dead and t.Party ~= ME then table.insert(list, S[t.ID]) end end end
	if kill_one(list, ME) then return end
	if wait > 240 and not kill_one(alive(function(s) return s.e.Party == 1 - ME and T - s.born > 60 end), ME) then       -- a wreck of his own he is to scuttle
		for _, l in pairs(listeners) do if l.kind == "hit" and type(l.t.attackType) == "table" then for _, w in pairs(l.t.attackType) do if DROPPED[w] and not foes_drop(l) then each(l.t.target, function(u) if u.Party == ME and not u.Dead then hit(S[u.ID], first_own(), w) end end) return end end end end
	end
end
function scenarios.rout()                                                      -- a player who kills everything he can as soon as it is there, whatever the objectives say
	if T < 30 or math.mod(T, 2) ~= 0 then return end
	if math.mod(T, 10) == 0 then travel() end
	local list = alive(function(s) return s.e.Party == 1 - ME end)
	local n = table.getn(list)
	if n > 0 then for _ = 1, 3 do if strike(list[1 + math.floor(rnd() * n)], ME) then return end end end
end
function scenarios.loss()                                                      -- the own side dies, the units of the main objectives first
	if T < 60 or math.mod(T, 6) ~= 0 then return end
	if math.mod(T, 30) == 0 then travel() end
	local list = {}
	for _, t in ipairs(goals("primary")) do if type(t) == "table" and t.ID and S[t.ID] and S[t.ID].kind and not t.Dead and t.Party == ME then table.insert(list, S[t.ID]) end end
	if kill_one(list, 1 - ME) then return end
	kill_one(alive(function(s) return s.e.Party == ME and s.kind ~= "CommandBuilding" end), 1 - ME)
	if table.getn(alive(function(s) return s.e.Party == ME and s.kind ~= "CommandBuilding" and s.floor == 0 end)) == 0 then kill_one(alive(function(s) return s.e.Party == ME end), 1 - ME) end
end
function scenarios.mixed()                                                     -- both sides lose units by chance
	if T < 40 or math.mod(T, 4) ~= 0 then return end
	if math.mod(T, 20) == 0 then travel() end
	local p = rnd() < 0.6 and 1 - ME or ME
	local list = alive(function(s) return s.e.Party == p end)
	local n = table.getn(list)
	if n > 0 then strike(list[1 + math.floor(rnd() * n)], 1 - p) end
end
-- a player with a plan (W.play, a Lua file that returns a function called every half second): P is all it needs. The regression cases (cases/*.lua) are such plans
P = { seats = {} }                                                       -- seats: what each seat of a network game was told
function P.t() return T end
function P.unit(name) return type(name) == "table" and name or byname[string.lower(name)] end
function P.alive(side, kind) local o = {}; for _, s in ipairs(alive(function(s) return (side == nil or s.e.Party == side) and (kind == nil or s.kind == kind) end)) do o[table.getn(o) + 1] = s.e end return o end
function P.kill(u, by) u = P.unit(u); if u and not u.Dead and u.Party ~= ME and (idle_hands() or spent and (spent == "nothing" or S[u.ID].floor > 0)) then return false end if u and not u.Dead then die(S[u.ID], "enemy", anyone(by or 1 - u.Party)); return true end return false end
function P.sink(list) local n = 0; for _, u in pairs(list) do if P.kill(u) then n = n + 1 end end return n end
function P.capture(u, side) u = P.unit(u); if u and not u.Dead then u.Party = side; S[u.ID].e.Party = side; say("CAPTURE", u.Name .. " by side " .. side); refresh_recon() end end
function P.put(u, x, z) u = P.unit(u); if u and not u.Dead then S[u.ID].x, S[u.ID].z = x, z end end
function P.leave(u) u = P.unit(u); if u and not u.Dead then fire("exitzone", u, function(l) return l.entity end, u, false); if not u.Dead then die(S[u.ID], "exitzone") end end end
function P.damage(u, hp, weapon) u = P.unit(u); if u and not u.Dead and luck and luck.kind == "blow" and u.Party ~= ME and S[u.ID].floor == 0 then return P.kill(u) end if u and not u.Dead and (u.Party == ME or spent ~= "nothing" and not idle_hands()) then S[u.ID].hp = math.max(hp, S[u.ID].floor < 1 and S[u.ID].floor or 0); hit(S[u.ID], anyone(1 - u.Party), weapon) end end
function P.empty(u, load) u = P.unit(u); if u and not u.Dead then S[u.ID].ammo, S[u.ID].torpedoes = load or 0, load or 0 end end      -- bombs, torpedoes, rockets are gone; or a new load
function P.goals(level) return goals(level) end
function P.ended() return results[1] end
function P.is(level, n) local o = Mission and Mission.Objectives and Mission.Objectives[level] and Mission.Objectives[level][n]; if not o then return nil end return o.Success == true and "completed" or o.Success == false and "failed" or o.Active and "open" or "never" end
function P.check(ok, text) say(ok and "PASS" or "FAIL", text); if not ok then P.stop() end end
function P.stop() W.tmax = T end                                                -- nothing more to see
function P.errors() return errors end                                             -- errors of the scripts so far
function P.ends() return table.concat(results, "+") end                         -- every end the script gave: "won+lost" is one too many
function P.last(fn) P.closing = fn end                                          -- run once, when the run is over (150 s after the end of the mission, or when nothing goes on)
function P.named(start) local n = 0; for _, u in ipairs(P.alive()) do if string.sub(u.Name, 1, string.len(start)) == start then n = n + 1 end end return n end
function P.travel() travel() end
function P.save() P.saving = true end                                            -- saved and loaded before the next step
if W.play then
	local chunk, before = assert(loadfile(W.play)), {}
	for k, v in pairs(_G) do before[k] = v end
	setfenv(chunk, setmetatable({}, { __index = function(_, k) return _G[k] end, __newindex = function(own, k, v) if rawget(_G, k) ~= nil or type(v) == "function" then rawset(_G, k, v); bridges[k] = v else rawset(own, k, v) end end }))
	local plan = chunk()                                                         -- its own globals stay its own: a load does not touch them
	for k, v in pairs(_G) do if before[k] ~= v then bridges[k] = v end end
	scenarios.plan = function() guard("plan", plan) end
end
local play = scenarios[W.scenario] or error("no scenario " .. tostring(W.scenario))

-- ---------------------------------------------------------------- bad luck in one step of the mission (W.luck = { kind, step }, mission_waits.py)
-- A step is the time between two changes of the objectives or of Mission.MissionPhase. In that step
--   guns   what the player's planes and ships could drop is gone (it fell into the sea); he goes on with guns, and what cannot be lost below a share stays at it
--   spent  no weapon of his is left at all (only submarines or planes and no base: nothing he has can sink a ship)
--   one    one ship or squadron of his that the script calls by its name (W.named) is lost, all others live
--   blow   what the player hits sinks at once, from full health: a script that looks for "below 50 %" never sees it
--   none   no unit is marked when a line of the script asks for it the first time, in every step: the player's own went down a moment ago (GetSelectedUnit gives nil: placing.cpp getSelectedUnit)
--   dead   every unit of his that something waits for is lost: the marked unit, those named by a trigger or by a listener. What goes on afterwards goes on as before
--   hands  he commands planes and nothing else, and all of them are lost; what the computer leads for him sails on (SetRoleAvailable(unit, EROLF_ALL, PLAYER_AI)). New units in his hands may go on with it
-- NEED rows say in which steps a kind can matter at all, WAIT rows what the mission was waiting for when it stood still.
local function text_of_step()
	local now = { tostring(Mission and type(Mission) == "table" and Mission.MissionPhase or "-") }
	for level, l in pairs(Mission and type(Mission) == "table" and Mission.Objectives or {}) do for num, o in pairs(l) do if type(o) == "table" and (o.Active or o.Success ~= nil) then table.insert(now, level .. tostring(num) .. (o.Success == true and "+" or o.Success == false and "-" or "?")) end end end
	table.sort(now); return table.concat(now, " ")
end
local STEP, since, sign, told = 0, 0, nil, {}
local OLD = 30                                                                  -- s: nobody loses a unit while the film shows how it comes
local function needed()
	local o, have = {}, {}
	local function take(u) local s = type(u) == "table" and u.ID and S[u.ID]; if s and not u.Dead and u.Party == ME and not have[u] and (PLANE[s.kind] or SHIP[s.kind] and s.floor == 0) then have[u] = true; table.insert(o, s) end end
	take(selected)
	for _, t in ipairs(triggers) do take(t.u); take(t.to) end
	for _, l in pairs(listeners) do each(l.t.entity, take); each(l.t.target, take); each(l.t.attacker, take) end
	return o
end
local function can_shoot()                                                     -- a ship with guns, or a base that sends new planes
	for _, s in ipairs(order) do if s.kind and not s.e.Dead and s.e.Party == ME and (SHIP[s.kind] and s.kind ~= "Submarine" and s.kind ~= "Cargo" and s.kind ~= "LandingShip" or s.kind == "AirField" or s.kind == "LandFort") then return true end end
	return false
end
local function need(kind, what) local k = STEP .. " " .. kind; local id = kind == "one" and k .. what or k; if not told[id] then told[id] = true; say("NEED", k .. " " .. what) end end
local function look_for_needs()
	need("none", "nothing marked"); need("blow", "sunk outright")
	for _, l in pairs(listeners) do if l.kind == "hit" and type(l.t.attackType) == "table" then for _, w in pairs(l.t.attackType) do if DROPPED[w] then each(l.t.target, function(u) if not u.Dead and (u.Party ~= ME or not foes_drop(l)) then need("guns", tostring(l.t.callback)) end end) end end end
		if l.kind == "ammoType" then need("guns", tostring(l.t.callback)) end end
	for _, s in ipairs(order) do if s.kind and not s.e.Dead and s.e.Party ~= ME and s.floor > 0 then need("guns", "floor of " .. s.e.Name) end end
	if anyone(ME) and not can_shoot() then need("spent", "no guns, no base") end
	for _, x in ipairs(W.named or {}) do local u = byname[string.lower(x)]; local s = u and S[u.ID]; if s and not u.Dead and u.Party == ME and s.floor == 0 and T - s.born >= OLD and (PLANE[s.kind] or SHIP[s.kind]) then need("one", x) end end
	local hand, led, more; for _, s in ipairs(order) do if s.kind and not s.e.Dead and s.e.Party == ME then if s.ai then led = led or (SHIP[s.kind] or PLANE[s.kind]) and s elseif PLANE[s.kind] then hand = s elseif SHIP[s.kind] or s.kind == "AirField" or s.kind == "Shipyard" then more = s end end end
	if hand and led and not more then need("hands", "only " .. led.e.Name .. " and others of the computer's left") end
	local n = needed(); if n[1] then need("dead", n[1].e.Name) end
end
local function misfortune()
	local now = text_of_step()
	if now ~= sign then sign, since, STEP = now, T, STEP + 1; say("STEP", STEP .. " " .. now) end
	if not luck then if math.mod(T, 2) == 0 and not results[1] then look_for_needs() end return end
	if STEP ~= luck.step then if STEP > luck.step then spent, lost_hands = nil, nil end return end
	if luck.kind == "dead" then if T - since >= 4 then for _, s in ipairs(needed()) do if T - s.born >= OLD then say("LUCK", s.e.Name .. " is lost"); die(s, "enemy") end end end return end
	if luck.kind == "one" then local u = byname[string.lower(luck.name)]; if u and not u.Dead and T - since >= 2 and T - S[u.ID].born >= OLD then say("LUCK", u.Name .. " is lost"); die(S[u.ID], "enemy") end return end
	if luck.kind == "none" or luck.kind == "blow" then return end
	if luck.kind == "hands" then if not lost_hands and T - since >= OLD then lost_hands = T; for _, s in ipairs(order) do if in_hand(s) and (SHIP[s.kind] or PLANE[s.kind]) and s.floor == 0 then say("LUCK", s.e.Name .. " is lost"); die(s, "enemy") end end end return end
	spent = luck.kind == "guns" and "guns" or "nothing"
	for _, s in ipairs(order) do if s.kind and not s.e.Dead and s.e.Party == ME and T - s.born >= 2 and (s.ammo ~= 0 or s.torpedoes ~= 0) then s.ammo, s.torpedoes = 0, 0; if PLANE[s.kind] then say("LUCK", s.e.Name .. " is empty") end end end
end
local function waits()                                                         -- what a mission that stands still was waiting for
	for k, l in pairs(listeners) do if l.kind ~= "input" and l.kind ~= "gui" then
		local who = {}; for _, f in ipairs({ "target", "entity", "attacker" }) do each(l.t[f], function(u) if table.getn(who) < 6 then table.insert(who, tostring(u.Name) .. (u.Dead and "(dead)" or "")) end end) end
		say("WAIT", "listener " .. k .. " -> " .. tostring(l.t.callback) .. " " .. (type(l.t.attackType) == "table" and table.concat(l.t.attackType, "/") or "") .. " [" .. table.concat(who, ", ") .. "]") end end
	for _, t in ipairs(triggers) do say("WAIT", "trigger " .. tostring(t.name) .. " -> " .. tostring(t.fn) .. " [" .. tostring(t.u.Name) .. "]") end
	for _, s in ipairs(order) do if s.kind and not s.e.Dead and s.e.Party ~= ME and s.floor > 0 then say("WAIT", "floor " .. s.floor .. " of " .. s.e.Name) end end
end

if W.multi then for _, f in ipairs({ "luaPrecacheUnits", "luaStageInitMulti", "luaStageInit", "luaEngineMovieInit" }) do if rawget(_G, f) then guard(f, _G[f]) end end
else for _, f in ipairs({ "luaPrecacheUnits", "luaStageInit", "luaEngineMovieInit" }) do if rawget(_G, f) then guard(f, _G[f]) end end end
if W.multi and W.mode == "Duel" then N.PermitSupportmanager() end
look()

local stop, saves, quiet = nil, {}, 0
for _, t in ipairs(W.save or {}) do saves[t] = true end
while T < W.tmax and not ended do
	T = T + DT
	if (saves[T] or rawget(_G, "P") and P.saving) and not results[1] then save_and_load(); if rawget(_G, "P") then P.saving = nil end end
	local due = {}
	for i = table.getn(later), 1, -1 do if later[i][1] <= T then table.insert(due, 1, table.remove(later, i)) end end
	for _, l in ipairs(due) do guard(l[2], l[3], unpack(l[4], 1, l[5])) end
	spawn_step()
	if clock and T >= clock.t then
		local c = clock; clock = nil
		say("CLOCK", "over" .. ((dark or T < film.till) and " during a film" or "")); local f = named(c.cb, "Countdown"); if f then guard("countdown " .. c.cb, f, unpack(c.args)) end
	end
	local run = {}
	for _, s in pairs(scripts) do if s.think and s.t <= T then table.insert(run, s) end end
	table.sort(run, function(a, b) return tonumber(a.this.ID) < tonumber(b.this.ID) end)
	for _, s in ipairs(run) do if s.think and not s.this.Dead and type(_G[s.think]) == "function" then guard("think " .. s.think, _G[s.think], s.this, nil) end end
	for i = 1, table.getn(order) do local s = order[i]; if s.speed and not s.e.Dead then sail(s) end end
	for i = table.getn(triggers), 1, -1 do
		local t = triggers[i]
		if t.u.Dead then table.remove(triggers, i)
		else
			local s = S[t.u.ID]; local x, z; if not t.drop then x, z = place(t.to, "trigger") end
			if t.drop and s.ammo == 0 or x and (x - s.x) ^ 2 + (z - s.z) ^ 2 <= (t.d + (s.speed or 0) * DT * FAST) ^ 2 then table.remove(triggers, i); if t.fn and type(_G[t.fn]) == "function" then guard("trigger " .. t.fn, _G[t.fn], t.u, t.name) end end
		end
	end
	if math.mod(T, 5) == 0 then look() end
	if math.mod(T, 60) == 0 then for i = table.getn(order), 1, -1 do if order[i].gone then table.remove(order, i) end end end
	misfortune()
	if not results[1] or W.play then play() end
	if math.mod(T, 10) == 0 then
		if clock or patience() == 0 then quiet = T end
		if T - quiet > (W.patience or 900) then say("NOTE", "stands still") break end
	end
	if W.skip and math.mod(T, 7) == 0 then
		for _, l in pairs(listeners) do if l.kind == "input" and type(_G[l.t.callback]) == "function" then guard("listener " .. l.t.callback, _G[l.t.callback]) break end end
	end
	if results[1] and not stop then stop = T + 150; W.tmax = math.min(W.tmax, stop) end
end
if W.play and P.closing then guard("plan", P.closing) end
if luck and not results[1] then waits() end
for level, l in pairs(Mission and Mission.Objectives or {}) do for num, o in pairs(l) do say("STATE", level .. " " .. tostring(num) .. " " .. (o.Success == true and "completed" or o.Success == false and "failed" or o.Active and "open" or "never")) end end
local never = {}
for n, c in pairs(ran) do if c == 0 then table.insert(never, n) end end
table.sort(never); say("NEVER", table.concat(never, " "))
local left = {}
for _, s in ipairs(order) do if s.kind and not s.e.Dead and SHIP[s.kind] then table.insert(left, s.e.Name .. ":" .. s.e.Party) end end
say("AFLOAT", table.concat(left, ", "))
local um = {}
for n, c in pairs(unmocked) do table.insert(um, n .. ":" .. c) end
table.sort(um); say("UNMOCKED", table.concat(um, " "))
for n, c in pairs(sites) do say("COUNT", c .. " " .. n) end
say("RESULT", table.concat(results, "+") .. " errors " .. errors)
