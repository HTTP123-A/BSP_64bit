-- ==== flights of the kind "missiles" (two fights in one start of the game, M_MSL_...): 20 s after the mission's Think begins four ships with anti-ship
-- missiles stand 6 km from each other, two of each side, all led by the computer. Each world must see the PLAYER'S side fire: the automatic salvos (smartweapons.lua luaSmartShipList) run for his side only (flights of 25.12: BSM03 allied, JM05 axis). Fault (25.12, found by reading):
-- the salvo shares of the first mission stayed when the clock went back to 0, so ships with the same numbers held their missiles in the second one. ====
PLAYER_MSL = { at = nil, up = {}, seen = {}, side = {}, said = 0 }
PLAYER_MSL_SHIPS = { { "j1", 969, 2, -300 }, { "j2", 979, 2, 300 }, { "a1", 969, 1, -300 }, { "a2", 979, 1, 300 } }
if PrepareClass then for _, s in ipairs(PLAYER_MSL_SHIPS) do pcall(PrepareClass, s[2]) end end   -- while the script is read: later is too late, SpawnNew then fails
for _, name in ipairs({ "lua_Think", "luaJM5_think", "luaUSN04Think", "US08Think" }) do
	if not PLAYER_MSL_THINK and type(_G[name]) == "function" then PLAYER_MSL_THINK = name end
end
PLAYER_MSL_inner = _G[PLAYER_MSL_THINK]
function luaPlayerMslUp(u)
	if type(u) ~= "table" then local ok, f = pcall(FindEntity, u); u = ok and f or nil end
	if type(u) ~= "table" then return end
	PLAYER_MSL.up[u.ID] = u
	pcall(SetInvincible, u, 0.5)
	print("PLAYER_MSL ship " .. tostring(u.Name) .. " id " .. tostring(u.ID) .. " party " .. tostring(u.Party) .. " at " .. string.format("%.1f", GameTime()))
end
function PLAYER_MSL_step(now)
	local M = PLAYER_MSL
	if not M.at then
		M.at = now + 20; M.home = GetPosition(GetSelectedUnit() or thisTable[next(thisTable)])
		for _, party in ipairs({ PARTY_ALLIED, PARTY_JAPANESE }) do for _, list in pairs(recon[party].own) do for _, u in pairs(list) do
			if type(u) == "table" and not u.Dead then pcall(SetInvincible, u, 0.5) end end end end   -- the mission itself must not be lost by our fight
		return
	end
	if now >= M.at and M.said < table.getn(PLAYER_MSL_SHIPS) then
		M.said = M.said + 1; M.at = now + 1
		local s = PLAYER_MSL_SHIPS[M.said]; local ours = s[3] == 1; local x, z = M.home.x + s[4] * 2, M.home.z + (ours and -3000 or 3000)
		local ok, e = pcall(SpawnNew, { ["party"] = ours and PARTY_ALLIED or PARTY_JAPANESE,
			["groupMembers"] = { { ["Type"] = s[2], ["Name"] = "PM_" .. s[1], ["Crew"] = 2, ["Race"] = ours and USA or Japan } },
			["area"] = { ["refPos"] = { ["x"] = x, ["y"] = 0, ["z"] = z }, ["angleRange"] = { 0, DEG(360) }, ["lookAt"] = { ["x"] = x + 9000, ["y"] = 0, ["z"] = z } },
			["callback"] = "luaPlayerMslUp",
			["excludeRadiusOverride"] = { ["ownHorizontal"] = 10, ["enemyHorizontal"] = 10, ["ownVertical"] = 5, ["enemyVertical"] = 5, ["formationHorizontal"] = 10 } })
		if not ok then print("PLAYER_MSL ERROR spawn " .. tostring(e)) end
	end
	if now >= (M.say or 0) and M.said > 0 then M.say = now + 15; print("PLAYER_MSL count allied " .. tostring(M.side[PARTY_ALLIED] or 0) .. " axis " .. tostring(M.side[PARTY_JAPANESE] or 0) .. " in the air " .. table.getn(Ultra.GetMissilesInFlight()) .. " at " .. string.format("%.1f", now))
		for _, u in pairs(M.up) do if not u.Dead then
			local n = 0; for _, list in pairs(recon[u.Party].enemy) do for _, t in pairs(list) do if type(t) == "table" and string.find(tostring(t.Name), "PM_") then n = n + 1 end end end
			print("PLAYER_MSL " .. tostring(u.Name) .. " party " .. tostring(u.Party) .. " sees " .. n .. " of ours, hull " .. string.format("%.2f", GetHpPercentage(u))) end end
	end
	for _, e in ipairs(Ultra.GetMissilesInFlight()) do
		if not M.told then M.told = {} end
		if not M.told[e.ID] and (M.nt or 0) < 14 then M.told[e.ID] = true; M.nt = (M.nt or 0) + 1; print("PLAYER_MSL raw id " .. tostring(e.ID) .. " party " .. tostring(e.Party) .. " class " .. tostring(e.Class and e.Class.ID) .. " target " .. tostring(type(e.Target) == "table" and (e.Target.Name or e.Target.ID) or e.Target) .. " shot " .. tostring(type(e.Target) == "table" and e.Target.Shot) .. " type " .. tostring(type(e.Target) == "table" and e.Target.Type)) end
		if not M.seen[e.ID] and type(e.Target) == "table" and e.Target.Type and not string.find(tostring(e.Target.Type), "PLANE") and not e.Target.Shot then   -- at a ship: a SAM's target is a plane or a missile
			M.seen[e.ID] = true; M.n = (M.n or 0) + 1
			local party = e.Party
			if party then
				M.side[party] = (M.side[party] or 0) + 1
				if M.side[party] == 1 then print("PLAYER_MSL side " .. tostring(party == PARTY_ALLIED and "allied" or "axis") .. " fires at " .. string.format("%.1f", now) .. " class " .. tostring(e.Class.ID) .. " target " .. tostring(e.Target.Name)) end
			end
		end
	end
end
_G[PLAYER_MSL_THINK] = function(this, msg)
	local now = GameTime()
	if now ~= PLAYER_MSL.last then
		PLAYER_MSL.last = now
		local ok, err = pcall(PLAYER_MSL_step, now)
		if not ok and not PLAYER_MSL.bad then PLAYER_MSL.bad = true; print("PLAYER_MSL ERROR " .. tostring(err)) end
	end
	return PLAYER_MSL_inner(this, msg)
end
