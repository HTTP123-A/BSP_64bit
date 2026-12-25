-- ==== Normandy bot (test package only): appended to the compiled script behind mkt_head.lua and MKT.mode by MISSIONKIT.sh, in the place of mk_tail.lua.
-- MKT.mode = "careful" | "average" | "careless": a player made of orders. It uses only what a player can: it takes what is offered (Enter), aims the unit it sits in
-- (SetFireTarget, PilotSetTarget), flies to the marks, sends its ship nearer. Nothing is killed, helped or made invulnerable, so the end of the flight counts.
--   careful   takes every offer after 6 s, a new target every 8 s: the nearest one the stage asks for
--   average   takes an offer after 20 s, a new target every 30 s, and one in three is not what the stage asks for
--   careless  takes no offer, a new target every 60 s: whatever is nearest
-- Lines: "OKT holds <unit|none> party <n> player <n> t <s>" (the unit the mission gave the player: judge rule R14), "OKT play stage <n> <pace> t <s>" (shots.py),
--        "BOT <mode> t <s> stage <n> unit <name> target <name> <m>" at each order, "BOT count t <s> <n> units" every 30 s, "BOT ERROR ...". ====
BOT = ({ careful = { take = 6, aim = 8, wrong = 0 }, average = { take = 20, aim = 30, wrong = 3 }, careless = { aim = 60, wrong = 1 } })[MKT.mode]
BOT.n, BOT.next, BOT.count = 0, 5, 0
function BOTWanted(n, u)															-- what the stage asks for, best first
	local t = {}
	local function add(names) for _, x in ipairs(luaNormLiving(names)) do table.insert(t, x) end end
	if n == 1 then add(NORM.ends); add(NORM.guns)
	elseif n == 2 then
		add(NORM.hoc)
		if table.getn(t) == 0 then add(luaNormPosts()) end
	elseif n == 3 then add(NORM.ends); if table.getn(t) == 0 then add(NORM.mgs) end
	elseif n == 4 then add(luaNormPosts())
	elseif n == 5 then if Mission.Found then add(luaNormLaneGuns()) end
	elseif n == 6 then
		for i = 1, 3 do local c = Mission.Cols[i]; if c and not c.over then for _, m in ipairs(luaNormMembers(c)) do table.insert(t, m) end end end
		if table.getn(t) == 0 then add(NORM.counters) end
	elseif n == 8 then add(NORM.boats); if table.getn(t) == 0 then add(NORM.night) end end
	return t
end
function BOTAny(n)
	local t = {}
	for _, s in ipairs({ NORM.raiders, NORM.counters, NORM.night, NORM.boats, luaNormPosts(), NORM.hoc }) do for _, x in ipairs(luaNormLiving(s)) do table.insert(t, x) end end
	return t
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
	local n, u = MK_Stage(), luaNormSelected()
	if n ~= BOT.stage and n > 0 then
		BOT.stage = n
		print(string.format("OKT play stage %d %s t %.0f", n, MK.stages[n] and MK.stages[n].pace or "battle", t))
	end
	if Mission.Offer and BOT.take then
		BOT.offered = BOT.offered or t
		if t - BOT.offered >= BOT.take then BOT.offered = nil; BOTEnter(); BOT.next = t + 4; return end
	elseif Mission.KeyOn ~= "luaNormReady" then BOT.offered = nil end
	if n == 7 and Mission.KeyOn == "luaNormReady" and BOT.take then											-- the screen stands: Enter again
		BOT.offered = BOT.offered or t
		if t - BOT.offered >= BOT.take then BOT.offered = nil; BOTEnter() end
	end
	if not u or t < BOT.next then return end
	BOT.next = t + BOT.aim
	BOT.n = BOT.n + 1
	local plane = luaNormIsPlane(u)
	if n == 5 and plane and not Mission.Found then										-- the search: over the marks, one after the other
		for _, k in ipairs(NORM.lanes) do
			if not Mission.LaneDone[k] then PilotMoveTo(u, MK_Unit("Lane_" .. k)); print(string.format("BOT %s t %.0f stage 5 unit %s look at lane %s", MKT.mode, t, u.Name, k)); return end
		end
	end
	if n == 7 then
		if not plane and luaNormHas(NORM.destroyers, u.Name) and BOT.take then NavigatorMoveToPos(u, GetPosition(MK_Unit("ScreenEast"))) end
		return
	end
	local wrong = BOT.wrong > 0 and math.mod(BOT.n, BOT.wrong) == 0
	local a = luaNormNearest(u, wrong and BOTAny(n) or BOTWanted(n, u))
	if not a then return end
	if plane then PilotSetTarget(u, a) else SetFireTarget(u, a); if n == 8 then NavigatorAttackMove(u, a, {}) end end
	print(string.format("BOT %s t %.0f stage %d unit %s target %s %.0f", MKT.mode, t, n, u.Name, tostring(a.Name), luaGetDistance(u, a)))
end
BOT.inner = _G[MKT.think]
_G[MKT.think] = function(this, msg)
	if this.Started and not this.EndMission and MKR.started then
		local ok, e = pcall(BOTPlay, MK_Time())
		if not ok and not BOT.said then BOT.said = true; print("BOT ERROR " .. tostring(e)) end
		if MK_Time() >= BOT.count then
			BOT.count = MK_Time() + 30
			print(string.format("BOT count t %.0f stage %d %s", MK_Time(), MK_Stage(), luaNormStatus()))
		end
	end
	return BOT.inner(this, msg)
end
