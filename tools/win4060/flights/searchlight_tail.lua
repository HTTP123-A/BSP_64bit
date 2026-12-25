-- ==== SEARCHLIGHT flight (test package only): the owner's scene of 24.12 (IJN11, Zao at night). The mission's own fight is frozen after its
-- intro; the light cruiser Sakawa (the lamp ship, AI: it lights an enemy it sees within [night] beam_m by itself) gets an enemy cruiser SLT.dist m
-- ahead, broadside on. Three fixed camera poses of SLT.hold s each, from mission clock SLT.at on:
--   pose 1 "along"  behind and above the lamp ship, looking down the beam at the enemy (the owner's view: the ship must stay visible)
--   pose 2 "side"   abeam of the beam: the cone from the side (thin with distance, smooth border)
--   pose 3 "target" near the enemy ship: the beam falls on it
-- After the poses the player's own ship (Zao) is selected and the game's own camera comes back (key O = the player's lamp).
-- Lines "SLT ..." in engine.log / the game's output. Judge: searchlight_judge.py. ====
SLT = { at = 45, hold = 30, dist = 1000, step = 0, lamp = "Sakawa", foe = "NewOrleans1", keep = { "Zao" }, last = -99 }
local function SLTquiet()
	for _, list in ipairs({ Mission.ZaoGang or {}, Mission.BaseShips or {}, Mission.FarragutSquad or {}, Mission.KiddSquad or {}, Mission.GearingSquad or {}, Mission.PTGang or {} }) do
		for _, u in pairs(list) do if u and not u.Dead then pcall(UnitHoldFire, u); pcall(SetInvincible, u, 0.9) end end
	end
end
local function SLTpose(name, cam, camParent, aim, aimParent)
	local function at(kind, p, parent, t)
		return { ["postype"] = kind, ["position"] = { ["pos"] = { ["x"] = p[1], ["y"] = p[2], ["z"] = p[3] }, ["parent"] = parent }, ["moveTime"] = t, ["transformtype"] = "keepall" }
	end
	local P = { at("camera", cam, camParent, 0), at("target", aim, aimParent, 0), at("target", aim, aimParent, 0), at("camera", cam, camParent, SLT.hold - 1) }
	local ok, e = pcall(luaIngameMovie, P, nil, false)
	pcall(BlackBars, false)
	print(string.format("SLT pose %s t %.0f camera %s %s", name, GameTime(), tostring(ok), tostring(e)))
end
function SLTTick()
	local t = GameTime()
	if t < SLT.at - 12 then return end
	local lamp, foe = FindEntity(SLT.lamp), FindEntity(SLT.foe)
	if not lamp or not foe or lamp.Dead or foe.Dead then if t - SLT.last > 10 then SLT.last = t; print("SLT ERROR no lamp ship or enemy") end return end
	if SLT.step == 0 then
		SLT.step = 1
		SLTquiet()
		if IsInFormation and IsInFormation(lamp) then pcall(LeaveFormation, lamp) end
		if IsInFormation and IsInFormation(foe) then pcall(LeaveFormation, foe) end
		local p = GetPosition(lamp)
		SLT.x, SLT.z = p.x, p.z
		pcall(PutTo, lamp, { x = p.x, y = 0, z = p.z }, 0)
		pcall(PutTo, foe, { x = p.x, y = 0, z = p.z + SLT.dist }, 90)
		pcall(NavigatorStop, lamp); pcall(NavigatorStop, foe); pcall(SetShipSpeed, lamp, 0); pcall(SetShipSpeed, foe, 0)
		print(string.format("SLT placed lamp %s at %.0f %.0f, enemy %s %.0f m ahead", SLT.lamp, p.x, p.z, SLT.foe, SLT.dist))
		return
	end
	local pose = math.floor((t - SLT.at) / SLT.hold) + 1
	if t >= SLT.at and pose ~= SLT.pose then
		SLT.pose = pose
		if pose == 1 then SLTpose("along", { 12, 48, -150 }, lamp, { 0, 12, 0 }, foe)
		elseif pose == 2 then SLTpose("side", { -420, 60, 380 }, lamp, { 0, 14, 480 }, lamp)
		elseif pose == 3 then SLTpose("target", { 170, 28, SLT.dist - 230 }, lamp, { 0, 10, 0 }, foe)
		elseif pose == 4 then pcall(SetSelectedUnit, FindEntity("Zao")); pcall(EnableInput, true); print("SLT own t " .. math.floor(t)) end
	end
	if t - SLT.last >= 5 then
		SLT.last = t
		local a, b = GetPosition(lamp), GetPosition(foe)
		print(string.format("SLT t %.0f pose %s lamp %.0f %.0f %.0f enemy %.0f %.0f %.0f", t, tostring(SLT.pose), a.x, a.y, a.z, b.x, b.y, b.z))
	end
end
local SLT_think = lua_Think
function lua_Think(this, msg)
	local ok, e = pcall(SLTTick); if not ok and not SLT.said then SLT.said = true; print("SLT ERROR " .. tostring(e)) end
	return SLT_think(this, msg)
end
