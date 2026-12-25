-- IJN26: phase 1: the carrier NAME is sunk, three others live, then the Hornet group is beaten
local NAME = "Zuiho"
return function()
	if P.t() == 90 then P.kill(NAME) end
	if P.t() == 130 then P.sink(Mission.IntroCv) end
	if P.t() == 900 then P.check(Mission.MissionPhase == 3 or P.ended(), NAME .. " sunk, own carriers " .. table.getn(luaRemoveDeadsFromTable(Mission.ToeSuccCV)) .. ", phase " .. Mission.MissionPhase .. ", ended " .. tostring(P.ended())) end
end
