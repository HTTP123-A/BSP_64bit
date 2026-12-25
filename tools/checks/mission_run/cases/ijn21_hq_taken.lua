-- IJN21: phase 2: the headquarters is taken by American troops between two looks: lost
local at
P.last(function() P.check(P.ends() == "lost", "headquarters American, end: " .. P.ends()) end)
return function()
	if P.t() == 60 then at = 60; Mission.MissionPhase = 2; luaObj_Add("primary", 2); Mission.Yamato = Mission.Yamato or GenerateObject("Yamato"); Mission.Musashi = Mission.Musashi or GenerateObject("Musashi"); P.capture(Mission.HQ, 0) end
	if P.t() == 90 then P.stop() end
end
