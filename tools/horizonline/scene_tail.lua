-- ==== HLS scenes (test package only; ng2_horizonline 24.12): fixed views for the side-effect check of the depth fix. fly.sh sets HLS in front:
-- HLS = { think=, ship=, burning=, own={}, foe={}, poses={ {t0, "name", target, distance, theta, rho}, ... }, binoc=clock|nil, smokes={ {x,y,z}, ... } }
-- As look_scene.lua (only the mission's set-up runs, no fight, ship on its course, GiantSmoke + BigFire on one ship, script camera, no film layer).
-- Judge lines: "HLS start", "HLS camera true", "HLS binoc".
function HLSTick()
	local t = GameTime(); local b = FindEntity(HLS.burning)
	if not HLS.on then
		HLS.on = true
		for _, n in ipairs(HLS.own) do local s = FindEntity(n); if s then pcall(SetInvincible, s, true); pcall(UnitHoldFire, s) end end
		for _, n in ipairs(HLS.foe) do local s = FindEntity(n); if s then pcall(UnitHoldFire, s); pcall(NavigatorStop, s) end end
		pcall(RepairEnable, b, false)
		for i, p in ipairs(HLS.smokes) do
			local a = pcall(Effect, "GiantSmoke", { ["x"] = p[1], ["y"] = p[2], ["z"] = p[3] }, b)
			print("HLS start smoke " .. i .. " " .. tostring(a))
		end
		pcall(Effect, "BigFire", { ["x"] = 0, ["y"] = 8, ["z"] = -10 }, b)
	end
	if t >= 38 and not HLS.cam and HLS.poses[1] then
		HLS.cam = true
		local P = {}
		for _, p in ipairs(HLS.poses) do for _, m in ipairs({ 1, HLS.hold - 1 }) do
			P[#P + 1] = { ["postype"] = "cameraandtarget", ["target"] = FindEntity(p[1]), ["distance"] = p[2], ["theta"] = p[3], ["rho"] = p[4], ["moveTime"] = m }
		end end
		local ok, e = pcall(luaIngameMovie, P, nil, false)
		pcall(BlackBars, false)
		print("HLS camera " .. tostring(ok) .. " " .. tostring(e) .. " at " .. t)
	end
	if HLS.binoc and t >= 42 and (HLS.na or 0) < HLS.aim[2] then   -- pitch the ship camera up: the binoculars then look at the horizon and not at the deck
		if not HLS.na then pcall(SetSelectedUnit, FindEntity(HLS.ship)) end
		HLS.na = (HLS.na or 0) + 1; local ok, e = pcall(HackPressInput, IC_GENCAM_V, HLS.aim[1])
		if HLS.na == 1 or not ok then print("HLS aim " .. tostring(ok) .. " " .. tostring(e)) end
	end
	if HLS.binoc and t >= HLS.binoc then
		HLS.binoc = HLS.binoc + 20; HLS.nb = (HLS.nb or 0) + 1
		if HLS.nb <= 4 then local ok, e = pcall(HackPressInput, IC_ZOOM_PC_TRICK); print("HLS binoc press " .. HLS.nb .. " " .. tostring(ok) .. " " .. tostring(e) .. " at " .. t) end
	end
end
HLS.inner = _G[HLS.think]
_G[HLS.think] = function(this, msg)
	if not this.Started then return HLS.inner(this, msg) end
	local ok, e = pcall(HLSTick); if not ok and not HLS.said then HLS.said = true; print("HLS ERROR " .. tostring(e)) end
end
