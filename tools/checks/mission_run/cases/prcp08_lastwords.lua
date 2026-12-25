-- PRCP08: the last plane is lost while the words after the train are spoken: the mission stays won
-- the stub's train has no wagons and its squadrons one plane: give it 8 wagons (things of no use) and 3 planes for a B-29 squadron
local real = GetSquadronPlanes
GetSquadronPlanes = function(u) local l = real(u); if table.getn(l) == 1 and l[1].Class and l[1].Class.ID == 117 then return { u, u, u } end return l end
local wag
local function train()
	if wag or not Mission or not Mission.Train or not Mission.PrimaryTargets then return end
	local used = {}
	for _, k in ipairs({ "PrimaryTargets", "SecondaryObjects", "Oiltanks", "BomberTargets" }) do for _, u in pairs(Mission[k] or {}) do used[u.ID] = true end end
	wag = {}
	for _, u in ipairs(P.alive()) do
		if table.getn(wag) < 8 and u.Class and u.Class.Type == "LandFort" and not used[u.ID] and not string.find(u.Name, "Bridge") and not string.find(u.Name, "bridge") then wag[table.getn(wag) + 1] = u; SetInvincible(u, true) end
	end
	Mission.Train.Members = wag
end
local n, f = 0, false
return function()
	local t = P.t(); train()
	if t == 1 then P.last(function() P.check(P.ends() == "won", "ended: " .. P.ends()) end) end
	if P.ended() then return end
	if Mission.MissionPhase == 2 and P.is("primary", 1) == "open" and t > 10 then P.sink(Mission.PrimaryTargets) end
	if Mission.MissionPhase == 4 and P.is("primary", 3) == "open" then
		if n < 4 then if Mission.PlayerPlane and not Mission.PlayerPlane.Dead then n = n + 1; P.kill(Mission.PlayerPlane) end return end
		if Mission.PlayerPlane and not Mission.PlayerPlane.Dead then P.kill(Mission.Train.Members[1]); f = true end
	elseif f and t then P.kill(Mission.PlayerPlane) end
end
