-- IJN10: won by the three bases are taken while Lexington and Saratoga live (sunk only 200 s later), then all US planes are shot down
local a, b, c, d
return function()
	local M = Mission
	if M.MissionPhase == 1 and P.is("primary", 4) == "open" and not a then a = P.t(); for _, u in pairs(M.HQs) do P.capture(u, 1) end end
	if a and not d and P.t() >= a + 60 then d = true; P.check(P.is("primary", 4) == "open" and M.MissionPhase == 1, "bases taken, " .. table.getn(luaRemoveDeadsFromTable(M.USCV)) .. " carriers afloat: phase " .. M.MissionPhase .. ", primary 4 " .. P.is("primary", 4)) end
	if a and P.t() == a + 200 and M.MissionPhase == 1 then P.sink(M.USCV) end
	if M.MissionPhase == 2 and P.is("primary", 3) == "open" and not b then b = true; P.sink(M.USPlanes) end
	if P.ended() and not c then c = true; P.check(table.getn(luaRemoveDeadsFromTable(M.USCV)) == 0, "end " .. P.ended() .. " with " .. table.getn(luaRemoveDeadsFromTable(M.USCV)) .. " carriers afloat, primary 4 " .. P.is("primary", 4)) end
end
