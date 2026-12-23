-- ==== SPRAY flight (test package only, B20.8): IJN23 (ijn_23_def_fiji, WaveHeight 500, rough). At mission clock 30 s the player's own
-- destroyers (up to 4, nearest the selected unit; none: the selected unit and the nearest warships) are sent 8 km into the waves at full
-- speed (head sea: against the run of the waves, wind = WindDirection 0.4 x pi on x / z as ocean/sea_state.h), the first of them becomes
-- the player's unit (sprays start only within 3 km of it). Every 10 s one line per ship: speed, cos between its way and the run of the waves.
-- Judge: SPRAY.sh (the C++ summary "hydro: sea spray summary" and "hydro: sea spray N at" lines). ====
SPR = { t0 = nil, ships = {}, last = 0, prev = {} }
SPR_RUN = { x = math.cos(0.4 * math.pi), z = math.sin(0.4 * math.pi) }
SPR_WAR = { Destroyer = true, Cruiser = true, LightCruiser = true, HeavyCruiser = true, Battleship = true, Escort = true }
function SPRPick()
	local sel = GetSelectedUnit()
	if not sel or sel.Dead then return nil end
	local dd, war = {}, {}
	for _, x in pairs(recon[sel.Party].own) do
		for _, u in pairs(x) do
			if u and not u.Dead and u.Class and luaGetType(u) == "ship" then
				local d = luaGetDistance(u, sel)
				if u.Class.Type == "Destroyer" then dd[#dd + 1] = { u = u, d = d } elseif SPR_WAR[tostring(u.Class.Type)] then war[#war + 1] = { u = u, d = d } end
			end
		end
	end
	local byNear = function(a, b) return a.d < b.d end
	table.sort(dd, byNear); table.sort(war, byNear)
	local out = {}
	for _, e in ipairs(#dd > 0 and dd or war) do if #out < 4 then out[#out + 1] = e.u end end
	if #out == 0 then out[1] = sel end
	return out
end
function SPRTick()
	local t = GameTime()
	if t < 30 then return end
	if not SPR.t0 then
		SPR.t0 = t
		SPR.ships = SPRPick() or {}
		for i, u in ipairs(SPR.ships) do
			local p = GetPosition(u)
			if IsInFormation and IsInFormation(u) then pcall(LeaveFormation, u) end
			local ok1 = pcall(NavigatorMoveToPos, u, { x = p.x - SPR_RUN.x * 8000, y = 0, z = p.z - SPR_RUN.z * 8000 })
			local ok2 = pcall(SetShipSpeed, u, KTS(40))
			print(string.format("SPR ship %d %s (%s %s) at %.0f %.0f: move %s speed %s", i, tostring(u.Name), tostring(u.Class.Name), tostring(u.Class.Type), p.x, p.z, tostring(ok1), tostring(ok2)))
		end
		if SPR.ships[1] then pcall(SetSelectedUnit, SPR.ships[1]); pcall(luaCamOnTargetFree, SPR.ships[1], 60, 20, 15, false, "noupdate", 1); pcall(EnableInput, true) end
		print(string.format("SPR %d ships into the waves (run %.2f %.2f)", #SPR.ships, SPR_RUN.x, SPR_RUN.z))
		return
	end
	if t - SPR.last < 10 then return end
	local dt = t - SPR.last; SPR.last = t
	for i, u in ipairs(SPR.ships) do
		if u and not u.Dead then
			local p = GetPosition(u); local q = SPR.prev[i]
			if q then
				local vx, vz = (p.x - q.x) / dt, (p.z - q.z) / dt; local v = math.sqrt(vx * vx + vz * vz)
				local c = v > 0.1 and (vx * SPR_RUN.x + vz * SPR_RUN.z) / v or 0
				print(string.format("SPR t %.0f ship %d %s %.1f m/s (%.0f kn), cos to the run of the waves %.2f", t - SPR.t0, i, tostring(u.Name), v, v / 0.51444, c))
			end
			SPR.prev[i] = { x = p.x, z = p.z }
		end
	end
end
local SPR_think = lua_Think
function lua_Think(this, msg)
	local ok, e = pcall(SPRTick); if not ok and not SPR.said then SPR.said = true; print("SPR ERROR " .. tostring(e)) end
	return SPR_think(this, msg)
end
