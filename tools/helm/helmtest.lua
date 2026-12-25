
-- ==== HELMTEST (tools/helm, test runs only): appended to Scripts/global/smartweapons.lua of a test overlay, never shipped.
-- Plans (HT_PLAN, set in front by helm_fly.sh):
--   "turns"  : 20 s after the start one ship of each kind (DD, CA, BB, CV; own side first, else the enemy's) leaves its group, sails straight,
--              then gets the orders a player gives on the map: a point HT_DIST (8 km) to the left (90 deg), later one HT_DIST behind (180 deg).
--              Line per turn: "HT TURN <kind> <class> <deg> t <s> ideal <s> idealfull <s> ratio <t/ideal> over <deg> swings <n> v0 vmin <m/s> turned <deg> rudmax".
--              ideal = when the hard turn of the game's own yaw law (MaxRotAngle, TurnMultipliers) at the speeds the ship really had reaches the angle it
--              turned until its bow pointed within 5 deg at the point; tools/helm/judge.py turns: ratio <= 1.2, overshoot <= 10 deg, at most one swing.
--   "island" : the C++ test driver does it ([helm] test=island, own/ai/helm_law.cpp): ships of the human side with land ahead get a point beyond it.
--   "sweep"  : nothing is ordered; the mission's own AI sails ([helm] stat=1 writes HELM STAT lines every 60 s).
-- Train 1 (24.12): in a hidden autostart flight every ship, the player's side too, is led by the computer (leadingParty 8: HELM T 'human 0'
-- on all 7485 trace lines of helm_turns_fix) and that side's AI gives its ships a new attack-move every ~20 s (HELM T goal -2500 -9177 for
-- all 25 side-0 ships at t 33.2, again at 52-54 s); first guess: a NavigatorMoveToPos of this harness was overwritten, no test ship turned to
-- its point (base / fix / plant alike, 'HT TURN ... t -1.0'). 24.12 flights (hlm_t*_role): the orders do reach the ships (HELM T goal = the
-- HT ORDER point, held), and SetRoleAvailable(PLAYER_1) does not make a ship the player's (still 'human 0'). So each test ship is marked
-- with AddUntouchableUnit (HT_ROLE = true: also the role, off by default) and helm_law.cpp, with a [helm] test= key, counts marked ships as
-- the player's (keepsThrottle, islandTest): the side of the law the turns are about is then on in a hidden flight as well.
-- "HT ORDER <kind> <name> goal x z" names every point; judge.py turns checks that the C++ trace (trace=1, 'HELM T ... goal x z') shows that
-- goal on some ship, else the run is a HARNESS fault (no data), never a PASS or FAIL of the law.
-- rudmax: Ultra.HelmProbe does not exist in the game (no rudder for Lua): -1 = not measured (the C++ trace has the rudder: HELM T 'hull').
-- Heading = the bow (GetRotation y; before 24.12 the direction of the speed) (0 = +z, +pi/2 = +x); left = heading - pi/2 (game: nose +z, left -x).
HELMT = HELMT or { plan = HT_PLAN or "turns", log = 0 }
function HT_say(text) HELMT.log = HELMT.log + 1; if HELMT.log < 4000 then print("HT " .. text) end end
local function wrap(a) while a > math.pi do a = a - 2 * math.pi end while a < -math.pi do a = a + 2 * math.pi end return a end
local function kindOf(u)
	local t = u.Class and u.Class.Type
	if t == "Destroyer" then return "DD" elseif t == "Cruiser" then return "CA" elseif t == "BattleShip" then return "BB" elseif t == "MotherShip" then return "CV" end
	return nil
end
local function pos(u) local ok, p = pcall(GetPosition, u); if ok and p then return p end return nil end
-- the yaw rate of the game's law at full rudder (ships/turning.cpp yawRateOf with shipglobals TurnMultipliers 0/0.4, 0.5/1.5, 1/2)
local function yawMax(u, v)
	local c = u.Class; local top = c.MaxSpeed or 15; local rot = c.MaxRotAngle or 0.1
	local s = math.abs(v) / top
	local f = s <= 0.5 and (0.4 + (1.5 - 0.4) * s / 0.5) or (1.5 + (2.0 - 1.5) * math.min(1, (s - 0.5) / 0.5))
	return rot * s / f
end
local function probe(u)
	if Ultra and Ultra.HelmProbe then local ok, r = pcall(Ultra.HelmProbe, u); if ok and type(r) == "table" then return r end end
	return nil
end
function HT_track(s, now)
	local p = pos(s.u); if not p then return false end
	if s.last then
		local dt = now - s.lastT
		if dt > 0.05 then
			local vx, vz = (p.x - s.last.x) / dt, (p.z - s.last.z) / dt
			s.v = math.sqrt(vx * vx + vz * vz)
			if s.v > 0.5 then s.hv = math.atan2(vx, vz) end
			-- the bow, not the way: a ship going astern (the game backs up to a point behind it) has its speed 180 deg off its bow; the
			-- direction of the speed then 'pointed at the point' at once (train 1 harness: DD 180 'reached' while backing). Bow from GetRotation
			-- (degrees, x = sin, z = cos, as luaMoveCoordinate); the speed's direction only when the game gives no rotation
			local okr, r = pcall(GetRotation, s.u)
			if okr and type(r) == "table" and r.y then s.h = wrap(math.rad(r.y)); s.bow = true elseif s.hv then s.h = s.hv end
			s.last, s.lastT = p, now
		end
	else s.last, s.lastT = p, now end
	s.p = p
	return true
end
local function order(s, bearing, dist)
	local p = s.p
	s.goal = { ["x"] = p.x + dist * math.sin(bearing), ["y"] = 0, ["z"] = p.z + dist * math.cos(bearing) }
	pcall(NavigatorMoveToPos, s.u, s.goal)
	HT_say(string.format("ORDER %s %s goal %.0f %.0f", s.kind, s.name, s.goal.x, s.goal.z))
end
-- take a ship from the computer: its side's AI must not give it new orders (every ~20 s an attack-move) while the harness steers it
function HT_take(u, label)
	local a = pcall(AddUntouchableUnit, u)
	local r = "off"
	if HT_ROLE then r = tostring(pcall(SetRoleAvailable, u, EROLF_ALL, PLAYER_1)) end
	HT_say("TAKE " .. label .. " untouchable " .. tostring(a) .. " role " .. r)
end
local function startTurn(s, now, deg)
	s.turnDeg, s.t0 = deg, now
	local b = deg == 180 and wrap(s.h + math.pi) or wrap(s.h - math.pi / 2)
	order(s, b, HT_DIST or 8000)   -- 8 km (was 4): at 4 km a DD at 20 m/s chased the point round with a steady error of ~18 deg (proportional rudder), never within 5
	s.bear = b; s.reached = nil; s.over = 0; s.swings = 0; s.lastSign = nil; s.v0 = s.v; s.vmin = s.v; s.rudmax = -1; s.idealAng = 0; s.idealT = nil
	s.turned = 0; s.lastH = s.h; s.curve = {}
	s.need = math.abs(wrap(b - s.h))
	s.idealFull = s.need / math.max(1e-4, yawMax(s.u, s.v))
end
local function stepTurn(s, now, dt)
	local toGoal = math.atan2(s.goal.x - s.p.x, s.goal.z - s.p.z)
	local err = wrap(toGoal - s.h)
	s.vmin = math.min(s.vmin, s.v)
	s.idealAng = s.idealAng + yawMax(s.u, s.v) * dt
	if s.curve then table.insert(s.curve, { now - s.t0, s.idealAng }) end   -- nil once the bow pointed at the point (train 1 harness: "bad argument #1 to 'insert'" stopped every later turn)
	if not s.reached then s.turned = s.turned + math.abs(wrap(s.h - s.lastH)) end
	s.lastH = s.h
	local pr = probe(s.u); if pr and pr.rudder then s.rudmax = math.max(s.rudmax, math.abs(pr.rudder)) end   -- -1 stays: no probe in this game
	if math.floor((now - s.t0) * 2) % 4 == 0 then
		HT_say(string.format("TRACE %s %s t %.1f err %.1f v %.1f bow %.1f way %.1f%s", s.kind, s.name, now - s.t0, math.deg(err), s.v, math.deg(s.h), math.deg(s.hv or 0),
			pr and string.format(" rud %.2f lever %.2f thr %.2f want %.1f", pr.rudder or -9, pr.lever or -9, pr.throttle or -9, math.deg(pr.want or 0)) or ""))
	end
	if not s.reached then
		if math.abs(err) < math.rad(5) then
			s.reached = now - s.t0; s.lastSign = err >= 0 and 1 or -1
			-- the ideal: when the hard turn of the game's law at the speeds the ship really had would have turned as far as it did
			for _, c in ipairs(s.curve) do if c[2] >= s.turned then s.idealT = c[1]; break end end
			s.curve = nil
		end
	else
		local sign = err >= 0 and 1 or -1
		if math.abs(err) > math.rad(2) and sign ~= s.lastSign then s.swings = s.swings + 1; s.lastSign = sign end
		s.over = math.max(s.over, math.deg(math.abs(err)))
	end
	local done = (s.reached and now - s.t0 > s.reached + 25) or now - s.t0 > 300
	if done then
		local t = s.reached or -1
		local ideal = s.idealT or s.idealFull
		HT_say(string.format("TURN %s %s %d t %.1f ideal %.1f idealfull %.1f ratio %.2f over %.1f swings %d v0 %.1f vmin %.1f turned %.1f rudmax %.2f",
			s.kind, s.name, s.turnDeg, t, ideal, s.idealFull, (t > 0 and ideal > 0) and t / ideal or 99, s.over, s.swings, s.v0, s.vmin, math.deg(s.turned), s.rudmax))
	end
	return done
end
function HT_turnsTick(now, dt)
	if not HELMT.ships then
		if now < 20 then return end
		HELMT.ships = {}
		-- per kind the ship nearest the middle of the map (train 1 + 24.12: the first one found was the CV at x -40 km and the CA at -30 km,
		-- outside the map: the game moved their points onto the map's edge (HELM T goal -22000 ...), they never turned to them)
		local best = {}
		for _, party in ipairs({ Mission.Party, Mission.Party == PARTY_ALLIED and PARTY_JAPANESE or PARTY_ALLIED }) do
			if recon and recon[party] and recon[party].own then
				for _, list in pairs(recon[party].own) do
					for _, u in pairs(list) do
						local k = not u.Dead and kindOf(u); local p = k and pos(u)
						local far = p and math.max(math.abs(p.x), math.abs(p.z))
						if far and (not best[k] or far < best[k].far) then best[k] = { u = u, far = far } end   -- either side (24.12: the own side's only CV lay 47 km out)
					end
				end
			end
		end
		for _, k in ipairs({ "DD", "CA", "BB", "CV" }) do
			local u = best[k] and best[k].u
			if u and best[k].far > (HT_FAR or 20000) then   -- IJN20: every CV of both sides waits 41-47 km out (off the map): no turn of that kind
				HT_say(string.format("SKIP %s %s %.0f m from the middle (off the map)", k, string.gsub(u.Class.Name or "?", " ", "_"), best[k].far)); u = nil
			end
			if u then
				if IsInFormation and IsInFormation(u) then pcall(LeaveFormation, u) end
				pcall(SetInvincible, u, 1.0)
				local name = string.gsub(u.Class.Name or "?", " ", "_")
				HT_take(u, k .. " " .. name .. string.format(" %.0f m from the middle", best[k].far))
				table.insert(HELMT.ships, { u = u, kind = k, name = name, stage = 0 })
			end
		end
		HT_say("ships " .. #HELMT.ships)
	end
	for _, s in ipairs(HELMT.ships) do
		-- a ship lying still (no bow after two samples): first sent north to get way on. Train 3: this ran on the first sample, before any
		-- heading was known, so every ship was sent north: BB / CA 128 deg off their bow backed and filled (v0 2.3 at the 90 deg order)
		if not s.u.Dead and HT_track(s, now) and not s.h and s.v and s.stage == 0 then s.h = 0 end
		if not s.u.Dead and s.p and s.h then
			if s.stage == 0 then if HT_NOSTRAIGHT then s.st = now - 40 else order(s, s.h, 6000); s.st = now end; s.stage = 1
			elseif s.stage == 1 then if now - s.st > 45 then startTurn(s, now, 90); s.stage = 2 end
			elseif s.stage == 2 then if stepTurn(s, now, dt) then order(s, s.h, 6000); s.stage = 3; s.st = now end
			elseif s.stage == 3 then if now - s.st > 30 then startTurn(s, now, 180); s.stage = 4 end
			elseif s.stage == 4 then if stepTurn(s, now, dt) then s.stage = 5; HT_say("DONE " .. s.kind) end
			end
		end
	end
end
-- plan island: the C++ driver orders ships that are not led by the computer; in a hidden autostart there are none, so at 20 s up to 10
-- ships of the mission's side (not in a formation as followers, no submarines / landing ships: kindOf) are taken from the AI as above
function HT_islandTick(now, dt)
	if HELMT.island or now < 20 then return end
	HELMT.island = 0
	local party = Mission.Party
	if recon and recon[party] and recon[party].own then
		for _, list in pairs(recon[party].own) do
			for _, u in pairs(list) do
				if HELMT.island < 10 and not u.Dead and kindOf(u) and not (IsFormationFollower and IsFormationFollower(u)) then
					HELMT.island = HELMT.island + 1
					HT_take(u, "island " .. kindOf(u) .. " " .. string.gsub(u.Class.Name or "?", " ", "_"))
				end
			end
		end
	end
	HT_say("island ships " .. HELMT.island)
end
function HT_statsTick(now)
	if not HELMT.nextStats or now >= HELMT.nextStats then
		HELMT.nextStats = now + 60
		if Ultra and Ultra.HelmStats then local ok, r = pcall(Ultra.HelmStats); HT_say("STATS t " .. math.floor(now) .. " " .. tostring(r)) end
	end
end
function HT_think(this, msg)
	if msg ~= nil then return end
	local now = GameTime()
	local dt = HELMT.lastNow and now - HELMT.lastNow or 0.5
	HELMT.lastNow = now
	local ok, e = pcall(function()
		if HELMT.plan == "turns" then HT_turnsTick(now, dt) elseif HELMT.plan == "island" then HT_islandTick(now, dt) end
		HT_statsTick(now)
	end)
	if not ok and not HELMT.said then HELMT.said = true; HT_say("ERROR " .. tostring(e)) end
	SetWait(this, 0.1)
end
function HT_init(this) SetThink(this, "HT_think"); SetWait(this, 0.1); HT_say("start plan " .. HELMT.plan .. " mission " .. tostring(Mission and Mission.Name)) end
HT_innerStart = luaSmartStart
luaSmartStart = function(...)
	if not HELMT.script or HELMT.mission ~= Mission then HELMT.mission = Mission; HELMT.ships = nil; HELMT.script = CreateScript("HT_init") end
	if HT_innerStart then return HT_innerStart(...) end
end
