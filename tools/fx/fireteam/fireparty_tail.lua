-- ==== FIREPARTY flight tail (test package only): the damage-control hose teams of [crew] fire_teams on chosen ships, near the camera, burning when asked.
-- Appended to IJN06 (think function lua_Think) by fireparty_job.sh, which writes the table FP_CFG in front of this:
--   ships  = { {class id, "tag" [, "entity"]}, ... }   with an entity name: that ship of the scene (a carrier: SpawnNew of one faults), else spawned for the player's side at mission set-up (a class first seen after 2 s of game time gets no hose
--            posts: gun_crew.h atLoad), 6 km apart, one after the other `win` seconds of camera each
--   fire   = "gun"  an enemy cruiser (class gun) gun_m abeam shells her until a section burns (IsFailure Fire / EngineJam / Explosion), then stops:
--                   the game's own section fire (repair.cpp setSectionEffect), the only fire with a flame on the deck
--            "pool" SetFireDamage: the fire pool only (no flame; fire_fallback gives the model's first fire point)
--   hold   = seconds the crew's failure repair stands still from the first fire on (FailureRepairEnable: the section fire burns on; without it the
--            game ends it after 15-20 s), 0 = the game's own time
--   burn   = seconds of fire of "pool"
--   aim    = {x, y, z}   the place in the ship's frame (x to starboard, y up, z ahead) the enemy shoots at (her fuel tank), per ship: ships[i].aim
--   cams   = { {eye x, y, z, look-at x, y, z, seconds}, ... }   in the ship's frame, in turn from the first fire on, over again; per ship: ships[i].cams
--   defer  = true: this file stands behind the game's own scripts/datatables/scoring.lua (a file no package has), which the mission's init loads: any
--            mission that loads it can be flown with a plain data overlay (Windows, the flight kit); its own think function is replaced
-- The mission's own intro and phases do not run. Lines "FP ..." (guest64.log "lua: FP", Windows engine.log). Judge: fireparty_judge.py ====
FP = { u = {}, st = {}, gun = {}, said = {}, hp = 0 }
FP.n = table.getn(FP_CFG.ships)
for _, s in ipairs(FP_CFG.ships) do pcall(PrepareClass, s[1]) end
pcall(PrepareClass, FP_CFG.gun or 18)
function FPLog(s) print("FP " .. s) end
function luaIntroMovie() pcall(Blackout, false, "", 0.1); FPLog(string.format("intro left out t %.2f", GameTime())) end
FP_noIntro = luaIntroMovie
for i = 1, FP.n do
	_G["FPSpawned" .. i] = function(u)
		FP.u[i] = u
		pcall(SetInvincible, u, FP_CFG.keep or 0.5)
		pcall(ArtilleryEnable, u, false); pcall(TorpedoEnable, u, false)
		FPLog(string.format("spawned t %.2f %d %s %s class %s HP %s", GameTime(), i, FP_CFG.ships[i][2], tostring(u and u.Name), tostring(u and u.Class and u.Class.ID), tostring(u and u.Class and u.Class.HP)))
	end
	_G["FPGunSpawned" .. i] = function(u)
		FP.gun[i] = u
		pcall(SetInvincible, u, 0.6); pcall(ArtilleryEnable, u, false); pcall(TorpedoEnable, u, false)
		FPLog(string.format("gun ship t %.2f %d %s", GameTime(), i, tostring(u and u.Name)))
	end
end
function FPSpawn(class, name, party, x, z, back)
	local ok, e = pcall(SpawnNew, {
		["party"] = party,
		["groupMembers"] = { { ["Type"] = class, ["Name"] = name, ["Crew"] = 2, ["Race"] = USA } },
		["area"] = { ["refPos"] = { ["x"] = x, ["y"] = 0, ["z"] = z }, ["angleRange"] = { 0, DEG(5) } },
		["excludeRadiusOverride"] = { ["ownHorizontal"] = 100, ["enemyHorizontal"] = 100, ["ownVertical"] = 100, ["enemyVertical"] = 100, ["formationHorizontal"] = 100 },
		["callback"] = back,
	})
	FPLog(string.format("spawn %s class %d at %.0f %.0f: %s %s", name, class, x, z, tostring(ok), tostring(e)))
end
function FPSpawnAll()
	if FP.spawned then return end
	FP.spawned = true
	local x0, z0 = FP_CFG.x or 10000, FP_CFG.z or -16000
	for i, s in ipairs(FP_CFG.ships) do
		if not s[3] then FPSpawn(s[1], "FP " .. s[2], PARTY_JAPANESE, x0 + (FP_CFG.step or 6000) * (i - 1), z0, "FPSpawned" .. i) end
	end
	if FP_CFG.fire == "gun" then
		for i = 1, FP.n do if not FP_CFG.ships[i][3] then FPSpawn(FP_CFG.gun or 18, "FPGUN" .. i, PARTY_ALLIED, x0 + (FP_CFG.step or 6000) * (i - 1) + (FP_CFG.gun_m or 1200), z0, "FPGunSpawned" .. i) end end
	end
end
FP_SetThink = SetThink
function SetThink(this, name, ...)                                -- the mission's init ends with it: the ships come before the mission runs
	local r = FP_SetThink(this, name, ...)
	local ok, e = pcall(FPSpawnAll); if not ok then FPLog("ERROR spawn " .. tostring(e)) end
	if FP_CFG.defer then _G[name] = FPOnly; pcall(function() luaIntroMovie = FP_noIntro end) end    -- the overlay way: the mission's functions are there only now
	return r
end
function FPOnly(this, msg)                                       -- instead of the mission's own think: its phases do not run
	if not FP.said.light0 then FP.said.light0 = true; pcall(Blackout, false, "", 0.1); pcall(EnableInput, true); FPLog(string.format("think t %.2f", GameTime())) end
	local ok, e = pcall(FPTick)
	if not ok and not FP.said.err then FP.said.err = true; FPLog("ERROR " .. tostring(e)) end
end
function FPWorld(u, p)                                          -- a place in the ship's frame -> the world
	local r = RelativePosition(u, { ["x"] = p[1], ["y"] = p[2], ["z"] = p[3] })
	return { ["x"] = r.x, ["y"] = r.y, ["z"] = r.z }
end
function FPCam(u, c)
	pcall(EnableInput, false)
	for k, a in ipairs({ { "camera", c[1], c[2], c[3] }, { "target", c[4], c[5], c[6] } }) do
		MovCamNew_AddPosition({ ["postype"] = a[1], ["position"] = { ["pos"] = { ["x"] = a[2], ["y"] = a[3], ["z"] = a[4] }, ["parent"] = u },
			["starttime"] = 0, ["blendtime"] = 0, ["transformtype"] = "keepall", ["smoothtime"] = 0 })
	end
	pcall(EnableInput, true)
end
function FPBurning(u)
	for _, k in ipairs({ "Fire", "EngineJam", "Explosion" }) do
		local ok, v = pcall(IsFailure, u, k)
		if ok and v then return k end
	end
	return nil
end
function FPTick()
	local t = GameTime()
	FPSpawnAll()
	if t < (FP_CFG.t0 or 12) then return end
	FP.start = FP.start or t
	local win = FP_CFG.win or 90
	local i = math.floor((t - FP.start) / win) + 1
	if i > FP.n then if not FP.said.over then FP.said.over = true; FPLog(string.format("over t %.1f", t)) end; return end
	if FP_CFG.ships[i][3] and not FP.u[i] then
		local ok, e
		for name in (string.gfind or string.gmatch)(FP_CFG.ships[i][3], "[^|]+") do       -- "A|B|C": the first one there is
			local k, x = pcall(FindEntity, name)
			if k and x and not x.Dead and not e then ok, e = true, x; FPLog("entity " .. i .. " is " .. name) end
		end
		if ok and e and not e.Dead then
			_G["FPSpawned" .. i](e)
			local p = GetPosition(e)
			if FP_CFG.fire == "gun" then FPSpawn(FP_CFG.gun or 18, "FPGUN" .. i, PARTY_ALLIED, p.x + (FP_CFG.gun_m or 1200), p.z, "FPGunSpawned" .. i) end
		end
	end
	local u = FP.u[i]
	if not u then if not FP.said[i] then FP.said[i] = true; FPLog("no ship " .. i) end; return end
	if u.Dead then if not FP.said[i] then FP.said[i] = true; FPLog(string.format("DEAD t %.1f %d", t, i)) end; return end
	local g = FP.gun[i]
	local s = FP.st[i]
	if not s then s = { from = t, cam = 0, camEnd = 0, shot = 0 }; FP.st[i] = s end
	-- the fire
	if not s.fire and t >= s.from + 3 then
		if FP_CFG.fire == "pool" then
			local a, b = pcall(SetFireDamage, u, FP_CFG.burn or 60)
			s.fire = t; s.camEnd = 0; s.cam = 0
			FPLog(string.format("light t %.1f %d pool %s %s", t, i, tostring(a), tostring(b)))
		else
			local k = FPBurning(u)
			if k then
				s.fire = t; s.camEnd = 0; s.cam = 0
				if (FP_CFG.hold or 0) > 0 then local a, b = pcall(FailureRepairEnable, u, false); FPLog("hold " .. tostring(a) .. " " .. tostring(b)) end
				if g then pcall(ArtilleryEnable, g, false); pcall(SetFireTarget, g, nil) end
				FPLog(string.format("light t %.1f %d gun %s", t, i, k))
			elseif g and t - s.shot >= 5 then
				s.shot = t
				pcall(ArtilleryEnable, g, true); pcall(UnitFreeAttack, g)
				local aim = FP_CFG.ships[i].aim or FP_CFG.aim
				local ok, e = pcall(SetFireTarget, g, aim and FPWorld(u, aim) or u)
				FPLog(string.format("shell t %.1f %d %s %s dist %.0f", t, i, tostring(ok), tostring(e or ""), luaGetDistance(g, u)))
			end
		end
	end
	if s.fire and not s.dark and FP_CFG.fire == "pool" and t - s.fire >= (FP_CFG.burn or 60) then s.dark = true; FPLog(string.format("dark t %.1f %d", t, i)) end
	if s.fire and not s.freed and (FP_CFG.hold or 0) > 0 and t - s.fire >= FP_CFG.hold then
		s.freed = true
		pcall(FailureRepairEnable, u, true); FPLog(string.format("repair again t %.1f %d", t, i))
	end
	if s.fire and FP_CFG.fire == "gun" then
		local k = FPBurning(u)
		if not k and not s.out then s.out = t; FPLog(string.format("out t %.1f %d", t, i)) end
	end
	-- the camera
	if t >= s.camEnd then
		s.cam = s.cam + 1
		local cams = FP_CFG.ships[i].cams or FP_CFG.cams
		local k = (s.cam - 1) % table.getn(cams) + 1
		local c = cams[k]
		s.camEnd = t + c[7]
		local ok, e = pcall(FPCam, u, c)
		FPLog(string.format("cam t %.1f %d %s cam %d eye %.0f %.0f %.0f at %.0f %.0f %.0f %s", t, i, FP_CFG.ships[i][2], k, c[1], c[2], c[3], c[4], c[5], c[6], ok and "" or tostring(e)))
	end
	if t - FP.hp >= 5 then
		FP.hp = t
		local ok, hp = pcall(GetHpPercentage, u)
		FPLog(string.format("hp t %.1f %d %s %.3f fire %s", t, i, FP_CFG.ships[i][2], ok and hp or -1, tostring(FPBurning(u))))
	end
end
if not FP_CFG.defer then
FP_think = THINKFN
function THINKFN(this, msg)
	local r = FP_think(this, msg)
	local ok, e = pcall(FPTick)
	if not ok and not FP.said.err then FP.said.err = true; FPLog("ERROR " .. tostring(e)) end
	return r
end
end
