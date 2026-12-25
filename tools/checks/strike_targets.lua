-- strike_targets.lua - who the bombers of the Fiji airfields are sent at (tools/checks/strike_targets.py starts it with the game's Lua VM).
-- Real: scripts/global/commandhelpers.lua (luaAirfieldManager) and the mission's own luaCheckObjectives. Mocked: the engine's natives.
-- T = { libs, script, units = {{name, x, z, class type}}, airfields = {...}, carriers = {...}, troops = {...} } is written by the .py
local bad, seen = 0, {}
local function fail(s) if not seen[s] then seen[s] = true; bad = bad + 1; print("FAIL " .. s) end end
PARTY_ALLIED, PARTY_JAPANESE, PARTY_NEUTRAL, AMMO_BOMB, AMMO_TORPEDO = 0, 1, 2, 1, 2
local SEED = 1                                                   -- the game's VM has no math.randomseed: a small generator of our own
function random(a, b, c)
	if c ~= nil then return end
	SEED = (SEED * 75) % 65537                                  -- the VM counts in 24 bits: a larger product goes in a small circle
	local r = SEED / 65537
	if a == nil then a, b = 0, 32766 elseif b == nil then a, b = 0, a end                -- whole numbers, as the game (random_use.py)
	return a + math.floor(r * (b - a + 1))
end
VehicleClass = { [334] = { ID = 334, Type = "Fighter" }, [167] = { ID = 167, Type = "LevelBomber" }, [103] = { ID = 103, Type = "Kamikaze" } }
thisTable = {}
local nid = 0
local function ent(name, x, z, class, party)
	nid = nid + 1
	local e = { ID = tostring(nid), Name = name, x0 = x, z0 = z, Class = class, Party = party, Dead = false }
	thisTable[e.ID] = e
	return e
end
function GetPosition(e) return { x = e.x0, y = 0, z = e.z0 } end
function GetProperty(e, p)
	if p == "NumSlots" then return 4 elseif p == "slots" then return e.slotlist elseif p == "ammoType" then return AMMO_BOMB end
end
function IsReadyToSendPlanes() return true end
function LaunchSquadron(base, class)
	local s = ent("sq" .. class, base.x0, base.z0, VehicleClass[class], base.Party); s.base = base
	table.insert(base.slotlist, { squadron = tonumber(s.ID) })
	return table.getn(base.slotlist)
end
function UnitGetAttackTarget(u) if u.target and not u.target.Dead then return u.target end end
function PilotSetTarget(u, t) if t == nil or t.Dead then fail("order at nothing or at a wreck") end u.target = t end
function PilotMoveToRange() end
function DoFile() end                                            -- the helpers are loaded below
assert(loadfile(T.libs .. "/scripts/global/commandhelpers.lua"))()
assert(loadfile(T.script))()
-- after the scripts: what they define themselves and this test does not want to run
luaDelay = function() end
luaObj_IsActive = function() return false end
luaGetShipsAround = function() return nil, 0 end
luaGetShipsAroundCoordinate = function() return nil end

local function world()
	thisTable = {}
	local by = {}
	for _, u in ipairs(T.units) do by[u[1]] = ent(u[1], u[2], u[3], { Type = u[4] }, u[5]); by[u[1]].slotlist = {} end
	local function list(names) local r = {}; for _, n in ipairs(names) do table.insert(r, by[n]) end return r end
	Mission = { MissionPhase = 2, JapAirfields = list(T.airfields), USCV = list(T.carriers), Troops = list(T.troops), JapCV = {}, LandInstallations = {} }
	return by
end
local function dist(a, b) return math.sqrt((a.x0 - b.x0) ^ 2 + (a.z0 - b.z0) ^ 2) end
local function run(tag, want, prepare)
	local n, off = 0, 0
	for seed = 1, 40 do
		local by = world(); SEED = seed * 7919
		if prepare then prepare(by) end
		for tick = 1, 6 do
			local ok, e = pcall(luaCheckObjectives)
			if not ok then fail(tag .. ": Lua error " .. tostring(e)); return end
		end
		for _, base in ipairs(Mission.JapAirfields) do
			for _, slot in ipairs(base.slotlist) do
				local s = thisTable[tostring(slot.squadron)]
				if s.Class.Type ~= "Fighter" then
					n = n + 1
					if want == "none" then
						if s.target then fail(tag .. ": a bomber has a target, none is left") end
					elseif not s.target then fail(tag .. ": a bomber without a target")
					else
						if s.target.Class.Type ~= want then fail(tag .. ": " .. base.Name .. " bombers sent at a " .. s.target.Class.Type .. ", wanted a " .. want) end
						if want == "MotherShip" then
							local near = math.huge
							for _, cv in ipairs(Mission.USCV) do if not cv.Dead then near = math.min(near, dist(base, cv)) end end
							if dist(base, s.target) > AirStrikeRadius then fail(tag .. ": target out of the strike radius") end
							local a = math.atan2(s.target.x0 - base.x0, s.target.z0 - base.z0)
							for _, cv in ipairs(Mission.USCV) do if not cv.Dead and dist(base, cv) == near then
								off = math.max(off, math.abs(math.deg(a - math.atan2(cv.x0 - base.x0, cv.z0 - base.z0)))) end end
						end
					end
				end
			end
		end
	end
	if n == 0 then fail(tag .. ": no bomber was launched") end
	print(string.format("  %-34s %4d bomber squadrons -> %s%s", tag, n, want, want == "MotherShip" and string.format(", at most %.0f deg off the nearest carrier", off) or ""))
end
local function kill(names) return function(by) for _, n in ipairs(names) do by[n].Dead = true end end end
run("carriers afloat", "MotherShip")
run("one carrier sunk", "MotherShip", kill({ T.carriers[1] }))
run("all carriers sunk", "Cargo", kill(T.carriers))
run("carriers out of the strike radius", "Cargo", function(by) for _, n in ipairs(T.carriers) do by[n].x0 = by[n].x0 + 90000 end end)
run("carriers and troops sunk", "none", function(by) kill(T.carriers)(by); kill(T.troops)(by) end)
print(bad == 0 and "strike_targets: ok" or "strike_targets: " .. bad .. " faults")
os.exit(bad == 0 and 0 or 1)
