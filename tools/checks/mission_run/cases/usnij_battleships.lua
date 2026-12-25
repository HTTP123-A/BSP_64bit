-- USNIJ: escorts and installations destroyed, the damaged battleships still afloat: no victory until they are sunk
local real = AddDamage
AddDamage = function(u, v) if u and u.Class and u.Class.Type == "BattleShip" then return end return real(u, v) end     -- the stub's battleships would die of the damage they start with
return function()
	local t = P.t()
	if P.ended() then return end
	if t == 60 then P.sink(Mission.JapCV) end
	if P.is("primary", 2) == "open" and not Mission.k then Mission.k = t; P.sink(Mission.JapEscorts) end
	if P.is("primary", 3) == "open" and not Mission.g and t > Mission.k + 30 then Mission.g = t; P.sink(Mission.Guns) end
	if Mission.g and t == Mission.g + 60 then P.sink(Mission.JapBB) end
	if t == 1 then P.last(function() P.check(P.ends() == "won" and Mission.g and table.getn(luaRemoveDeadsFromTable(Mission.JapBB)) == 0, "ended: " .. P.ends() .. ", battleships afloat " .. table.getn(luaRemoveDeadsFromTable(Mission.JapBB))) end) end
end
