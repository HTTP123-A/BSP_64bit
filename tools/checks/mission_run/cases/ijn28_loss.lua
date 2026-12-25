-- IJN28: five capital ships are enough (primary 1); LIST is sunk, then the first attackers
local LIST = "IJNCV"
local s = 0
return function()
	if s == 0 and P.is("primary", 1) == "open" then s = 1; at = P.t(); P.sink(Mission[LIST]) end
	if s == 1 and P.t() == at + 30 then P.sink(Mission.InitAttackers) end
	if s == 1 and P.t() == at + 800 then s = 2; P.check(Mission.BlockActive and Mission.BacklineHere, LIST .. " sunk, capital ships " .. table.getn(luaRemoveDeadsFromTable(Mission.IJNCapitalShips)) .. ", blockade " .. tostring(Mission.BlockActive) .. ", backline " .. tostring(Mission.BacklineHere) .. ", ended " .. tostring(P.ended())) end
end
