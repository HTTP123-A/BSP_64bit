-- ==== vehjp flight tail (layer 37, test runs only; appended to the mission's own script by the flight runner) ====
-- VEH_POS is written in front of this by `vehjp_layer.py tail SCENE`: { label, world x, y, z, forward x, forward z [, speed, length] }; an entry with a speed is
-- the LandConvoy: its middle is followed along the path (head at speed x mission clock, one row gap behind).
-- From mission clock VEH_START, VEH_SLOT s per view, two views per vehicle (front-right 9 m / 4 m up, rear-left 11 m / 6 m up) by luaCamIngameMovieAuto
-- (camera + target positions, as the game's own films). One line per cut with the camera's real distance. Objective / mission-end calls are logged (VJ OBJ).
VEH = { last = -1, done = false, pending = nil, said = false }
VEH_START = VEH_START or 40; VEH_SLOT = VEH_SLOT or 5
function VEHNoop() end
function VEHWhere(v, t)
	if not v[7] then return v[2], v[3], v[4] end
	local s = math.max(0, math.min(v[7] * t, v[8]) - 16)
	return v[2] + v[5] * s, v[3], v[4] + v[6] * s
end
function VEHTick()
	local t = GameTime()
	if t < VEH_START or VEH.done then return end
	local k = math.floor((t - VEH_START) / VEH_SLOT)
	if k == VEH.last then return end
	VEH.last = k
	local n = table.getn(VEH_POS)
	if k >= 2 * n then VEH.done = true; pcall(EnableInput, true); print(string.format("VEH end t %.1f", t)); return end
	local v = VEH_POS[math.floor(k / 2) + 1]; local side = k % 2
	local fx, fz = v[5], v[6]
	local x, y, z = VEHWhere(v, t + 1.5)
	local d = side == 0 and 9 or 11; local s = side == 0 and 1 or -1
	local cx, cy, cz = x + s * (fx * d + fz * d * 0.6), y + (side == 0 and 4 or 6), z + s * (fz * d - fx * d * 0.6)
	local tgt = { ["x"] = x, ["y"] = y + 1.2, ["z"] = z }
	pcall(EnableInput, false)
	local ok, e = pcall(luaCamIngameMovieAuto, {
		{ ["postype"] = "camera", ["position"] = { ["pos"] = { ["x"] = cx, ["y"] = cy, ["z"] = cz }, ["parent"] = nil }, ["moveTime"] = 0, ["transformtype"] = "keepall" },
		{ ["postype"] = "target", ["position"] = { ["pos"] = tgt, ["parent"] = nil }, ["moveTime"] = 0, ["transformtype"] = "keepall" },
		{ ["postype"] = "camera", ["position"] = { ["pos"] = { ["x"] = cx, ["y"] = cy, ["z"] = cz }, ["parent"] = nil }, ["moveTime"] = VEH_SLOT, ["transformtype"] = "keepall" },
	}, VEHNoop, true)
	VEH.pending = { name = v[1], at = t, side = side, ok = ok, e = e, x = x, y = y, z = z }
end
function VEHReport()
	local p = VEH.pending
	if not p or GameTime() - p.at < 1.5 then return end
	VEH.pending = nil
	local cs = GetCameraState(); local c = cs and cs.Position; local dd = -1
	if c then local dx, dy, dz = c.x - p.x, c.y - p.y, c.z - p.z; dd = math.sqrt(dx * dx + dy * dy + dz * dz) end
	print(string.format("VEH t %.1f %s view %d (%s) camera-vehicle %.1f m, vehicle at %.0f %.0f %.0f", p.at, p.name, p.side, p.ok and "ok" or ("ERR " .. tostring(p.e)), dd, p.x, p.y, p.z))
end
-- objective / end log (no behaviour change: the game's own functions are called with the same arguments)
VJ_wrap = {}
for _, fn in ipairs({ "luaObj_Completed", "luaObj_Failed", "luaMissionCompleted", "luaMissionCompletedNew", "luaMissionFailed", "luaMissionFailedNew" }) do
	local f = _G[fn]
	if type(f) == "function" then
		VJ_wrap[fn] = f
		_G[fn] = function(a, b, ...)
			pcall(function() print(string.format("VJ OBJ t %.1f %s %s %s", GameTime(), fn, tostring(a), type(b) == "table" and "" or tostring(b))) end)
			return VJ_wrap[fn](a, b, ...)
		end
	end
end
-- the mission's think function(s), looked up by name every tick (SetThink(this, "name")): each one found is wrapped
function VEHStep()
	if VEH_OFF then return end
	local ok, e = pcall(function() VEHReport(); VEHTick() end)
	if not ok and not VEH.said then VEH.said = true; print("VEH ERROR " .. tostring(e)) end
end
VEH_think = {}
for _, fn in ipairs({ "lua_Think", "US07Think", "luaJM8_think", "luaJM16_think" }) do
	if type(_G[fn]) == "function" then
		VEH_think[fn] = _G[fn]
		_G[fn] = function(this, msg) VEHStep(); return VEH_think[fn](this, msg) end
		print("VEH tail hooks " .. fn)
	end
end
