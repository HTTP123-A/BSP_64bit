-- ==== TACTICS TEST (test flights only, tools/tactics/tactics_fly.sh): appended to scripts/missions/newmis/ww2_denmark_strait.lua (open sea, 42 km).
-- The mission's own think is replaced: its ships are parked, each case spawns its own (SpawnNew + PutTo). TT_CASES (set in front) names the cases:
--   T1  a cruiser group (Allied, led by the computer) has an attack order on a far, harmless destroyer; at +40 s an enemy heavy cruiser stands 5 km
--       off its beam and fires. T3: 100 s later the cruiser is gone: the attack goes on.
--   T2  the same group with only a move order to a place (T3 as above: it sails on to the place)
--   T2A as T2, but the enemy appears astern: the group is not drawn back (it fires and sails on)
--   T4  a lone light cruiser has an attack order on a battleship that outranges it; a second group with the same order joins later (T4) or never (T4N)
--   T4S a battleship and a cruiser against one heavy cruiser: closes in
--   T5  a cruiser is ordered onto an enemy cruiser, own dive bombers are on their way to it; T5N: they never arrive (put back again and again)
--   T6  a cruiser group attacks an enemy battleship: one destroyer is hurt to 20 % at the edge of its reach: it leaves, still aiming, and comes back
--   T6D the same deep in the reach: it cannot get away and stays in the line; T6M the group has a move order: nobody leaves
--   T7  a formation (cruiser + 4 destroyers) sails; two squadrons of enemy dive bombers attack it, then they are gone.
--       Its places are settled only at +340 s (900 m to the leader): the bombers come after that. Fly it without T5N, whose cruiser is in its way
--   T8  Savo Island on open sea: a sleeping column of 5 (cruisers, destroyers; holds its fire for 60 s, never has an attack order) and a passing column
--       of 8 with torpedoes, 3.4 km abeam, both on their way: each keeps its course, the fire is spread, nobody hits his own side with torpedoes
--   T9  Sibuyan Sea: 14 single ships (2 battleships, 4 heavy cruisers, 8 destroyers) sail in rings, a submarine comes up at 3 km: two destroyers hunt it,
--       and are back in their places at the ring's speed after it is gone; T9L the submarine goes out of sight at once: a hunt all the same, not a flick
-- Lines: "TT S t <s> case <c> <name> id <ID> hp <%> at <x> <z> v <m/s> tgt <name|none> d <m to the case's enemy>" every 2 s for the watched ships,
-- "TT E t <s> case <c> <event>". Judge: tools/tactics/tactics_judge.py (reads these lines, and the C++ "aitactics:" lines for the reasons).
TT = { u = {}, case = {}, last = 0, said = 0 }
local JP, US = PARTY_JAPANESE, PARTY_ALLIED
local function say(s) print("TT " .. s) end
local function ev(c, s) say(string.format("E t %.1f case %s %s", GameTime() - TT.t0, c, s)) end
function luaPrecacheUnits()
	for _, id in ipairs({ 7, 9, 19, 18, 23, 30, 59, 69, 75, 38, 158 }) do PrepareClass(id) end
end
local function alive(k) local u = TT.u[k]; return u and not u.Dead and u end
local function V(x, z, y) return { ["x"] = x, ["y"] = y or 0, ["z"] = z } end
-- one unit; o: hold (holds its fire), still (does not move), planes (squadron, height), after (function(u))
local function spawn(k, class, party, x, z, lx, lz, o)
	o = o or {}
	_G["TTcb_" .. k] = function(u)
		TT.u[k] = u
		pcall(PutTo, u, V(x, z, o.planes and 1200 or o.y or 0))
		pcall(EntityTurnToPosition, u, V(lx, lz, o.planes and 1200 or 0))
		pcall(SetForcedReconLevel, u, 2, party == JP and US or JP)
		if not o.planes then pcall(RepairEnable, u, false); pcall(TorpedoEnable, u, o.torpedoes or false) end
		if o.hold then UnitHoldFire(u) end
		if o.still then pcall(NavigatorStop, u); pcall(SetShipMaxSpeed, u, 0.1) end
		if o.tough then SetInvincible(u, o.tough) end
		if o.after then local ok, e = pcall(o.after, u); if not ok then say("ERROR after " .. k .. " " .. tostring(e)) end end
		say(string.format("U %s id %s class %s", k, tostring(u.ID), tostring(u.Class and u.Class.ID)))
	end
	SpawnNew({ ["party"] = party, ["groupMembers"] = { { ["Type"] = class, ["Name"] = k, ["Skill"] = SKILL_SPNORMAL, ["Race"] = party == JP and Japan or USA, ["Equipment"] = o.planes and 1 or nil, ["WingCount"] = o.planes and 3 or nil } },
		["area"] = { ["refPos"] = V(x, z, o.planes and 1200 or 0), ["angleRange"] = { -1, 1 }, ["lookAt"] = V(lx, lz) }, ["callback"] = "TTcb_" .. k,
		["excludeRadiusOverride"] = { ["ownHorizontal"] = 5, ["enemyHorizontal"] = 5, ["ownVertical"] = 5, ["enemyVertical"] = 5, ["formationHorizontal"] = 100 } })
end
local function group(ks) return function() for i = 2, #ks do if alive(ks[1]) and alive(ks[i]) then JoinFormation(TT.u[ks[i]], TT.u[ks[1]]) end end end end
local function order(k, t) return function() if alive(k) and alive(t) then NavigatorAttackMove(TT.u[k], TT.u[t], {}) end end end
local function gone(k) return function() local u = alive(k); if u then pcall(SetInvincible, u, false); pcall(Kill, u, true) end end end
-- each case: watch = ships in the S lines, foe = the ship the distance goes to, steps = { seconds, event name, function }
local C = TT.case
local function threatCase(name, cx, cz, begin, dx, dz)
	local n = name
	C[n] = { watch = { n .. "lead", n .. "dd" }, foe = n .. "foe", steps = {
		{ 2, "spawn", function() spawn(n .. "lead", 19, US, cx, cz, cx, cz + 9000, { tough = 0.6 }); spawn(n .. "dd", 23, US, cx + 500, cz - 500, cx, cz + 9000, { tough = 0.6 })
			spawn(n .. "far", 75, JP, cx, cz + 17000, cx, cz + 20000, { hold = true, still = true, tough = 0.9 }) end },
		{ 12, "group", group({ n .. "lead", n .. "dd" }) },
		{ 15, "order", begin },
		{ 55, "threat", function() local p = GetPosition(TT.u[n .. "lead"]); spawn(n .. "foe", 69, JP, p.x + (dx or 5000), p.z + (dz or 1500), p.x, p.z, { still = true, tough = 0.5,
			after = function(u) SetFireTarget(u, TT.u[n .. "lead"]) end }) end },
		{ 155, "threat gone", gone(n .. "foe") },
		{ 260, "end", function() end } } }
end
threatCase("T1", -15000, -12000, order("T1lead", "T1far"))
threatCase("T2", 15000, -12000, function() NavigatorMoveToPos(TT.u.T2lead, V(15000, 12000)) end)
threatCase("T2A", 0, -12000, function() NavigatorMoveToPos(TT.u.T2Alead, V(0, 12000)) end, 1000, -5000)
-- weaker against a battleship
local function weakCase(n, cx, cz, helped)
	C[n] = { watch = { n .. "cl" }, foe = n .. "bb", steps = {
		{ 2, "spawn", function() spawn(n .. "cl", 18, US, cx, cz, cx, cz + 9000, { tough = 0.5 }); spawn(n .. "bb", 59, JP, cx, cz + 15000, cx, cz, { still = true, tough = 0.9 })
			if helped then spawn(n .. "help", 7, US, cx + 500, cz - 6200, cx, cz + 9000, { tough = 0.5 }); spawn(n .. "help2", 9, US, cx + 1300, cz - 6200, cx, cz + 9000, { tough = 0.5 }) end end },
		{ 12, "group", group({ n .. "help", n .. "help2" }) },
		{ 15, "order", function() order(n .. "cl", n .. "bb")(); order(n .. "help", n .. "bb")() end },
		{ 1000, "end", function() end } } }
end
weakCase("T4", -15000, -5000, true); weakCase("T4N", 15000, -8000, false)
C.T4S = { watch = { "T4Sbb" }, foe = "T4Sca", steps = {
	{ 2, "spawn", function() spawn("T4Sbb", 9, US, 0, -6000, 0, 9000, { tough = 0.5 }); spawn("T4Scl", 18, US, 600, -6400, 0, 9000, { tough = 0.5 })
		spawn("T4Sca", 69, JP, 0, 1500, 0, -8000, { still = true, tough = 0.9 }) end },
	{ 12, "group", group({ "T4Sbb", "T4Scl" }) }, { 15, "order", order("T4Sbb", "T4Sca") }, { 1000, "end", function() end } } }
-- own bombers
local function airCase(n, cx, cz, arrive)
	C[n] = { watch = { n .. "ca" }, foe = n .. "foe", steps = {
		{ 2, "spawn", function() spawn(n .. "ca", 19, US, cx, cz, cx, cz + 9000, { tough = 0.5 }); spawn(n .. "foe", 69, JP, cx, cz + 10700, cx, cz, { still = true, tough = 0.9 }) end },
		{ 15, "order", order(n .. "ca", n .. "foe") },
		{ 55, "bombers", function() spawn(n .. "air", 38, US, cx - (arrive and 5000 or 4000), cz + (arrive and 5200 or 6780), cx, cz + 9000, { planes = true, tough = 0.9, after = function(u) PilotSetTarget(u, TT.u[n .. "foe"]) end }) end },
		{ 1000, "end", function() end } } }
	if not arrive then C[n].tick = function(t) local a, c = alive(n .. "air"), alive(n .. "ca"); if a and c and t - (C[n].back or 0) > 3 and luaGetDistance(a, TT.u[n .. "foe"]) < 4500 then C[n].back = t; PutTo(a, V(cx - 4000, cz + 6780, 1200)) end end end
end
airCase("T5", -15000, -8000, true); airCase("T5N", 15000, -8000, false)
-- a hurt destroyer in a group of a cruiser and three destroyers against a battleship d metres off
local function hurtCase(n, cx, d, begin)
	C[n] = { watch = { n .. "lead", n .. "sick", n .. "well" }, foe = n .. "bb", steps = {
	{ 2, "spawn", function() spawn(n .. "lead", 19, US, cx, -4000, cx, 9000, { tough = 0.6 }); spawn(n .. "sick", 23, US, cx + 500, -4500, cx, 9000, { tough = 0.12 })
		spawn(n .. "well", 23, US, cx - 500, -4500, cx, 9000, { tough = 0.7 }); spawn(n .. "third", 23, US, cx, -5000, cx, 9000, { tough = 0.7 })
		spawn(n .. "bb", 59, JP, cx, -4000 + d, cx, -4000, { still = true, hold = true, tough = 0.9 }) end },
	{ 12, "group", group({ n .. "lead", n .. "sick", n .. "well", n .. "third" }) },
	{ 15, "order", function() begin(n)(); SetFireTarget(TT.u[n .. "sick"], TT.u[n .. "bb"]) end },
	{ 40, "hurt", function() local u = TT.u[n .. "sick"]; SetInvincible(u, 0.12); AddDamage(u, u.Class.HP * 0.82) end },
	{ 500, "end", function() end } } }
end
hurtCase("T6", -9000, 12500, function(n) return order(n .. "lead", n .. "bb") end)
hurtCase("T6D", -10000, 8000, function(n) return order(n .. "lead", n .. "bb") end)
hurtCase("T6M", 10000, 12500, function(n) return function() NavigatorMoveToPos(TT.u[n .. "lead"], V(18000, 2000)) end end)
C.T7 = { watch = { "T7lead", "T7a", "T7b", "T7c", "T7d" }, foe = "T7v1", steps = {
	{ 2, "spawn", function() spawn("T7lead", 19, US, 10000, -12000, 10000, 9000, { tough = 0.7 })
		for i, k in ipairs({ "T7a", "T7b", "T7c", "T7d" }) do spawn(k, 23, US, 10000 + (i - 2.5) * 700, -12600, 10000, 9000, { tough = 0.7 }) end end },
	{ 12, "group", group({ "T7lead", "T7a", "T7b", "T7c", "T7d" }) }, { 14, "shape", function() pcall(SetFormationShape, TT.u.T7lead, 2) end },
	{ 15, "order", function() NavigatorMoveToPos(TT.u.T7lead, V(10000, 16000)) end },
	{ 360, "bombers", function() for i = 1, 2 do spawn("T7v" .. i, 158, JP, 10000 + i * 900, 4000, 10000, -9000, { planes = true, after = function(u) PilotSetTarget(u, TT.u.T7lead) end }) end end },
	{ 500, "bombers gone", function() gone("T7v1")(); gone("T7v2")() end },
	{ 700, "end", function() end } } }
-- two columns
local function row(k, n) local r = {}; for i = 1, n do r[i] = k .. i end return r end
local sleepers, column = row("T8us", 5), row("T8jp", 8)
C.T8 = { watch = { "T8jp1", "T8jp2", "T8jp3", "T8jp4", "T8jp5", "T8jp6", "T8jp7", "T8jp8", "T8us1", "T8us2", "T8us3", "T8us4", "T8us5" }, foe = "T8us1", steps = {
	{ 2, "spawn", function()
		for i, k in ipairs(column) do spawn(k, i < 8 and 69 or 75, JP, -12000, -9000 - 450 * i, -12000, 9000, { tough = 0.6, torpedoes = true }) end
		for i, k in ipairs(sleepers) do spawn(k, i < 4 and 19 or 23, US, -8600, -7600 - 450 * i, -8600, 9000, { tough = 0.6, hold = true }) end end },
	{ 20, "group and order", function() group(column)(); group(sleepers)(); NavigatorMoveToPos(TT.u.T8jp1, V(-12000, 14000)); NavigatorMoveToPos(TT.u.T8us1, V(-8600, 14000)); for _, k in ipairs(sleepers) do pcall(SetShipMaxSpeed, TT.u[k], 12) end end },
	{ 75, "free", function() for _, k in ipairs(sleepers) do if alive(k) then UnitFreeFire(TT.u[k]) end end end },
	{ 260, "end", function() end } } }
-- rings of single ships at the speed the script gives them (SetShipSpeed), as in the Sibuyan Sea
local function ringCase(n, cx, lost, over)
	local ring = row(n .. "s", 14)
	C[n] = { watch = ring, foe = n .. "boat", steps = {
	{ 2, "spawn", function() for i, k in ipairs(ring) do
		local r, a = i <= 2 and 350 or i <= 6 and 900 or 1500, i <= 2 and i * math.pi or i <= 6 and i * math.pi / 2 or i * math.pi / 4
		TT[k] = { cx + r * math.sin(a), -14000 + r * math.cos(a) }
		spawn(k, i <= 2 and 59 or i <= 6 and 69 or 75, JP, TT[k][1], TT[k][2], TT[k][1], 9000, { tough = 0.7 }) end end },
	{ 30, "order", function() for _, k in ipairs(ring) do if alive(k) then NavigatorMoveToPos(TT.u[k], V(TT[k][1], TT[k][2] + 32000)); SetShipSpeed(TT.u[k], 8) end end end },
	{ 70, "submarine", function() local p = GetPosition(TT.u[n .. "s1"]); spawn(n .. "boat", 30, US, p.x + 1800, p.z + 2600, p.x, p.z, { y = -22, tough = 0.9, torpedoes = false }) end },
	{ lost, "lost", function() if n == "T9L" then ClearForcedReconLevel(TT.u.T9Lboat, JP) end end },
	{ over, "submarine gone", gone(n .. "boat") },
	{ over + 480, "end", function() end } } }
end
ringCase("T9", 12000, 85, 180); ringCase("T9L", 0, 85, 180)
-- who hits his own side
function TT_hit(...)
	local v, by, kind = arg[1], arg[3], tostring(arg[4])
	if v and by and v.Party == by.Party then say(string.format("H t %.1f %s hit by %s %s own", GameTime() - TT.t0, string.gsub(v.Name or "?", " ", "_"), string.gsub(by.Name or "?", " ", "_"), kind)) end
end
local function name(u) for k, v in pairs(TT.u) do if v == u or (v.ID and u.ID and v.ID == u.ID) then return k end end return string.gsub(u.Name or "?", " ", "_") end
local function spread(c)                                                     -- the mean distance of the followers to the leader (T7)
	local l, s, n = alive(c.watch[1]), 0, 0
	for i = 2, #c.watch do local u = alive(c.watch[i]); if l and u then s = s + luaGetDistance(l, u); n = n + 1 end end
	return n > 0 and s / n or -1
end
function TT_tick()
	local t = GameTime() - TT.t0
	for n in string.gmatch(TT_CASES, "%w+") do
		local c = C[n]
		c.at = c.at or 1
		while c.steps[c.at] and t >= c.steps[c.at][1] do
			local st = c.steps[c.at]; c.at = c.at + 1
			ev(n, st[2])
			local ok, e = pcall(st[3]); if not ok then say("ERROR " .. n .. " " .. st[2] .. " " .. tostring(e)) end
		end
		if c.tick then local ok, e = pcall(c.tick, t); if not ok and TT.said < 5 then TT.said = TT.said + 1; say("ERROR tick " .. tostring(e)) end end
	end
	if t - TT.last < 2 then return end
	TT.last = t
	for n in string.gmatch(TT_CASES, "%w+") do
		local c = C[n]
		for _, k in ipairs({ n .. "air", n .. "v1", n .. "v2" }) do                -- the squadrons
			local a, g = alive(k), alive(c.watch[1])
			if a then pcall(function() local p = GetPosition(a); say(string.format("A t %.1f case %s %s at %.0f %.0f h %.0f lead %.0f foe %.0f", t, n, k, p.x, p.z, p.y,
				g and luaGetDistance(a, g) or -1, alive(c.foe) and luaGetDistance(a, TT.u[c.foe]) or -1)) end) end
		end
		for _, k in ipairs(c.watch) do
			local u, f = alive(k), alive(c.foe)
			if u then
				local p, tg = GetPosition(u), UnitGetAttackTarget(u)
				say(string.format("S t %.1f case %s %s id %s hp %.2f at %.0f %.0f v %.1f tgt %s d %.0f spread %.0f", t, n, k, tostring(u.ID), GetHpPercentage(u), p.x, p.z, GetEntitySpeed(u),
					tg and name(tg) or "none", f and luaGetDistance(u, f) or -1, k == c.watch[1] and spread(c) or -1))
			elseif TT.u[k] and not c["dead" .. k] then c["dead" .. k] = true; ev(n, "LOST " .. k) end
		end
	end
end
function luaDStrait_think(this, msg)
	if luaMessageHandler(this, msg) == "killed" then return end
	if not TT.t0 then
		TT.t0 = GameTime()
		for i, u in ipairs({ this.Bismarck, this.Eugen, this.Hood, this.PoW, this.Shadows[1], this.Shadows[2] }) do
			PutTo(u, V(i <= 2 and 20500 or -20500, 20600 - (i <= 2 and i or i - 2) * 300))   -- the corners: no help for a case (8 km)
		; UnitHoldFire(u); NavigatorStop(u); SetInvincible(u, 0.9); SetShipMaxSpeed(u, 0.1)
		end
		SetSelectedUnit(this.Bismarck)
		local ok, e = pcall(AddListener, "hit", "TT_hit", { ["callback"] = "TT_hit", ["target"] = {}, ["targetDevice"] = {}, ["attacker"] = {}, ["attackType"] = {}, ["attackerPlayerIndex"] = {}, ["damageCaused"] = {}, ["fireCaused"] = {}, ["leakCaused"] = {} })
		if not ok then say("ERROR listener " .. tostring(e)) end
		Blackout(false, "", 1)
		say("start cases " .. TT_CASES)
		return
	end
	local ok, e = pcall(TT_tick)
	if not ok and TT.said < 5 then TT.said = TT.said + 1; say("ERROR " .. tostring(e)) end
end
