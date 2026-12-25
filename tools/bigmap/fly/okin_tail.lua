-- ==== bigmap flight tail (test package only): appended by tools/bigmap/fly/tail.py behind the table OKT (names from missions/<id>.json).
-- Plays the player's side of a staged big-map mission by ORDERS only, from what the side knows: the stage's own targets (they are on the map) and
-- the enemies its recon holds (recon[party].enemy). Modes (OKT.mode):
--   win       fair play, nothing helped:
--             battle stage: each formation leader / single warship goes for the nearest living target of the stage's objectives (a known enemy warship nearer
--             than OKT.threat comes first), stands at 0.8 of its gun range; formation members keep station and fire at the same target
--             quiet stage: the ships keep the mission's courses; nobody leaves the line unless an enemy is known near
--             destroyers and torpedo boats hunt a submarine the side has detected within OKT.hunt; carriers and own airfields keep one fighter squadron up,
--             send bombers at known ships / stage targets, and scouts (carrier planes, catapults) on a fan of search legs while nothing is known
--             transports stay with the mission's orders until stage OKT.land.stage, then sail to the nearest enemy base that can be taken and land
--   help      as win; what fair play leaves over is removed so that the LOGIC of every stage can be seen: one stage target every 10 s is taken away
--             from OKT.help_s s after its stage began (quiet stages: never), transports do not sink, a base not taken OKT.base_s s after a transport arrived changes hands. Every such
--             deed is a line "OKT FORCED ..."
--   noeffect  as help, but the targets of OKT.suppress (the names of the effects) are never attacked and never removed; a stage that waits for them is ended
--             by force after OKT.stage_s s: the later waves and the enemy's fire are then those WITHOUT the effects
--   ckpt      as help (the flight script starts the game again on the saved profile when checkpoint OKT.ckpt is there)
--   loss      the ships of the primary protect objectives (none: every own ship) are sunk one by one from 90 s on
--   soak      no orders at all, nothing helped
-- Lines, all with t = the mission clock of the MK lines (MK_Time, else since MK_Start):
--   OKT holds <unit|none> party <n> player <n>: the unit the mission gave the player (judge rule R14)
--   OKT start <log id> mode <m> own <n> foe <n> targets <n per stage>          OKT play stage <n> <pace> targets <alive>/<n>
--   OKT t <s> game <GameTime> stage <n> own <ships> <subs> <planes> <bases> foe <ships> <subs> <planes> <bases> known <n> left <stage targets alive>
--       hull <own mean %> <foe mean %> sel <name|none> ticks <think calls since the last line>            every 10 s of mission clock
--   OKT cam <unit> <type> t <s> (the pictures after it show this unit), OKT near <own> <enemy> <m> x<factor> t <s> (contact while the clock is compressed; the judge's R7)
--   OKT lost <own|foe> <name> <type>, OKT launch <base> <class> -> <target|cap|scout>, OKT hunt <ship> -> <sub>, OKT land <ship> <base>, OKT captured <base>
--   OKT FORCED <what>, OKT zero <name> (a target at 0 % hull that the game does not call Dead: once), OKT ERROR <text> ====
OKT.last, OKT.cmd, OKT.kill, OKT.air, OKT.ticks, OKT.stage, OKT.stage_t = -99, -99, -99, -99, 0, 0, 0
OKT.gone, OKT.had, OKT.arr, OKT.zero, OKT.sent, OKT.leg, OKT.saidland, OKT.hunted = {}, {}, {}, {}, {}, 0, {}, {}
OKT.isTr, OKT.isSup, OKT.gun = {}, {}, OKT.gun or {}
for _, n in ipairs(OKT.transports) do OKT.isTr[n] = true end
for _, n in ipairs(OKT.suppress) do OKT.isSup[n] = true end
OKT.WAR = { Destroyer = true, Cruiser = true, BattleShip = true, TorpedoBoat = true }
OKT.ESC = { Destroyer = true, TorpedoBoat = true }
OKT.SHIP = { "destroyer", "cruiser", "battleship", "mothership", "torpedoboat", "cargo", "landingship" }
OKT.AIR = { "fighter", "levelbomber", "divebomber", "torpedobomber", "reconplane", "kamikaze" }
OKT.BASE = { "airfield", "landfort", "shipyard", "commandbuilding" }

function OKTTime()
	if MK_Time then local ok, t = pcall(MK_Time); if ok and type(t) == "number" then return t end end
	return GameTime() - ((MKR and MKR.started and MKR.t0) or 0)
end
function OKTHp(u) local ok, h = pcall(GetHpPercentage, u); return ok and type(h) == "number" and h or 1 end
function OKTShip(u) local c = u.Class and u.Class.Type; return OKT.WAR[c] or c == "MotherShip" or c == "Cargo" or c == "LandingShip" or c == "Submarine" end
-- up = a target worth a shell: not Dead, not at 0 % hull, not ours (flight PW04 R5: a land battery at 0 % is not Dead, and every ship kept firing at it)
function OKTUp(u, foe)
	if not u or u.Dead then return false end
	if foe and u.Party == Mission.Party then return false end
	if OKTHp(u) <= 0.01 then
		if not OKT.zero[u.Name] then OKT.zero[u.Name] = true; print("OKT zero " .. tostring(u.Name)) end
		return false
	end
	return true
end
function OKTUnits(names, foe)
	local out = {}
	for _, n in ipairs(names or {}) do
		local u = MK_Unit and MK_Unit(n) or FindEntity(n)
		if OKTUp(u, foe) then table.insert(out, u) end
	end
	return out
end
function OKTDist(a, b) local ok, d = pcall(luaGetDistance, a, b); return ok and type(d) == "number" and d or 1e9 end
function OKTNearest(u, list, max)
	local best, bd = nil, max or 1e9
	for _, f in ipairs(list) do local d = OKTDist(u, f); if d < bd then best, bd = f, d end end
	return best, bd
end
-- what a side has (own) or what the player's side knows of the enemy (its recon table), by kind
function OKTRecon(party, rel, kinds)
	local out, r = {}, recon and recon[party] and recon[party][rel]
	for _, k in ipairs(kinds) do for _, u in pairs(r and r[k] or {}) do if type(u) == "table" and not u.Dead then table.insert(out, u) end end end
	return out
end
function OKTFoe() return Mission.Party == PARTY_JAPANESE and PARTY_ALLIED or PARTY_JAPANESE end
function OKTTargets(n)
	local s = OKT.stages[n]; if not s then return {} end
	local out = {}
	-- a base that turned neutral is done (WW2OKIN R1: the headquarters was neutral before stage 5, and the whole fleet lay off it for 15 minutes in place of going for Yamato)
	for _, u in ipairs(OKTUnits(s.targets, true)) do if u.Party == OKTFoe() and not (OKT.mode == "noeffect" and OKT.isSup[u.Name]) then table.insert(out, u) end end
	return out
end
function OKTQuiet() local s = OKT.stages[OKT.stage]; return s and s.pace == "quiet" end

-- ---------------------------------------------------------------- ships
function OKTFire(u, f)
	pcall(UnitFreeAttack, u); pcall(TorpedoEnable, u, true)
	if f then pcall(SetFireTarget, u, f) end
end
function OKTShips(own, targets, foes, subs)
	for _, u in ipairs(own) do
		local ty = u.Class and u.Class.Type
		if OKT.WAR[ty] and not OKT.isTr[u.Name] then
			local sub, sd = nil, nil
			if OKT.ESC[ty] then sub, sd = OKTNearest(u, subs, OKT.hunt) end
			if sub then
				if OKT.hunted[u.Name] ~= sub.Name then OKT.hunted[u.Name] = sub.Name; print(string.format("OKT hunt %s -> %s %.0f m", u.Name, tostring(sub.Name), sd)) end
				if IsInFormation(u) then pcall(LeaveFormation, u) end
				pcall(UnitFreeAttack, u); pcall(NavigatorAttackMove, u, sub, {})
			else
				local reach = (OKT.gun[u.Name] or 0) > 0 and OKT.gun[u.Name] * 0.8 or OKT.stand
				local f, d = OKTNearest(u, foes, OKT.threat)
				if not f and not OKTQuiet() then f, d = OKTNearest(u, targets) end
				if not f then f, d = OKTNearest(u, foes, OKTQuiet() and OKT.threat or nil) end
				if f then
					local lead = GetFormationLeader(u)
					if IsInFormation(u) and lead and lead ~= u and not lead.Dead then OKTFire(u, d < reach * 1.25 and f or nil)
					elseif d > reach then pcall(UnitFreeAttack, u); pcall(NavigatorAttackMove, u, f, {})
					else OKTFire(u, f); if not OKTShip(f) then pcall(NavigatorStop, u) end end
				end
			end
		elseif ty == "Submarine" then
			local f = OKTNearest(u, foes, 12000)
			if f then pcall(UnitFreeAttack, u); pcall(NavigatorAttackMove, u, f, {}) end
		end
	end
end

-- ---------------------------------------------------------------- aircraft
-- the next search leg: a fan of 8 bearings round the ship, first to the enemy's side (OKT.search = {x, z} of the JSON, else the middle of the stage's targets)
function OKTLeg(u)
	local p = GetPosition(u); local q = OKT.search
	local a = q and math.atan2(q[1] - p.x, q[2] - p.z) or 0
	local step = ({ 0, 1, -1, 2, -2, 3, -3, 4 })[math.mod(OKT.leg, 8) + 1]; OKT.leg = OKT.leg + 1
	a = a + step * math.pi / 6
	local bx, bz = OKT.border[1] - 1500, OKT.border[2] - 1500
	return { x = math.max(-bx, math.min(bx, p.x + math.sin(a) * OKT.leg_m)), y = 600, z = math.max(-bz, math.min(bz, p.z + math.cos(a) * OKT.leg_m)) }
end
function OKTPick(b, types)                                   -- a stock row of the wished types with planes in it
	local st = GetProperty(b, "Stock")
	for _, ty in ipairs(types) do
		for _, s in pairs(type(st) == "table" and st or {}) do
			local c = s.classid and VehicleClass[s.classid]
			if c and c.Type == ty and (s.count or 0) > 0 then return s.classid, ty end
		end
	end
	return nil
end
function OKTBases(all, foes, subs)
	local ships, targets = {}, {}                             -- a ship of the objectives counts for the planes only when the side has found it (foes, subs); a place on land is on the map
	for _, f in ipairs(all) do if not OKTShip(f) then table.insert(targets, f) end end
	for _, f in ipairs(subs) do table.insert(ships, f) end
	for _, f in ipairs(foes) do table.insert(ships, f) end
	for _, b in ipairs(OKTRecon(Mission.Party, "own", { "mothership", "airfield" })) do
		local n, sq = luaGetSlotsAndSquads(b)
		local cap = 0
		for _, s in pairs(sq or {}) do
			if s and not s.Dead and s.Class then
				if s.Class.Type == "Fighter" then cap = cap + 1
				else
					local ammo = GetProperty(s, "ammoType")
					local list = ammo == AMMO_TORPEDO and ships or (table.getn(targets) > 0 and targets or ships)          -- bombs go to the places on land first (O3: the headquarters stood at 2 % and healed while every plane flew at the Yamato force)
					if ammo ~= 0 and UnitGetAttackTarget(s) == nil then
						local f = OKTNearest(s, list)
						if f then OKT.sent[s.ID] = f.Name; PilotSetTarget(s, f)
						elseif not OKT.sent[s.ID] then OKT.sent[s.ID] = "leg"; PilotMoveTo(s, OKTLeg(b)) end
					end
				end
			end
		end
		if n and n < (GetProperty(b, "NumSlots") or 4) and IsReadyToSendPlanes(b) then
			local cls, ty, what
			if cap == 0 then cls, ty = OKTPick(b, { "Fighter" }); what = "cap" end
			local both = table.getn(ships) > 0 and table.getn(targets) > 0; OKT.turn = (OKT.turn or 0) + 1
			if not cls and table.getn(ships) > 0 and not (both and math.mod(OKT.turn, 2) == 0) then cls, ty = OKTPick(b, both and { "TorpedoBomber" } or { "TorpedoBomber", "DiveBomber", "LevelBomber" }); what = "ships" end
			if not cls and table.getn(targets) > 0 and not OKTQuiet() then cls, ty = OKTPick(b, { "DiveBomber", "LevelBomber" }); what = "land" end
			if not cls and table.getn(ships) == 0 and (n or 0) < 3 then cls, ty = OKTPick(b, { "SmallReconPlane", "LargeReconPlane", "DiveBomber", "TorpedoBomber" }); what = "scout" end
			if cls then
				local slot = LaunchSquadron(b, cls, 3)
				print(string.format("OKT launch %s %s -> %s slot %s", tostring(b.Name), tostring(ty), what, tostring(slot)))
			end
		end
	end
end
function OKTCatapults(own)                                   -- the float planes of cruisers and battleships look round while the enemy is not found
	for _, u in ipairs(own) do
		local ok, n = pcall(GetCatapultStock, u)
		if ok and type(n) == "number" then
			local p = GetLastCatapulted(u)
			if p and not p.Dead then
				if not OKT.sent[p.ID] then OKT.sent[p.ID] = "leg"; PilotMoveTo(p, OKTLeg(u)); print("OKT launch " .. u.Name .. " catapult -> scout") end
			elseif n > 0 and not OKT.sent["cat" .. u.Name] then OKT.sent["cat" .. u.Name] = true; ShipUseCatapult(u); return end          -- one ship at a time
		end
	end
end

-- ---------------------------------------------------------------- transports
function OKTLand(t)
	if table.getn(OKT.transports) == 0 or OKT.stage < OKT.land.stage then return end
	local open = OKTUnits(OKT.land.bases, true)
	for _, u in ipairs(OKTUnits(OKT.transports)) do
		local b, d = OKTNearest(u, open)
		if b then
			if d < 2500 then OKT.arr[b.Name] = OKT.arr[b.Name] or t end
			if d < 1500 then
				local ok, r = pcall(StartLanding2, u)
				local k = u.Name .. b.Name; if not OKT.saidland[k] then OKT.saidland[k] = true; print(string.format("OKT land %s %s %.0f m: %s %s", u.Name, b.Name, d, tostring(ok), tostring(r))) end
				if not (ok and type(r) == "number" and r >= 0) then pcall(NavigatorMoveToPos, u, GetPosition(b)) end
			else
				if IsInFormation(u) then pcall(LeaveFormation, u) end
				pcall(NavigatorMoveToRange, u, b)
			end
			if OKT.helps and OKT.arr[b.Name] and t - OKT.arr[b.Name] > OKT.base_s and b.Party ~= Mission.Party then
				print("OKT FORCED base " .. b.Name); OKT.had[b.Name] = "forced"; pcall(SetParty, b, Mission.Party)
			end
		end
	end
end

-- ---------------------------------------------------------------- help and loss
function OKTKill(u, why)
	print(string.format("OKT FORCED kill %s (%s)", tostring(u.Name), why))
	if OKTShip(u) then Kill(u) else AddDamage(u, 100000000) end   -- a building: as the game's own checkpoint loader takes it away
end
function OKTHelp(t, targets)
	local age = t - OKT.stage_t
	if OKTQuiet() or age < OKT.help_s then return end
	if t - OKT.kill < 10 then return end
	local u = targets[1]
	if u then OKT.kill = t; OKTKill(u, string.format("stage %d, %.0f s old", OKT.stage, age)); return end
	-- nothing of its targets is up, or they are the ones "noeffect" spares: a stage that still runs is ended by the runtime's own function
	if OKT.mode == "noeffect" and age >= OKT.stage_s and MKR and MKR.endStage and MKR.stages[OKT.stage] and MKR.stages[OKT.stage].status == "run" and OKT.stages[OKT.stage].sup then
		OKT.kill = t; print("OKT FORCED stage " .. OKT.stage .. " done (its suppression targets are spared)"); MKR.endStage(OKT.stage, MKR.now())
	end
end
function OKTLoss(t)
	if t < 90 or t - OKT.kill < 10 then return end
	local u = OKTUnits(OKT.victims)[1]
	if u then OKT.kill = t; OKTKill(u, "loss") end
end

-- ---------------------------------------------------------------- the picture of a stage: the player's unit = an own ship near the stage's targets, never a group's leader
-- (the runtime gives no scripted course to a leader the player has selected)
function OKTLook(own, targets)
	local best, bd = nil, 1e9
	for _, u in ipairs(own) do
		if OKT.WAR[u.Class and u.Class.Type] and not OKT.leaders[u.Name] and not OKT.isTr[u.Name] then
			local _, d = OKTNearest(u, targets); if not best or d < bd then best, bd = u, d end
		end
	end
	if not best then for _, u in ipairs(own) do if not best and OKTShip(u) then best = u end end end    -- only leaders left
	OKT.want, OKT.tries = best, 0
end
function OKTSame(a, b) return a ~= nil and b ~= nil and (a == b or (a.ID ~= nil and a.ID == b.ID)) end
function OKTSelect()                                         -- the game may refuse a selection for a while (intro, narrative): asked again at each look, 20 times
	local u = OKT.want
	if not OKT.select or not u or u.Dead or OKT.tries >= 20 then return end      -- a real player holds a ship too; it must be no group leader, else the runtime skips that group's courses (WW2OKIN starts with Tennessee, leader of TF54)
	local ok, s = pcall(GetSelectedUnit)
	if ok and OKTSame(s, u) then if OKT.tries > 0 and OKT.tries < 20 then print("OKT selected " .. u.Name .. " after " .. OKT.tries); OKT.tries = 20 end; return end
	OKT.tries = OKT.tries + 1; pcall(SetRoleAvailable, u, EROLF_ALL, PLAYER_1)
	local okS, e = pcall(SetSelectedUnit, u)
	if OKT.tries == 1 or OKT.tries == 20 then print(string.format("OKT select %s try %d: %s %s", u.Name, OKT.tries, tostring(okS), tostring(e))) end
end
-- the camera (the pictures of the stages): in turn on the selected ship, a target of the stage, the nearest known enemy, an own carrier / plane; every OKT.cam_s s. It changes nothing in the fight
-- NOT in a quiet stage: it is the game's film camera, and the engine refuses SetTimeCompression while a film shows (flight T4: "TIMECOMP x1 (x4 refused: film)"):
-- there the view goes back to the player's own unit, whose picture (with the HUD) is the stage's picture
function OKTCam(t)
	if OKTQuiet() or (OKT.mark and MKR.cpDone) then                          -- (tail.py --mark, never set on the A40: a checkpoint saved into a battle stage: the film would refuse the mark's x7 for good)
		if not OKT.camoff then
			OKT.camoff = true
			OKTLook(OKTRecon(Mission.Party, "own", OKT.SHIP), OKTTargets(OKT.stage)); local u = OKT.want      -- no group leader: the runtime gives a leader the player holds no scripted course
			if u then local o, e = pcall(SetSelectedUnit, u); print("OKT cam off, view of " .. tostring(u.Name) .. " " .. tostring(o) .. " " .. tostring(e)) end
			pcall(EnableInput, true)
		end
		return
	end
	OKT.camoff = false
	if OKT.cam_s <= 0 or t - (OKT.cam or -99) < OKT.cam_s or t - OKT.stage_t < 2 then return end
	OKT.cam = t; OKT.shot = (OKT.shot or -1) + 1
	local list, w = {}, OKT.want
	if not w or w.Dead then w = OKTRecon(Mission.Party, "own", OKT.SHIP)[1] end
	if w then table.insert(list, w) end
	local g = OKTTargets(OKT.stage); if g[1] then table.insert(list, w and OKTNearest(w, g) or g[1]) end
	local f = OKTRecon(Mission.Party, "enemy", OKT.SHIP); if f[1] then table.insert(list, w and OKTNearest(w, f) or f[1]) end
	local c = OKTRecon(Mission.Party, "own", OKT.AIR)[1] or OKTRecon(Mission.Party, "own", { "mothership" })[1]; if c then table.insert(list, c) end
	local n = table.getn(list); if n == 0 then return end
	local u = list[math.mod(OKT.shot, n) + 1]; local ty = u.Class and u.Class.Type or "?"
	local dist = ({ BattleShip = 260, MotherShip = 280, Cruiser = 210, Destroyer = 140, TorpedoBoat = 60, Submarine = 110, Cargo = 180, LandingShip = 150 })[ty] or (OKTShip(u) and 200 or (u.Class and u.Class.Type and string.find(ty, "Plane") or string.find(ty, "Bomber") or ty == "Fighter") and 60 or 300)
	local ok, e = pcall(luaCamOnTargetFree, u, 14, 130 + math.mod(OKT.shot, 4) * 25, dist, false, "noupdate", 1); pcall(EnableInput, true)
	print(string.format("OKT cam %s %s t %.0f%s", tostring(u.Name), ty, t, ok and "" or " FAILED " .. tostring(e)))
end
-- the judge's own measure of a contact: the clock runs compressed and a detected enemy is within the stage's contact range of one of ours
-- battle stages, every 60 s: what stands of the stage's targets, its hull and the nearest warship: tells why a target does not fall (O2: all of stage 1 had to be FORCED)
function OKTAim(u) local ok, a = pcall(UnitGetAttackTarget, u); return ok and a and tostring(a.Name) or "none" end
function OKTTargetLines(t)
	if OKTQuiet() or t - (OKT.tl or -99) < 60 then return end
	OKT.tl = t
	local war = {}; for _, u in ipairs(OKTRecon(Mission.Party, "own", OKT.SHIP)) do if u.Class and OKT.WAR[u.Class.Type] then table.insert(war, u) end end
	for _, f in ipairs(OKTTargets(OKT.stage)) do
		local u, d = OKTNearest(f, war); local ok, h = pcall(GetHpPercentage, f); local n = 0
		for _, w in ipairs(war) do if OKTDist(w, f) < OKT.stand then n = n + 1 end end
		print(string.format("OKT target %s side %s hull %s nearest %s %.0f m aims at %s, %d ships within the stand-off distance t %.0f", tostring(f.Name), tostring(f.Party), ok and h and string.format("%.0f", h * 100) or "?", u and tostring(u.Name) or "none", u and d or 0, u and OKTAim(u) or "-", n, t))
	end
end
function OKTNear(t)
	if type(GetTimeCompression) ~= "function" or not OKTQuiet() or t - (OKT.nearsaid or -99) < 30 then return end
	local ok, f = pcall(GetTimeCompression); if not ok or type(f) ~= "number" or f <= 1 then return end
	local r = OKT.stages[OKT.stage].range or 9000
	local own = OKTRecon(Mission.Party, "own", OKT.SHIP)
	for _, e in ipairs(OKTRecon(Mission.Party, "enemy", { "submarine" })) do local u, d = OKTNearest(e, own, r); if u then OKT.nearsaid = t; print(string.format("OKT near %s %s %.0f x%g t %.0f", u.Name, tostring(e.Name), d, f, t)); return end end
	for _, e in ipairs(OKTRecon(Mission.Party, "enemy", OKT.SHIP)) do local u, d = OKTNearest(e, own, r); if u then OKT.nearsaid = t; print(string.format("OKT near %s %s %.0f x%g t %.0f", u.Name, tostring(e.Name), d, f, t)); return end end
end

-- where the group leaders are, every 60 s: tells a fleet that stands still from one that sails (R2: Task Force 54 stood for 400 s in the quiet stage)
function OKTPos(t)
	if t - (OKT.posT or -99) < 60 then return end
	OKT.posT = t
	local l, who = "", {}
	for n, _ in pairs(OKT.leaders) do table.insert(who, n) end
	for n, _ in pairs(OKT.foeleaders or {}) do table.insert(who, n) end            -- the enemy's too: R6, Yamato stood 12 km off for 700 s and the log could not say where
	for _, n in ipairs(who) do
		local u = MK_Unit and MK_Unit(n) or FindEntity(n)
		if u and not u.Dead and OKTShip(u) then
			local p = GetPosition(u); local q = OKT.at and OKT.at[n]
			local ok, c = pcall(GetProperty, u, "unitcommand"); local okv, v = pcall(GetEntitySpeed, u); local okm, vm = pcall(GetShipMaxSpeed, u)
			l = l .. string.format(" %s %.0f %.0f %.1fm/s of %s %s", n, p.x, p.z, q and math.sqrt((p.x - q.x) * (p.x - q.x) + (p.z - q.z) * (p.z - q.z)) / math.max(1, t - q.t) or 0, tostring(okv and v) .. "/" .. tostring(okm and vm), ok and tostring(c) or "?")
			OKT.at = OKT.at or {}; OKT.at[n] = { x = p.x, z = p.z, t = t }
		end
	end
	print(string.format("OKT pos%s t %.0f", l, t))
end

function OKTCount(p) return table.getn(OKTRecon(p, "own", OKT.SHIP)), table.getn(OKTRecon(p, "own", { "submarine" })), table.getn(OKTRecon(p, "own", OKT.AIR)), table.getn(OKTRecon(p, "own", OKT.BASE)) end
function OKTHull(names)
	local s, n = 0, 0
	for _, x in ipairs(names) do local u = MK_Unit and MK_Unit(x) or FindEntity(x); if u then n = n + 1; if not u.Dead then s = s + OKTHp(u) end end end
	return n > 0 and 100 * s / n or 0
end
function OKTLost()                                          -- units that were there and are now Dead; false = the mission is being taken down (over half of all at once: flight F1, 76 "losses" in the look after its end)
	local new, up = {}, 0
	for side, names in pairs({ own = OKT.own, foe = OKT.foe }) do
		for _, n in ipairs(names) do
			local u = OKT.gone[n]
			if u == nil then u = MK_Unit and MK_Unit(n) or FindEntity(n); if u and not u.Dead then OKT.gone[n] = u; up = up + 1 end
			elseif u and u.Dead then OKT.gone[n] = false; table.insert(new, string.format("OKT lost %s %s %s t %.0f", side, n, tostring(u.Class and u.Class.Type), OKTTime()))
			elseif u then up = up + 1 end
		end
	end
	if table.getn(new) > 10 and table.getn(new) > up then OKT.over = true; print("OKT end of the world"); return false end
	for _, l in ipairs(new) do print(l) end
	return true
end

-- what the MISSION gave the player: read before this tail selects a unit itself, which would hide a mission that starts without one (25.12.2026: four did, the judge
-- passed them). Up to 2 s: the game may refuse a selection for a moment. false = still asking
function OKTHolds()
	if OKT.held then return true end
	local t = OKTTime(); OKT.held0 = OKT.held0 or t
	local ok, s = pcall(GetSelectedUnit); if not ok or not s or s.Dead then s = nil end
	if not s and t - OKT.held0 < 2 then return false end
	OKT.held = true
	print(string.format("OKT holds %s party %s player %s t %.0f", s and tostring(s.Name) or "none", s and tostring(s.Party) or "-", tostring(Mission.Party), t))
	return true
end
function OKTTick()
	if OKT.over or not (MKR and MKR.started) then return end                 -- the mission's intro still runs
	local t = OKTTime(); OKT.ticks = OKT.ticks + 1
	if not OKT.begun then
		for k, v in pairs(OKT.set or {}) do Mission[k] = v; print("OKT set " .. k .. " " .. tostring(v)) end
		OKT.begun = true; OKT.helps = OKT.mode == "help" or OKT.mode == "noeffect" or OKT.mode == "ckpt"
		local c = ""; for _, s in ipairs(OKT.stages) do c = c .. " " .. table.getn(s.targets) end
		print(string.format("OKT start %s mode %s own %d foe %d targets%s t %.0f", OKT.id, OKT.mode, table.getn(OKT.own), table.getn(OKT.foe), c, t))
	end
	local now = MK_Stage()
	if now ~= OKT.stage and now > 0 then
		OKT.stage, OKT.stage_t, OKT.cmd, OKT.air, OKT.look = now, t, -99, -99, true; OKT.sent = {}; OKT.shot = -1; OKT.camlast = OKT.cam or OKT.camlast; OKT.cam = -99
		print(string.format("OKT play stage %d %s targets %d/%d t %.0f", now, tostring(OKT.stages[now] and OKT.stages[now].pace), table.getn(OKTTargets(now)), OKT.stages[now] and table.getn(OKT.stages[now].targets) or 0, t))
	end
	local play = not Mission.EndMission and not MKR.ended and OKT.mode ~= "soak"
	if t - OKT.last >= 10 or t < OKT.last then
		if not OKTLost() then return end
		local a1, a2, a3, a4 = OKTCount(Mission.Party); local b1, b2, b3, b4 = OKTCount(OKTFoe())
		local ok, sel = pcall(GetSelectedUnit)
		print(string.format("OKT t %.0f game %.1f stage %d own %d %d %d %d foe %d %d %d %d known %d left %d hull %.0f %.0f sel %s ticks %d", t, GameTime(), OKT.stage, a1, a2, a3, a4, b1, b2, b3, b4,
			table.getn(OKTRecon(Mission.Party, "enemy", OKT.SHIP)) + table.getn(OKTRecon(Mission.Party, "enemy", { "submarine" })), table.getn(OKTTargets(OKT.stage)),
			OKTHull(OKT.own), OKTHull(OKT.foe), ok and sel and tostring(sel.Name) or "none", OKT.ticks))
		OKT.last, OKT.ticks = t, 0
		for _, n in ipairs(OKT.land.bases) do local b = FindEntity(n); if b and b.Party == Mission.Party and not OKT.had[n] then OKT.had[n] = "landed"; print("OKT captured " .. n) end end
	end
	if OKT.mark and MKR.cpDone then                                          -- Windows, a chain of starts: a line in guest64.log says "saved, close the game now" (tail.py --mark)
		OKT.markT = OKT.markT or t
		if t - OKT.markT >= 15 and SetTimeCompression(7) == 7 then OKT.mark = nil; SetTimeCompression(1); print(string.format("OKT mark t %.0f", t)) end
	end
	OKTPos(t); OKTNear(t); OKTTargetLines(t)
	if not OKTHolds() then return end                                       -- no selection, no camera, no order before that is known
	OKTSelect(); OKTCam(t)
	if not play then return end
	if OKT.mode == "loss" then OKTLoss(t); return end
	if t - OKT.cmd >= 20 then
		OKT.cmd = t
		local own, targets = OKTRecon(Mission.Party, "own", OKT.SHIP), OKTTargets(OKT.stage)
		local subs_own = OKTRecon(Mission.Party, "own", { "submarine" }); for _, u in ipairs(subs_own) do table.insert(own, u) end
		local foes, subs = OKTRecon(Mission.Party, "enemy", OKT.SHIP), OKTRecon(Mission.Party, "enemy", { "submarine" })
		-- the guns fire by themselves at what is in range: spared targets must also not die of that (flight N3: all eight batteries did)
		if OKT.mode == "noeffect" then for _, u in ipairs(OKTUnits(OKT.suppress, true)) do pcall(SetInvincible, u, 0.5) end end
		if OKT.helps then for _, u in ipairs(OKTUnits(OKT.transports)) do pcall(SetInvincible, u, 0.5) end end
		if OKT.look then OKT.look = false; OKTLook(own, targets) end
		OKTShips(own, targets, foes, subs)
		OKTLand(t)
		OKTBases(targets, foes, subs)
		if table.getn(foes) == 0 then OKTCatapults(own) end
	end
	if OKT.helps then OKTHelp(t, OKTTargets(OKT.stage)) end
end
OKT.inner = _G[OKT.think]
_G[OKT.think] = function(this, msg)
	local ok, e = pcall(OKTTick); if not ok and not OKT.said then OKT.said = true; print("OKT ERROR " .. tostring(e)) end
	return OKT.inner(this, msg)
end
