-- ==== sky_tail.lua (tools/sky; test flights only): appended to a mission's own script; sky_run.sh puts "SKY = { id = .., only = .. }" in front.
-- Fixed camera views of the sky, the same in every run: the mission is only set up, its think function never runs and nothing it has delayed happens (no spawns,
-- no fight, no intro film). One ship ("hero") lies still at a fixed place; cameras stand at fixed world places. A new view every SKY.step s of mission clock from
-- SKY.first on; the picture is taken SKY.step - 1 s later (shot_clock=10), when the exposure has settled.
-- "at" = the ship (PutTo does not move a ship far: use the place it has in the scene), "high" = where the views without a ship stand (default: at).
-- Azimuth = atan2(x, z) in degrees (as in the brief); sun = HorizontalAngle of the mission's scene. Lines "SKY start / SKY view / SKY ERROR" in the log.
-- views: a ship with the sun behind it, b the other way, c1 1500 m level, c2 1500 m 10 deg down, d low toward the coast, f low over open sea to the horizon,
--        e1 nearly straight up, e2 the corner of the sky box where two walls meet the roof
SKY.sets = {
	USN16  = { think = "luaMission_think", el = 40, sun = 180, hero = "Yamato", spawn = true, at = { -6000, 9500 }, coast = { -8000, 9500, 278 }, open = 100 },
	LOMP07 = { think = "luaMission_think", el = 35, sun = 60, hero = "Salt Lake City", at = { -9242, -946 }, coast = { -9000, 3000, 350 }, open = 270 },
	PRCP08 = { think = "US12Think", sun = 20, hero = "Mogami-class 01", at = { 1845, -4878 }, coast = { 1200, -5200, 345 }, open = 180 },
	USN19  = { think = "US14Think", sun = 190, hero = "New Jersey", spawn = true, at = { -46036, 47742 }, high = { -7000, 0 }, coast = { -4500, -1000, 90 }, open = 270 },
	USN02  = { think = "lua_Think", el = 35, sun = 130, hero = "DeRuyter", at = { 243, -16510 }, coast = { 243, -14500, 40 }, open = 220 },      -- no land in this scene: d is open sea too
	IJN15  = { think = "lua_Think", el = 55, sun = 180, hero = "Amagi", at = { -17678, 10957 }, coast = { 9000, -5500, 300 }, open = 90 },
}
SKY.still = { "Fanshaw Bay", "Saint Lo", "White Plains", "Kalinin Bay", "Kitkun Bay", "Gambier Bay", "Samuel B. Roberts", "Johnston", "John C. Butler", "Heerman", "Dennis", "Raymond", "Hoel",
	"Salt Lake City", "Richmond", "Bailey", "Coghlan", "Dale", "Monaghan", "Nachi", "Maya", "Tama", "Abukuma", "Wakaba", "Hatsushimo", "Ikazuchi", "Inazuma", "Asaka Maru", "Sakito Maru", "Usugumo", "Sanko Maru",
	"Kuma-class 01", "Kuma-class 02", "Mogami-class 01", "Japan Cargo Transport 01", "Japan Cargo Transport 02", "Japan Cargo Transport 03", "Japan Tanker 01", "Japan Tanker 02", "Japan Tanker 03", "Minekaze", "Minekaze_2",
	"LSM 01", "LSM 02", "LSM 03", "LSM 04", "Remey", "McNair", "DeRuyter", "Java", "Kortenaer", "Electra", "Houston", "Alden", "John1", "John2", "John3", "Exeter", "Perth", "Encounter", "Jupiter", "Witte", "Amagi", "Hakuryu", "Oryu", "Kokuryu", "Zuiryu", "Kii", "Zao", "Myoko", "Tone", "Sakawa", "Noshiro" }
SKY.s = SKY.sets[SKY.id]; SKY.first = SKY.first or 21; SKY.step = SKY.step or 10; SKY.k = 0
SKY.movie, SKY.delay, SKY.bars, SKY.black = luaIngameMovie, luaDelay, BlackBars, Blackout
function SKY.V(x, y, z) return { ["x"] = x, ["y"] = y, ["z"] = z } end
function SKY.views()
	local s = SKY.s; local d = math.pi / 180; local hx, hz = s.at[1], s.at[2]; local mx, mz = (s.high or s.at)[1], (s.high or s.at)[2]; local V = {}
	-- name, camera x y z, look azimuth, look pitch
	local function add(n, x, y, z, az, up) V[#V + 1] = { n, x, y, z, az, up } end
	local function ship(n, az) local a = (az + 14) * d; add(n, hx - math.sin(a) * 210, 42, hz - math.cos(a) * 210, az, 6) end   -- 210 m off, the ship right of the middle
	add("c1", mx, 1500, mz, s.sun + 30, 0); add("c2", mx, 1500, mz, s.sun + 210, -10)
	add("d", s.coast[1], 25, s.coast[2], s.coast[3], 6); add("f", mx + 900 * math.sin(s.open * d), 25, mz + 900 * math.cos(s.open * d), s.open, 6)
	add("e1", mx, 60, mz, s.sun, 80); add("e2", mx, 60, mz, s.sun - 180 + 45, 36)
	if SKY.only and s.el then add("g", mx, 60, mz, s.sun, s.el - 10); add("h", mx, 250, mz, s.sun, 4 - s.el) end   -- g: at the sun, h: at its glitter on the sea (only when asked for)
	ship("a", s.sun); ship("b", s.sun + 180)   -- last: by then the ship has lost its way (0.3 m/s at clock 90)
	if SKY.only then local W = {}; for n in string.gmatch(SKY.only, "[^+]+") do for _, v in ipairs(V) do if v[1] == n then W[#W + 1] = v end end end; V = W end
	return V
end
function SKY.tick()
	local t = GameTime(); local s = SKY.s
	if not SKY.on then
		SKY.on = true; SKY.black(false, "", 0); pcall(SKY.bars, false); pcall(EnableMessages, false)
		local n = 0
		for _, name in ipairs(SKY.still) do local u = FindEntity(name); if u and not u.Dead then n = n + 1; pcall(UnitHoldFire, u); pcall(SetInvincible, u, true); pcall(SetShipSpeed, u, 0); pcall(NavigatorStop, u) end end
		local h = s.spawn and GenerateObject(s.hero, s.hero) or FindEntity(s.hero); SKY.ship = h
		if h then pcall(UnitHoldFire, h); pcall(SetInvincible, h, true); pcall(PutTo, h, SKY.V(s.at[1], 0, s.at[2])); pcall(SetShipSpeed, h, 0); pcall(NavigatorStop, h) end
		SKY.list = SKY.views(); print(string.format("SKY start %s t %.2f hero %s, %d ships stopped, %d views", SKY.id, t, tostring(h and h.Name), n, #SKY.list))
	end
	local v = SKY.list[SKY.k + 1]
	if not v or t < SKY.first + SKY.k * SKY.step then return end
	SKY.k = SKY.k + 1; local d = math.pi / 180
	if (v[1] == "a" or v[1] == "b") and SKY.ship then pcall(PutTo, SKY.ship, SKY.V(s.at[1], 0, s.at[2])) end
	local n, x, y, z, az, up = unpack(v); local c = math.cos(up * d) * 1000
	local eye, aim = SKY.V(x, y, z), SKY.V(x + math.sin(az * d) * c, y + math.sin(up * d) * 1000, z + math.cos(az * d) * c)
	local P = {}
	for _, m in ipairs({ 0, SKY.step * 3 }) do P[#P + 1] = { ["postype"] = "camera", ["position"] = { ["pos"] = eye }, ["moveTime"] = 0 }; P[#P + 1] = { ["postype"] = "target", ["position"] = { ["pos"] = aim }, ["moveTime"] = m } end
	luaDelay = SKY.delay; local ok, e = pcall(SKY.movie, P, nil, false); luaDelay = SKY.nothing; pcall(SKY.bars, false)
	local p = SKY.ship and GetPosition(SKY.ship) or SKY.V(0, 0, 0)
	print(string.format("SKY view %s t %.2f eye %.0f %.0f %.0f azimuth %.0f pitch %.0f hero at %.1f %.1f %.1f: %s %s", n, t, x, y, z, az, up, p.x, p.y, p.z, tostring(ok), tostring(e)))
end
function SKY.nothing() end
luaDelay = SKY.nothing; luaIngameMovie = SKY.nothing; luaStartDialog = SKY.nothing; MissionNarrative = SKY.nothing
_G[SKY.s.think] = function(this, msg)
	local ok, e = pcall(SKY.tick); if not ok and not SKY.said then SKY.said = true; print("SKY ERROR " .. tostring(e)) end
end
