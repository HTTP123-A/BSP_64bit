-- CHG05: phase 4, both transports sunk, the last boat afloat is the sixth that lands
local s
P.last(function() P.check(P.ends() == "lost" or P.ends() == "won", "ends: " .. P.ends()) end)
return function()
	local M = Mission
	if P.t() == 30 then
		local u = GenerateObject(M.LCVPTmpl.Name); u.LandingStarted = true
		P.sink(M.Transports or {}); M.Transports = {}; M.LandingBoats = { u }; M.LandedBoatNum = M.LandedBoatMaxNum
		M.LOIntro = true; M.IntroRunning = false; luaObj_Add("primary", 4); M.MissionPhase = 4
	end
end
