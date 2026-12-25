-- ==== SUBSPEED flight (test package only; IJN08: three Type B, a map of 99 x 100 km; USN21: two Gatos). The first boat of the player runs full ahead at every
-- depth level for SBS.hold seconds of mission clock, then at periscope depth with an order of SBS.slow m/s (stage 4: does the helm reckon with the speed at depth?); a line every 5 s with its speed and height. At 30 s GetBorderCross is asked from four places.
-- Stage 5: 1:00 at night, the boat on the surface 1,500 m, after half the time 700 m beside an enemy destroyer ([realism] night_size: the lines "detection:" of
-- guest64.log say how far an eye reaches). Judge: subspeed_judge.py ====
SBS = { t0 = nil, hold = 180, slow = 2.5, foes = { "Fletch1", "Fletch2", "Fletch3", "Isokaze", "Yukikaze", "Naganami" }, last = -99, level = -1, half = 40000 }
function SBSBorder()
	local h = SBS.half
	for _, q in ipairs({ { "middle", 0, 0, 0 }, { "south_edge_north", 0, -h, 0 }, { "south_edge_south", 0, -h, 180 }, { "north_edge_south", 0, h, 180 }, { "outside", 0, 3 * h, 0 } }) do
		local ok, r = pcall(GetBorderCross, { x = q[2], y = 0, z = q[3] }, q[4])
		if ok and type(r) == "table" then print(string.format("SBS border %s crosses %.0f %.0f %.0f", q[1], r.x, r.y, r.z)) else print("SBS border " .. q[1] .. " " .. tostring(r)) end
	end
end
function SBSBeside(metres)
	for _, n in ipairs(SBS.foes) do
		local f = FindEntity(n)
		if f and not f.Dead then
			local p = GetPosition(f)
			PutTo(SBS.boat, { x = p.x + metres, y = 0, z = p.z }); print(string.format("SBS night %.0f m beside %s", metres, n)); return
		end
	end
	print("SBS night no destroyer")
end
function SBSTick()
	local t = GameTime()
	if t < 30 then return end
	if not SBS.t0 then
		SBS.t0 = t; SBSBorder()
		for _, u in ipairs(Mission.JapSubs or Mission.Subs or {}) do if u and not u.Dead and not SBS.boat then SBS.boat = u end end
		if not SBS.boat then print("SBS no boat"); return end
		pcall(SetInvincible, SBS.boat, 0.5); if IsInFormation and IsInFormation(SBS.boat) then pcall(LeaveFormation, SBS.boat) end
		print(string.format("SBS boat %s class %s id %s MaxSpeed %s", tostring(SBS.boat.Name), tostring(SBS.boat.Class.Name), tostring(SBS.boat.Class.ID), tostring(SBS.boat.Class.MaxSpeed)))
	end
	local u, dt = SBS.boat, t - SBS.t0
	if not u or SBS.done then return end
	if u.Dead then SBS.done = true; print("SBS boat lost"); return end
	local level = math.floor(dt / SBS.hold)
	if level > 5 then SBS.done = true; print("SBS done"); return end
	if level == 5 then
		local near = dt - 5 * SBS.hold > SBS.hold / 2
		if not SBS.night then SBS.night = 1; SetDayTime(1); SetSubmarineDepthLevel(u, 0); SetShipSpeed(u, 3); SBSBeside(1500) end
		if near and SBS.night == 1 then SBS.night = 2; SBSBeside(700) end
	elseif level ~= SBS.level then
		SBS.level = level
		local p = GetPosition(u); local far = p.z > 0 and -30000 or 30000                                   -- a long straight way across the map
		pcall(SetSubmarineDepthLevel, u, level < 4 and level or 1); pcall(NavigatorMoveToPos, u, { x = p.x, y = 0, z = p.z + far }); pcall(SetShipSpeed, u, level < 4 and 100 or SBS.slow)
	end
	if dt - SBS.last >= 5 then
		SBS.last = dt
		print(string.format("SBS t %.0f ordered %d level %s y %.1f speed %.2f", dt, level, tostring(GetSubmarineDepthLevel(u)), GetPosition(u).y, GetEntitySpeed(u)))
	end
end
local SBS_think = lua_Think
function lua_Think(this, msg)
	local ok, e = pcall(SBSTick); if not ok and not SBS.said then SBS.said = true; print("SBS ERROR " .. tostring(e)) end
	return SBS_think(this, msg)
end
