-- ==== HELMRANGE (tools/helm, test flights only, never shipped): a sailing range for the captains.
-- Appended behind a mission's own script (range.sh); its luaStageInit then starts this file instead of the mission's story, so no battle, no
-- goals and no side AI plan disturb the ships. The scene's own ships are removed, the test ships are spawned kilometres apart.
-- Set in front of it: HR_PLAN = "turns" | "form" | "island" | "shore", HR_SET = "a" | "b" (which classes), HR_ONLY = "p" | "c" | nil (both kinds of order).
-- The order of a ship: name ends in #p = the player's (AddUntouchableUnit + [helm] test=turns: helm_law.cpp counts it as the player's, 'human 1'),
-- #c = the computer's own ship (nothing marked, 'human 0'). Both get the same NavigatorMoveToPos.
-- Lines (judge.py): HT ORDER kind name goal x z deg d speed full|half t T        every ordered turn
--                   HT TURN  ... the old numbers of helmtest.lua (bow against the bearing of the far point), for comparison only
--                   HT FIN   ... time and overshoot against the heading the ship really settled on (independent of the C++ watch)
--                   HT FORM / HT GAP (plan form), HT ISLE (plan island)
HR = { plan = HR_PLAN or "turns", ships = {}, groups = {}, log = 0, t0 = nil }
local sin, cos, abs, max, min, pi = math.sin, math.cos, math.abs, math.max, math.min, math.pi
function HR_say(text) HR.log = HR.log + 1; if HR.log < 20000 then print("HT " .. text) end end
local function wrap(a) while a > pi do a = a - 2 * pi end while a < -pi do a = a + 2 * pi end return a end
local function pos(u) local ok, p = pcall(GetPosition, u); if ok and p then return p end return nil end
local function V(x, z) return { ["x"] = x, ["y"] = 0, ["z"] = z } end

HR_CLASSES = {
	a = { { "DD", 23 }, { "CL", 18 }, { "CA", 21 }, { "BB", 9 }, { "CV", 2 }, { "SS", 30 }, { "AP", 234 }, { "BB2", 15 } },
	b = { { "DD", 73 }, { "CL", 70 }, { "CA", 69 }, { "BB", 59 }, { "CV", 257 }, { "SS", 93 }, { "AP", 87 }, { "DD2", 25 } },
}
-- leader first; the followers join it
HR_FORMS = HR_FORMS or {
	{ "F1", { 9, 21, 21, 23, 23, 23 } },   -- a battleship, two cruisers, three destroyers
	{ "F2", { 2, 23, 23, 23, 23 } },       -- a carrier and four destroyers
	{ "F3", { 18, 23, 23, 23 } },          -- a light cruiser and three destroyers
	{ "F4", { 234, 234, 234, 25, 25 } },   -- transports with two old destroyers
}
HR_PHASES = HR_PHASES or { { 1, 45 }, { 1, 90 }, { 1, 180 }, { 0.5, 45 }, { 0.5, 90 }, { 0.5, 180 } }
HR_SPAN = HR_SPAN or 8000        -- metres between the test ships
HR_EDGE = HR_EDGE or 19000       -- goals stay inside this square
HR_DIST = HR_DIST or 8000

-- ---- the ships
function HR_spawn(s)
	local member = { ["Type"] = s.class, ["Name"] = s.name, ["Skill"] = SKILL_SPNORMAL, ["Crew"] = 2, ["Race"] = USA }
	if s.class == 2 or s.class == 257 then   -- a carrier without its deck (slots, planes) stops the game at the spawn (address 0000000C, 25.12)
		member["NumSlots"] = 1; member["MaxInAirPlanes"] = 12
		member["PlaneStock 1"] = { ["Type"] = 134, ["Count"] = 20, ["SquadLimit"] = 5 }
		member["Slot 1"] = { ["Type"] = 134, ["Arm"] = 1, ["Count"] = 3 }
	end
	SpawnNew({ ["party"] = PARTY_ALLIED, ["groupMembers"] = { member },
		["area"] = { ["refPos"] = V(s.x, s.z), ["angleRange"] = { -1, 1 }, ["distRange"] = { 10, 60 }, ["lookAt"] = V(s.x, s.z + 1000) },
		["callback"] = "HR_spawned", ["id"] = s.name,
		["excludeRadiusOverride"] = { ["ownHorizontal"] = 5, ["enemyHorizontal"] = 5, ["ownVertical"] = 5, ["enemyVertical"] = 5, ["formationHorizontal"] = 100 } })
end
function HR_spawned(u)
	local s = u and HR.byName[u.Name]
	if not s then HR_say("SPAWN unknown " .. tostring(u and u.Name)); return end
	s.u = u
	pcall(PutTo, u, V(s.x, s.z), s.head or 0)
	pcall(SetInvincible, u, 1.0)
	pcall(UnitHoldFire, u)
	if s.kind == "SS" then pcall(SetSubmarineDepthLevel, u, 0) end
	if s.player then pcall(AddUntouchableUnit, u) end
	local c = u.Class or {}
	s.top, s.rot, s.len, s.wide = c.MaxSpeed or 15, c.MaxRotAngle or 0.1, c.Length or 150, c.Width or 20
	s.label = string.gsub(c.Name or "?", " ", "_") .. (s.player and "#p" or "#c")
	HR_say(string.format("TAKE %s %s untouchable %s at %.0f %.0f top %.1f rot %.4f len %.0f", s.kind, s.label, tostring(s.player), s.x, s.z, s.top, s.rot, s.len))
end
local function add(s) s.name = "HR" .. (table.getn(HR.ships) + 1); table.insert(HR.ships, s); HR.byName[s.name] = s; return s end

-- the yaw rate of the game's law at full rudder (ships/turning.cpp yawRateOf with shipglobals TurnMultipliers 0/0.4, 0.5/1.5, 1/2)
local function yawMax(s, v)
	local x = abs(v) / s.top
	local f = x <= 0.5 and (0.4 + 1.1 * x / 0.5) or (1.5 + 0.5 * min(1, (x - 0.5) / 0.5))
	return s.rot * x / f
end
function HR_track(s, now)
	if not s.u or s.u.Dead then return false end
	local p = pos(s.u); if not p then return false end
	if s.p and now > s.at + 0.02 then
		local dt = now - s.at
		s.v = math.sqrt((p.x - s.p.x) ^ 2 + (p.z - s.p.z) ^ 2) / dt
	end
	local ok, r = pcall(GetRotation, s.u)
	if not ok or type(r) ~= "table" then return false end
	s.h = wrap(math.rad(r.y)); s.p, s.at = p, now; s.v = s.v or 0
	return true
end

-- ---- orders
local function inside(g) return abs(g.x) < HR_EDGE and abs(g.z) < HR_EDGE end
local function ahead(p, h, d) return V(p.x + d * sin(h), p.z + d * cos(h)) end
local function far(g, s) return (g.x - s.x) ^ 2 + (g.z - s.z) ^ 2 end
local function send(s, g) s.goal = g; pcall(NavigatorMoveToPos, s.u, g) end
-- the limit of SetShipSpeed is gone after some orders (25.12: the turns after the first one at half speed were sailed at full speed): said again every second
local function keepSpeed(s, now)
	if s.frac and s.frac ~= 1 and now > (s.nextSpeed or 0) then s.nextSpeed = now + 1; pcall(SetShipSpeed, s.u, s.top * s.frac) end
end
local function straight(s, now, frac)
	if frac ~= s.frac then s.frac = frac; pcall(SetShipSpeed, s.u, s.top * frac) end
	s.stage, s.since = "straight", now
	local d = 6000; local g = ahead(s.p, s.h, d)
	while not inside(g) and d > 2500 do d = d - 500; g = ahead(s.p, s.h, d) end
	send(s, g)
end
local function startTurn(s, now, frac, deg)
	-- the side whose point lies nearer to the ship's own place on the range, inside the edge
	local best, side
	for _, k in ipairs({ -1, 1 }) do
		local d = HR_DIST; local g = ahead(s.p, s.h + k * math.rad(deg), d)
		while not inside(g) and d > 4000 do d = d - 500; g = ahead(s.p, s.h + k * math.rad(deg), d) end
		if not best or (inside(g) and not inside(best)) or (inside(g) == inside(best) and far(g, s) < far(best, s)) then best, side = g, k end
	end
	send(s, best)
	s.stage, s.t0, s.deg, s.side = "turn", now, deg, side
	s.v0, s.vmin, s.curve, s.turned, s.lastH, s.ideal, s.still, s.oldT, s.oldOver, s.oldSwings, s.oldSign = s.v, s.v, {}, 0, s.h, 0, 0, nil, 0, 0, nil
	HR_say(string.format("ORDER %s %s goal %.0f %.0f deg %d speed %s t %.1f v %.1f side %d", s.kind, s.label, best.x, best.z, deg, frac == 1 and "full" or "half", now, s.v, side))
end
local function endTurn(s, now)
	-- against the heading it settled on: the first moment within 5 degrees of it, the most beyond it, the ideal hard turn at the speeds it had
	local sign = s.turned >= 0 and 1 or -1
	local final, t5, idealT, over = s.turned * sign, -1, -1, 0
	for _, c in ipairs(s.curve) do
		if t5 < 0 and c[2] * sign >= final - math.rad(5) then t5 = c[1] end
		if idealT < 0 and c[3] >= final - math.rad(5) then idealT = c[1] end
		over = max(over, c[2] * sign - final)
	end
	local speed = s.frac == 1 and "full" or "half"
	local need = math.rad(s.deg)
	HR_say(string.format("TURN %s %s %d t %.1f ideal %.1f idealfull %.1f ratio %.2f over %.1f swings %d v0 %.1f vmin %.1f turned %.1f rudmax -1.00 speed %s",
		s.kind, s.label, s.deg, s.oldT or -1, s.oldIdeal or need / max(1e-4, yawMax(s, s.v0)), need / max(1e-4, yawMax(s, s.v0)), s.oldT and s.oldIdeal and s.oldIdeal > 0 and s.oldT / s.oldIdeal or 99,
		math.deg(s.oldOver), s.oldSwings, s.v0, s.vmin, math.deg(abs(s.turned)), speed))
	HR_say(string.format("FIN %s %s %d speed %s tfin %.1f idealfin %.1f ratio %.2f overfin %.1f turned %.1f v0 %.1f vmin %.1f goal %.0f %.0f", s.kind, s.label, s.deg, speed, t5, idealT,
		(t5 > 0 and idealT > 0) and t5 / idealT or 99, math.deg(over), math.deg(s.turned), s.v0, s.vmin, s.goal.x, s.goal.z))
end
local function stepTurn(s, now, dt)
	local d = wrap(s.h - s.lastH); s.lastH = s.h; s.turned = s.turned + d
	s.ideal = s.ideal + yawMax(s, s.v) * dt; s.vmin = min(s.vmin, s.v)
	local since = now - s.t0
	if not s.done5 then table.insert(s.curve, { since, s.turned, s.ideal }) end
	-- the old numbers: the bow against the bearing of the point
	local err = wrap(math.atan2(s.goal.x - s.p.x, s.goal.z - s.p.z) - s.h)
	if not s.oldT then
		if abs(err) < math.rad(5) then
			s.oldT = since; s.oldSign = err >= 0 and 1 or -1; s.oldIdeal = nil
			for _, c in ipairs(s.curve) do if c[3] >= abs(s.turned) then s.oldIdeal = c[1]; break end end
			s.oldIdeal = s.oldIdeal or since
		end
	else
		local sg = err >= 0 and 1 or -1
		if abs(err) > math.rad(2) and sg ~= s.oldSign then s.oldSwings = s.oldSwings + 1; s.oldSign = sg end
		if since < s.oldT + 25 then s.oldOver = max(s.oldOver, abs(err)) end
	end
	-- settled: more than half of the turn is done and the bow has kept its heading (0.15 deg/s) for 30 s
	if abs(s.turned) > 0.5 * math.rad(s.deg) and dt > 0 and abs(d) / dt < math.rad(0.15) then s.still = s.still + dt else s.still = 0 end
	return s.still > 30 or since > 330
end
local function stepShip(s, now, dt)
	if not HR_track(s, now) then return end
	if not s.stage then straight(s, now, 1); s.phase = 1; return end
	keepSpeed(s, now)
	if s.stage == "straight" then
		local ph = HR_PHASES[s.phase]
		if not ph then return end
		local want = s.top * ph[1]
		-- way on (or off): within 7 % of the speed it shall turn at
		local least = s.phase == 1 and 60 or 25
		if now - s.since > least and (abs(s.v - want) < 0.07 * want or now - s.since > 240) then
			if abs(s.v - want) >= 0.07 * want then HR_say(string.format("SPEED %s %s wants %.1f has %.1f", s.kind, s.label, want, s.v)) end
			startTurn(s, now, ph[1], ph[2])
		end
	elseif s.stage == "turn" then
		if stepTurn(s, now, dt) then
			endTurn(s, now)
			s.phase = s.phase + 1
			local ph = HR_PHASES[s.phase]
			straight(s, now, ph and ph[1] or s.frac)
			if not ph then s.stage = "done"; HR_say("DONE " .. s.kind .. " " .. s.label) end
		end
	end
end

-- ---- how near two hulls came: the distance of the keel lines less both half beams, metres
local function gap(a, b)
	local best = 1e9
	local d = math.sqrt((a.p.x - b.p.x) ^ 2 + (a.p.z - b.p.z) ^ 2)
	if d > 600 then return d - (a.len + b.len) / 2 end
	for i = -4, 4 do
		local ax, az = a.p.x + sin(a.h) * a.len * i / 8, a.p.z + cos(a.h) * a.len * i / 8
		-- the nearest point of b's keel line
		local t = (ax - b.p.x) * sin(b.h) + (az - b.p.z) * cos(b.h); t = max(-b.len / 2, min(b.len / 2, t))
		local x, z = b.p.x + sin(b.h) * t - ax, b.p.z + cos(b.h) * t - az
		best = min(best, math.sqrt(x * x + z * z))
	end
	return best - (a.wide + b.wide) / 2
end

-- ---- plan form
local function slot(l, f)   -- the follower's place seen from the leader: right, ahead
	local x, z = f.p.x - l.p.x, f.p.z - l.p.z
	return x * cos(l.h) - z * sin(l.h), x * sin(l.h) + z * cos(l.h)
end
-- the farthest place (as it was before the turn) from the follower that fills it now: the game gives the places out anew in a turn, so two
-- destroyers may change theirs (25.12: 800/-810 and 400/-411 exchanged, both filled)
local function unfilled(g)
	local l, free, worst = g.ships[1], {}, 0
	for i = 2, table.getn(g.ships) do local x, z = slot(l, g.ships[i]); table.insert(free, { x, z }) end
	for i = 2, table.getn(g.ships) do
		local s, best, at = g.ships[i], 1e9, nil
		for k, f in ipairs(free) do local d = math.sqrt((f[1] - s.sx) ^ 2 + (f[2] - s.sz) ^ 2); if d < best then best, at = d, k end end
		table.remove(free, at); worst = max(worst, best)
	end
	return worst
end
local function stepForm(g, now, dt)
	local all = true
	for _, s in ipairs(g.ships) do if not HR_track(s, now) then all = false end end
	if not all then return end
	local l = g.ships[1]
	keepSpeed(l, now)
	if not g.stage then
		for i = 2, table.getn(g.ships) do pcall(JoinFormation, g.ships[i].u, l.u) end
		l.phase = 1; straight(l, now, 1); l.stage = nil; g.stage, g.since = "settle", now
		return
	end
	for i = 1, table.getn(g.ships) do for j = i + 1, table.getn(g.ships) do
		local d = gap(g.ships[i], g.ships[j])
		if now - g.since > 5 or g.stage == "turn" then
			if not g.gap or d < g.gap then g.gap = d; g.gapWho = g.ships[i].kind .. "-" .. g.ships[j].kind end
		end
	end end
	if g.stage == "settle" then
		-- every follower's place has moved less than 60 m in 30 s
		if not g.look or now - g.look >= 30 then
			local calm = g.look ~= nil
			for i = 2, table.getn(g.ships) do
				local f = g.ships[i]; local x, z = slot(l, f)
				if not f.sx or (x - f.sx) ^ 2 + (z - f.sz) ^ 2 > 60 * 60 then calm = false end
				f.sx, f.sz = x, z
			end
			g.look = now
			if (calm and now - g.since > 60) or now - g.since > 420 then
				local text = ""
				for i = 2, table.getn(g.ships) do text = text .. string.format(" %.0f/%.0f", g.ships[i].sx, g.ships[i].sz) end
				HR_say(string.format("SLOTS %s calm %s after %.0f s v %.1f gap %.0f %s:%s", g.name, tostring(calm), now - g.since, l.v, g.gap or -1, g.gapWho or "", text))
				local ph = HR_PHASES[l.phase]
				if not ph then g.stage = "done"; HR_say("DONE " .. g.name); return end
				startTurn(l, now, ph[1], ph[2]); g.stage, g.since, g.back, g.backAt, g.off, g.gap = "turn", now, nil, nil, 0, nil
			end
		end
	elseif g.stage == "turn" then
		if l.stage == "turn" and stepTurn(l, now, dt) then endTurn(l, now); l.stage = nil end
		local worst = unfilled(g)
		g.off = max(g.off, worst)
		if worst > 150 then g.backAt = nil elseif not g.backAt then g.backAt = now end
		if not l.stage and ((g.backAt and now - g.backAt > 15) or now - g.since > 480) then
			HR_say(string.format("FORM %s %d order %s back %.0f off %.0f end %.0f gap %.0f %s", g.name, l.deg, l.player and "player" or "computer",
				(g.backAt and now - g.backAt > 15) and max(0, g.backAt - g.since) or -1, g.off, worst, g.gap or -1, g.gapWho or ""))
			l.phase = l.phase + 1; g.stage, g.since, g.look, g.gap = "settle", now, nil, nil
			local ph = HR_PHASES[l.phase]; straight(l, now, ph and ph[1] or 1); l.stage = nil
		end
	end
end

-- ---- plan island: ships round the islands, each sent to the point on the other side, again and again
local function stepIsle(s, now)
	if not HR_track(s, now) then return end
	if s.stage == "done" then return end
	if s.stage ~= "sail" then
		if HR.now0 + s.wait > now then return end   -- one after the other (25.12: 16 ships met in the middle of the ring at once, 13 contacts)
		s.leg = (s.leg or 0) + 1
		if s.leg > (HR_LEGS or 1) then s.stage = "done"; HR_say("DONE " .. s.kind .. " " .. s.label); return end
		-- through the middle of the ring to the other side, a little further round each time
		local c = HR_RING; local a = math.atan2(s.p.x - c.x, s.p.z - c.z) + pi + (s.leg - 1) * 0.35
		send(s, V(c.x + c.r * sin(a), c.z + c.r * cos(a)))
		s.stage, s.t0, s.near = "sail", now, 1e9
		HR_say(string.format("ORDER %s %s goal %.0f %.0f isle %d t %.1f", s.kind, s.label, s.goal.x, s.goal.z, s.leg, now))
	else
		local d = math.sqrt((s.goal.x - s.p.x) ^ 2 + (s.goal.z - s.p.z) ^ 2); s.near = min(s.near, d)
		if s.v > 1 then s.moved = now end
		if d < 500 or now - s.t0 > 1500 or now - (s.moved or now) > 120 then
			HR_say(string.format("ISLE %s %s leg %d goal %.0f %.0f %s after %.0f nearest %.0f at %.0f %.0f", s.kind, s.label, s.leg, s.goal.x, s.goal.z,
				d < 500 and "ARRIVED" or (now - s.t0 > 1500 and "LATE" or "STUCK"), now - s.t0, s.near, s.p.x, s.p.z))
			s.stage, s.moved = nil, nil
		end
	end
end

-- ---- plan shore: straight at a shoal at full speed; HR_NEAR ship lengths before it the order to a point behind the island.
-- (25.12: on the ring of plan island the planned way is clear of land from the start, so a program without the look ahead passed it too)
local function stepShore(s, now)
	if s.stage == nil and s.leg == nil then
		if not HR_track(s, now) or HR.now0 + s.wait > now then return end
		s.stage, s.t1 = "runin", now; send(s, V(s.lane.x, s.lane.z)); s.goal = nil
	elseif s.stage == "runin" then
		if not HR_track(s, now) then return end
		local d = math.sqrt((s.lane.x - s.p.x) ^ 2 + (s.lane.z - s.p.z) ^ 2)
		s.fast = max(s.fast or 0, s.v)
		-- it may turn off or slow down by itself before that: then the order comes there, and the line says so
		local off = d < 1500 and (abs(wrap(s.h - math.rad(s.lane.bear))) > 0.26 or s.v < s.fast * 0.7)
		if d > s.len * (HR_NEAR or 3) and not off and now - s.t1 < 700 then return end
		s.leg = 1; send(s, V(s.lane.gx, s.lane.gz)); s.stage, s.t0, s.near, s.moved = "sail", now, 1e9, now
		HR_say(string.format("ORDER %s %s goal %.0f %.0f isle 1 t %.1f", s.kind, s.label, s.goal.x, s.goal.z, now))
		HR_say(string.format("SHORE %s %s %.0f m before the shoal v %.1f of %.1f %s", s.kind, s.label, d, s.v, s.top, off and "TURNED OFF" or "straight"))
	else stepIsle(s, now) end
end

function HR_think(this, msg)
	if msg ~= nil then return end
	local now = GameTime()
	local dt = HR.last and now - HR.last or 0.1; HR.last = now
	local ok, e = pcall(function()
		if HR.plan == "form" then for _, g in ipairs(HR.groups) do stepForm(g, now, dt) end
			-- two different groups must not come near each other
		elseif HR.plan == "island" then for _, s in ipairs(HR.ships) do stepIsle(s, now) end
		elseif HR.plan == "shore" then for _, s in ipairs(HR.ships) do stepShore(s, now) end
		else for _, s in ipairs(HR.ships) do stepShip(s, now, dt) end end
	end)
	if not ok and (HR.errors or 0) < 5 then HR.errors = (HR.errors or 0) + 1; HR_say("ERROR " .. tostring(e)) end
	if HR.plan == "turns" and now > (HR.nextSee or 0) then   -- how near the test ships are to each other: a neighbour within 1500 m is said
		HR.nextSee = now + 10
		for i, a in ipairs(HR.ships) do for j = i + 1, table.getn(HR.ships) do
			local b = HR.ships[j]
			if a.p and b.p and (a.p.x - b.p.x) ^ 2 + (a.p.z - b.p.z) ^ 2 < 1500 * 1500 then HR_say(string.format("CLOSE %s %s t %.0f", a.label, b.label, now)) end
		end end
	end
	SetWait(this, 0.1)
end

function HR_init(this)
	Mission = this
	this.Name = "HelmRange"
	this.Party = SetParty(this, PARTY_ALLIED)
	pcall(SetDayTime, 12); pcall(SetWeather, "Clear")
	HR.byName = {}; HR.now0 = GameTime()
	for _, name in ipairs(HR_REMOVE or {}) do local u = FindEntity(name); if u then Kill(u, true) end end
	local orders = HR_ONLY == "p" and { true } or HR_ONLY == "c" and { false } or { true, false }
	if HR.plan == "form" then
		for gi, f in ipairs(HR_FORMS) do for oi, player in ipairs(orders) do
			local g = { name = f[1] .. (player and "#p" or "#c"), ships = {} }
			local n = (gi - 1) * table.getn(orders) + oi - 1
			local x, z = (n % 4) * 8000 - 12000, math.floor(n / 4) * 10000 - 7000
			-- one kind of order: a corner of the sea for each formation (25.12: at 8 km two formations sailed through each other)
			if table.getn(orders) == 1 then x, z = (n % 2) * 18000 - 9000, math.floor(n / 2) * 18000 - 9000 end
			for i, class in ipairs(f[2]) do
				local k = i - 1; local side = k % 2 == 1 and 1 or -1; local row = math.floor((k + 1) / 2)
				table.insert(g.ships, add({ kind = i == 1 and g.name or (g.name .. "." .. k), class = class, player = player, x = x + side * row * 400 * (k > 0 and 1 or 0), z = z - row * 400 }))
			end
			table.insert(HR.groups, g)
		end end
	elseif HR.plan == "shore" then
		local i = 0
		for _, player in ipairs(orders) do for _, c in ipairs(HR_CLASSES[HR_SET or "a"]) do
			local l = HR_LANES[i % 4 + 1]; local b = math.rad(l.bear); local back = 3000 + 1200 * math.floor(i / 4)
			add({ wait = 30 + i * (HR_APART or 100), kind = c[1], class = c[2], player = player, lane = l, x = l.x - back * sin(b), z = l.z - back * cos(b), head = (360 - l.bear) % 360 })
			i = i + 1
		end end
	elseif HR.plan == "island" then
		local list = {}
		for _, player in ipairs(orders) do for _, c in ipairs(HR_CLASSES[HR_SET or "a"]) do table.insert(list, { c, player }) end end
		local n = table.getn(list)
		for i, e in ipairs(list) do
			-- on one half of the ring, their points on the other half: no ship waits on another's point
			local a = pi * (i - 0.5) / n
			-- PutTo's angle: 360 - bearing (stock luaSpawn); the bow to the middle
			add({ wait = 30 + (i - 1) * (HR_APART or 200), kind = e[1][1], class = e[1][2], player = e[2], x = HR_RING.x + HR_RING.r * sin(a), z = HR_RING.z + HR_RING.r * cos(a), head = 360 - math.deg(a + pi) % 360 })
		end
	else
		local n = 0
		for oi, player in ipairs(orders) do for i, c in ipairs(HR_CLASSES[HR_SET or "a"]) do
			local row = table.getn(orders) == 2 and ((oi - 1) + 2 * math.floor((i - 1) / 4)) or math.floor((i - 1) / 4) * 2
			add({ kind = c[1], class = c[2], player = player, x = ((i - 1) % 4) * HR_SPAN - 1.5 * HR_SPAN, z = row * HR_SPAN - 1.5 * HR_SPAN })
		end end
	end
	for _, s in ipairs(HR.ships) do HR_spawn(s) end
	HR_say("start plan " .. HR.plan .. " set " .. (HR_SET or "a") .. " ships " .. table.getn(HR.ships))
	SetThink(this, "HR_think"); SetWait(this, 3)
end

function luaPrecacheUnits()
	local seen = {}
	PrepareClass(134)   -- the carrier's plane
	local function want(id) if not seen[id] then seen[id] = true; PrepareClass(id) end end
	if HR.plan == "form" then for _, f in ipairs(HR_FORMS) do for _, id in ipairs(f[2]) do want(id) end end
	else for _, c in ipairs(HR_CLASSES[HR_SET or "a"]) do want(c[2]) end end
end
function luaStageInit() CreateScript("HR_init") end
