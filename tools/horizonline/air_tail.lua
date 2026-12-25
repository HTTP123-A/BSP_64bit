-- ==== HLS air (test package only): IJN20 (overcast sky_080, clouds) or IJN23 (rough sea, spray). HLA = { ship poses as HLS.poses, hold }: the
-- mission runs as it is; a script camera rides the player's selected unit from clock 38. "cloud": from 1,280 m up, looking level (sky_band.webp).
HLA.old = lua_Think
function HLATick()
	local t = GameTime(); if t < 38 or HLA.cam then return end
	local u = GetSelectedUnit(); if HLA.rough and SPR.ships[1] then u = SPR.ships[1] end; if not u or u.Dead then return end
	HLA.cam = true; pcall(SetInvincible, u, true)
	local P = {}
	for _, p in ipairs(HLA.poses) do for _, m in ipairs({ 1, HLA.hold - 1 }) do
		if p.look then
			P[#P + 1] = { ["postype"] = "camera", ["position"] = { ["parent"] = u, ["pos"] = { ["x"] = 0, ["y"] = p.h, ["z"] = 0 } }, ["moveTime"] = 0 }
			P[#P + 1] = { ["postype"] = "target", ["position"] = { ["parent"] = u, ["pos"] = { ["x"] = p.look[1], ["y"] = p.look[2], ["z"] = p.look[3] } }, ["moveTime"] = m }
		else P[#P + 1] = { ["postype"] = "cameraandtarget", ["target"] = u, ["distance"] = p[2], ["theta"] = p[3], ["rho"] = p[4], ["moveTime"] = m } end
	end end
	local ok, e = pcall(luaIngameMovie, P, nil, false); pcall(BlackBars, false)
	print("HLS camera " .. tostring(ok) .. " " .. tostring(e) .. " at " .. t .. " unit " .. tostring(u.Name))
end
function lua_Think(this, msg)
	local ok, e = pcall(HLATick); if not ok and not HLA.said then HLA.said = true; print("HLS ERROR " .. tostring(e)) end
	return HLA.old(this, msg)
end
