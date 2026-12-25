-- ==== pwunits camera tour (test flight only: PWPOLISH_LX.sh pw02): points the camera at the own Black Swan and at the G-5 boats
-- at fixed mission-clock times so the 20 s shots show the new models. Prints "PWCAM <key> <unit> t <s>". ====
PWC = { done = {} }
PWC.inner = _G[NMA.think]
function PWCam(names, theta, rho, dist, sel, key)
	if PWC.done[key] then return end
	for _, n in ipairs(names) do
		local u = FindEntity(n)
		if u and not u.Dead then
			PWC.done[key] = true
			if sel then pcall(SetSelectedUnit, u) end
			pcall(luaCamOnTargetFree, u, theta, rho, dist, false, "noupdate", 1); pcall(EnableInput, true)
			print(string.format("PWCAM %s %s t %.0f", key, n, GameTime()))
			return
		end
	end
end
_G[NMA.think] = function(this, msg)
	local ok, e = pcall(function()
		local t = GameTime()
		if t >= 22 then PWCam({"BlackSwan"}, 60, 14, 140, true, "bs1") end
		if t >= 62 then PWCam({"G5_1", "G5_2", "G5_3", "G5_4"}, 45, 12, 45, false, "g5a") end
		if t >= 102 then PWCam({"BlackSwan"}, 210, 10, 110, true, "bs2") end
		if t >= 142 then PWCam({"G5_3", "G5_4", "G5_2", "G5_1", "Gunboat_1"}, 130, 8, 35, false, "g5b") end
		if t >= 182 then PWCam({"Gunboat_2", "Gunboat_1"}, 90, 10, 40, false, "gb") end
		if t >= 222 then PWCam({"Juneau"}, 0, 20, 300, true, "back") end
	end)
	if not ok and not PWC.said then PWC.said = true; print("PWCAM ERROR " .. tostring(e)) end
	return PWC.inner(this, msg)
end
