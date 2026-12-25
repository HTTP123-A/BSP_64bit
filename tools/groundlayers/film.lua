-- ==== film.lua (tools/groundlayers; test runs only): appended to a mission's own script with RW = { think, target, t0, secs, path } set in front.
-- A film camera moves slowly round RW.target (name of an entity): RW.path = { { d1, theta1, rho1, d2, theta2, rho2 }, .. }, RW.secs seconds each, the first at RW.t0.
-- Only the mission's set-up runs, no fight (RW.live = true: it goes on). Lines "RW start / RW pose / RW ERROR" in guest64.log. ====
RW.k = 0
function RWTick()
	local t = GameTime(); if t < RW.t0 + RW.k * RW.secs then return end
	RW.k = RW.k + 1; local p = RW.path[RW.k]; if not p then return end
	RW.unit = RW.unit or FindEntity(RW.target); local u = RW.unit; if not u then print("RW NO TARGET " .. tostring(RW.target)) return end
	if RW.k == 1 then local s = GetPosition(u); print(string.format("RW start t %.2f target %s at %.1f %.1f %.1f", t, tostring(u.Name), s.x, s.y, s.z)); pcall(DisplayScores, 0) end
	local function m(d, th, rh, s) return { ["postype"] = "cameraandtarget", ["target"] = u, ["distance"] = d, ["theta"] = th, ["rho"] = rh, ["moveTime"] = s } end
	local ok, e = pcall(luaIngameMovie, { m(p[1], p[2], p[3], 0), m(p[4], p[5], p[6], RW.secs * 1.5) }, nil, false); pcall(BlackBars, false)
	print(string.format("RW pose %d t %.2f dist %.0f theta %.1f rho %.0f: %s %s", RW.k, t, p[1], p[2], p[3], tostring(ok), tostring(e)))
end
RW.inner = _G[RW.think]
_G[RW.think] = function(this, msg)
	local ok, e = pcall(RWTick); if not ok and not RW.said then RW.said = true; print("RW ERROR " .. tostring(e)) end
	if this.Started and RW.done1 and not RW.live then return end
	if this.Started then RW.done1 = true end
	return RW.inner(this, msg)
end
