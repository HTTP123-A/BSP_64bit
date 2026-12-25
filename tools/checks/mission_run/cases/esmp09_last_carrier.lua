-- ESMP09: one carrier is left and the player's fleet is sunk: "Your fleet must remain above 35% health" is failed
local s = 0
P.last(function() P.check(P.is("primary", 1) == "failed", "fleet sunk, primary1 " .. tostring(P.is("primary", 1)) .. ", ends " .. tostring(P.ends())) end)
return function()
	if s == 0 and Mission.Stage == 1 and P.is("primary", 1) == "open" and P.t() > 60 then s = 1; at = P.t(); local cv = luaRemoveDeadsFromTable(Mission.CVs); for i = 2, table.getn(cv) do P.kill(cv[i]) end end
	if s == 1 and P.t() > at + 10 then s = 2; P.sink(Mission.CenterForce) end
	if s == 2 and P.t() > at + 60 then s = 3; P.stop() end
end
