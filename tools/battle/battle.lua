-- ==== BATTLE (tools/battle, test flights only): battle_lx.sh appends this to scripts/global/smartweapons.lua of a test overlay, never shipped.
-- It gives no order and changes no unit: every ship and plane is led by the mission and the computer. It only counts and prints.
-- Set in front of it: BT_RUN = number of the repeat (other random numbers), BT_PLAY = seconds of the mission after which it is ended.
-- Lines (print = "lua: ..." in guest64.log). t = seconds since the first tick. side J / A. Classes: CV BB CA DD PT SS TR (cargo) LS (landing).
--   BT START mission M party J run N play S      party = the side a player would have
--   BT SIDE t side alive CV1,BB2 seen CV1,BB3 lost BB1 planes_up N planes_seen N planes_lost N squads_lost N land_lost N gone N     once a minute and at the end
--       lost = dead units; gone = units that left the lists without being dead (the script took them away)
--   BT OBJ t p1=OK p2=A s1=X ...      objectives: OK done, X failed, A active, - not yet
--   BT KILL t side class id name      every ship as it is lost
--   BT CAUSE t side class id name hp60 P hp10 P | last 60 s: KIND/BY/foe Nx D .. | before: ..     behind each KILL: what hit that ship, by kind of weapon and class of
--       the attacker, N hits with D damage together; BY = "none" when the engine names no attacker (a weapon whose plane is gone). hp60, hp10 = health (0..1) 60 and 10 s
--       earlier. "nothing" with a falling health = no weapon: a collision, the ground, fire or water in the ship
--   BT LEFT t side class name hp D, ..   at the end: every ship still afloat, its health and the damage of all hits it took
--   BT HITRAW kind ..                 the first hit of every kind as the engine gives it
--   BT END t result won|lost|time text     the last line of every flight: a flight without it broke off
BTL = { run = BT_RUN or 1, play = BT_PLAY or 3600, next = 0, units = {}, squads = {}, lost = {}, seen = {}, cnt = { J = {}, A = {} }, raw = {} }
local SHIP = { MotherShip = "CV", BattleShip = "BB", Cruiser = "CA", Destroyer = "DD", TorpedoBoat = "PT", Submarine = "SS", Cargo = "TR", LandingShip = "LS" }
local AIR = { Fighter = 1, DiveBomber = 1, TorpedoBomber = 1, LevelBomber = 1, SmallReconPlane = 1, LargeReconPlane = 1, Kamikaze = 1, ReconPlane = 1 }
local ORDER = { "CV", "BB", "CA", "DD", "PT", "SS", "TR", "LS" }
function BTsay(s) print("BT " .. s) end
local function add(side, key, n) local c = BTL.cnt[side]; c[key] = (c[key] or 0) + (n or 1) end
local function get(side, key) return BTL.cnt[side][key] or 0 end
local function planesOf(u)
	local ok, l = pcall(GetSquadronPlanes, u)
	if not ok or type(l) ~= "table" then return nil end
	local n = 0; for _ in pairs(l) do n = n + 1 end
	return n
end
-- every hit on a ship of either side, whatever the weapon and whoever fired: summed up in tens of seconds, so a long battle stays small
function BThit(...)
	local ok, e = pcall(function(a)
		local v, by, kind, damage = a[1], a[3], tostring(a[4]), tonumber(a[6]) or 0
		if not BTL.raw[kind] then
			BTL.raw[kind] = true
			BTsay(string.format("HITRAW %s target %s attacker %s/%s player %s damage %s fire %s leak %s", kind, type(v), type(by), tostring(type(by) == "table" and by.Name), tostring(a[5]), tostring(a[6]), tostring(a[7]), tostring(a[8])))
		end
		local r = type(v) == "table" and v.ID and BTL.units[v.ID]
		if not r or not r.ship or r.over then return end
		local c, who = "none", "-"
		if type(by) == "table" then
			local k = by.Class and by.Class.Type
			c = SHIP[k] or tostring(k); who = by.Party == v.Party and "own" or "foe"
		end
		local ten = math.floor((GameTime() - (BTL.t0 or 0)) / 10); local key = kind .. "/" .. c .. "/" .. who
		r.hits = r.hits or {}; r.hits[ten] = r.hits[ten] or {}
		local h = r.hits[ten][key] or { 0, 0 }; h[1] = h[1] + 1; h[2] = h[2] + damage; r.hits[ten][key] = h
	end, arg)
	if not ok and not BTL.saidHit then BTL.saidHit = true; BTsay("ERROR hit " .. tostring(e)) end
end
local function cause(r, t)
	local now, sum = math.floor(t / 10), { {}, {} }
	for ten, l in pairs(r.hits or {}) do
		local into = sum[ten >= now - 6 and 1 or 2]
		for key, h in pairs(l) do into[key] = into[key] or { 0, 0 }; into[key][1] = into[key][1] + h[1]; into[key][2] = into[key][2] + h[2] end
	end
	local s = {}
	for i = 1, 2 do
		local l, x = {}, ""
		for key, h in pairs(sum[i]) do table.insert(l, { key, h[1], h[2] }) end
		table.sort(l, function(a, b) if a[3] ~= b[3] then return a[3] > b[3] end return a[1] < b[1] end)
		for _, h in ipairs(l) do x = x .. string.format(" %s %dx %.0f", h[1], h[2], h[3]) end
		s[i] = x == "" and " nothing" or x
	end
	local hp = r.hp or {}
	return string.format("hp60 %.2f hp10 %.2f | last 60 s:%s | before:%s", hp[now - 6] or -1, hp[now - 1] or -1, s[1], s[2])
end
-- one look at both sides: new units are written down, dead ones counted once
function BTlook(t)
	for _, s in ipairs({ { "J", PARTY_JAPANESE }, { "A", PARTY_ALLIED } }) do
		local own = recon and recon[s[2]] and recon[s[2]].own
		for _, list in pairs(own or {}) do
			for _, u in pairs(list) do
				if type(u) == "table" and u.ID and u.Class and not BTL.units[u.ID] and not u.Dead then
					local k = u.Class.Type
					local r = { u = u, side = s[1], ship = SHIP[k], air = AIR[k] and true or false, name = tostring(u.Name), n = 0, most = 0 }
					BTL.units[u.ID] = r
					if r.ship then add(r.side, "seen" .. r.ship) elseif r.air then add(r.side, "squads") end
				end
				if type(u) == "table" and u.ID and BTL.units[u.ID] then BTL.units[u.ID].look = t end
			end
		end
	end
	for id, r in pairs(BTL.units) do
		if not r.over then
			local dead = r.u.Dead
			if r.air then
				local n = (not dead) and planesOf(r.u) or nil
				if r.u.LandingStarted then r.landing = true end
				local okl, landed = pcall(GetSquadronLanded, r.u); if okl and landed then r.landing = true end
				if n then
					if n > r.most then add(r.side, "planes", n - r.most); r.most = n end
					if n < r.n and not r.landing then add(r.side, "plost", r.n - n) end
					r.n = n
				end
				if dead then
					r.over = true
					if not r.landing then add(r.side, "plost", r.n); add(r.side, "sqlost") end
				elseif r.look ~= t then r.over = true end
			elseif dead then
				r.over = true
				if r.ship then
					add(r.side, "lost" .. r.ship)
					BTsay(string.format("KILL %.0f %s %s %s %s", t, r.side, r.ship, tostring(id), (string.gsub(r.name, "%s", "_"))))
					local okc, c = pcall(cause, r, t)
					BTsay(string.format("CAUSE %.0f %s %s %s %s %s", t, r.side, r.ship, tostring(id), (string.gsub(r.name, "%s", "_")), okc and c or "ERROR " .. tostring(c)))
				else add(r.side, "land") end
			elseif r.look == t and r.ship then
				r.hp = r.hp or {}; local ten = math.floor(t / 10)
				if not r.hp[ten] then local okh, h = pcall(GetHpPercentage, r.u); r.hp[ten] = okh and tonumber(h) or -1 end
			elseif r.look ~= t then
				r.over = true; add(r.side, "gone"); if r.ship then add(r.side, "gone" .. r.ship) end
			end
		end
	end
end
local function classes(side, f)
	local s = ""
	for _, k in ipairs(ORDER) do local n = f(k); if n ~= 0 then s = s .. (s ~= "" and "," or "") .. k .. n end end
	return s == "" and "-" or s
end
function BTreport(t)
	for _, side in ipairs({ "J", "A" }) do
		local up = 0
		for _, r in pairs(BTL.units) do if r.air and not r.over and r.side == side then up = up + r.n end end
		BTsay(string.format("SIDE %.0f %s alive %s seen %s lost %s planes_up %d planes_seen %d planes_lost %d squads_lost %d land_lost %d gone %d", t, side,
			classes(side, function(k) return get(side, "seen" .. k) - get(side, "lost" .. k) - get(side, "gone" .. k) end),
			classes(side, function(k) return get(side, "seen" .. k) end), classes(side, function(k) return get(side, "lost" .. k) end),
			up, get(side, "planes"), get(side, "plost"), get(side, "sqlost"), get(side, "land"), get(side, "gone")))
	end
	local s = ""
	for _, level in ipairs({ "primary", "secondary", "hidden" }) do
		for i, o in ipairs((Mission.Objectives or {})[level] or {}) do
			s = s .. " " .. string.sub(level, 1, 1) .. i .. "=" .. (o.Success == true and "OK" or o.Success == false and "X" or o.Active and "A" or "-")
		end
	end
	BTsay(string.format("OBJ %.0f%s", t, s == "" and " none" or s))
end
function BTleft(t)
	for _, side in ipairs({ "J", "A" }) do
		local s = ""
		for _, r in pairs(BTL.units) do
			if r.ship and r.side == side and not r.over then
				local okh, h = pcall(GetHpPercentage, r.u); local sum = 0
				for _, l in pairs(r.hits or {}) do for _, x in pairs(l) do sum = sum + x[2] end end
				s = s .. string.format(" %s %s %.2f %.0f,", r.ship, (string.gsub(r.name, "%s", "_")), okh and tonumber(h) or -1, sum)
			end
		end
		BTsay(string.format("LEFT %.0f %s%s", t, side, s == "" and " none" or s))
	end
end
function BTfinish(result, text)
	if BTL.over then return end
	local t = GameTime() - (BTL.t0 or GameTime())
	local ok, e = pcall(function() BTlook(t); BTreport(t); BTleft(t) end)
	if not ok then BTsay("ERROR " .. tostring(e)) end
	BTL.over = true
	BTsay(string.format("END %.0f result %s %s", t, result, string.gsub(tostring(text or "-"), "%s", "_")))
end
function BTthink(this, msg)
	if msg ~= nil then return end
	if BTL.over then return end
	local now = GameTime(); if not BTL.t0 then
		BTL.t0 = now      -- not in BTinit: the script names its side (Mission.Party) only after that
		BTsay("START mission " .. tostring(Mission and Mission.Name) .. " party " .. (Mission and Mission.Party == PARTY_JAPANESE and "J" or "A") .. " run " .. BTL.run .. " play " .. BTL.play)
	end
	local t = now - BTL.t0
	if not BTL.listens then
		BTL.listens = true
		local okl, e = pcall(AddListener, "hit", "BThitListener", { ["callback"] = "BThit", ["target"] = {}, ["targetDevice"] = {}, ["attacker"] = {}, ["attackType"] = {}, ["attackerPlayerIndex"] = {}, ["damageCaused"] = {}, ["fireCaused"] = {}, ["leakCaused"] = {} })
		if not okl then BTsay("ERROR listener " .. tostring(e)) end
	end
	local ok, e = pcall(function() BTlook(t); if t >= BTL.next then BTL.next = BTL.next + 60; BTreport(t) end end)
	if not ok and not BTL.said then BTL.said = true; BTsay("ERROR " .. tostring(e)) end
	if t >= BTL.play then BTfinish("time") return end
	SetWait(this, 1)
end
-- every way a mission script ends its mission goes through one of these four; the clock stands still soon after, so the last lines are written here
function BTwrap()
	for name, word in pairs({ luaMissionCompletedNew = "won", luaMissionFailedNew = "lost", luaMissionCompleted = "won", luaMissionFailed = "lost" }) do
		local f = _G[name]
		if f and not BTL["w_" .. name] then
			BTL["w_" .. name] = true
			_G[name] = function(...) pcall(BTfinish, word, arg[2]); return f(unpack(arg)) end
		end
	end
end
function BTinit(this)
	-- the runner starts every flight from the same random numbers (test key fixed=1): each repeat takes some first, else three flights are one
	for _ = 1, 17 * BTL.run do pcall(luaRnd, 1, 100) end
	-- a unit chosen by the script has its main guns in the player's hands, and nobody fires them in a hidden flight: the computer keeps every ship
	if not BT_SELECT then SetSelectedUnit = function() end end
	BTwrap(); SetThink(this, "BTthink"); SetWait(this, 1)
end
BT_innerStart = luaSmartStart
luaSmartStart = function(...)
	if not BTL.script then BTL.script = CreateScript("BTinit") end
	if BT_innerStart then return BT_innerStart(unpack(arg)) end
end
