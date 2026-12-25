-- ==== GUNDOTS flight (test package only): the sight icons of the gun group of a submarine with SUBDOORS tube doors (owner photo 23.12 iboat_6dots).
-- Appended to IJN13 (Yorktown: the scene's own I-111 is selected) or BSM01 (Pearl Harbor: one is spawned). At mission clock 15 s a Type B I-boat (VehicleClass 93, the I-111 of the owner's photo: one 14 cm gun on a
-- MainPlatform, six bow tube doors on platforms 30..35) is spawned 400 m from the player's first unit, made invincible, surfaced and selected;
-- GUNDOTS.sh then presses 2 (the gun group). Lines "GUNDOTS ..." in engine.log; pictures every 5 s of mission clock. Judge: GUNDOTS.sh ====
PrepareClass(93)   -- the Type B before it is spawned (an unprepared class: SpawnNew fails "attempt to index a nil value")
GUNDOTS = { spawned = false, sub = nil, last = 0 }
function luaGUNDOTSSpawned(unit)
	GUNDOTS.sub = unit
	print("GUNDOTS spawned " .. tostring(unit and unit.Name) .. " class " .. tostring(unit and unit.Class and unit.Class.ID))
	if unit then
		pcall(SetInvincible, unit, 0.5)
		pcall(SetSubmarineDepthLevel, unit, 0)
		local ok, e = pcall(SetSelectedUnit, unit)
		print("GUNDOTS selected " .. tostring(ok) .. " " .. tostring(e))
	end
end
function GUNDOTSTick()
	local t = GameTime()
	if t < 15 then return end
	if not GUNDOTS.spawned then
		GUNDOTS.spawned = true
		local okI, i111 = pcall(FindEntity, "I-111")      -- IJN13 Yorktown: the owner's own boat (scene entity, TypeB_Jake = VehicleClass 93)
		if okI and i111 then print("GUNDOTS scene boat I-111"); luaGUNDOTSSpawned(i111); return end
		local okU, u = pcall(GetSelectedUnit)
		local p = okU and u and GetPosition(u) or { x = 0, y = 0, z = 0 }
		local ok, e = pcall(SpawnNew, {
			["party"] = PARTY_ALLIED,
			["groupMembers"] = { { ["Type"] = 93, ["Name"] = "GUNDOTS I-111", ["Crew"] = 1, ["Race"] = USA } },
			["area"] = { ["refPos"] = { ["x"] = p.x + 400, ["y"] = 0, ["z"] = p.z + 400 }, ["angleRange"] = { 0, DEG(10) } },
			["callback"] = "luaGUNDOTSSpawned",
		})
		print("GUNDOTS spawn Type B at " .. string.format("%.0f %.0f", p.x, p.z) .. ": " .. tostring(ok) .. " " .. tostring(e))
		return
	end
	if not GUNDOTS.sub and t - GUNDOTS.last >= 5 then   -- the spawn callback did not come (B20.11 Lenovo 23.12): look the boat up by name
		GUNDOTS.last = t
		local okE, u = pcall(FindEntity, "GUNDOTS I-111")
		print("GUNDOTS t " .. string.format("%.0f", t) .. " lookup " .. tostring(okE) .. " " .. tostring(u and u.Name))
		if okE and u then luaGUNDOTSSpawned(u) end
		return
	end
	if GUNDOTS.sub and t - GUNDOTS.last >= 5 then
		GUNDOTS.last = t
		pcall(SetSubmarineDepthLevel, GUNDOTS.sub, 0)
		local okS, s = pcall(GetSelectedUnit)
		local okW, w = pcall(GetPlayerActWeapon)
		local okF, f = pcall(GetSubmarineOnSurface, GUNDOTS.sub)
		if okS and s ~= GUNDOTS.sub and not GUNDOTS.sub.Dead then pcall(SetSelectedUnit, GUNDOTS.sub) end
		print(string.format("GUNDOTS t %.0f dead %s selected %s surface %s weapon %s", t, tostring(GUNDOTS.sub.Dead), tostring(okS and s and s.Name),
			tostring(okF and f), tostring(okW and w)))
	end
end
GUNDOTS_old_think = lua_Think
function lua_Think(this, msg)
	local ok, e = pcall(GUNDOTSTick)
	if not ok then print("GUNDOTS ERROR " .. tostring(e)) end
	return GUNDOTS_old_think(this, msg)
end
