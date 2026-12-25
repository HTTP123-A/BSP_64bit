-- IJN09: Taiho sunk before the carriers are spotted
local a, n
return function()
	if P.t() >= 60 and Mission.MissionPhase == 1 and not a then a = P.t(); P.kill("Taiho") end
	if P.t() == 400 then P.check(P.named("CVSpotter") <= 1 and P.is("secondary", 2) == "open", "CVSpotters " .. P.named("CVSpotter") .. ", secondary 2 " .. P.is("secondary", 2)) end
end
