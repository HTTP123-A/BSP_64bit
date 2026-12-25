-- IJN15: Zao is sunk in phase 2, then the air wave is beaten
local z
return function()
	local M = Mission
	if P.t() > 60 and M.MissionPhase == 1 then P.sink(M.PhaseOneTrgs) end
	if M.MissionPhase == 2 and P.is("primary", 2) == "open" then if not z then z = P.t(); P.kill("Zao") elseif P.t() > z + 40 and M.MidwayWave then P.sink(M.MidwayWave) end end
	if z and P.t() == z + 120 then P.check(P.named("Sub1") <= 1, "Sub1 afloat: " .. P.named("Sub1") .. ", phase " .. M.MissionPhase) end
end
