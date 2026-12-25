-- random_use.lua - runs lines and functions that take random numbers in the game's own Lua with the engine's random() (tools/checks/random_use.py starts it).
-- KIND "lines": the lines the layer lua_fix writes, one in each of see(p), delay(), dir(). KIND "stand-in": the random() of a test's engine.
-- KIND "data": the real functions of commandhelpers.lua and timetable.lua. TEXT = the file with them.
local function fail(s) print("FAIL " .. s) end
-- Wichmann-Hill: every product stays below 2^24, the game's Lua counts in 32-bit floats
local R1, R2, R3 = 101, 202, 303
local function share()
	R1, R2, R3 = math.mod(171 * R1, 30269), math.mod(172 * R2, 30307), math.mod(170 * R3, 30323)
	return math.mod(R1 / 30269 + R2 / 30307 + R3 / 30323, 1)
end
local function whole(x) if x < 0 then return math.ceil(x) end return math.floor(x) end
-- as own/script/world.cpp random(): the bounds cut to whole numbers, the upper one + 1, the result cut towards 0; more than two arguments: nothing
local function engine(...)
	local n, a, b = select("#", ...), ...
	if n > 2 then return end
	local lo, hi = 0, 32767
	if n == 1 then hi = whole(a) + 1 elseif n == 2 then lo, hi = whole(a), whole(b) + 1 end
	return whole(lo + share() * (hi - lo))
end
random = engine
local function near(what, got, want, tol) if math.abs(got - want) > tol then fail(string.format("%s: %.3f, wanted %.3f", what, got, want)) end end

-- luaSmartRand() of smartweapons.lua: any start of the mission, no small circle, every tenth as often, a..b evenly
local function smart()
	for _, start in ipairs({ 0.05, 1.3, 12.7, 100.45, 1500.35 }) do
		if SmartRandSeed then SmartRandSeed = 12345 end
		GameTime = function() return start end
		local seen, many, low, five = {}, 0, 0, {}
		for _ = 1, 4000 do
			local r = luaSmartRand()
			if r < 0 or r >= 1 then fail("luaSmartRand() gives " .. r) return end
			if not seen[r] then seen[r] = true; many = many + 1 end
			if r < 0.3 then low = low + 1 end
			local k = luaSmartRand(-2, 2); five[k] = (five[k] or 0) + 1
		end
		if many < 1000 then fail(string.format("luaSmartRand: only %d different numbers in 4000, mission time %.2f", many, start)) end
		near("luaSmartRand() < 0.3", low / 4000, 0.3, 0.03)
		for k = -2, 2 do near("luaSmartRand(-2, 2) = " .. k, (five[k] or 0) / 4000, 0.2, 0.03) end
	end
end

if KIND == "lines" then
	luaRnd = engine                                               -- hands its arguments on; the real one runs under "data"
	assert(loadfile(TEXT))()
	for _, p in ipairs({ 0, 0.25, 0.6, 0.9 }) do
		local n = 0
		for _ = 1, 4000 do if see(p) then n = n + 1 end end
		near("smoke: seen with chance " .. p, n / 4000, p, 0.03)
	end
	local lo, hi, sum = 1e9, 0, 0
	for _ = 1, 4000 do local d = delay(); lo, hi, sum = math.min(lo, d), math.max(hi, d), sum + d end
	if lo < 0.0999 or hi > 1.1001 then fail(string.format("the delay runs from %.1f to %.1f s, wanted 0.1 to 1.1", lo, hi)) end
	near("mean delay", sum / 4000, 0.6, 0.03)
	local got = {}
	for _ = 1, 3000 do local d = dir() or "nil"; got[d] = (got[d] or 0) + 1 end
	for d = 1, 3 do near("direction " .. d, (got[d] or 0) / 3000, 1 / 3, 0.04) end
	smart()

elseif KIND == "stand-in" then
	rnd, SEED, N = share, 1, {}
	random = nil
	assert(loadfile(TEXT))()
	random = random or N.random
	local top, lo, hi = 0, 99, -99
	for _ = 1, 2000 do
		local r = random(); top = math.max(top, r)
		if r ~= math.floor(r) or r < 0 or r > 32767 then fail("random() gives " .. r .. ", the game a whole number 0..32766") break end
		local q = random(3); lo, hi = math.min(lo, q), math.max(hi, q)
		local z = random(4, 6); if z < 4 or z > 6 or z ~= math.floor(z) then fail("random(4, 6) gives " .. z) break end
	end
	if top <= 1 then fail("random() never goes over 1") end
	if random(1, 2, 3) ~= nil then fail("random(1, 2, 3) gives a number, the game nothing") end
	-- one fixed number will do (mission_ends.lua)
	if lo < 0 or hi > 3 or lo ~= hi and (lo ~= 0 or hi ~= 3) then fail("random(3) gives " .. lo .. ".." .. hi .. ", the game 0..3") end

elseif KIND == "data" then
	assert(loadfile(TEXT))()
	smart()
	-- ---- the smoke: one ship behind a cloud, one observer; the comment above SmokeV2 says with which chance he sees her
	RRT_RADAR = 2
	Mission = { SmokeClouds = { { x = 100, z = 0, r = SmokeV2.CloudRadius } } }
	local function class(dist) return { Details = { ObserverSurface = { SubjectSurface = { { RawType = RRT_RADAR, Dist = dist } } } } } end
	ReconClass = { none = class(0), half = class(4000), best = class(8000) }
	local span = SmokeV2.FarHide - SmokeV2.NearSee
	for _, radar in ipairs({ "none", "half", "best" }) do
		local q = radar == "none" and 0 or radar == "half" and 0.5 or 1
		for _, d in ipairs({ SmokeV2.NearSee - 10, 400, 650, 900, SmokeV2.FarHide + 10 }) do
			local want = d <= SmokeV2.NearSee and 1 or d >= SmokeV2.FarHide and 0 or (SmokeV2.FarHide - d) / span * (0.15 + 0.75 * q)
			local seen, now, ship, foe = 0, 0, { ID = "1" }, { ID = "2", Class = { ReconClass = radar } }
			for _ = 1, 2000 do
				now = now + SmokeV2.Roll
				if not luaSmokeV2Hidden({ u = ship, x = 0, z = 0 }, { { u = foe, x = d, z = 0 } }, now) then seen = seen + 1 end
			end
			print(string.format("  smoke: radar %-4s %4d m: seen %.3f, meant %.3f", radar, d, seen / 2000, want))
			near(string.format("smoke: radar %s, %d m, seen", radar, d), seen / 2000, want, 0.04)
		end
	end
	-- ---- the three helpers that do something to one unit after the other, a moment apart: with the real timetable
	local T, jobs, made = 0, {}, {}
	function SETLOG() end
	function SetThink(this, name) this.think = name end
	function SetWait(this, s) this.next = T + s end
	function DeleteScript(this) this.gone = true end
	function CreateScript(name, timer, param) local this = { next = T }; table.insert(jobs, this); _G[name](this, timer, param); return this end
	function GetPosition(e) return { x = 0, y = 0, z = 0 } end
	function Spawn(name) table.insert(made, { name, T }); return { Name = name } end
	function GenerateObject(name) table.insert(made, { name, T }); return { Name = name } end
	function Kill(e) table.insert(made, { e.Name, T }) end
	local units = { { Name = "A" }, { Name = "B" }, { Name = "C" }, { Name = "D" } }
	local calls = {
		luaSpawnDelayed = function() luaSpawnDelayed(units, 1, { ID = 5 }, 1, 2, 0, 0, 360) end,
		luaGenerateObjectsDelayed = function() luaGenerateObjectsDelayed(units) end,
		luaMassKillDelayed = function() luaMassKillDelayed(units) end }
	for _, name in ipairs({ "luaSpawnDelayed", "luaGenerateObjectsDelayed", "luaMassKillDelayed" }) do
		local first, last = 0, 0
		for _ = 1, 100 do
			T, jobs, made = 0, {}, {}
			calls[name]()
			while true do                                             -- the next script that is due, until none is left
				local j
				for _, s in ipairs(jobs) do if not s.gone and (not j or s.next < j.next) then j = s end end
				if not j then break end
				T = j.next; _G[j.think](j)
			end
			if table.getn(made) ~= 4 then fail(name .. ": " .. table.getn(made) .. " of 4 units") return end
			first, last = first + made[1][2] / 100, last + made[4][2] / 100
		end
		print(string.format("  %s of 4 units: the first after %.1f s, the last after %.1f s (mean of 100)", name, first, last))
		if last > 5 then fail(string.format("%s: 4 units take %.0f s, meant are 2 to 3", name, last)) end
	end
end
print("DONE " .. KIND)
