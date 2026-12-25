-- ==== missionkit stage runtime (tools/missionkit/runtime/mk_stages.lua) - Lua 5.1, inlined into a compiled mission script by mk_compile.py ====
-- Driven by the generated data table MK (missions/<id>.json -> mk_compile.py): MK.id, MK.groups, MK.objectives, MK.stages, MK.hooks.
-- The mission calls:
--   MK_BuildObjectives()  -> the game's Mission.Objectives table (levels / numbers / ID / Text = lockit key / scores) from MK.objectives
--   MK_Start()            once, when the mission's phase 1 begins (after the intro)
--   MK_Tick()             from its objective checker (every MissionObjectiveCheckerDelay s); everything inside runs under pcall
--   MK_End(won)           from its win / loss functions (log line only)
--   MK_Stage(), MK_StageDone(n), MK_Unit(name), MK_GroupUnits(id), MK_Leader(id), MK_Spawned(id)
-- Conditions (stage start / end, wave at): { t = s } seconds since the base time (stage start: the previous stage's end or MK_Start; stage
-- end and waves: the stage's start), { after = n, delay = s } stage n done s seconds ago, { when = function } true, { any = {...} }, { all = {...} }.
-- A wave still comes at its time when its stage ends earlier; with call_off = true in the stage the waves that have not come when it ends stay away, but for a wave
-- with after_end = true.
-- Orders of a stage (at its start): { group, path, mode = "circle"|"simple" } sail a path (leader; the others are in its formation),
-- { group, follow = other, offset = {dx, dz} } keep the leader at the other group's leader + offset (re-issued every 20 s),
-- { group, path, wait_for = escort, margin = m, max_hold = 900, text = key } sail the path but never be nearer its end than the escort's leader
--   + margin, until the escort is within margin + 1000 m of that end or one wait has lasted max_hold s ("open": no more waiting).
-- Pace (stage: pace = "battle" | "quiet", quiet = { factor, contact_range, calm_s, safety, scout_range }): while only quiet stages run and there is no contact, the
--   game runs factor times faster (native SetTimeCompression); see "pace" below. Checkpoints (stage: checkpoint = n): saved when the stage starts,
--   MK_Start() loads a saved one and goes on in that stage; hooks save / load carry the script's own state; see "checkpoints" below.
--   Effects (MK.effects): the script's function apply(id, dead, total) each time more of the named targets are dead. Hook units(group, names)
--   gives the names a wave brings now. MK_Time() = mission clock (goes on across a load), MK_HasCheckpoint() = its number or nil, before MK_Start.
-- Hook busy() -> true: the script knows of something to do that is no contact (a fight with guns on land): a quiet stage runs at normal speed.
-- Hook next_unit(lost) -> the unit the player goes on with when his own is lost.
-- Scripted orders skip a leader the player has selected (the player's command wins). Log lines for tests (print -> engine log):
--   MK <id> init | stage <n> start | stage <n> done | wave <group> [n units] | wave <group> delayed|skipped | hold|resume|open <group> |
--   status t <s> stage <n> ... (every 60 s) | won | lost | ERROR <where>: <message> (once per place)
--   and, only in missions with the new fields: pace <battle|quiet> stage <n> t <s> | timecomp x<f> on|off <reason> t <s> | timecomp none t <s> |
--   contact <unit> <ship|sub|plane|hit> <m> t <s> | checkpoint <n> saved|loaded stage <n> t <s> | effect <id> <dead>/<total> <answer> t <s> |
--   restored <...> (after a load)

MKR = { started = false, t0 = 0, stages = {}, waves = {}, spawned = {}, units = {}, follow = {}, gates = {}, said = {}, errs = {},
	lastFollow = -999, lastGate = -999, lastStatus = -999, ended = nil,
	tc = { on = false }, effects = {}, dead = {}, known = {}, party0 = {}, orders = {}, lastEffect = -999 }

function MKR.log(s)
	print("MK " .. tostring(MK and MK.id or "?") .. " " .. s)
end

function MKR.err(where, e)
	if not MKR.errs[where] then
		MKR.errs[where] = true
		MKR.log("ERROR " .. tostring(where) .. ": " .. tostring(e))
	end
end

function MKR.call(where, f, ...)
	if type(f) ~= "function" then return nil end
	local ok, a, b = pcall(f, ...)
	if not ok then MKR.err(where, a); return nil end
	return a, b
end

function MKR.hook(name, ...)
	if not name or name == "" then return nil end
	local f = _G[name]
	if type(f) ~= "function" then MKR.err("hook " .. tostring(name), "not a function"); return nil end
	return MKR.call("hook " .. name, f, ...)
end

function MKR.now()
	local ok, t = pcall(GameTime)
	if ok and type(t) == "number" then return t end
	return 0
end

function MKR.alive(u)
	return u ~= nil and type(u) == "table" and not u.Dead
end

-- an entity by scene name: a unit a wave spawned, else the scene's (nil when it does not exist or is still hidden)
function MK_Unit(name)
	if name == nil then return nil end
	local u = MKR.spawned[name]
	if u then return u end
	local ok, e = pcall(FindEntity, name)
	if ok then return e end
	return nil
end

function MK_GroupUnits(id)
	local g = MK.groups and MK.groups[id]
	local out = {}
	if not g then return out end
	for _, n in ipairs(g.units or {}) do
		local u = MK_Unit(n)
		if MKR.alive(u) then table.insert(out, u) end
	end
	return out
end

-- seconds of the mission clock since MK_Start; after a checkpoint load it goes on where the save was
function MK_Time()
	if not MKR.started then return 0 end
	return MKR.now() - MKR.t0
end

-- the group's leader, or its first living unit when the leader is gone
function MK_Leader(id)
	local g = MK.groups and MK.groups[id]
	if not g then return nil end
	local l = MK_Unit(g.leader)
	if MKR.alive(l) then return l end
	return MK_GroupUnits(id)[1]
end

function MK_Spawned(id)
	return MKR.waves[id] ~= nil and MKR.waves[id].spawned == true
end

function MK_Stage()
	local cur = 0
	for i, s in ipairs(MK.stages or {}) do
		local st = MKR.stages[i]
		if st and st.status ~= "wait" then cur = i end
	end
	return cur
end

function MK_StageDone(n)
	local st = MKR.stages[n]
	return st ~= nil and st.status == "done"
end

function MKR.dist(a, b)
	local ok, d = pcall(luaGetDistance, a, b)
	if ok and type(d) == "number" then return d end
	return nil
end

function MKR.distXZ(u, x, z)
	local ok, p = pcall(GetPosition, u)
	if not ok or type(p) ~= "table" or not p.x then return nil end
	local dx, dz = p.x - x, p.z - z
	return math.sqrt(dx * dx + dz * dz)
end

function MKR.selected(u)
	local ok, s = pcall(GetSelectedUnit)
	return ok and s ~= nil and s == u
end

-- ---------------------------------------------------------------- the player's own unit
-- hook next_unit(lost) -> the unit the player goes on with when his own is lost. The engine gives him none by itself: GetSelectedUnit is nil from then on (with an open map, in
-- a film or while the computer steers it is not), and SetSelectedUnit does nothing for a unit he may not take, so the role comes first. Asked at every look until he holds one
function MKR.doHold(now)
	if not (MK.hooks and MK.hooks.next_unit) then return end
	local ok, u = pcall(GetSelectedUnit)
	if ok and MKR.alive(u) then MKR.mine = u; MKR.mineSince = nil; return end
	local old = MKR.mine
	if not old then return end                                    -- the mission has given him none yet
	if not old.Dead then                                          -- his unit lives, but he does not hold it: a moment between two units is no loss
		MKR.mineSince = MKR.mineSince or now
		if now - MKR.mineSince < 1 then return end
		u = old
	else u = MKR.hook(MK.hooks.next_unit, old) end
	if not MKR.alive(u) then return end
	MKR.call("role " .. tostring(u.Name), SetRoleAvailable, u, EROLF_ALL, PLAYER_ANY)
	MKR.call("select " .. tostring(u.Name), SetSelectedUnit, u)
	MKR.log(string.format("the player goes on with %s, %s %s t %.0f", tostring(u.Name), tostring(old.Name), old.Dead and "is lost" or "was let go", now - MKR.t0))
end

-- ---------------------------------------------------------------- conditions
function MKR.cond(c, base, now)
	if type(c) ~= "table" then return false end
	if c.any then
		for _, x in ipairs(c.any) do if MKR.cond(x, base, now) then return true end end
		return false
	end
	if c.all then
		for _, x in ipairs(c.all) do if not MKR.cond(x, base, now) then return false end end
		return table.getn(c.all) > 0
	end
	if c.after then
		local st = MKR.stages[c.after]
		if not st or st.status ~= "done" then return false end
		return now - st.t1 >= (c.delay or 0)
	end
	if c.when then
		local ok, v = pcall(c.when)
		if not ok then MKR.err("when " .. tostring(c.src or "?"), v); return false end
		return v and true or false
	end
	if c.t then return now - (base or 0) >= c.t end
	return false
end

-- ---------------------------------------------------------------- objectives
function MK_BuildObjectives()
	local out = { ["primary"] = {}, ["secondary"] = {}, ["hidden"] = {} }
	for _, o in ipairs(MK.objectives or {}) do
		out[o.level] = out[o.level] or {}
		local mult = 1
		if o.level == "hidden" then mult = OBJ_HIDDEN_MULTIPLIER or 1 else mult = OBJ_PRIMARY_MULTIPLIER or 1 end
		out[o.level][o.n] = { ["ID"] = o.id, ["Text"] = o.text, ["Active"] = false, ["Success"] = nil, ["Target"] = {},
			["ScoreCompleted"] = (o.score or 1000) * mult, ["ScoreFailed"] = 0 }
	end
	return out
end

function MKR.objective(level, n)
	for _, o in ipairs(MK.objectives or {}) do
		if o.level == level and o.n == n then return o end
	end
	return nil
end

function MKR.addObjective(level, n)
	local o = MKR.objective(level, n)
	if not o then MKR.err("objective " .. tostring(level) .. "/" .. tostring(n), "not in MK.objectives"); return end
	if o.add == "hook" then return end                      -- the mission adds it itself (e.g. after a movie)
	local trg = nil
	if o.targets and table.getn(o.targets) > 0 then
		trg = {}
		for _, nm in ipairs(o.targets) do
			local u = MK_Unit(nm)
			if u then table.insert(trg, u) end
		end
		if table.getn(trg) == 0 then trg = nil end
	end
	MKR.call("luaObj_Add " .. level .. "/" .. n, luaObj_Add, level, n, trg)
end

-- ---------------------------------------------------------------- texts
function MKR.say(key)
	if not key or MKR.said[key] then return end
	MKR.said[key] = true
	if MK.hooks and MK.hooks.say then MKR.hook(MK.hooks.say, key); return end
	MKR.call("say " .. key, StartDialog, key, { ["sequence"] = { { ["message"] = key } } })
end

-- ---------------------------------------------------------------- orders
function MKR.pathMode(m)
	if m == "circle" then return PATH_FM_CIRCLE end
	return PATH_FM_SIMPLE
end

function MKR.sail(gid, path, mode)
	local l = MK_Leader(gid)
	if not MKR.alive(l) or not path then return end
	if MKR.selected(l) then MKR.log("order skipped " .. gid .. " (selected by the player)"); return end
	local p = MK_Unit(path)
	if not p then MKR.err("path " .. path, "no such path in the scene"); return end
	MKR.call("sail " .. gid, NavigatorMoveOnPath, l, p, MKR.pathMode(mode), PATH_SM_JOIN)
end

function MKR.order(o, stage, index)
	if not o or not o.group then return end
	MKR.orders[o.group] = { stage = stage, index = index }
	MKR.follow[o.group] = nil
	MKR.gates[o.group] = nil
	if o.follow then
		MKR.follow[o.group] = { target = o.follow, dx = (o.offset and o.offset[1]) or 0, dz = (o.offset and o.offset[2]) or 0 }
		MKR.lastFollow = -999
	elseif o.wait_for then
		MKR.gates[o.group] = { escort = o.wait_for, margin = o.margin or 1500, path = o.path, mode = o.mode, ex = o.path_end and o.path_end[1],
			ez = o.path_end and o.path_end[2], held = false, max = o.max_hold or 900, text = o.text }
		MKR.sail(o.group, o.path, o.mode)
	elseif o.path then
		MKR.sail(o.group, o.path, o.mode)
	end
end

function MKR.doFollow(now)
	if now - MKR.lastFollow < 20 then return end
	MKR.lastFollow = now
	for gid, f in pairs(MKR.follow) do
		local l, t = MK_Leader(gid), MK_Leader(f.target)
		if MKR.alive(l) and MKR.alive(t) and not MKR.selected(l) then
			local ok, p = pcall(GetPosition, t)
			if ok and type(p) == "table" and p.x then
				MKR.call("follow " .. gid, NavigatorMoveToPos, l, { ["x"] = p.x + f.dx, ["y"] = 0, ["z"] = p.z + f.dz })
			end
		end
	end
end

function MKR.doGates(now)
	if now - MKR.lastGate < 10 then return end
	MKR.lastGate = now
	for gid, g in pairs(MKR.gates) do
		local l, e = MK_Leader(gid), MK_Leader(g.escort)
		if not MKR.alive(l) then
			MKR.gates[gid] = nil
		elseif not MKR.alive(e) or not g.ex then
			if g.held then g.held = false; MKR.log("resume " .. gid .. " (no escort)"); MKR.sail(gid, g.path, g.mode) end
			MKR.gates[gid] = nil
		else
			local dl, de = MKR.distXZ(l, g.ex, g.ez), MKR.distXZ(e, g.ex, g.ez)
			if dl and de then
				if de <= g.margin + 1000 or (g.held and now - g.t >= g.max) then
					-- the escort is there (it stops short of the end: waiting for more would last for ever), or it does not get on
					MKR.log("open " .. gid .. (de <= g.margin + 1000 and " (escort there)" or " (waited long enough)"))
					if g.held then MKR.sail(gid, g.path, g.mode) end
					MKR.gates[gid] = nil
				elseif not g.held and dl < de + g.margin and not MKR.selected(l) then
					g.held = true; g.t = now
					MKR.call("hold " .. gid, NavigatorStop, l)
					MKR.log(string.format("hold %s (%.0f m to go, escort %.0f m)", gid, dl, de))
					if g.text then MKR.say(g.text) end
				elseif g.held and dl >= de + g.margin + 500 then
					g.held = false
					MKR.log("resume " .. gid)
					MKR.sail(gid, g.path, g.mode)
				end
			end
		end
	end
end

-- ---------------------------------------------------------------- waves
function MKR.enemyNear(w, side)
	if not w.min_enemy_dist or not w.x or not MK.hooks or not MK.hooks.enemies then return false end
	local list = MKR.hook(MK.hooks.enemies, side)
	if type(list) ~= "table" then return false end
	for _, u in pairs(list) do
		if MKR.alive(u) then
			local d = MKR.distXZ(u, w.x, w.z)
			if d and d < w.min_enemy_dist then return true end
		end
	end
	return false
end

function MKR.diffOK(w)
	if not w.difficulty then return true end
	local d = Mission and Mission.Difficulty
	if d == nil then d = 1 end
	for _, v in ipairs(w.difficulty) do if v == d then return true end end
	return false
end

-- the units a wave brings: all of its group, or those of them the mission's hook "units" names now
function MKR.waveNames(id, g)
	if not (MK.hooks and MK.hooks.units) then return g.units or {} end
	local all, pick = {}, {}
	for _, n in ipairs(g.units or {}) do table.insert(all, n) end
	local want = MKR.hook(MK.hooks.units, id, all)
	if type(want) ~= "table" then return g.units or {} end
	for _, n in ipairs(g.units or {}) do
		for _, x in pairs(want) do if x == n then table.insert(pick, n); break end end
	end
	return pick
end

function MKR.generate(names)
	local units = {}
	for _, n in ipairs(names) do
		local ok, u = pcall(GenerateObject, n)
		if ok and u then
			MKR.spawned[n] = u
			table.insert(units, u)
		elseif not ok then
			MKR.err("GenerateObject " .. n, u)
		else
			MKR.err("GenerateObject " .. n, "returned nil")
		end
	end
	return units
end

function MKR.spawn(w)
	local g = MK.groups[w.group]
	local st = MKR.waves[w.group]
	st.spawned = true
	if not g then MKR.err("wave " .. tostring(w.group), "no such group"); return end
	local names = MKR.waveNames(w.group, g)
	if table.getn(names) == 0 and table.getn(g.units or {}) > 0 then
		st.spawned = false; st.skipped = true
		MKR.log("wave " .. w.group .. " skipped (units hook)")
		return
	end
	local units = MKR.generate(names)
	local lead = units[1]
	if g.join then
		local j = MK_Leader(g.join)
		if MKR.alive(j) then lead = j end
	end
	for i, u in ipairs(units) do
		if u ~= lead and lead then MKR.call("JoinFormation " .. w.group, JoinFormation, u, lead) end
		if MK.hooks and MK.hooks.setup then MKR.hook(MK.hooks.setup, u, g.side, w.group) end
	end
	MKR.log("wave " .. w.group .. " " .. table.getn(units) .. " units")
	if g.path and units[1] and not g.join then
		local p = MK_Unit(g.path)
		if p then MKR.call("wave path " .. w.group, NavigatorMoveOnPath, units[1], p, MKR.pathMode(g.mode or "circle"), PATH_SM_JOIN)
		else MKR.err("wave path " .. g.path, "no such path") end
	end
	if w.text then MKR.say(w.text) end
	if MK.hooks and MK.hooks.wave then MKR.hook(MK.hooks.wave, w.group, units) end
	if w.on_spawn then MKR.hook(w.on_spawn, units, w.group) end
end

function MKR.doWaves(i, s, st, now)
	for _, w in ipairs(s.waves or {}) do
		local ws = MKR.waves[w.group]
		if not ws then ws = { spawned = false }; MKR.waves[w.group] = ws end
		if not ws.spawned and not ws.skipped then
			if not MKR.diffOK(w) then
				ws.skipped = true
				MKR.log("wave " .. w.group .. " skipped (difficulty)")
			elseif ws.due or MKR.cond(w.at, st.t0, now) then
				ws.due = ws.due or now
				local g = MK.groups[w.group]
				if MKR.enemyNear(w, g and g.side) and now - ws.due < (w.max_delay or 0) then
					if not ws.delayed then ws.delayed = true; MKR.log("wave " .. w.group .. " delayed (enemy within " .. w.min_enemy_dist .. " m)") end
				else
					MKR.spawn(w)
				end
			end
		end
	end
end

-- ---------------------------------------------------------------- units of a side
MKR.KIND = { MotherShip = "ship", BattleShip = "ship", Cruiser = "ship", Destroyer = "ship", TorpedoBoat = "ship", Cargo = "ship", LandingShip = "ship",
	Submarine = "sub", Fighter = "plane", DiveBomber = "plane", TorpedoBomber = "plane", LevelBomber = "plane", SmallReconPlane = "plane",
	LargeReconPlane = "plane", Kamikaze = "plane" }

function MKR.kind(u)
	return u.Class and MKR.KIND[u.Class.Type] or nil               -- nil: a building, a fort, a vehicle
end

function MKR.playerSide()
	if MK.player == "Japanese" then return PARTY_JAPANESE end
	return PARTY_ALLIED
end

-- f(unit, kind) for every living unit of recon[side].own or .enemy; f answers true = stop
function MKR.each(side, which, f)
	local r = recon and recon[side]
	local l = r and r[which]
	if type(l) ~= "table" then return end
	for _, units in pairs(l) do
		if type(units) == "table" then
			for _, u in pairs(units) do
				if MKR.alive(u) and f(u, MKR.kind(u)) then return end
			end
		end
	end
end

function MKR.xz(u)
	local ok, p = pcall(GetPosition, u)
	if ok and type(p) == "table" and p.x then return p.x, p.z, p.y or 0 end
	return nil
end

-- ---------------------------------------------------------------- pace
-- Quiet = every running stage has pace "quiet". Then, about once a second of real time, the player's side is looked over. A contact is
--   seen: a living enemy ship, submarine or plane on the side's own recon list (recon[side].enemy) within contact_range of a ship, submarine or plane of
--         the player's side,
--   near: an enemy ship or plane within `safety` (2500 m) of one, seen or not. An enemy submarine that is not on the recon list is left out at any
--         distance: a clock that slows down would tell the player that she is there, better than any sonar,
--   busy: the hook busy says so,
--   hit:  a ship or submarine of the player's side has less hull than at the last look, or is gone.
-- calm_s seconds without one (also at the start of the stage, so that its texts can be read) and the clock runs factor times faster; a contact sets
-- it back at the same look. Without the native: one line "timecomp none" and normal speed.
function MKR.usesPace()
	if MKR.paceUsed == nil then
		MKR.paceUsed = false
		for _, s in ipairs(MK.stages) do if s.pace then MKR.paceUsed = true end end
	end
	return MKR.paceUsed
end

function MKR.quietStage()
	local q, n = nil, nil
	for i, s in ipairs(MK.stages) do
		if MKR.stages[i].status == "run" then
			if s.pace ~= "quiet" or type(s.quiet) ~= "table" then return nil end
			q, n = s.quiet, i
		end
	end
	return q, n
end

function MKR.tcSay(f, word, why, now)
	MKR.log(string.format("timecomp x%g %s %s t %.0f", f, word, why, now - MKR.t0))
end

function MKR.tcOff(why, now)
	local tc = MKR.tc
	tc.on = false; tc.calm = now
	MKR.call("SetTimeCompression", SetTimeCompression, 1)
	MKR.tcSay(1, "off", why, now)
end

function MKR.tcOn(f, now)
	local tc = MKR.tc
	local got = MKR.call("SetTimeCompression", SetTimeCompression, f)
	if type(got) ~= "number" then got = f end
	if got > 1 then
		tc.on = true; tc.factor = got; tc.tick = now
		MKR.tcSay(got, "on", "calm", now)
	else                                                         -- the engine does not allow it now (movie, multiplayer): tried again after calm_s
		tc.calm = now
		if tc.refused ~= tc.stage then tc.refused = tc.stage; MKR.tcSay(1, "off", "engine", now) end
	end
end

-- the first contact: name, kind, metres; nil = none. Own positions are read once; an enemy outside the box around them + range costs four compares
function MKR.contact(q)
	local tc, side = MKR.tc, MKR.playerSide()
	local xs, zs, sc, n = {}, {}, {}, 0
	local x0, x1, z0, z1 = 1e9, -1e9, 1e9, -1e9
	local hit = nil
	MKR.each(side, "own", function(u, k)
		if not k then return end
		local x, z = MKR.xz(u)
		if x then
			n = n + 1; xs[n] = x; zs[n] = z; sc[n] = k ~= "ship"
			if x < x0 then x0 = x end
			if x > x1 then x1 = x end
			if z < z0 then z0 = z end
			if z > z1 then z1 = z end
		end
		if k ~= "plane" then
			local ok, hp = pcall(GetHpPercentage, u)
			if ok and type(hp) == "number" then
				local h = tc.hull[u.ID]
				if h and hp < h.hp - 0.0005 then hit = hit or u.Name end
				if h then h.hp = hp else tc.hull[u.ID] = { u = u, hp = hp } end
			end
		end
	end)
	for id, h in pairs(tc.hull) do
		if h.u.Dead then hit = hit or h.u.Name; tc.hull[id] = nil end
	end
	if hit then return hit, "hit", 0 end
	local name, kind, dist = nil, nil, nil
	local function look(range, noSubs, scout)
		return function(u, k)
			if not k or (noSubs and k == "sub") then return end
			local x, z = MKR.xz(u)
			if not x or x < x0 - range or x > x1 + range or z < z0 - range or z > z1 + range then return end
			local best = range * range
			local far = (scout or range) * (scout or range)
			for i = 1, n do
				local dx, dz = xs[i] - x, zs[i] - z
				local d2 = dx * dx + dz * dz
				if d2 <= best and (not sc[i] or d2 <= far) then best = d2; name, kind = u.Name, k end
			end
			if name then dist = math.sqrt(best); return true end          -- the first unit that is near enough is the answer
		end
	end
	MKR.each(side, "enemy", look(q.contact_range, nil, q.scout_range))
	if name then return name, kind, dist end
	local foe = PARTY_JAPANESE
	if side == PARTY_JAPANESE then foe = PARTY_ALLIED end
	MKR.each(foe, "own", look(q.safety or 2500, true))
	return name, kind, dist
end

function MKR.doPace(now)
	if not MKR.usesPace() then return end
	local tc = MKR.tc
	local q, n = MKR.quietStage()
	if not q then
		if tc.on then MKR.tcOff("stage", now) end
		tc.stage = nil
		return
	end
	if type(SetTimeCompression) ~= "function" then
		if not tc.none then tc.none = true; MKR.log(string.format("timecomp none t %.0f", now - MKR.t0)) end
		return
	end
	if tc.stage ~= n then tc.stage = n; tc.calm = now; tc.hull = {}; tc.inContact = false; tc.next = now end
	if tc.on then
		-- the look comes with the mission's tick: too slow a tick would let an enemy come near unseen
		if now - tc.tick > 2 * tc.factor + 1 then
			MKR.err("pace", string.format("ticks %.1f s apart at x%g: call MK_Tick more often", now - tc.tick, tc.factor))
		end
		tc.tick = now
	end
	if now < tc.next then return end
	tc.next = now + math.max(1, (tc.on and tc.factor or 1) / 2)       -- half a second of real time when it runs faster
	local name, kind, dist = MKR.contact(q)
	if not name and MK.hooks and MK.hooks.busy and MKR.hook(MK.hooks.busy, n) then name, kind, dist = "mission", "busy", 0 end
	if name then
		tc.calm = now
		if not tc.inContact then
			tc.inContact = true
			MKR.log(string.format("contact %s %s %.0f t %.0f", tostring(name), kind, dist, now - MKR.t0))
		end
		if tc.on then MKR.tcOff("contact", now) end
		return
	end
	if now - tc.calm < (q.calm_s or 15) then return end
	tc.inContact = false
	if not tc.on then MKR.tcOn(q.factor or 4, now); return end
	if type(GetTimeCompression) == "function" then                    -- the engine sets it back by itself (movies): seen here, on again after calm_s
		local f = MKR.call("GetTimeCompression", GetTimeCompression)
		if type(f) == "number" and f <= 1 then tc.on = false; tc.calm = now; MKR.tcSay(1, "off", "engine", now) end
	end
end

-- ---------------------------------------------------------------- effects
-- a target counts when it is dead, or when it was not the player's and is now (a base that was taken); a wave unit that has not come yet does not
function MKR.isOut(name)
	if MKR.dead[name] then return true end
	local u = MKR.known[name]
	if not u then
		u = MK_Unit(name)
		if not u then return false end
		MKR.known[name] = u; MKR.party0[name] = u.Party
	end
	local side = MKR.playerSide()
	if u.Dead or (u.Party == side and MKR.party0[name] ~= side) then MKR.dead[name] = true; return true end
	return false
end

function MKR.applyEffect(e, n, total)
	if e.when_dead and n < total then return end
	local said = MKR.hook(e.apply, e.id, n, total)
	MKR.log(string.format("effect %s %d/%d %s t %.0f", e.id, n, total, tostring(said or "-"), MKR.now() - MKR.t0))
end

function MKR.doEffects(now, force)
	if not MK.effects or (not force and now - MKR.lastEffect < 1) then return end
	MKR.lastEffect = now
	for _, e in ipairs(MK.effects) do
		local list, n = e.when_dead or e.count_dead or {}, 0
		for _, name in ipairs(list) do if MKR.isOut(name) then n = n + 1 end end
		if n > (MKR.effects[e.id] or 0) then
			MKR.effects[e.id] = n
			MKR.applyEffect(e, n, table.getn(list))
		end
	end
end

-- ---------------------------------------------------------------- checkpoints
-- Built on the game's luaCheckpoint / luaLoadCheckpoint (scripts/global/commandhelpers.lua). What those do by themselves: objective states, power-ups, hints,
-- plane stocks of airfields and carriers, side and death of airfields, forts, shipyards and vehicles. What they do NOT: ships. A restart loads the scene
-- anew, so every ship is back at its start with a full hull and no wave has come. The runtime's part (Mission.Checkpoint.MK, plain values only):
-- mission clock, stages, waves, texts said, last orders, effects; every living ship / submarine: place, heading, hull, torpedoes, formation leader; every
-- living building: side, hull; the script's own state (hook save). On a load: wave units that lived are generated again, ships that are not in the save are
-- removed, the others are put to their place; then the hook load, the hooks of the waves (restored = true), the last orders, the effects (once), and
-- the stage of the checkpoint starts as it did.
-- Not restored: planes in the air (they are back in the stock; plane waves start again where the scene has them), fires, floods and broken devices, depth-charge
-- and ammunition stocks, wrecks, targets and orders the player gave, ships made by the script itself (SpawnNew).
function MKR.usesCheckpoints()
	for _, s in ipairs(MK.stages or {}) do if s.checkpoint then return true end end
	return false
end

-- a copy with numbers, strings, booleans and tables of them; anything else (a unit, a function) is a fault of the script and is left out
function MKR.plain(v, where, depth)
	local t = type(v)
	if t == "string" or t == "boolean" then return v end
	if t == "number" then
		if v ~= v or v > 1e30 or v < -1e30 then MKR.err("save " .. where, "not a finite number"); return nil end
		return v
	end
	if t ~= "table" then MKR.err("save " .. where, "a " .. t .. " cannot be saved"); return nil end
	if depth > 6 or (v.ID ~= nil and v.Class ~= nil) then MKR.err("save " .. where, "a unit or a table in itself: save the name"); return nil end
	local out = {}
	for k, x in pairs(v) do
		if type(k) == "string" or (type(k) == "number" and math.floor(k) == k) then out[k] = MKR.plain(x, where .. "." .. tostring(k), depth + 1)
		else MKR.err("save " .. where, "key " .. tostring(k)) end
	end
	return out
end

function MKR.hull(u)
	local ok, hp = pcall(GetHpPercentage, u)
	if ok and type(hp) == "number" then return hp end
	return 1
end

-- called by luaCheckpoint between its own tables and the file
function MKR.cpWrite()
	local i, now = MKR.cpStage, MKR.now()
	local t0 = MKR.t0
	local cp = { key = MK.cpkey, id = MK.id, num = MK.stages[i].checkpoint, stage = i, t = now - t0, stages = {}, waves = {}, ships = {}, bases = {},
		dead = {}, said = {}, orders = {}, effects = {} }
	for k, st in ipairs(MKR.stages) do
		local r = { s = st.status }
		if k == i then r.s = "wait" else r.a = st.t0 and st.t0 - t0; r.b = st.t1 and st.t1 - t0 end
		cp.stages[k] = r
	end
	for id, ws in pairs(MKR.waves) do
		local r = { g = id, s = ws.spawned or false, k = ws.skipped or false, d = ws.due and ws.due - t0, u = {} }
		if ws.spawned and MK.groups[id] then
			for _, n in ipairs(MK.groups[id].units or {}) do if MKR.alive(MKR.spawned[n]) then table.insert(r.u, n) end end
		end
		table.insert(cp.waves, r)
	end
	for side = 0, 2 do
		MKR.each(side, "own", function(u, k)
			if k == "ship" or k == "sub" then
				local x, z, y = MKR.xz(u)
				if not x then return end
				local r = { n = u.Name, x = x, y = y, z = z, hp = MKR.hull(u) }
				r.h = MKR.heading(u)
				local okt, tp = pcall(GetProperty, u, "TorpedoStock")
				if okt and type(tp) == "number" and tp >= 0 then r.tp = tp end
				if k == "sub" then
					local okd, dl = pcall(GetSubmarineDepthLevel, u)
					if okd and type(dl) == "number" then r.dl = dl end
				end
				local okl, l = pcall(GetFormationLeader, u)
				if okl and type(l) == "table" and l.Name and l.Name ~= u.Name then r.l = l.Name end
				table.insert(cp.ships, r)
			elseif not k then
				table.insert(cp.bases, { n = u.Name, p = side, hp = MKR.hull(u) })
			end
		end)
	end
	for n, _ in pairs(MKR.dead) do table.insert(cp.dead, n) end
	for k, _ in pairs(MKR.said) do table.insert(cp.said, k) end
	for g, o in pairs(MKR.orders) do if o.stage then table.insert(cp.orders, { g = g, s = o.stage, o = o.index }) end end
	for id, n in pairs(MKR.effects) do table.insert(cp.effects, { id = id, n = n }) end
	if MK.hooks and MK.hooks.save then
		local own = MKR.hook(MK.hooks.save)
		if own ~= nil then cp.own = MKR.plain(own, "hook save", 0) end
	end
	Mission.Checkpoint.MK = cp
	MKR.cpDone = true
end

-- the tables luaCheckpoint / luaLoadCheckpoint read; functions the script put there stay
function MKR.cpTables()
	if MKR.cpHooked then return end
	MKR.cpHooked = true
	Mission.CheckpointSaveFunctions = Mission.CheckpointSaveFunctions or {}
	Mission.CheckpointLoadFunctions = Mission.CheckpointLoadFunctions or {}
	for _, s in ipairs(MK.stages) do
		if s.checkpoint then
			local a, b = Mission.CheckpointSaveFunctions, Mission.CheckpointLoadFunctions
			a[s.checkpoint] = a[s.checkpoint] or {}; b[s.checkpoint] = b[s.checkpoint] or {}
			table.insert(a[s.checkpoint], MKR.cpWrite)
		end
	end
end

function MKR.cpSave(i, now)
	local n = MK.stages[i].checkpoint
	MKR.doEffects(now, true)
	MKR.cpTables()
	MKR.cpStage = i; MKR.cpDone = false
	MKR.call("checkpoint " .. n .. " save", luaCheckpoint, n, nil)
	if MKR.cpDone then MKR.log(string.format("checkpoint %d saved stage %d t %.0f", n, i, now - MKR.t0)) end
end

-- the saved table of this mission when this version of the mission can use it, else nil
function MKR.cpRead()
	if MKR.cpRaw == nil then
		MKR.cpRaw = false
		if MKR.usesCheckpoints() then
			local raw = MKR.call("LoadCheckpoint", LoadCheckpoint)
			local cp = type(raw) == "table" and raw.MK
			if type(cp) == "table" then
				if cp.key == MK.cpkey and MK.stages[cp.stage] and MK.stages[cp.stage].checkpoint == cp.num then MKR.cpRaw = raw
				else MKR.log("checkpoint " .. tostring(cp.num) .. " ignored (saved by another version of the mission)") end
			end
		end
	end
	return MKR.cpRaw or nil
end

function MK_HasCheckpoint()
	local raw = MKR.cpRead()
	return raw and raw.MK.num or nil
end

function MKR.damageTo(u, hp)
	if type(hp) ~= "number" then return end
	local was = MKR.hull(u)
	if was - hp < 0.005 then return end
	if not u.Class or type(u.Class.HP) ~= "number" then
		MKR.log(string.format("not restored hull of %s: %.2f, saved %.2f (its class has no HP)", tostring(u.Name), was, hp))
		return
	end
	-- as the campaign's jm08 does it for its buildings, in two steps: the first shows how much hull she really has (OverrideHP, difficulty)
	local half = (was - hp) / 2 * u.Class.HP
	MKR.call("damage " .. tostring(u.Name), AddDamage, u, half)
	local went = was - MKR.hull(u)
	local rest = half
	if went > 0.0005 then rest = (was - went - hp) * half / went end
	if rest > 0 then MKR.call("damage " .. tostring(u.Name), AddDamage, u, rest) end
end

function MKR.heading(u)
	local ok, rot = pcall(GetRotation, u)
	if ok and type(rot) == "table" then return rot.y end
	return nil
end

-- to a saved place and heading. The campaign's scripts give PutTo the heading in both senses (rot.y and 360 - rot.y), so the result is read back
function MKR.putBack(u, r)
	local pos = { ["x"] = r.x, ["y"] = r.y, ["z"] = r.z }
	if not r.h then PutTo(u, pos); return end
	for _, h in ipairs({ 360 - r.h, r.h }) do
		PutTo(u, pos, h)
		local now = MKR.heading(u)
		if not now then return end
		local off = math.abs(now - r.h)
		while off > 180 do off = math.abs(off - 360) end
		if off < 3 then return end
	end
	MKR.err("heading " .. r.n, "not the saved one after PutTo")
end

function MKR.cpLoad()
	local raw = MKR.cpRead()
	if not raw then return end
	local cp, now = raw.MK, MKR.now()
	local i = cp.stage
	MKR.t0 = now - cp.t
	local t0 = MKR.t0
	for k, r in ipairs(cp.stages) do MKR.stages[k] = { status = r.s, t0 = r.a and t0 + r.a, t1 = r.b and t0 + r.b } end
	for _, k in ipairs(cp.said) do MKR.said[k] = true end
	for _, n in ipairs(cp.dead) do MKR.dead[n] = true end
	for _, e in ipairs(cp.effects) do MKR.effects[e.id] = e.n end

	-- waves: the units that lived come again
	local back = {}
	for _, r in ipairs(cp.waves) do
		MKR.waves[r.g] = { spawned = r.s, skipped = r.k, due = r.d and t0 + r.d }
		if table.getn(r.u or {}) > 0 then table.insert(back, { group = r.g, units = MKR.generate(r.u) }) end
	end
	-- ships
	local saved, gone, lost = {}, {}, 0
	for _, r in ipairs(cp.ships) do saved[r.n] = r end
	for _, b in ipairs(back) do for _, u in ipairs(b.units) do saved[u.Name] = saved[u.Name] or {} end end
	for side = 0, 2 do
		MKR.each(side, "own", function(u, k)
			if (k == "ship" or k == "sub") and not saved[u.Name] then table.insert(gone, u) end
		end)
	end
	for _, u in ipairs(gone) do MKR.call("remove " .. tostring(u.Name), Kill, u, true) end
	local ships = 0
	for _, r in ipairs(cp.ships) do
		local u = MK_Unit(r.n)
		if MKR.alive(u) then
			ships = ships + 1
			MKR.call("PutTo " .. r.n, MKR.putBack, u, r)
			if r.dl then MKR.call("depth " .. r.n, SetSubmarineDepthLevel, u, r.dl) end
			MKR.damageTo(u, r.hp)
			if r.tp then MKR.call("torpedoes " .. r.n, ShipSetTorpedoStock, u, r.tp) end
		else
			lost = lost + 1
			MKR.log("not restored " .. r.n .. " (no such unit in the scene)")
		end
	end
	for _, r in ipairs(cp.ships) do
		local u, l = MK_Unit(r.n), r.l and MK_Unit(r.l)
		if MKR.alive(u) then
			local ok, cur = pcall(GetFormationLeader, u)
			cur = ok and type(cur) == "table" and cur.Name ~= u.Name and cur or nil
			if MKR.alive(l) then
				if cur ~= l then MKR.call("JoinFormation " .. r.n, JoinFormation, u, l) end
			elseif cur then
				MKR.call("LeaveFormation " .. r.n, LeaveFormation, u)
			end
		end
	end
	-- objectives with their targets, then the game's own part (it would add them without markers)
	local ob = raw.Objectives and raw.Objectives.ObjectiveTable and raw.Objectives.ObjectiveTable[1] or {}
	local over = {}
	for _, w in ipairs({ "Completed", "Failed" }) do for _, r in pairs(ob[w] or {}) do over[r[1] .. "/" .. r[2]] = true end end
	for _, r in pairs(ob.Active or {}) do
		local o = MKR.objective(r[1], r[2])
		if o and not over[r[1] .. "/" .. r[2]] then
			local trg = {}
			for _, n in ipairs(o.targets or {}) do
				local u = MK_Unit(n)
				if MKR.alive(u) and not MKR.dead[n] then table.insert(trg, u) end
			end
			if table.getn(trg) == 0 then trg = nil end
			MKR.call("luaObj_Add " .. r[1] .. "/" .. r[2], luaObj_Add, r[1], r[2], trg, true)
		end
	end
	MKR.cpTables()
	MKR.call("luaLoadCheckpoint", luaLoadCheckpoint)
	-- buildings: hull, and the side of those the game leaves out (command buildings)
	local bases = 0
	for _, r in ipairs(cp.bases) do
		local u = MK_Unit(r.n)
		if MKR.alive(u) then
			bases = bases + 1
			if u.Party ~= r.p then MKR.call("SetParty " .. r.n, SetParty, u, r.p) end
			MKR.damageTo(u, r.hp)
		end
	end
	MKR.loadedStage = i
	MKR.log(string.format("checkpoint %d loaded stage %d t %.0f", cp.num, i, now - t0))
	MKR.log(string.format("restored %d ships, %d removed, %d not possible, %d buildings t %.0f", ships, table.getn(gone), lost, bases, now - t0))
	if MK.hooks and MK.hooks.load then MKR.hook(MK.hooks.load, cp.own or {}, i) end
	for _, b in ipairs(back) do
		local g = MK.groups[b.group]
		if MK.hooks and MK.hooks.setup then for _, u in ipairs(b.units) do MKR.hook(MK.hooks.setup, u, g.side, b.group) end end
		MKR.log(string.format("restored wave %s %d/%d units", b.group, table.getn(b.units), table.getn(g.units or {})))
		if g.path and not g.join then MKR.sail(b.group, g.path, g.mode or "circle") end
		if MK.hooks and MK.hooks.wave then MKR.hook(MK.hooks.wave, b.group, b.units, true) end
		for _, s in ipairs(MK.stages) do
			for _, w in ipairs(s.waves or {}) do if w.group == b.group and w.on_spawn then MKR.hook(w.on_spawn, b.units, b.group, true) end end
		end
	end
	for _, r in ipairs(cp.orders) do
		local o = MK.stages[r.s] and (MK.stages[r.s].orders or {})[r.o]
		if o then MKR.call("order again " .. r.g, MKR.order, o, r.s, r.o) end
	end
	for _, e in ipairs(MK.effects or {}) do
		local n = MKR.effects[e.id] or 0
		if n > 0 then MKR.applyEffect(e, n, table.getn(e.when_dead or e.count_dead or {})) end
	end
	MKR.startStage(i, now)
end

-- ---------------------------------------------------------------- stages
function MKR.startStage(i, now)
	local s = MK.stages[i]
	local st = MKR.stages[i]
	st.status = "run"; st.t0 = now
	MKR.log("stage " .. i .. " start")
	if MKR.tc.on then MKR.tcOff("stage", now) end                 -- its texts are read at normal speed
	if MKR.usesPace() then MKR.log(string.format("pace %s stage %d t %.0f", s.pace or "battle", i, now - MKR.t0)) end
	if s.checkpoint and MKR.loadedStage ~= i then MKR.cpSave(i, now) end
	if s.texts and s.texts.start then MKR.say(s.texts.start) end
	if s.texts and s.texts.extra then for _, k in ipairs(s.texts.extra) do MKR.say(k) end end
	for _, ref in ipairs(s.objectives or {}) do MKR.addObjective(ref[1], ref[2]) end
	for j, o in ipairs(s.orders or {}) do MKR.call("order stage " .. i, MKR.order, o, i, j) end
	if s.on_start then MKR.hook(s.on_start, i) end
	if MK.hooks and MK.hooks.stage then MKR.hook(MK.hooks.stage, i, "start") end
end

function MKR.endStage(i, now)
	local s = MK.stages[i]
	local st = MKR.stages[i]
	st.status = "done"; st.t1 = now
	MKR.log("stage " .. i .. " done")
	if s.call_off then
		for _, w in ipairs(s.waves or {}) do
			local ws = MKR.waves[w.group]
			if not ws then ws = { spawned = false }; MKR.waves[w.group] = ws end
			if not ws.spawned and not ws.skipped and not w.after_end then ws.skipped = true; MKR.log("wave " .. w.group .. " skipped (stage over)") end
		end
	end
	if s.on_end then MKR.hook(s.on_end, i) end
	if MK.hooks and MK.hooks.stage then MKR.hook(MK.hooks.stage, i, "done") end
end

function MK_Start()
	if MKR.started then return end
	if type(MK) ~= "table" or type(MK.stages) ~= "table" then print("MK ? ERROR no MK table"); return end
	MKR.started = true
	MKR.t0 = MKR.now()
	for i, _ in ipairs(MK.stages) do MKR.stages[i] = { status = "wait" } end
	MKR.log("init " .. table.getn(MK.stages) .. " stages")
	MKR.call("checkpoint load", MKR.cpLoad)                       -- nothing in a mission without checkpoints
	MKR.tick()
	return MKR.loadedStage
end

function MKR.tick()
	if not MKR.started or MKR.ended then return end
	local now = MKR.now()
	for i, s in ipairs(MK.stages) do
		local st = MKR.stages[i]
		if st.status == "wait" then
			local prevOK = (i == 1) or (MKR.stages[i - 1].status ~= "wait")
			local base = MKR.t0
			if i > 1 and MKR.stages[i - 1].t1 then base = MKR.stages[i - 1].t1 end
			if prevOK and MKR.cond(s.start, base, now) then MKR.startStage(i, now) end
		end
		if st.status == "run" then
			MKR.doWaves(i, s, st, now)
			if s["end"] and MKR.cond(s["end"], st.t0, now) then MKR.endStage(i, now) end
		elseif st.status == "done" then
			MKR.doWaves(i, s, st, now)                 -- a stage won early does not call off its waves (but for call_off): they still come at their time
		end
	end
	MKR.call("next unit", MKR.doHold, now)
	MKR.doFollow(now)
	MKR.doGates(now)
	MKR.call("effects", MKR.doEffects, now)
	MKR.call("pace", MKR.doPace, now)
	if now - MKR.lastStatus >= 60 then
		MKR.lastStatus = now
		local nw, sp = 0, 0
		for _, ws in pairs(MKR.waves) do nw = nw + 1; if ws.spawned then sp = sp + 1 end end
		local extra = ""
		if MK.hooks and MK.hooks.status then extra = tostring(MKR.hook(MK.hooks.status) or "") end
		MKR.log(string.format("status t %.0f stage %d waves %d/%d %s", now - MKR.t0, MK_Stage(), sp, nw, extra))
	end
end

function MK_Tick()
	local ok, e = pcall(MKR.tick)
	if not ok then MKR.err("tick", e) end
end

function MK_End(won)
	if MKR.ended ~= nil then return end
	if MKR.tc.on then MKR.tcOff("end", MKR.now()) end
	MKR.ended = won and "won" or "lost"
	MKR.log(MKR.ended)
end
-- ==== end of mk_stages.lua ====
