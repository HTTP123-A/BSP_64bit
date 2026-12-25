-- IJN27: won by the headquarters taken and the landing group
-- IJN27: phase 2: the headquarters is taken from the Americans; WAY "direct": Allied -> Japanese between two checks, "late": neutral only, captured in phase 4, "never": neutral only
local WAY = "direct"
local s = 0
return function()
	if s == 0 and P.is("primary", 1) == "open" then s = 1; P.sink(Mission.Cargos) end
	if s == 1 and P.is("primary", 2) == "open" then s = 2; at = P.t(); P.capture(Mission.HQs[1], WAY == "direct" and 1 or 2); P.sink(Mission.AlphaGuns) end
	if s == 2 and Mission.BaltHere and not Mission.BaltDead and Mission.BaltGang then P.sink(Mission.BaltGang) end
	if s == 2 and Mission.PTHere and Mission.PTGang and P.t() % 20 == 0 then P.sink(Mission.PTGang) end
	if s == 2 and P.t() == at + 400 then P.check(Mission.MissionPhase > 2, "phase " .. Mission.MissionPhase .. ", headquarters side " .. Mission.HQs[1].Party .. ", patrol boats left " .. (Mission.PTGang and table.getn(luaRemoveDeadsFromTable(Mission.PTGang)) or -1) .. ", BaseNeutral " .. tostring(Mission.BaseNeutral)) end
	if s == 2 and Mission.MissionPhase == 3 and Mission.CvPlane and P.t() % 60 == 0 then P.sink(Mission.CvPlane) end
	if s == 2 and Mission.MissionPhase == 4 and P.is("primary", 4) == "open" then s = 3; at = P.t(); if WAY == "late" then P.capture(Mission.HQs[1], 1) end end
	if s == 3 and P.t() == at + 60 then P.check(WAY ~= "late" or P.is("primary", 2) == "completed", "phase 4, headquarters side " .. Mission.HQs[1].Party .. ", primary2 " .. P.is("primary", 2)); P.sink(Mission.Targets) end
	if s == 3 and Mission.MissionPhase == 5 and Mission.Transports and P.t() % 60 == 0 then P.sink(Mission.Transports) end
	if s == 3 and P.ended() then s = 4; P.check(not (Mission.HQs[1].Party ~= 1 and P.is("primary", 2) == "completed"), "end: headquarters side " .. Mission.HQs[1].Party .. ", primary2 " .. P.is("primary", 2)) end
end
