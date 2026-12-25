-- CRIJNE: won by steering the minelayer round the patrols to the escape point
-- The player: the Abraham Crijnssen sails at her own speed (12.86 m/s) round the east end of the land and comes to the point from the east, where no patrol
-- goes; if one comes near she turns away: never nearer than 1300 m to one (the script's limit). Nothing is sunk.
-- Stub gap bridged: the stub has no helm for the player, so P.put moves the ship one step every half second: her class speed x 0.5 s x 6, the factor all
-- ships of the stub sail with. The stub knows no land either: the route goes round the scene's "AvoidZoneG all 5" zones.
local ROUTE = { { 12000, -21500 }, { 17500, -18500 }, { 17500, -5000 }, { 13000, 8500 }, { 7000, 7000 } }
local STEP = 12.8611 * 0.5 * 6
local at, near, ashore, zones = 1, 5000, 0, nil	-- near: 5000 = none came nearer than that
P.last(function()
	P.check(P.ends() == "won", "ends: " .. P.ends())
	P.check(P.is("primary", 1) == "completed", "primary 1 " .. tostring(P.is("primary", 1)))
	P.check(near > 1300, "nearest patrol on the way: " .. math.floor(near) .. " m")
	P.check(ashore == 0, "steps over land: " .. ashore)
end)
local function dist(ax, az, bx, bz) return math.sqrt((ax - bx) ^ 2 + (az - bz) ^ 2) end
local function read_zones()
	zones = {}
	for _, e in pairs(thisTable) do
		if type(e) == "table" and type(e.Name) == "string" and string.find(e.Name, "^AvoidZoneG all 5 ") then
			local q = FillPathPoints(e)
			q.a, q.b, q.c, q.d = 1e9, -1e9, 1e9, -1e9
			for _, p in ipairs(q) do q.a, q.b, q.c, q.d = math.min(q.a, p.x), math.max(q.b, p.x), math.min(q.c, p.z), math.max(q.d, p.z) end
			table.insert(zones, q)
		end
	end
end
local function on_land(x, z)
	for _, q in ipairs(zones) do
		if x > q.a and x < q.b and z > q.c and z < q.d then
			local inside, j = false, table.getn(q)
			for i = 1, table.getn(q) do
				if (q[i].z > z) ~= (q[j].z > z) and x < (q[j].x - q[i].x) * (z - q[i].z) / (q[j].z - q[i].z) + q[i].x then inside = not inside end
				j = i
			end
			if inside then return true end
		end
	end
	return false
end
return function()
	if P.is("primary", 1) ~= "open" or P.ended() then return end
	if not zones then read_zones() end
	local p, foes = GetPosition(Mission.Cringe), {}
	if ROUTE[at + 1] and dist(p.x, p.z, ROUTE[at][1], ROUTE[at][2]) < 400 then at = at + 1 end
	for _, u in ipairs(P.alive(1)) do local f = GetPosition(u); if dist(p.x, p.z, f.x, f.z) < 5000 then table.insert(foes, f) end end
	local bx, bz, best
	for a = 0, 35 do
		local c, s = math.cos(a * math.pi / 18), math.sin(a * math.pi / 18)
		local x, z = p.x + c * STEP, p.z + s * STEP
		local cost = dist(x, z, ROUTE[at][1], ROUTE[at][2])
		for _, f in ipairs(foes) do cost = cost + math.max(0, 3000 - dist(x, z, f.x, f.z)) * 3 end
		for k = 1, 4 do if on_land(p.x + c * STEP * k, p.z + s * STEP * k) then cost = cost + 1e5 / k end end
		if not best or cost < best then bx, bz, best = x, z, cost end
	end
	P.put(Mission.Cringe, bx, bz)
	if on_land(bx, bz) then ashore = ashore + 1 end
	for _, f in ipairs(foes) do near = math.min(near, dist(bx, bz, f.x, f.z)) end
end
