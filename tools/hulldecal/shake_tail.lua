-- ==== HULL DECAL SHAKE flight tail (test package only): TRN9 community_allied. Takao (69) under way, 18 m/s ordered, in the mission's own swell (Hs 1.9 m), held above
-- 60 % HP (the guns stop at 63 %: a wreck slows down), is hit from starboard by a Northampton (19, 8 in APHE) and a Fletcher (23, 5 in/38 HE) that keep station beside her. Then the guns are silent and
-- a camera rides with her: the marks must stand still on their plates (shake_judge.py: the renderer's meter [render] hull_decals_probe and the pictures).
-- Last a decoy that jumps from bearing to bearing: her turrets train with marks on them (the meter's line "turned parts").
-- Lines: "SHK t <s> view <what> hp <h>", "SHK t <s> go <m/s> hp <h>" every 5 s. SHK.t = seconds of the mission clock (burst_clock of SHAKE.sh counts on "beam").
SHK = { k = 0, u = {}, n = 0, v = 0 }
SHK.spawn = { { "TGT", 69, PARTY_JAPANESE, -1500, 0 }, { "AP1", 19, PARTY_ALLIED, -1500, 5200 }, { "HE1", 23, PARTY_ALLIED, -1900, 5200 } }
SHK.far = 0     -- m farther to the side: a place far from the map's centre (shake_fly.sh SHK_FAR), where a float of a world position has 1 mm steps
SHK.t = { spawn = 12, attack = 34, quiet = 94 }
SHK.view = {   -- start, what, elevation deg, azimuth deg (270 = starboard beam, 0 = ahead), metres
	{ 98, "beam", 7, 270, 75 }, { 130, "close", 8, 290, 55 }, { 146, "stern", 10, 235, 80 }, { 158, "turrets", 14, 310, 70 }, { 190, "end", 7, 270, 90 },
}
local ShkPre = luaPrecacheUnits
function luaPrecacheUnits() for _, s in ipairs(SHK.spawn) do PrepareClass(s[2]) end; ShkPre() end
local ShkInit = luaUSN_SeaTraining
function luaUSN_SeaTraining(this) ShkInit(this); print("SHK hook loaded"); luaDelay(luaShkSpawn, SHK.t.spawn) end
local function ent(unit) if type(unit) == "table" then return unit end; local ok, f = pcall(FindEntity, unit); return ok and f or nil end
local function say(what, ok, e) if not ok then print("SHK ERROR " .. what .. " " .. tostring(e)) end end
function luaShkSpawn()      -- one a second
	SHK.k = SHK.k + 1; local s = SHK.spawn[SHK.k]
	if not s then print("SHK spawned"); luaDelay(luaShkTick, 1) return end
	local r = GetPosition(Mission.Replenish or Mission.SY); local l = GetPosition(Mission.NavLookat)
	local dx, dz = l.x - r.x, l.z - r.z; local n = (dx * dx + dz * dz) ^ 0.5; if n < 1 then dx, dz, n = 1, 0, 1 end; dx = dx / n; dz = dz / n
	SHK.dx = dx; SHK.dz = dz
	local pos = { x = r.x + dx * s[4] + dz * (s[5] + SHK.far), y = r.y, z = r.z + dz * s[4] - dx * (s[5] + SHK.far) }
	local ok, err = pcall(SpawnNew, { ["party"] = s[3],
		["groupMembers"] = { { ["Type"] = s[2], ["Name"] = "SHK_" .. s[1], ["Crew"] = 2, ["Race"] = s[3] == PARTY_ALLIED and USA or JAPAN, ["NumSlots"] = 0, ["MaxInAirPlanes"] = 0, }, },
		["area"] = { ["refPos"] = pos, ["angleRange"] = { DEG(0), DEG(0) }, ["lookAt"] = { x = pos.x + dx * 9000, y = pos.y, z = pos.z + dz * 9000 } },
		["callback"] = "luaShkGot",
		["excludeRadiusOverride"] = { ["ownHorizontal"] = 100, ["enemyHorizontal"] = 100, ["ownVertical"] = 5, ["enemyVertical"] = 5, ["formationHorizontal"] = 100, }, })
	say("spawn " .. s[1], ok, err); luaDelay(luaShkSpawn, 1)
end
local function quiet(a) pcall(SetFireTarget, a, nil); pcall(ArtilleryEnable, a, false); pcall(TorpedoEnable, a, false); pcall(UnitSetFireStance, a, 0) end
function luaShkGot(unit)
	local u = ent(unit); if type(u) ~= "table" then print("SHK ERROR odd unit " .. tostring(unit)) return end
	local tag = string.gsub(tostring(u.Name), "^SHK_", ""); SHK.u[tag] = u; quiet(u); pcall(SetInvincible, u, tag == "TGT" and 0.60 or 0.8)
	if tag == "TGT" then local p = GetPosition(u)
		say("move", pcall(NavigatorMoveToPos, u, { x = p.x + SHK.dx * 9000, y = p.y, z = p.z + SHK.dz * 9000 })); say("speed", pcall(SetShipSpeed, u, 18))
	else pcall(NavigatorStop, u) end
	print(string.format("SHK got %s class %s %s", tag, tostring(u.Class and u.Class.ID), tostring(u.Class and u.Class.Name)))
end
local function ahead(u) local p = GetPosition(u); pcall(NavigatorMoveToPos, u, { x = p.x + SHK.dx * 9000, y = p.y, z = p.z + SHK.dz * 9000 }); pcall(SetShipSpeed, u, 18) end
local function put(a, x, z) pcall(PutRelTo, a, SHK.u.TGT, { x = x, y = 0, z = z }); pcall(NavigatorStop, a) end
function luaShkTick()       -- every second
	local t, u = GameTime(), SHK.u.TGT; SHK.n = SHK.n + 1; luaDelay(luaShkTick, 1)
	if not u then if SHK.n == 5 then print("SHK ERROR no target ship") end return end
	local ok, hp = pcall(GetHpPercentage, u); hp = ok and hp or -1
	if SHK.n % 5 == 0 then local p = GetPosition(u)
		if SHK.p then local a, b = p.x - SHK.p.x, p.z - SHK.p.z; print(string.format("SHK t %.1f go %.1f hp %.2f y %.2f at %.0f %.0f", t, (a * a + b * b) ^ 0.5 / math.max(t - SHK.pt, 0.01), hp, p.y, p.x, p.z)) end
		SHK.p = { x = p.x, z = p.z }; SHK.pt = t   -- again: a ship that is told to shoot turns to her target and slows down
		ahead(u) end
	local A, H = SHK.u.AP1, SHK.u.HE1
	if t >= SHK.t.attack and t < SHK.t.quiet and hp >= 0.63 and not SHK.off and A and H then
		if SHK.n % 6 == 0 or not SHK.on then put(A, 550, 40); put(H, 450, -60) end
		if not SHK.on then SHK.on = true; print(string.format("SHK t %.1f attack", t))
			for _, a in ipairs({ A, H }) do pcall(ArtilleryEnable, a, true); pcall(UnitFreeAttack, a); pcall(UnitSetFireStance, a, 2); say("fire", pcall(SetFireTarget, a, u)) end end
	elseif (t >= SHK.t.quiet or (SHK.on and hp < 0.63)) and not SHK.off and A and H then
		SHK.off = true; for i, a in ipairs({ A, H }) do quiet(a); put(a, 6000, 1500 * i) end;   -- not both on one spot: then the marks of the one lie on the other, and she drifts off
		 print(string.format("SHK t %.1f quiet", t))
	end
	local v = SHK.view[SHK.v + 1]
	if v and t >= v[1] then
		SHK.v = SHK.v + 1; local okC, e = pcall(luaCamOnTargetFree, u, v[3], v[4], v[5], false, "noupdate", 0.1); pcall(EnableInput, true)
		print(string.format("SHK t %.1f view %s hp %.2f", t, v[2], hp)); say("camera", okC, e)
		SHK.train = v[2] == "turrets"
		if SHK.train then pcall(ArtilleryEnable, u, true); pcall(UnitSetFireStance, u, 2) elseif v[2] == "end" then quiet(u); print("SHK done") end
	end
	if SHK.train and H and SHK.n % 6 == 0 then   -- the decoy: bow, beams, quarters in turn, 2500 m off
		SHK.b = (SHK.b or 0) + 1; local b = ({ 60, 130, 300, 230, 20 })[(SHK.b - 1) % 5 + 1] * math.pi / 180
		put(H, 2500 * math.sin(b), 2500 * math.cos(b)); say("train", pcall(SetFireTarget, u, H)); ahead(u) end
end
