-- ==== HULL DECAL AMMO flight tail (test package only): TRN9 community_allied. Three stopped Japanese cruisers of different tonnage (so the damage
-- model's log lines tell them apart), held above 45 % HP, are attacked one after the other from the starboard side, only the slot's attackers in range:
--   AP = Takao (69) by a Northampton (19, 8 in APHE), HE = Mogami (67) by two Fletchers (23, 5 in/38 HE, torpedoes off), TORP = Tone (68: grey, Agano's black camouflage hid the tear) by two Fletchers (381, guns off).
-- Then every target is seen close from starboard; then the hull fixes of 23-24.12: DDG-173 (1012) at the waterline, Black Swan / Admirable / PC-461
-- (1955 1957 1958) near and far (LOD2). One line per camera view: "HDA t <s> view <tag> <what> <name> hp <h>" (ammo_judge.py reads them). ====
HDA = { k = 0, u = {}, first = 12, v = 0 }
HDA.spawn = {
	{ "AP", 69, PARTY_JAPANESE, 1200, 0 }, { "HE", 67, PARTY_JAPANESE, 2700, 0 }, { "TORP", 68, PARTY_JAPANESE, 4200, 0 },
	{ "aAP1", 19, PARTY_ALLIED, 1200, 5200 }, { "aHE1", 23, PARTY_ALLIED, 2400, 5200 }, { "aHE2", 23, PARTY_ALLIED, 2900, 5200 },
	{ "aTORP1", 381, PARTY_ALLIED, 3900, 5200 }, { "aTORP2", 381, PARTY_ALLIED, 4500, 5200 },
	{ "KONGO", 1012, PARTY_ALLIED, -1500, 1500 }, { "SWAN", 1955, PARTY_ALLIED, -2200, 1500 }, { "ADMIRABLE", 1957, PARTY_ALLIED, -2700, 1500 }, { "PC461", 1958, PARTY_ALLIED, -3200, 1500 },
}
HDA.slot = {   -- target, attackers, metres to starboard, metres along, seconds
	{ "AP", { "aAP1" }, { 550 }, { 0 }, 60 },
	{ "HE", { "aHE1", "aHE2" }, { 450, 450 }, { -90, 90 }, 45 },
	{ "TORP", { "aTORP1", "aTORP2" }, { 900, 900 }, { -30, 30 }, 80 },
}
HDA.view = {   -- tag, what, elevation deg, azimuth deg (270 = starboard beam, 90 = port), metres
	{ "AP", "beam", 5, 270, 85 }, { "AP", "close", 7, 285, 50 }, { "AP", "bow", 8, 320, 85 },
	{ "HE", "beam", 5, 270, 85 }, { "HE", "close", 7, 255, 50 }, { "HE", "bow", 8, 320, 85 },
	{ "TORP", "full", 4, 270, 150 }, { "TORP", "beam", 4, 270, 85 }, { "TORP", "close", 4, 285, 50 }, { "TORP", "bow", 5, 315, 75 },
	{ "HE", "late", 6, 270, 85 }, { "AP", "late", 6, 260, 70 },
	{ "KONGO", "waterline", 2, 270, 110 }, { "KONGO", "port", 3, 90, 110 }, { "KONGO", "quarter", 4, 220, 80 },
	{ "SWAN", "near", 6, 290, 75 }, { "SWAN", "far", 5, 290, 350 }, { "ADMIRABLE", "near", 6, 290, 60 }, { "ADMIRABLE", "far", 5, 290, 350 }, { "PC461", "near", 6, 290, 50 }, { "PC461", "far", 5, 290, 350 },
}
local HdaPre = luaPrecacheUnits
function luaPrecacheUnits() for _, s in ipairs(HDA.spawn) do PrepareClass(s[2]) end; HdaPre() end
local HdaInit = luaUSN_SeaTraining
function luaUSN_SeaTraining(this) HdaInit(this); print("HDA hook loaded"); luaDelay(luaHdaSpawn, HDA.first) end
local function ent(unit) if type(unit) == "table" then return unit end; local ok, f = pcall(FindEntity, unit); return ok and f or nil end
function luaHdaSpawn()      -- one a second
	HDA.k = HDA.k + 1; local s = HDA.spawn[HDA.k]
	if not s then print("HDA spawned"); HDA.k = 0; luaDelay(luaHdaSlot, 5) return end
	local r = GetPosition(Mission.Replenish or Mission.SY); local l = GetPosition(Mission.NavLookat)
	local dx, dz = l.x - r.x, l.z - r.z; local n = (dx * dx + dz * dz) ^ 0.5; if n < 1 then dx, dz, n = 1, 0, 1 end; dx = dx / n; dz = dz / n
	local pos = { x = r.x + dx * s[4] + dz * s[5], y = r.y, z = r.z + dz * s[4] - dx * s[5] }
	local ok, err = pcall(SpawnNew, { ["party"] = s[3],
		["groupMembers"] = { { ["Type"] = s[2], ["Name"] = "HDA_" .. s[1], ["Crew"] = 2, ["Race"] = s[3] == PARTY_ALLIED and USA or JAPAN, ["NumSlots"] = 0, ["MaxInAirPlanes"] = 0, }, },
		["area"] = { ["refPos"] = pos, ["angleRange"] = { DEG(0), DEG(0) }, ["lookAt"] = { x = pos.x + dx * 9000, y = pos.y, z = pos.z + dz * 9000 } },
		["callback"] = "luaHdaGot",
		["excludeRadiusOverride"] = { ["ownHorizontal"] = 100, ["enemyHorizontal"] = 100, ["ownVertical"] = 5, ["enemyVertical"] = 5, ["formationHorizontal"] = 100, }, })
	if not ok then print("HDA ERROR spawn " .. s[1] .. " " .. tostring(err)) end
	luaDelay(luaHdaSpawn, 1)
end
function luaHdaGot(unit)
	local u = ent(unit); if type(u) ~= "table" then print("HDA ERROR odd unit " .. tostring(unit)) return end
	local tag = string.gsub(tostring(u.Name), "^HDA_", ""); HDA.u[tag] = u
	pcall(NavigatorStop, u); pcall(ArtilleryEnable, u, false); pcall(TorpedoEnable, u, false); pcall(UnitSetFireStance, u, 0)
	pcall(SetInvincible, u, (tag == "AP" or tag == "HE" or tag == "TORP") and 0.45 or 0.8)
	print(string.format("HDA got %s class %s %s", tag, tostring(u.Class and u.Class.ID), tostring(u.Class and u.Class.Name)))
end
function luaHdaCam(tag, what, theta, rho, dist)
	local u = HDA.u[tag]; if not u then print("HDA ERROR no unit " .. tag) return end
	local ok, e = pcall(luaCamOnTargetFree, u, theta, rho, dist, false, "noupdate", 0.1); pcall(EnableInput, true)
	local okH, hp = pcall(GetHpPercentage, u)
	print(string.format("HDA t %.1f view %s %s %s hp %s%s", GameTime(), tag, what, tostring(u.Class and u.Class.Name), okH and string.format("%.2f", hp or -1) or "?", ok and "" or (" ERROR " .. tostring(e))))
end
function luaHdaSlot()
	HDA.k = HDA.k + 1; local s = HDA.slot[HDA.k]
	if not s then print("HDA attacks done"); luaDelay(luaHdaView, 6) return end
	local t = HDA.u[s[1]]; if not t then print("HDA ERROR no target " .. s[1]); luaDelay(luaHdaSlot, 1) return end
	luaHdaCam(s[1], "attack", 7, 300, 140)
	for i, n in ipairs(s[2]) do local a = HDA.u[n]; if a then
		pcall(PutRelTo, a, t, { x = s[3][i], y = 0, z = s[4][i] }); pcall(NavigatorStop, a)
		pcall(ArtilleryEnable, a, s[1] ~= "TORP"); pcall(TorpedoEnable, a, s[1] == "TORP"); pcall(UnitFreeAttack, a); pcall(UnitSetFireStance, a, 2)
		local ok, e = pcall(SetFireTarget, a, t); if not ok then print("HDA ERROR fire " .. tostring(e)) end
	end end
	print(string.format("HDA t %.1f slot %s", GameTime(), s[1])); luaDelay(luaHdaStop, s[5])
end
function luaHdaStop()
	local s = HDA.slot[HDA.k]
	for _, n in ipairs(s[2]) do local a = HDA.u[n]; if a then
		pcall(SetFireTarget, a, nil); pcall(ArtilleryEnable, a, false); pcall(TorpedoEnable, a, false); pcall(UnitSetFireStance, a, 0); pcall(PutRelTo, a, a, { x = 6000, y = 0, z = 0 }); pcall(NavigatorStop, a) end end
	print(string.format("HDA t %.1f stop %s", GameTime(), s[1]))
	luaDelay(luaHdaSlot, 3)
end
function luaHdaView()
	HDA.v = HDA.v + 1; local v = HDA.view[HDA.v]
	if not v then print("HDA done") return end
	luaHdaCam(v[1], v[2], v[3], v[4], v[5]); luaDelay(luaHdaView, 5)
end
