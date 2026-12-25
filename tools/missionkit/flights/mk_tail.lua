-- ==== missionkit flight (test package only): appended to a compiled mission's script behind mkt_head.lua (MKT, written by mk_compile.py) and
-- MKT.mode = "win" | "loss" | "soak" (MISSIONKIT.sh). Fair play is only "soak"; "win" and "loss" test the mission's LOGIC in the game:
--   win   own ships attack the nearest enemy, transports sail to the bases and land (StartLanding2). Help: transports do not sink; the targets of the
--         destroy objectives and the enemies get Kill()ed one by one, 240 s after they came. A base that is still not taken 420 s after a transport
--         arrived is given to the player's side and named "MKT FORCED <base>": the judge does not count it as a capture.
--         A mission without bases (MKT.fair): nothing is helped, the own ships fight it out: at the nearest enemy (MKT.prio first, until
--         Mission.<MKT.prio_until>), no nearer than
--         MKT.stand m, a ship below MKT.retire hull goes out of the fight, and from stage MKT.go.stage on they sail to the point MKT.go.to.
--   loss  the transports (none: MKT.victims, the ships of the primary protect objectives) get Kill()ed from clock 90 s on, one every 10 s.
--   soak  own ships attack the nearest enemy, transports keep the mission's orders; nothing is helped or hindered.
-- Lines: "OKT holds <unit|none> party <n> player <n> t <s>" (the unit the mission gave the player), "MKT t <s> own a/n foe a/n transports a/n bases k/n" every 30 s, "MKT land ...", "MKT captured <base>", "MKT ERROR ...". The mission's own
-- lines ("MK <id> ...") say stages, waves, won, lost. ====
MKT.last, MKT.cmd, MKT.kill, MKT.seen, MKT.had, MKT.arr, MKT.sail = -99, -99, 0, {}, {}, {}, {}
MKT.isTr = {}
for _, n in ipairs(MKT.transports) do MKT.isTr[n] = true end
function MKTUnits(names)                       -- found again every time: waves come later, the dead go
	local out = {}
	for _, n in ipairs(names or {}) do
		local u = MK_Unit and MK_Unit(n) or FindEntity(n)
		if u and not u.Dead then table.insert(out, u) end
	end
	return out
end
function MKTNearest(u, list)
	local best, bd = nil, nil
	for _, f in ipairs(list) do local d = luaGetDistance(u, f); if d and (not bd or d < bd) then best, bd = f, d end end
	return best, bd
end
function MKTMine(b) return b.Party == Mission.Party end
-- a point for ship u at distance r from f, a little round it (never past the border: +-18000 is inside every map the tail flies)
function MKTStand(u, f, r, a)
	local pf, pu = GetPosition(f), GetPosition(u)
	local dx, dz = pu.x - pf.x, pu.z - pf.z
	local d = math.sqrt(dx * dx + dz * dz)
	if d < 1 then dx, dz, d = 0, 1, 1 end
	local c, s = math.cos(math.rad(a)), math.sin(math.rad(a))
	pu.x = math.max(-18000, math.min(18000, pf.x + (dx * c - dz * s) / d * r))
	pu.z = math.max(-18000, math.min(18000, pf.z + (dx * s + dz * c) / d * r))
	pcall(NavigatorMoveToPos, u, pu)
end
function MKTDuel(own, foe)
	local prio, to = MKTUnits(MKT.prio), nil
	if MKT.prio_until and Mission[MKT.prio_until] then prio = {} end
	if MKT.go and MK_Stage and MK_Stage() >= MKT.go.stage then to = FindEntity(MKT.go.to); if to and not MKT.gone then MKT.gone = true; print("MKT go " .. MKT.go.to) end end
	for i, u in ipairs(own) do
		local f, d = MKTNearest(u, prio)
		if not f or d > 12000 then f, d = MKTNearest(u, foe) end
		if IsInFormation and IsInFormation(u) then pcall(LeaveFormation, u) end
		pcall(UnitFreeFire, u); pcall(TorpedoEnable, u, true)
		if f then pcall(SetFireTarget, u, f) end
		if to then pcall(NavigatorMoveToPos, u, GetPosition(to))
		elseif f then
			local st = MKT.stand or 3500
			if MKT.retire and GetHpPercentage(u) < MKT.retire then
				if not u.MktOut then u.MktOut = true; print("MKT retire " .. u.Name) end
				MKTStand(u, f, 9000, 10)
			elseif d > st * 1.15 then MKTStand(u, f, st, 10)
			else MKTStand(u, f, st, (math.mod(i, 2) == 0) and 50 or -50) end
		end
	end
end
function MKTFight(own, foe)
	if MKT.fair then return MKTDuel(own, foe) end
	for _, u in ipairs(own) do
		if not MKT.isTr[u.Name] then
			local f, d = MKTNearest(u, foe)
			pcall(UnitFreeAttack, u); pcall(TorpedoEnable, u, true)
			local carrier = u.Class and u.Class.Type == "MotherShip"
			if f and not carrier and d < 15000 then
				if d > 4000 then
					if IsInFormation and IsInFormation(u) then pcall(LeaveFormation, u) end
					pcall(NavigatorAttackMove, u, f, {})
				else pcall(SetFireTarget, u, f) end
			end
		end
	end
end
-- the transport sails to the base; no 50 m nearer in 60 s = the other order (which of the two gets a ship close to a building is not known)
function MKTSail(u, b, d, t)
	local s = MKT.sail[u.Name]
	if not s or s.b ~= b.Name then s = { b = b.Name, d = d, t = t, n = 0 }; MKT.sail[u.Name] = s end
	if d < s.d - 50 then s.d, s.t = d, t elseif t - s.t > 60 then s.n, s.d, s.t = s.n + 1, d, t; print("MKT no progress " .. u.Name .. " to " .. b.Name .. string.format(" %.0f m", d)) end
	if math.mod(s.n, 2) == 0 then pcall(NavigatorMoveToRange, u, b) else pcall(NavigatorMoveToPos, u, GetPosition(b)) end
end
function MKTLand(t, bases)
	local open = {}
	for _, b in ipairs(bases) do if not MKTMine(b) then table.insert(open, b) end end
	for i, u in ipairs(MKTUnits(MKT.transports)) do
		pcall(SetInvincible, u, 0.5)
		local b, d = MKTNearest(u, open)
		if b then
			if d < 2500 then MKT.arr[b.Name] = MKT.arr[b.Name] or t end
			if d < 1500 then
				local ok, r = pcall(StartLanding2, u)
				print(string.format("MKT land %s at %s %.0f m: %s %s", u.Name, b.Name, d, tostring(ok), tostring(r)))
				if not (ok and type(r) == "number" and r >= 0) then MKTSail(u, b, d, t) end
			else
				if IsInFormation and IsInFormation(u) then pcall(LeaveFormation, u) end
				MKTSail(u, b, d, t)
			end
			if MKT.arr[b.Name] and t - MKT.arr[b.Name] > 420 and not MKTMine(b) then
				print("MKT FORCED " .. b.Name); MKT.had[b.Name] = "forced"; pcall(SetParty, b, Mission.Party)
			end
		end
	end
end
-- what the MISSION gave the player: read before this tail selects a unit itself, which would hide a mission that starts without one (25.12.2026: four did, the judge
-- passed them). Up to 2 s: the game may refuse a selection for a moment. false = still asking
function MKTHolds()
	if MKT.held then return true end
	local t = GameTime(); MKT.held0 = MKT.held0 or t
	local ok, s = pcall(GetSelectedUnit); if not ok or not s or s.Dead then s = nil end
	if not s and t - MKT.held0 < 2 then return false end
	MKT.held = true
	print(string.format("OKT holds %s party %s player %s t %.0f", s and tostring(s.Name) or "none", s and tostring(s.Party) or "-", tostring(Mission.Party), t))
	return true
end
function MKTTick()
	local t = GameTime()
	local own, foe, bases = MKTUnits(MKT.own), MKTUnits(MKT.foe), MKTUnits(MKT.bases)
	if not MKT.nb then MKT.nb = table.getn(bases); print("MKT start " .. MKT.id .. " mode " .. MKT.mode) end
	if MKR and MKR.started then MKTHolds() end
	local k = 0
	for _, b in ipairs(bases) do
		if MKTMine(b) then k = k + 1; if not MKT.had[b.Name] then MKT.had[b.Name] = "landed"; print("MKT captured " .. b.Name) end end
	end
	if t >= 60 and t - MKT.cmd >= 20 and not Mission.EndMission then
		MKT.cmd = t
		if MKT.mode ~= "loss" then MKTFight(own, foe) end
		if MKT.mode == "win" then MKTLand(t, bases) end
	end
	if t >= 90 and t - MKT.kill >= 10 and not Mission.EndMission then
		if MKT.mode == "loss" then
			local u = MKTUnits(MKT.victims or MKT.transports)[1]
			if u then MKT.kill = t; print("MKT kill " .. u.Name); Kill(u) end
		elseif MKT.mode == "win" and not MKT.fair then
			for _, l in ipairs({ MKTUnits(MKT.destroy), foe }) do
				for _, u in ipairs(l) do
					MKT.seen[u.Name] = MKT.seen[u.Name] or t
					if t - MKT.kill >= 10 and t - MKT.seen[u.Name] >= 240 then MKT.kill = t; print("MKT kill " .. u.Name); Kill(u) end
				end
			end
		end
	end
	if t - MKT.last >= 30 then
		MKT.last = t
		print(string.format("MKT t %.0f own %d/%d foe %d/%d transports %d/%d bases %d/%d", t, table.getn(own), table.getn(MKT.own), table.getn(foe),
			table.getn(MKT.foe), table.getn(MKTUnits(MKT.transports)), table.getn(MKT.transports), k, MKT.nb))
	end
end
MKT.inner = _G[MKT.think]
_G[MKT.think] = function(this, msg)
	local ok, e = pcall(MKTTick); if not ok and not MKT.said then MKT.said = true; print("MKT ERROR " .. tostring(e)) end
	return MKT.inner(this, msg)
end
