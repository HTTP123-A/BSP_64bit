-- ==== CARRIERPROOF arrest + flaps flight (test package only): JM07 (prcpijn_midway.lua). 40 s: up to 4 slots of one player carrier launch (camera low beside its deck:
-- take-off flaps). 75 s: a dive bomber squadron of them (name with Val / D3A / Aichi, else the 2nd launched) gets the nearest Midway airfield / oil tank / HQ / cruiser as target (PilotSetTarget) and the camera follows it close (dive brakes); every 3 s a line: its height and distance to the target.
-- 170 s (or 40 s after its height first fell 600 m): every squadron is told to land on the carrier, the camera sits behind the stern (flaps + gear
-- down, the hook and the wires). The wires decide in the C++ ("arrest: ..."), the flaps log "plane_flaps: touchdown ...". Judge: fly_arr.sh ====
ARR = { t0 = nil, cv = nil, sq = {}, landAt = nil, last = 0, dv = nil, tgt = nil, top = nil, low = nil, mode = "none" }
function ARRCarrier()
	for _, n in pairs({ "Kaga-class 01", "Akagi-class 02", "Soryu-class 01", "Hiryu-class 01" }) do
		local u = FindEntity(n)
		if u and not u.Dead then return u, n end
	end
end
function ARRTarget(from)
	local best, bd = nil, 1e12
	for _, list in pairs({ Mission.Airfields or {}, Mission.OilTanks or {}, Mission.HQs or {}, Mission.Cruisers or {} }) do
		for _, u in pairs(list) do
			if u and not u.Dead then local ok, d = pcall(luaGetDistance, from, u); if ok and d and d < bd then best, bd = u, d end end
		end
	end
	return best
end
function ARRCam(u, d, a, p) pcall(luaCamOnTargetFree, u, p, a, d, false, "noupdate", 1); pcall(EnableInput, true) end
-- 24.12 (carrier4): close views of the wire area, offsets in the carrier's own axes. Kaga's flight deck is at y = about 8 (flight CP_ARR_C5: a camera at y 7 was under
-- the deck, one at y 9 just over it). z on a 260 m deck: ramp -130, wires -107..-70, barrier -49. View 0 = from astern and higher, ramp to barrier in one picture.
function ARRPos(kind, x, y, z)
	return { ["postype"] = kind, ["position"] = { ["parent"] = ARR.cv, ["pos"] = { ["x"] = x, ["y"] = y, ["z"] = z } }, ["starttime"] = 0, ["blendtime"] = 0, ["transformtype"] = "keepall", ["smoothtime"] = 0 }
end
function ARRWires(n)
	local k = n % 4
	local v = ({ [0] = { 0, 30, -150, 0, 6, -84 }, [1] = { 0, 13, -128, 0, 6, -92 }, [2] = { 10, 16, -116, -2, 6, -90 }, [3] = { -16, 12, -104, 3, 7, -88 } })[k]
	local ok, e = pcall(function()
		EnableInput(false)
		MovCamNew_AddPosition(ARRPos("camera", v[1], v[2], v[3]))
		MovCamNew_AddPosition(ARRPos("target", v[4], v[5], v[6]))
	end)
	pcall(EnableInput, true)
	print(string.format("ARR cam t %.0f wires view %d %s %s", GameTime(), k, tostring(ok), tostring(e)))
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
		ARR.mode = "deck"; ARR.cam = 0
		return
	end
	if not ARR.cv or ARR.cv.Dead then return end
	if not ARR.dv and t >= ARR.t0 + 35 then
		for _, sq in pairs(ARR.sq) do
			local n = tostring(sq.Name)
			if not sq.Dead and (n:find("Val") or n:find("D3A") or n:find("Aichi") or n:find("val")) then ARR.dv = sq; break end
		end
		if not ARR.dv and ARR.sq[2] and not ARR.sq[2].Dead then ARR.dv = ARR.sq[2] end
		if not ARR.dv then ARR.dv = false; ARR.landAt = t; return end
		ARR.tgt = ARRTarget(ARR.dv)
		local ok, e = pcall(PilotSetTarget, ARR.dv, ARR.tgt)
		print(string.format("ARR dive %s -> %s %s %s", tostring(ARR.dv.Name), tostring(ARR.tgt and ARR.tgt.Name), tostring(ok), tostring(e)))
		ARR.mode = "dive"; ARR.landAt = t + 95
	end
	if ARR.landAt and t >= ARR.landAt then
		ARR.landAt = nil
		for _, sq in pairs(ARR.sq) do
			if not sq.Dead then local ok, e = pcall(PilotLand, sq, ARR.cv); print("ARR land " .. tostring(sq.Name) .. " " .. tostring(ok) .. " " .. tostring(e)) end
		end
		pcall(SetSelectedUnit, ARR.cv)
		ARR.mode = "stern"; ARR.cam = 0
	end
	local every = ARR.mode == "stern" and 10 or 3
	if t - ARR.last >= every then
		ARR.last = t
		ARR.cam = (ARR.cam or 0) + 1
		if ARR.mode == "deck" then ARRCam(ARR.cv, 110 + (ARR.cam % 2) * 40, ({ 60, 120, 300 })[(ARR.cam % 3) + 1], 25)
		elseif ARR.mode == "dive" then
			local att, ad = nil, 8000                                   -- a US strike near the Kido Butai (SBDs dive) wins the camera over our far Val
			for _, a in pairs(Mission.Attackers or {}) do
				if a and not a.Dead then local ok, d = pcall(luaGetDistance, a, ARR.cv); if ok and d and d < ad then att, ad = a, d end end
			end
			local u = att or (ARR.dv and not ARR.dv.Dead and ARR.dv) or nil
			if u then ARRCam(u, 60 + (ARR.cam % 2) * 25, ({ 90, 270, 150 })[(ARR.cam % 3) + 1], 6) end
			if att then print(string.format("ARR cam US %s %.0f m from the carrier", tostring(att.Name), ad)) end
		elseif ARR.mode == "stern" then ARRWires(ARR.cam) end
		if ARR.mode == "dive" and ARR.dv and not ARR.dv.Dead then
			local p = GetPosition(ARR.dv); local y = p and p.y or -1
			ARR.top = math.max(ARR.top or y, y); ARR.low = math.min(ARR.low or y, y)
			print(string.format("ARR dive t %.0f %s y %.0f top %.0f dist %.0f m", t, tostring(ARR.dv.Name), y, ARR.top, ARR.tgt and not ARR.tgt.Dead and luaGetDistance(ARR.dv, ARR.tgt) or -1))
			if ARR.top - y > 600 and ARR.landAt and ARR.landAt > t + 40 then ARR.landAt = t + 40 end
		end
		if ARR.mode == "stern" then
			for _, sq in pairs(ARR.sq) do
				if not sq.Dead then
					local p = GetPosition(sq)
					print(string.format("ARR t %.0f %s dist %.0f m y %.0f", t, tostring(sq.Name), luaGetDistance(sq, ARR.cv), p and p.y or -1))
				end
			end
		end
	end
end
ARR_old_think = lua_Think
function lua_Think(this, msg)
	local ok, e = pcall(ARRTick)
	if not ok then print("ARR ERROR " .. tostring(e)) end
	return ARR_old_think(this, msg)
end
