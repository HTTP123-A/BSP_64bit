-- ==== CIWS flight (test package only): a close-in weapon works by itself while the player's aim goes round in circles (owner 25.12).
-- Appended to BSM03. At 15 s of mission clock a ship of class CIWS_CLASS is spawned beside the player's unit, made invincible and selected; the flight script
-- chooses the AA group and moves the mouse in circles all the time. 70 s: six torpedo bombers (162), 110 s: six dive bombers (158), 150 s: an enemy ship of the
-- same class 7 km away, whose AI fires its missiles. Lines "CIWS ..." in engine.log, one line per mount every 0.25 s ([aa] ciws_log). Judge: ciws_judge.py ====
CIWS_CLASS = 985
PrepareClass(CIWS_CLASS) PrepareClass(162) PrepareClass(158)
CIWST = { ship = nil, done = {}, last = 0 }
function luaCIWSTShip(unit)
	CIWST.ship = unit
	print("CIWS ship " .. tostring(unit and unit.ID) .. " " .. tostring(unit and unit.Name))
	if unit then pcall(SetInvincible, unit, 0.5) print("CIWS selected " .. tostring(pcall(SetSelectedUnit, unit))) end
end
function luaCIWSTPlanes(unit) if unit and CIWST.ship then pcall(PilotSetTarget, unit, CIWST.ship) print("CIWS planes on their way " .. tostring(unit.Name)) end end
function luaCIWSTEnemy(unit) print("CIWS enemy ship " .. tostring(unit and unit.ID)) if unit and CIWST.ship then pcall(NavigatorAttackMove, unit, CIWST.ship) end end
function CIWSTSpawn(name, members, party, dx, dz, y, callback)
	if CIWST.done[name] then return end
	CIWST.done[name] = true
	local okU, u = pcall(GetSelectedUnit)
	local p = GetPosition(CIWST.ship or (okU and u))
	local ok, e = pcall(SpawnNew, { ["party"] = party, ["groupMembers"] = members, ["callback"] = callback,
		["area"] = { ["refPos"] = { ["x"] = p.x + dx, ["y"] = y, ["z"] = p.z + dz }, ["angleRange"] = { 0, DEG(10) } } })
	print("CIWS spawn " .. name .. ": " .. tostring(ok) .. " " .. tostring(e))
end
function CIWSTTick()
	local t = GameTime()
	if t >= 15 then CIWSTSpawn("ship", { { ["Type"] = CIWS_CLASS, ["Name"] = "CIWS test", ["Crew"] = 1, ["Race"] = USA } }, PARTY_ALLIED, 500, 500, 0, "luaCIWSTShip") end
	if not CIWST.ship or CIWST.ship.Dead then return end
	local squad = function(class, name) return { { ["Type"] = class, ["Name"] = name, ["Crew"] = 1, ["Race"] = Japan, ["WingCount"] = 3, ["Equipment"] = 1 } } end
	if t >= 70 then CIWSTSpawn("torpedo1", squad(162, "CIWS B5N 1"), PARTY_JAPANESE, 5000, 0, 300, "luaCIWSTPlanes") CIWSTSpawn("torpedo2", squad(162, "CIWS B5N 2"), PARTY_JAPANESE, 0, -5000, 300, "luaCIWSTPlanes") end
	if t >= 110 then CIWSTSpawn("dive1", squad(158, "CIWS D3A 1"), PARTY_JAPANESE, -5000, 0, 1500, "luaCIWSTPlanes") CIWSTSpawn("dive2", squad(158, "CIWS D3A 2"), PARTY_JAPANESE, 0, 5000, 1500, "luaCIWSTPlanes") end
	if t >= 150 then CIWSTSpawn("enemy", { { ["Type"] = CIWS_CLASS, ["Name"] = "CIWS enemy", ["Crew"] = 1, ["Race"] = Japan } }, PARTY_JAPANESE, 5000, 5000, 0, "luaCIWSTEnemy") end
	if t - CIWST.last >= 5 then
		CIWST.last = t
		local okS, s = pcall(GetSelectedUnit)
		if okS and s ~= CIWST.ship then pcall(SetSelectedUnit, CIWST.ship) end
		print(string.format("CIWS t %.0f hp %.2f weapon %s", t, GetHpPercentage(CIWST.ship) or -1, tostring(select(2, pcall(GetPlayerActWeapon)))))
	end
end
CIWST_old_think = lua_Think
function lua_Think(this, msg)
	local ok, e = pcall(CIWSTTick)
	if not ok then print("CIWS ERROR " .. tostring(e)) end
	return CIWST_old_think(this, msg)
end
