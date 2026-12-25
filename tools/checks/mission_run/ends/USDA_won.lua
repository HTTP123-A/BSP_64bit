-- USDA: won by the attack fleet sunk, the air raid shot down, the five carriers sunk and the last Japanese headquarters captured
-- STUB GAP: every ship has 1000 HP here, so the script's AddDamage at the start (6000 to the Alaska, 3000 to her escorts) sinks the player's group. Only that start damage is left out
local damage = AddDamage
rawset(_G, "AddDamage", function(u, v) if P.t() > 0 then return damage(u, v) end end)
local near, landing
local function first(list) for _, u in ipairs(list or {}) do if not u.Dead then return P.kill(u) end end end
P.last(function()
	P.check(P.ends() == "won", "the mission is won once: " .. P.ends())
	for i = 1, 5 do P.check(P.is("primary", i) == "completed", "primary " .. i .. " is " .. tostring(P.is("primary", i))) end
end)
return function()
	local t = P.t()
	if P.ended() then return end
	if P.is("primary", 2) == "open" then
		if math.mod(t, 10) == 0 then first(Mission.IJNAttackGrp) end                 -- guns of the Des Moines groups
	end
	if P.is("primary", 3) == "open" and math.mod(t, 5) == 0 then first(Mission.JapBombers) end   -- fighters of the six carriers
	if P.is("primary", 4) == "open" and P.is("primary", 3) == "completed" and math.mod(t, 20) == 0 then first(Mission.JapCV) end   -- their bombers
	if P.is("primary", 5) == "open" then
		local T1 = Mission.USTroops[1]
		if not landing then landing = true; for _, u in ipairs(Mission.USTroops) do LeaveFormation(u); NavigatorMoveToPos(u, Mission.MainHQ) end end   -- the player's own orders to the two transports
		if math.mod(t, 10) == 0 then first(Mission.BaseDefendas) end                 -- guns of the Concorde and the Constellation
		if not near and luaGetDistance(T1, Mission.MainHQ) < 2000 then near = true; P.check(true, "transport " .. math.floor(luaGetDistance(T1, Mission.MainHQ)) .. " m from the headquarters"); P.capture(Mission.MainHQ, 0) end   -- the troops take it
	end
end
