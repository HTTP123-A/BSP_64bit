-- night_scripts.lua - the mission functions the layer nightbal changed, run in the game's Lua VM (tools/checks/night_scripts.py starts it).
-- Real: the mission script as it stands in the data. Mocked: the engine and the helpers; a clock runs what luaDelay asks for.
-- T = { script = path, case = "alt_coral" | "shogo_two" | "ijn_11" | "ijn_16" | "jm10" } is written by the .py
local bad = 0
local function fail(s) bad = bad + 1; print("FAIL " .. T.case .. ": " .. s) end
local nothing = setmetatable({}, { __index = function() return nil end })
setmetatable(_G, { __index = function(_, k) if type(k) == "string" and string.find(k, "^%l?[%a_]*%u") and not string.find(k, "^%u[%u_%d]+$") then return function() return nil end end return 0 end })
PARTY_ALLIED, PARTY_JAPANESE, PARTY_NEUTRAL = 0, 1, 2
Dialogues, PLAYER_ANY, PLAYER_AI, EROLF_ALL = nothing, 1, 2, 3
local now, waiting, ents = 0, {}, {}
function luaDelay(f, t) if type(t) ~= "number" then t = 1e9 end table.insert(waiting, { f = f, at = now + t, n = table.getn(waiting) }) end
local function runTo(t)
	while true do
		local best
		for i, w in ipairs(waiting) do if w.at <= t and (best == nil or w.at < waiting[best].at) then best = i end end
		if best == nil then break end
		local w = table.remove(waiting, best); now = w.at
		if type(w.f) == "function" then w.f() end
	end
	now = t
end
function FindEntity(name) if ents[name] == nil then ents[name] = { Name = name, Dead = false, Class = { ID = 1, HP = 100, Type = "Destroyer" } } end return ents[name] end
function luaRemoveDeadsFromTable(t) local r = {}; for _, v in pairs(t) do if not v.Dead then table.insert(r, v) end end return r end
function luaPickRnd(t) return t[1 + math.mod(table.getn(waiting) + math.floor(now), math.max(1, table.getn(t)))] end
function luaSumTablesIndex(...) local r = {}; for i = 1, table.getn(arg) do for _, v in ipairs(arg[i]) do table.insert(r, v) end end return r end
function GetPosition() return { x = 0, y = 0, z = 0 } end
function GetDifficulty() return 1 end
function GetHpPercentage() return 1 end
function Blackout(_, f) if type(f) == "string" and f ~= "" then _G[f]() end end
function luaIngameMovie(_, f) if type(f) == "function" then luaDelay(f, 8) end end
local orders, objectives, known, listeners = {}, {}, {}, {}
function NavigatorAttackMove(u, t) if u == nil or t == nil then fail("an order without a ship or a target") return end if t.Dead then fail("an order at a wreck") end table.insert(orders, { u = u, t = now }) end
function luaObj_Add(level, n) local k = level .. n; if objectives[k] then fail(k .. " added twice") end objectives[k] = now end
function SetForcedReconLevel(u, l, p) if l == 2 and p == PARTY_JAPANESE then known[u.Name] = now end end
function AddListener(kind, name, t) listeners[name] = t end
function RemoveListener(kind, name) if listeners[name] == nil then fail("listener " .. name .. " removed twice") end listeners[name] = nil end
local function level(name, n) local l = listeners[name]; if l == nil then return false end for _, v in pairs(l.newLevel) do if v == n then return true end end return false end
assert(loadfile(T.script))()
local function group(n, pre) local r = {}; for i = 1, n do table.insert(r, FindEntity(pre .. i)) end return r end
local function ordered(from, to) local n = 0; for _, o in ipairs(orders) do if o.t >= from and o.t <= to then n = n + 1 end end return n end
local function want(what, got, w) if got ~= w then fail(what .. ": " .. tostring(got) .. ", wanted " .. tostring(w)) end end

local cases = {}
function cases.alt_coral()
	local function start()
		now, waiting, objectives, listeners = 0, {}, {}, {}
		Mission = { BattleGrp = group(9, "BB"), NeoshoTable = group(1, "Neosho"), JapSubs = group(2, "Sub"), ShohoTable = group(1, "Shoho") }
		luaAttackWaveMovie = function() end; luaShohoSlots = function() end; luaSpawnTaiho = function() end
		luaIn()
	end
	start(); want("a radar contact opens it", level("BattleGrpListener", 1), true); want("an eye opens it", level("BattleGrpListener", 2), true)
	runTo(599); want("nobody has seen them, before the report", objectives.primary2, nil)
	runTo(700); want("nobody has seen them: objective 2 at", objectives.primary2, 608)
	start(); runTo(100); luaBattleGrpSighted(); runTo(1500); want("seen at 100 s: objective 2 at", objectives.primary2, 108)
	start(); Mission.EndMission = true; runTo(1500); want("the mission is over", objectives.primary2, nil)
end
function cases.shogo_two()
	Mission = { SouthernForce = group(17, "J"), SkillLevel = 1 }
	Mission.SouthernForce[3].Dead = true
	luaPTAttack(); want("boats of the first wave", ordered(0, 1), 25)
	FindEntity("Elco40").Dead = true
	runTo(300); want("boats of the second wave (one is sunk)", ordered(89, 91), 24); want("all orders", table.getn(orders), 49)
	orders = {}; now, waiting = 0, {}; luaPTAttack(); for _, u in ipairs(Mission.SouthernForce) do u.Dead = true end; runTo(300); want("nobody left to attack", ordered(80, 300), 0)
end
function cases.ijn_11()
	luaInit({}); local first = ordered(0, 1)
	want("at the start: the Gearings and 6 PT boats", first, 7)
	runTo(89); want("nobody more before 90 s", table.getn(orders), first)
	runTo(200)
	want("the Farraguts at 90 s", ordered(90, 90), 1); want("the Kidds at 180 s", ordered(180, 180), 1)
	want("who comes second", orders[first + 1] and orders[first + 1].u.Name, "Farra1"); want("who comes third", orders[first + 2] and orders[first + 2].u.Name, "Kidd1")
end
function cases.ijn_16()
	Mission = { PTGang = group(9, "PT"), DamBBTable = group(1, "SD") }
	luaPTListener(); luaDmgBBListener()
	for _, n in ipairs({ "PTListener", "BBListener" }) do want(n .. " hears radar", level(n, 1), true); want(n .. " hears eyes", level(n, 2), true) end
end
function cases.jm10()
	Mission = { Cruisers = group(2, "CA"), Cargos = group(10, "AK"), LSMs = group(2, "LSM"), USUnits = {}, Ph1TimeLimit = 180, Ph3TimeLimit = 500 }
	luaPh1CompleteCheck = function() end; luaPh3Fail = function() end
	luaAddFirstObjs(); runTo(19); want("the first seconds", known.CA1, nil); runTo(30); want("cruiser 1", known.CA1, 20); want("cruiser 2", known.CA2, 20)
	want("a cargo ship in phase 1", known.AK1, nil)
	Mission.Cargos[4].Dead = true
	luaAddThirdObjs(); for i = 1, 10 do want("cargo ship " .. i, known["AK" .. i] ~= nil, i ~= 4) end
end
local ok, e = pcall(cases[T.case]); if not ok then fail("Lua error " .. tostring(e)) end
if bad == 0 then print("ok " .. T.case) end
os.exit(bad == 0 and 0 or 1)
