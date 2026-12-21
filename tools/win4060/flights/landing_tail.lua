-- ==== LANDING flight (test package only): JM05 Port Moresby. The player's transport is put 150 m off capture point MainNavpoint 01,
-- StartLanding2 sends its landing craft (Daihatsu) to the beach; the camera follows the craft; every 10 s one line with the craft
-- (name, class, distance to the point, height), the point's party and the transport. Judge: LANDING_FLIGHT.sh ====
LND_WAR = { Destroyer = true, Cruiser = true, Battleship = true, Carrier = true, Submarine = true, LightCruiser = true, HeavyCruiser = true, Escort = true }
LND = { t0 = nil, cargo = nil, err = nil, last = 0, cam = 0, seen = {} }
function LNDCraft()
	local out = {}
	for _, party in pairs({ PARTY_JAPANESE, PARTY_ALLIED }) do
		for _, x in pairs(recon[party].own) do
			for _, u in pairs(x) do
				if u and not u.Dead and u.Class and u ~= LND.cargo and luaGetType(u) == "ship" and not LND_WAR[tostring(u.Class.Type)] and LND.pt and luaGetDistance(u, LND.pt) < 1500 then out[#out + 1] = u end
			end
		end
	end
	return out
end
function LNDTick()
	local t = GameTime()
	if t < 40 then return end
	if not LND.t0 then
		LND.t0 = t
		for _, u in pairs(Mission.PlayerUnits or {}) do if not u.Dead and u.Class and u.Class.Type == "Cargo" then LND.cargo = u end end
		LND.pt = Mission.MainCapPoints and Mission.MainCapPoints[1]
		if not LND.cargo or not LND.pt then print("LND no cargo or no point " .. tostring(LND.cargo) .. " " .. tostring(LND.pt)); return end
		local p = GetPosition(LND.pt)
		pcall(SetInvincible, LND.cargo, 0.5)
		local ok, e = pcall(PutTo, LND.cargo, { x = p.x + 40, y = 0, z = p.z })
		if IsInFormation and IsInFormation(LND.cargo) then pcall(LeaveFormation, LND.cargo) end
		pcall(NavigatorMoveToRange, LND.cargo, LND.pt)   -- PutTo did not move this ship in the first flights (distance stayed 9.4 km): it also sails there, as the mission's own helper cargo does
		print(string.format("LND put %s (%s) at point %s %.0f %.0f %.0f: %s %s", tostring(LND.cargo.Name), tostring(LND.cargo.Class.Name), tostring(LND.pt.Name), p.x, p.y, p.z, tostring(ok), tostring(e)))
		return
	end
	local dt = t - LND.t0
	if not LND.started and dt >= 5 and dt - (LND.try or -99) >= 5 and luaGetDistance(LND.cargo, LND.pt) < 220 then   -- the mission's own call needs the ship stopped within 200 m; codes: 0 big ship lands, 1-5 craft launched, -1..-4 see jm05.lua, others unknown: try again every 5 s
		LND.try = dt
		pcall(NavigatorStop, LND.cargo); local ok, e = pcall(StartLanding2, LND.cargo)
		print("LND StartLanding2 " .. tostring(ok) .. " " .. tostring(e) .. " t " .. string.format("%.1f", t) .. " dist " .. string.format("%.0f", luaGetDistance(LND.cargo, LND.pt)))
		if ok and type(e) == "number" and e >= 0 then LND.started = true; print("LND started " .. e) end
		if not LND.camset then LND.camset = true; pcall(SetSelectedUnit, LND.cargo); pcall(luaCamOnTargetFree, LND.cargo, 20, 200, 120, false, "noupdate", 1); pcall(EnableInput, true) end
	end
	if dt - LND.last >= 10 then
		if not LND.started then print(string.format("LND sailing dist %.0f t %.0f", luaGetDistance(LND.cargo, LND.pt), dt)) end
		LND.last = dt
		local s, n, near = "", 0, nil
		for _, u in ipairs(LNDCraft()) do
			local d = luaGetDistance(u, LND.pt); local p = GetPosition(u); n = n + 1
			if n <= 8 then s = s .. string.format(" [%s|%s|%s %.0f m y %.1f]", tostring(u.Name), tostring(u.Class.Name), tostring(u.Class.Type), d, p.y) end
			if not near or d < near.d then near = { u = u, d = d } end
		end
		print(string.format("LND t %.0f craft %d point party %s cargo %s%s", dt, n, tostring(LND.pt.Party), tostring(LND.cargo and not LND.cargo.Dead), s))
		if near and dt >= 15 then   -- camera on the craft nearest the point: low and close, to see the bow on the sand, the ramp and the men
			LND.cam = LND.cam + 1
			pcall(luaCamOnTargetFree, near.u, 12, (LND.cam % 4) * 90, 45, false, "noupdate", 1); pcall(EnableInput, true)
		end
	end
end
local LND_think = luaJM5_think
function luaJM5_think(this, msg)
	local ok, e = pcall(LNDTick); if not ok and not LND.said then LND.said = true; print("LND ERROR " .. tostring(e)) end
	return LND_think(this, msg)
end
