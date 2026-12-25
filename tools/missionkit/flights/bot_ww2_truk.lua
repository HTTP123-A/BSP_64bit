-- ==== Truk bot (test package only): appended to the compiled script behind mkt_head.lua and MKT.mode by MISSIONKIT.sh, in the place of mk_tail.lua.
-- MKT.mode = "careful" | "average" | "careless": a player made of orders. It uses only what a player can: it takes what is offered and changes the main target (Enter), sails and dives
-- the unit it sits in, gives it a target. Nothing is killed, helped or made invulnerable, so the end of the flight counts.
--   careful   takes every offer after 6 s, a new order every 8 s; looks into the lagoon, then Agano; airfields first, then the tanks, then ships; sails along the reported bearing
--   average   takes an offer after 20 s, a new order every 25 s, one in three is not what the stage asks for; airfields first, then ships
--   passive   offline only (tests/estimate_truk.py): presses nothing, steers nothing: what the mission does without a player
--   careless  takes an offer after 45 s, a new order every 60 s: whatever is nearest; never changes the main target
-- Lines: "OKT holds <unit|none> party <n> player <n> t <s>" (the unit the mission gave the player: judge rule R14), "OKT play stage <n> <pace> t <s>" (shots.py),
--        "BOT <mode> t <s> stage <n> unit <name> target <name> <m>" at each order, "BOT count t <s> <n> units" every 30 s, "BOT ERROR ...". ====
BOT = ({ careful = { take = 6, aim = 8, wrong = 0, plan = { "fields", "fuel", "ships", "base" } }, average = { take = 20, aim = 25, wrong = 3, plan = { "fields", "ships", "fuel", "base" } }, careless = { take = 45, aim = 60, wrong = 1 }, passive = { take = 1e9, aim = 1e9, wrong = 0 } })[MKT.mode]
if BOT.plan and MKT.plan then BOT.plan = MKT.plan end
BOT.n, BOT.next, BOT.count = 0, 5, 0
function BOTGo(u, x, z) NavigatorMoveToPos(u, { ["x"] = x, ["y"] = 0, ["z"] = z }) end
function BOTFoes(n)
	local t = {}
	local function add(names) for _, x in ipairs(luaTrukLiving(names)) do if not Mission.Escaped[x.Name] then table.insert(t, x) end end end
	if n == 1 then add({ "Agano" }); if table.getn(t) == 0 then add({ "Oite" }) end
	elseif n == 2 then t = luaTrukZeros()
	elseif n == 4 then if Mission.Sighted then add(TRUK.katori) end
	elseif n == 5 then add({ "Snooper" })
	elseif n == 6 then add(TRUK.kates) end
	return t
end
-- the main target: the first of the plan that still stands; one press at a time, as a hand on the key
function BOTAim(t)
	if not BOT.plan or Mission.KeyOn ~= "luaTrukChangeAim" or t < (BOT.nextAim or 0) then return end
	local want = nil
	for _, a in ipairs(BOT.plan) do
		local enough = a == "fields" and Mission.FieldsOut >= MK.rules.fields_needed and MKT.mode ~= "careful" or a == "ships" and Mission.Sunk >= MK.rules.ships_needed and Mission.FieldsOut < MK.rules.fields_needed
		if not want and not enough and table.getn(luaTrukAimList(a)) > 0 then want = a end
	end
	if want and want ~= Mission.Aim then BOT.nextAim = t + 4; BOTEnter() end
end
-- Enter. HackPressInput cannot do it: the game sets such a press after the input listeners of the frame have been asked, so no listener ever hears it (the key itself needs a
-- hand on the keyboard: FLY.txt). The bot calls what the listener would call
function BOTEnter() print("BOT presses " .. tostring(Mission.KeyName) .. " for " .. tostring(Mission.KeyOn)); if Mission.KeyOn then _G[Mission.KeyOn](Mission.Key, 1) end end
-- for tools/bigmap (pace_judge.py, shots.py): the counts of living units every 10 s; the pictures show the view of the player's own unit
function BOTShow(t)
	if t - (BOT.shown or -99) >= 10 then
		BOT.shown = t
		local function n(p, kinds)
			local r, c = recon and recon[p] and recon[p].own, 0
			for _, k in ipairs(kinds) do for _, u in pairs(r and r[k] or {}) do if type(u) == "table" and not u.Dead then c = c + 1 end end end
			return c
		end
		local s, u, a, b = { "destroyer", "cruiser", "battleship", "mothership", "torpedoboat", "cargo", "landingship" }, { "submarine" }, { "fighter", "levelbomber", "divebomber", "torpedobomber", "reconplane", "kamikaze" }, { "airfield", "landfort", "shipyard", "commandbuilding" }
		local x, y, sel = PARTY_ALLIED, PARTY_JAPANESE, GetSelectedUnit()
		print(string.format("OKT t %.0f game %.1f stage %d own %d %d %d %d foe %d %d %d %d known 0 left 0 hull 100 100 sel %s ticks 1", t, GameTime(), MK_Stage(), n(x, s), n(x, u), n(x, a), n(x, b), n(y, s), n(y, u), n(y, a), n(y, b), sel and tostring(sel.Name) or "none"))
	end
end
-- what the MISSION gave the player: read before this tail selects a unit itself, which would hide a mission that starts without one (25.12.2026: four did, the judge
-- passed them). Up to 2 s: the game may refuse a selection for a moment. false = still asking
function BOTHolds()
	if BOT.held then return true end
	local t = MK_Time(); BOT.held0 = BOT.held0 or t
	local ok, s = pcall(GetSelectedUnit); if not ok or not s or s.Dead then s = nil end
	if not s and t - BOT.held0 < 2 then return false end
	BOT.held = true
	print(string.format("OKT holds %s party %s player %s t %.0f", s and tostring(s.Name) or "none", s and tostring(s.Party) or "-", tostring(Mission.Party), t))
	return true
end
function BOTPlay(t)
	BOTShow(t)
	if not BOTHolds() then return end
	local n, u = MK_Stage(), luaTrukSelected()
	if n ~= BOT.stage and n > 0 then
		BOT.stage = n
		print(string.format("OKT play stage %d %s t %.0f", n, MK.stages[n] and MK.stages[n].pace or "battle", t))
	end
	if Mission.Offer then
		BOT.offered = BOT.offered or t
		if t - BOT.offered >= BOT.take and Mission.KeyOn == "luaTrukTake" then BOT.offered = nil; BOTEnter(); BOT.next = t + 4; return end
	else BOT.offered = nil; BOTAim(t) end
	if not u then return end
	if n == 5 and not luaTrukIsPlane(u) and MKT.mode ~= "careless" then							-- the raft: near it, stop
		for _, e in ipairs(Mission.Rafts) do local p = GetPosition(u); if e.s == "wait" and math.sqrt((p.x - e.x) ^ 2 + (p.z - e.z) ^ 2) < 90 then NavigatorStop(u); return end end
	end
	if t < BOT.next then return end
	BOT.next = t + BOT.aim
	BOT.n = BOT.n + 1
	local a, name = nil, u.Name
	local wrong = BOT.wrong > 0 and math.mod(BOT.n, BOT.wrong) == 0
	if luaTrukIsPlane(u) then
		local foes = {}
		if n == 2 or luaTrukJobOf(name) == "fighter" then foes = luaTrukZeros()
		elseif luaTrukStrikeStage() and not luaTrukEmpty(u) then foes = luaTrukAimList((wrong or luaTrukJobOf(name) == "torpedo") and "ships" or Mission.Aim) end
		a = luaTrukNearest(u, foes)
		if a and BOT.plane == name and BOT.at and not BOT.at.Dead then a = BOT.at end					-- one target until it falls
		BOT.plane, BOT.at = name, a
		if a then PilotSetTarget(u, a) end
	elseif n == 1 and name == "Skate" then
		SetSubmarineDepthLevel(u, Mission.Hunted and MKT.mode ~= "careless" and 2 or 1)
		local m = GetPosition(MK_Unit("Lookout"))
		if not Mission.Looked and MKT.mode ~= "careless" then BOTGo(u, m.x, m.z)
		else
			a = BOTFoes(1)[1]
			if a then local p = GetPosition(a); local d = luaGetDistance(u, a); BOTGo(u, p.x - 100, p.z + math.min(1800, d)); if d < 1500 then SetFireTarget(u, a) end end		-- ahead of her, then torpedoes
		end
	elseif n == 4 and luaTrukHas(TRUK.hunters, name) then
		a = luaTrukNearest(u, BOTFoes(4))
		if a then SetFireTarget(u, a); NavigatorAttackMove(u, a, {})
		elseif Mission.CtKm > 0 and MKT.mode ~= "careless" then local p, r = GetPosition(u), math.rad(Mission.CtBrg); BOTGo(u, p.x + math.sin(r) * 4000, p.z + math.cos(r) * 4000) end
	elseif n == 5 and MKT.mode ~= "careless" then
		local best, bd, p = nil, 1e12, GetPosition(u)
		for _, e in ipairs(Mission.Rafts) do local d = (p.x - e.x) ^ 2 + (p.z - e.z) ^ 2; if e.s == "wait" and d < bd then best, bd = e, d end end
		if best then BOTGo(u, best.x, best.z) end
		a = BOTFoes(5)[1]; if a then SetFireTarget(u, a) end
	elseif n == 5 or n == 6 then
		a = luaTrukNearest(u, BOTFoes(n))
		if a then SetFireTarget(u, a) end
		local i = MK_Unit("Intrepid")
		if n == 6 and MKT.mode ~= "careless" and i and not i.Dead and luaGetDistance(u, i) > 900 then local p = GetPosition(i); BOTGo(u, p.x - 600, p.z) end
	end
	print(string.format("BOT %s t %.0f stage %d unit %s target %s %.0f", MKT.mode, t, n, name, tostring(a and a.Name), a and luaGetDistance(u, a) or 0))
end
BOT.inner = _G[MKT.think]
_G[MKT.think] = function(this, msg)
	if this.Started and not this.EndMission and MKR.started then
		local ok, e = pcall(BOTPlay, MK_Time())
		if not ok and not BOT.said then BOT.said = true; print("BOT ERROR " .. tostring(e)) end
		if MK_Time() >= BOT.count then
			BOT.count = MK_Time() + 30
			print(string.format("BOT count t %.0f stage %d %s", MK_Time(), MK_Stage(), luaTrukStatus()))
		end
	end
	return BOT.inner(this, msg)
end
