-- ==== feat_tail.lua (tools/visuals; test runs only; own tail of the reef / wake / island flights, from cam_tail.lua): appended to a mission's own script with
-- FT = { think, hour, poses, acts } set in front. FT.poses = { { at = mission clock, cam = {x,y,z}, tgt = {x,y,z}, on = entity name or nil }, .. }: a still camera
-- (luaIngameMovie, camera + target); on = nil: world places; on = a unit: both places relative to it (they move with it). hold s after the last pose: 60.
-- FT.skip = true: no opening film and no objective text (luaIntroMovie -> luaIn at once), so the poses can start at clock 6.
-- FT.acts = { { at, name, function }, .. }: run once each. Lines "FT start / FT pose / FT act / FT ERROR" in engine.log. ====
FT.k = 0; FT.a = 0; FT.poses = FT.poses or {}; FT.acts = FT.acts or {}
if FT.hour then local set = SetDayTime; SetDayTime = function() return set(FT.hour) end; pcall(set, FT.hour) end
if FT.skip then luaAddFirstObjs = function() end; luaStartDialog = function() end; luaIntroMovie = function() luaIn() end end
function FTShip(name, x, z, sx, sz)   -- a hidden ship of the scene brought to x, z, steaming toward sx, sz
	local u = FindEntity(name) or GenerateObject(name)
	PutTo(u, { ["x"] = x, ["y"] = 0, ["z"] = z }); NavigatorMoveToRange(u, { ["x"] = sx, ["y"] = 0, ["z"] = sz })
	return u
end
function FTTick()
	local t = GameTime()
	if not FT.on then FT.on = true; if FT.hour then pcall(SetDayTime, FT.hour) end; print(string.format("FT start t %.1f hour %s poses %d", t, tostring(FT.hour), table.getn(FT.poses))) end
	local c = FT.acts[FT.a + 1]
	if c and t >= c[1] then FT.a = FT.a + 1; local ok, e = pcall(c[3]); print(string.format("FT act %d t %.1f %s: %s %s", FT.a, t, c[2], tostring(ok), tostring(e))) end
	local p = FT.poses[FT.k + 1]
	if p and t >= p.at then
		FT.k = FT.k + 1
		local u = p.on and FindEntity(p.on)
		if p.on and not u then print("FT pose " .. FT.k .. " NO TARGET " .. tostring(p.on)); return end
		local q = FT.poses[FT.k + 1]; local hold = (q and q.at or p.at + 60) - p.at + 2
		local function key(kind, v, m) return { ["postype"] = kind, ["position"] = { ["pos"] = { ["x"] = v[1], ["y"] = v[2], ["z"] = v[3] }, ["parent"] = u }, ["moveTime"] = m, ["transformtype"] = "keepall" } end
		local ok, e = pcall(luaIngameMovie, { key("camera", p.cam, 0), key("target", p.tgt, 0), key("target", p.tgt, hold), key("camera", p.cam, hold) }, nil, false); pcall(BlackBars, false)
		local s = u and GetPosition(u) or { x = 0, y = 0, z = 0 }
		print(string.format("FT pose %d t %.1f on %s cam %.0f %.0f %.0f tgt %.0f %.0f %.0f at %.0f %.0f %.0f: %s %s", FT.k, t, tostring(p.on), p.cam[1], p.cam[2], p.cam[3], p.tgt[1], p.tgt[2], p.tgt[3], s.x, s.y, s.z, tostring(ok), tostring(e)))
	end
end
FT.inner = _G[FT.think or "lua_Think"]
_G[FT.think or "lua_Think"] = function(this, msg)
	local ok, e = pcall(FTTick); if not ok and not FT.said then FT.said = true; print("FT ERROR " .. tostring(e)) end
	return FT.inner(this, msg)
end
