-- fx_hook.lua (test runs only): goes behind scripts/global/timetable.lua (a file the package does not carry, so a data overlay may bring it). SetThink is
-- wrapped: when the mission names its think function all its functions exist, and the camera tail of that mission is installed.
VISTAIL = {}
VISTAIL["luaP02_think"] = function()
VIS = { think = 'luaP02_think', calm = true, poses = { { at = 14, target = 'Juneau', dist = 260, theta = 3, rho = 135 }, { at = 20, target = 'Juneau', dist = 170, theta = 1.5, rho = 131 }, { at = 26, target = 'Juneau', dist = 130, theta = 1, rho = 131 }, { at = 32, target = 'Juneau', dist = 130, theta = 1, rho = 136 }, { at = 38, target = 'Juneau', dist = 400, theta = 1.5, rho = 133 }, { at = 44, target = 'Juneau', dist = 200, theta = 0.8, rho = 128 }, { at = 50, target = 'Juneau', dist = 90, theta = 0.5, rho = 133 } } }
-- ==== fx_tail.lua (tools/visuals; test runs only; from cam_tail.lua): appended to a mission's own script with VIS = { think, poses, calm, nointro, hour } set in front.
-- As cam_tail.lua (script camera poses, lines "VIS start / VIS pose / VIS ERROR"), and: VIS.nointro = name of the intro function to drop (the screen just fades in:
-- no film bars, no sepia, the mission stays in its phase 0 = no fight); poses may be theta / rho / dist with fractions, p.rho2 = slow move to that rho.
-- "VIS sight K": where the pose looks from, so a judge can match the poses of two flights.
VIS.k = 0; VIS.poses = VIS.poses or {}
if VIS.nointro then _G[VIS.nointro] = function() print("VIS intro dropped"); pcall(Blackout, false, "", 0) end end
if VIS.hour then local set = SetDayTime; SetDayTime = function() return set(VIS.hour) end end
function VISTick()
	local t = GameTime()
	if not VIS.on then VIS.on = true; print(string.format("VIS start t %.1f poses %d", t, table.getn(VIS.poses))) end
	local p = VIS.poses[VIS.k + 1]
	if p and t >= p.at then
		VIS.k = VIS.k + 1
		local u = p.target and FindEntity(p.target) or GetSelectedUnit()
		if not u then print("VIS pose " .. VIS.k .. " NO TARGET " .. tostring(p.target)); return end
		local q = VIS.poses[VIS.k + 1]; local hold = (q and q.at or p.at + 60) - p.at
		local P = {}
		for i, m in ipairs({ 0, hold + 1 }) do P[#P + 1] = { ["postype"] = "cameraandtarget", ["target"] = u, ["distance"] = p.dist, ["theta"] = p.theta, ["rho"] = (i == 2 and p.rho2) or p.rho, ["moveTime"] = m } end
		local ok, e = pcall(luaIngameMovie, P, nil, false); pcall(BlackBars, false)
		local s = GetPosition(u)
		print(string.format("VIS pose %d t %.1f %s dist %.0f theta %.1f rho %.1f at %.0f %.0f %.0f: %s %s", VIS.k, t, tostring(u.Name), p.dist, p.theta, p.rho, s.x, s.y, s.z, tostring(ok), tostring(e)))
	end
end
VIS.inner = _G[VIS.think]
_G[VIS.think] = function(this, msg)
	local ok, e = pcall(VISTick); if not ok and not VIS.said then VIS.said = true; print("VIS ERROR " .. tostring(e)) end
	if VIS.calm and this.Started and VIS.done1 then return end
	if this.Started then VIS.done1 = true end
	return VIS.inner(this, msg)
end

end
VISTAIL["lua_Think"] = function()
VIS = { think = 'lua_Think', nointro = 'luaIntroMovie', poses = { { at = 8, target = 'Kongo', dist = 330, theta = 3, rho = 180 }, { at = 18, target = 'Kongo', dist = 330, theta = 2, rho = 45 }, { at = 60, target = 'Kongo', dist = 200, theta = 2, rho = 215 } } }
-- ==== fx_tail.lua (tools/visuals; test runs only; from cam_tail.lua): appended to a mission's own script with VIS = { think, poses, calm, nointro, hour } set in front.
-- As cam_tail.lua (script camera poses, lines "VIS start / VIS pose / VIS ERROR"), and: VIS.nointro = name of the intro function to drop (the screen just fades in:
-- no film bars, no sepia, the mission stays in its phase 0 = no fight); poses may be theta / rho / dist with fractions, p.rho2 = slow move to that rho.
-- "VIS sight K": where the pose looks from, so a judge can match the poses of two flights.
VIS.k = 0; VIS.poses = VIS.poses or {}
if VIS.nointro then _G[VIS.nointro] = function() print("VIS intro dropped"); pcall(Blackout, false, "", 0) end end
if VIS.hour then local set = SetDayTime; SetDayTime = function() return set(VIS.hour) end end
function VISTick()
	local t = GameTime()
	if not VIS.on then VIS.on = true; print(string.format("VIS start t %.1f poses %d", t, table.getn(VIS.poses))) end
	local p = VIS.poses[VIS.k + 1]
	if p and t >= p.at then
		VIS.k = VIS.k + 1
		local u = p.target and FindEntity(p.target) or GetSelectedUnit()
		if not u then print("VIS pose " .. VIS.k .. " NO TARGET " .. tostring(p.target)); return end
		local q = VIS.poses[VIS.k + 1]; local hold = (q and q.at or p.at + 60) - p.at
		local P = {}
		for i, m in ipairs({ 0, hold + 1 }) do P[#P + 1] = { ["postype"] = "cameraandtarget", ["target"] = u, ["distance"] = p.dist, ["theta"] = p.theta, ["rho"] = (i == 2 and p.rho2) or p.rho, ["moveTime"] = m } end
		local ok, e = pcall(luaIngameMovie, P, nil, false); pcall(BlackBars, false)
		local s = GetPosition(u)
		print(string.format("VIS pose %d t %.1f %s dist %.0f theta %.1f rho %.1f at %.0f %.0f %.0f: %s %s", VIS.k, t, tostring(u.Name), p.dist, p.theta, p.rho, s.x, s.y, s.z, tostring(ok), tostring(e)))
	end
end
VIS.inner = _G[VIS.think]
_G[VIS.think] = function(this, msg)
	local ok, e = pcall(VISTick); if not ok and not VIS.said then VIS.said = true; print("VIS ERROR " .. tostring(e)) end
	if VIS.calm and this.Started and VIS.done1 then return end
	if this.Started then VIS.done1 = true end
	return VIS.inner(this, msg)
end

end
print("VIS hook file read, SetThink " .. type(SetThink))
if not VISSet and SetThink then
	VISSet = SetThink
	SetThink = function(this, name, ...)
		local f = VISTAIL and VISTAIL[name]
		if f and not VISDone then VISDone = true; f(); print("VIS hook installed for " .. name) end
		return VISSet(this, name, ...)
	end
end
