-- IJN11: won by nothing lost, the headquarters goes neutral and the ships of the base are sunk, the cargo is brought to the exit, the blockade is sunk
local b, c
return function()
	local M = Mission
	if P.t() >= 60 and M.MissionPhase == 1 and not b then b = true; M.HQ.Party = 2; P.sink(M.BaseShips) end
	if P.is("primary", 2) == "open" and not c then c = true; P.put(M.Cargo, -7945, -11000) end
	if P.is("primary", 4) == "open" then P.sink(M.IowaTable); P.sink(M.HenryGang) end
end
