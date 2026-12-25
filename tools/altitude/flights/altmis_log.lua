-- ==== flight log of the altitude layer (test copies only): fly_all.py appends this behind autoplay.lua. ALTM = { watch = { [class id] = true } }.
-- "ALTM t=.. id=.. class=.. party=.. name=.. x= y= z= n= ammo=" every 10 s for each watched squadron, "ALTM DROP" when its bombs are gone, "ALTM GONE" when it is
-- dead or has left the map. The commands of the mission stay as they are: this only looks.
ALTM.sq, ALTM.wrapped = {}, {}
function ALTMLook()
	local t = GameTime(); ALTM.t0 = ALTM.t0 or t; t = t - ALTM.t0
	if ALTM.last and t - ALTM.last < 2 then return end
	ALTM.last = t; local seen = {}
	for word, party in pairs({ US = PARTY_ALLIED, JP = PARTY_JAPANESE }) do
		for _, u in pairs(luaGetOwnUnits("plane", party) or {}) do
			local c = u.ClassID or u.Class and u.Class.ID
			if ALTM.watch[c] and not u.Dead then
				local p, a, s = GetPosition(u), GetProperty(u, "ammoType"), ALTM.sq[u.ID]; local ok, n = pcall(function() return table.getn(GetSquadronPlanes(u)) end)
				if not s then s = { log = -99, class = c, party = word, name = tostring(u.Name) }; ALTM.sq[u.ID] = s end
				seen[u.ID] = true; s.x, s.y, s.z, s.n = p.x, p.y, p.z, ok and n or -1
				local line = string.format("t=%.0f id=%s class=%d party=%s name=%s x=%.0f y=%.0f z=%.0f n=%d ammo=%s", t, tostring(u.ID), c, word, string.gsub(s.name, " ", "_"), p.x, p.y, p.z, s.n, tostring(a))
				if s.ammo and s.ammo ~= 0 and a == 0 then print("ALTM DROP " .. line) end
				s.ammo = a or s.ammo
				if t - s.log >= 10 then s.log = t; print("ALTM " .. line) end
			end
		end
	end
	for id, s in pairs(ALTM.sq) do if not seen[id] and not s.gone then s.gone = true; print(string.format("ALTM GONE t=%.0f id=%s class=%d party=%s y=%.0f x=%.0f z=%.0f", t, tostring(id), s.class, s.party, s.y, s.x, s.z)) end end
end
ALTM.SetThink = SetThink                                  -- on top of the wrapper of autoplay.lua
SetThink = function(this, name)
	if type(name) == "string" and _G[name] and not ALTM.wrapped[name] then
		ALTM.wrapped[name] = true; local inner = _G[name]
		_G[name] = function(a, b) local ok, e = pcall(ALTMLook); if not ok and not ALTM.bad then ALTM.bad = true; print("ALTM ERROR " .. tostring(e)) end return inner(a, b) end
	end
	return ALTM.SetThink(this, name)
end
-- own fighters go for the enemy's planes: autoplay.lua leaves them to the player
function ALTMFighters(own, foe)
	local planes, prey = {}, {}
	for _, u in pairs(luaGetOwnUnits("plane", own) or {}) do if not u.Dead and u.Class.Type == "Fighter" then planes[#planes + 1] = u end end
	for _, u in pairs(luaGetOwnUnits("plane", foe) or {}) do if not u.Dead then prey[#prey + 1] = u end end
	for _, f in ipairs(planes) do
		local best, bd
		for _, e in ipairs(prey) do local d = luaGetDistance(f, e); if (not bd or d < bd) and d < 15000 then best, bd = e, d end end
		if best and UnitGetAttackTarget(f) == nil then PilotSetTarget(f, best) end
	end
end
