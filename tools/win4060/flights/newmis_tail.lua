-- ==== NEWMIS flight (test package only): appended to a new mission's script (tools/newmis), with NMA = { think, own, foe } set in front by NEWMIS.sh.
-- Auto-play for the player's side: from mission clock 20 s every 20 s each own ship free-attacks and sails at the nearest enemy (NMA.prio first,
-- stops closing at NMA.stand m, default 2500; torpedoes on; NMA.nomove: no course orders, only the target - a ship sent straight at a gun
-- on land runs aground, flight R2 of PW04);
-- every 30 s one line "NMA t <s> own <alive>/<n> foe <alive>/<n> p1 <state> p2 <state> s1 <state> s2 <state>" (state: - not added, A active, OK done, X failed).
-- The mission's own lines (NEWMIS <id> ...) say win / loss. Judge: NEWMIS.sh ====
NMA.last, NMA.lastcmd, NMA.t0 = -99, -99, nil
function NMAList(names)
	local out = {}
	for _, n in ipairs(names) do local u = FindEntity(n); if u then out[#out + 1] = u end end
	return out
end
function NMAState(level, i)
	local o = Mission and Mission.Objectives and Mission.Objectives[level] and Mission.Objectives[level][i]
	if not o then return "none" end
	if o.Success == true then return "OK" elseif o.Success == false then return "X" elseif o.Active then return "A" else return "-" end
end
-- a target is up while not dead and above 1 % hull (flight PW04 R5: a land battery at 0 % is not Dead, and every ship kept firing at it)
function NMAUp(f)
	if f.Dead then return false end
	local ok, hp = pcall(GetHpPercentage, f)
	return not (ok and hp and hp <= 0.01)
end
function NMATick()
	local t = GameTime()
	if not NMA.ownu then NMA.ownu = NMAList(NMA.own); NMA.foeu = NMAList(NMA.foe); NMA.prioU = NMAList(NMA.prio or {}); print("NMA start own " .. #NMA.ownu .. " foe " .. #NMA.foeu) end
	if t >= 20 and t - NMA.lastcmd >= 20 then
		NMA.lastcmd = t
		for _, u in ipairs(NMA.ownu) do
			if not u.Dead then
				local best, bd = nil, nil
				for _, f in ipairs(NMA.prioU or {}) do      -- the targets a player goes for first (Savo: the heavy cruisers) when within 12 km
					if NMAUp(f) then local d = luaGetDistance(u, f); if d < 12000 and (not bd or d < bd) then best, bd = f, d end end
				end
				if not best then
					for _, f in ipairs(NMA.foeu) do
						if NMAUp(f) then local d = luaGetDistance(u, f); if not bd or d < bd then best, bd = f, d end end
					end
				end
				if NMA.nomove then pcall(UnitFreeFire, u); pcall(ArtilleryEnable, u, true) else pcall(UnitFreeAttack, u) end
				pcall(TorpedoEnable, u, true)
				if best and NMA.nomove then
					-- NMA.nomove (shore targets, PW04): keep the mission's own course orders (the channel, the anchorage), only pick the target
					if bd < 9000 then pcall(SetFireTarget, u, best) end
				elseif best then
					if IsInFormation and IsInFormation(u) then pcall(LeaveFormation, u) end
					if bd > (NMA.stand or 2500) then pcall(NavigatorAttackMove, u, best, {}) else pcall(SetFireTarget, u, best) end
				end
			end
		end
	end
	if t - NMA.last >= 30 then
		NMA.last = t
		local a, b = 0, 0
		for _, u in ipairs(NMA.ownu) do if not u.Dead then a = a + 1 end end
		for _, u in ipairs(NMA.foeu) do if not u.Dead then b = b + 1 end end
		print(string.format("NMA t %.0f own %d/%d foe %d/%d p1 %s p2 %s s1 %s s2 %s", t, a, #NMA.ownu, b, #NMA.foeu,
			NMAState("primary", 1), NMAState("primary", 2), NMAState("secondary", 1), NMAState("secondary", 2)))
	end
end
NMA.inner = _G[NMA.think]
_G[NMA.think] = function(this, msg)
	local ok, e = pcall(NMATick); if not ok and not NMA.said then NMA.said = true; print("NMA ERROR " .. tostring(e)) end
	return NMA.inner(this, msg)
end
