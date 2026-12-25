-- IJN09: Maru1 sunk when the transports are spotted, the Iowa group comes 180 s later
local a, n
return function()
	if P.t() >= 80 and Mission.MissionPhase == 1 and not a then a = P.t(); P.kill(Mission.JapTrans[1]); if not Mission.JapTransSpotted then luaTransportSighted() end end
	if a and not n and P.t() >= a + 190 then n = true; P.check(P.named("Iowa") <= 1, "Iowas afloat: " .. P.named("Iowa") .. ", SD1: " .. P.named("SD1")) end
end
