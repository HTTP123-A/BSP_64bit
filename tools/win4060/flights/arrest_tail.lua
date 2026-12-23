-- ==== ARREST flight (test package only): JM07 Midway, the player's carriers. At mission clock 40 s up to 4 slots of one carrier are launched,
-- 70 s later every launched squadron is told to land on it (PilotLand); the camera sits behind the carrier's stern from then on, so the
-- traps are in the pictures. Every 10 s one line per squadron (distance to the carrier, height). The wires decide in the C++ (guest log lines
-- "arrest: ..."). Judge: ARREST.sh ====
ARR = { t0 = nil, cv = nil, sq = {}, landAt = nil, last = 0 }
function ARRCarrier()
	for _, n in pairs({ "Kaga", "Akagi", "Soryu", "Hiryu" }) do
		local u = Mission[n]
		if u and not u.Dead then return u, n end
	end
end
function ARRTick()
	local t = GameTime()
	if t < 40 then return end
	if not ARR.t0 then
		ARR.t0 = t
		local cv, name = ARRCarrier()
		ARR.cv = cv
		if not cv then print("ARR no carrier"); return end
		pcall(SetInvincible, cv, 0.5)
		for idx = 1, 6 do
			local st = GetAirBaseSlotStatus and GetAirBaseSlotStatus(cv, idx)
			local ok, sq = pcall(LaunchAirBaseSlot, cv, idx, true)
			print(string.format("ARR launch %s slot %d status %s: %s %s", tostring(name), idx, tostring(st), tostring(ok), tostring(sq and sq.Name)))
			if ok and sq and sq.Name then ARR.sq[#ARR.sq + 1] = sq end
			if #ARR.sq >= 4 then break end
		end
		ARR.landAt = t + 70
		return
	end
	if not ARR.cv or ARR.cv.Dead then return end
	if ARR.landAt and t >= ARR.landAt then
		ARR.landAt = nil
		for _, sq in pairs(ARR.sq) do
			if not sq.Dead then local ok, e = pcall(PilotLand, sq, ARR.cv); print("ARR land " .. tostring(sq.Name) .. " " .. tostring(ok) .. " " .. tostring(e)) end
		end
		pcall(SetSelectedUnit, ARR.cv)
		ARR.cam = 0
		pcall(EnableInput, true)
	end
	if t - ARR.last >= 10 then
		ARR.last = t
		if ARR.cam then   -- behind the stern, low, a little to each side in turn: the landing area, its wires, the planes coming in (distance, angle, pitch as LANDING)
			ARR.cam = ARR.cam + 1
			pcall(luaCamOnTargetFree, ARR.cv, 150, 180 + ((ARR.cam % 3) - 1) * 15, 10, false, "noupdate", 1); pcall(EnableInput, true)
		end
		for _, sq in pairs(ARR.sq) do
			if not sq.Dead then
				local p = GetPosition(sq)
				print(string.format("ARR t %.0f %s dist %.0f m y %.0f", t, tostring(sq.Name), luaGetDistance(sq, ARR.cv), p and p.y or -1))
			end
		end
	end
end
ARR_old_think = luaJM7_think
function luaJM7_think(this, msg)
	local ok, e = pcall(ARRTick)
	if not ok then print("ARR ERROR " .. tostring(e)) end
	return ARR_old_think(this, msg)
end
