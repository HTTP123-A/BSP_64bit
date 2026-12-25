-- ==== cam_tail.lua (tools/visuals; test runs only): appended to a mission's own script with VIS = { think, hour, poses, calm, hold } set in front.
-- VIS.think = name of the mission's think function; VIS.hour = clock of the day for SetDayTime (nil: the mission's own); VIS.calm = true: only the mission's first
-- think runs (set-up), no fight. VIS.poses = { { at = mission clock, target = entity name or nil (player's unit), dist, theta (elevation deg), rho (deg) }, .. }:
-- a script camera (luaIngameMovie, as the look scene) holds each pose until the next. Lines "VIS start / VIS pose / VIS ERROR" in engine.log. ====
VIS.k = 0; VIS.poses = VIS.poses or {}
if VIS.hour then local set = SetDayTime; SetDayTime = function() return set(VIS.hour) end; pcall(set, VIS.hour) end
function VISTick()
	local t = GameTime()
	if not VIS.on then VIS.on = true; if VIS.hour then pcall(SetDayTime, VIS.hour) end; print(string.format("VIS start t %.1f hour %s poses %d", t, tostring(VIS.hour), table.getn(VIS.poses))) end
	local p = VIS.poses[VIS.k + 1]
	if p and t >= p.at then
		VIS.k = VIS.k + 1
		local u = p.target and FindEntity(p.target) or GetSelectedUnit()
		if not u then print("VIS pose " .. VIS.k .. " NO TARGET " .. tostring(p.target)); return end
		local q = VIS.poses[VIS.k + 1]; local hold = (q and q.at or p.at + 60) - p.at
		local P = {}
		for _, m in ipairs({ 0, hold }) do P[#P + 1] = { ["postype"] = "cameraandtarget", ["target"] = u, ["distance"] = p.dist, ["theta"] = p.theta, ["rho"] = p.rho, ["moveTime"] = m } end
		local ok, e = pcall(luaIngameMovie, P, nil, false); pcall(BlackBars, false)
		local s = GetPosition(u)
		print(string.format("VIS pose %d t %.1f %s dist %d theta %d rho %d at %.0f %.0f %.0f: %s %s", VIS.k, t, tostring(u.Name), p.dist, p.theta, p.rho, s.x, s.y, s.z, tostring(ok), tostring(e)))
	end
end
VIS.inner = _G[VIS.think]
_G[VIS.think] = function(this, msg)
	local ok, e = pcall(VISTick); if not ok and not VIS.said then VIS.said = true; print("VIS ERROR " .. tostring(e)) end
	if VIS.calm and this.Started and VIS.done1 then return end
	if this.Started then VIS.done1 = true end
	return VIS.inner(this, msg)
end
