-- ==== PWPOLISH flight (test package only): JM05 Port Moresby, the new parts of the post-war models (data layer postwar_units, branch pw_polish).
-- MiG-17F (or the class in PWP_PLANE, a line the flight script writes before this file: 1950 F9F-5, 1951 MiG-15bis, 1952 F-86F, 1954 Sea Fury): at mission clock 40 s the Secondary Airfield goes to the player's side, gets MiG-17Fs (class 1953) and launches slot 1; the camera stays
-- on the plane (gear down on the runway, gear up in the climb); 70 s later PilotLand on the same field (gear down again).
-- Ship: at 45 s a Petya (class 1956) and a Black Swan (1955) are spawned at sea 600 m off the player's transport; at 130 s the camera goes to the
-- Petya, at 145 s AddDamage, at 160 s ExplodeToParts (the bridge must give way to its wreck, debris thrown), at 185 s Kill.
-- Lines "PWP ..."; judge: PWPOLISH.sh ====
PWP = { done = {}, last = 0 }
function PWPOnce(key, t, at, f)
	if PWP.done[key] or t < at then return end
	PWP.done[key] = true
	local ok, e = pcall(f)
	print(string.format("PWP %s t %.0f %s %s", key, t, tostring(ok), tostring(e)))
	if not ok then print("PWP ERROR " .. key .. " " .. tostring(e)) end
end
function PWPCam(u, theta, rho, dist)
	pcall(luaCamOnTargetFree, u, theta, rho, dist, false, "noupdate", 1); pcall(EnableInput, true)
end
function PWPSpawned(...)
	for _, u in ipairs(arg) do
		local id = u.Class and u.Class.ID
		if id == 1956 then PWP.petya = u elseif id == 1955 then PWP.swan = u end
		pcall(UnitHoldFire, u); pcall(NavigatorStop, u)
		print("PWP spawned " .. tostring(u.Name) .. " class " .. tostring(id))
	end
end
function PWPTick()
	local t = GameTime()
	local af = Mission.Airfields and Mission.Airfields[2]
	local say = t - PWP.last >= 5
	if say then PWP.last = t end
	PWPOnce("field", t, 40, function()
		SetParty(af, PARTY_JAPANESE); pcall(SetInvincible, af, 0.5)
		AddAirBaseStock(af, PWP_PLANE or 1953, 6)
		SetAirBaseSlot(af, 1, PWP_PLANE or 1953, 2, 0)
		PWP.sq = LaunchAirBaseSlot(af, 1, true)
		return PWP.sq and PWP.sq.Name
	end)
	PWPOnce("ships", t, 45, function()
		local ref
		for _, u in pairs(Mission.PlayerUnits or {}) do if not u.Dead and u.Class and u.Class.Type == "Cargo" then ref = u end end
		local p = GetPosition(ref)
		SpawnNew({ ["party"] = PARTY_JAPANESE,
			["groupMembers"] = { { ["Type"] = 1956, ["Name"] = "PWP Petya", ["Crew"] = 1, ["Race"] = JAPANESE }, { ["Type"] = 1955, ["Name"] = "PWP Black Swan", ["Crew"] = 1, ["Race"] = JAPANESE } },
			["area"] = { ["refPos"] = { ["x"] = p.x + 600, ["y"] = 0, ["z"] = p.z + 600 }, ["angleRange"] = { 0, 1 } },
			["excludeRadiusOverride"] = { ["ownHorizontal"] = 150, ["enemyHorizontal"] = 150, ["ownVertical"] = 75, ["enemyVertical"] = 75, ["formationHorizontal"] = 200 },
			["callback"] = "PWPSpawned", ["id"] = 1956 })
	end)
	local sq = PWP.sq
	if sq and not sq.Dead then
		if t < 110 then PWPOnce("cam_takeoff", t, 41, function() PWPCam(sq, 8, 90, 25) end) end
		PWPOnce("land", t, 110, function() PilotLand(sq, af) end)
		PWPOnce("cam_land", t, 200, function() PWPCam(sq, 5, 90, 25) end)
		if say then local p = GetPosition(sq); print(string.format("PWP plane t %.0f y %.1f field %.0f m", t, p.y, luaGetDistance(sq, af))) end
	end
	local s = PWP.petya
	if s then
		PWPOnce("cam_ship", t, 130, function() PWPCam(s, 12, 250, 90) end)
		PWPOnce("damage", t, 145, function() AddDamage(s, 600) end)
		PWPOnce("parts", t, 160, function() ExplodeToParts(s) end)
		PWPOnce("kill", t, 185, function() if not s.Dead then Kill(s) end end)
		if say and t < 220 then
			local ok, hp = pcall(GetHpPercentage, s)
			print(string.format("PWP ship t %.0f hp %s dead %s", t, tostring(ok and hp), tostring(s.Dead == true)))
		end
	end
end
local PWP_think = luaJM5_think
function luaJM5_think(this, msg)
	local ok, e = pcall(PWPTick); if not ok and not PWP.said then PWP.said = true; print("PWP ERROR " .. tostring(e)) end
	return PWP_think(this, msg)
end
