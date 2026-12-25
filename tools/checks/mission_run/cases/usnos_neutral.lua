-- USNOS: a taken base is neutral again after the last transport is gone: the mission can still be won
MODE = function(t) if t == 1 then P.last(function() P.check(P.ends() == "won", "ended: " .. P.ends()) end) end if Mission.k and t == Mission.k + 104 then P.sink(Mission.Troops); P.capture(Mission.JapHQs[1], 2) end end
local function far() return function(u) end end
return function()
	local t = P.t(); if t == 1 then W.tmax = 2500 end
	if P.ended() then return end
	if MODE then MODE(t) end
	if Mission.MissionPhase == 1 and Mission.AtkTime and t > (HOLD or 0) then P.sink(Mission.PhOneAttackers) end
	if P.is("primary", 2) == "open" and not Mission.k then Mission.k = t end
	if Mission.k and t == Mission.k + 10 then P.put(Mission.TilmanGrp[2], -5132, 7000) end
	if Mission.k and t == Mission.k + 40 then P.put(Mission.LouiGrp[1], -5000, 9000) end
	if Mission.k and t == Mission.k + 80 then P.sink(Mission.Blockade); P.kill(Mission.Shimotsuke) end
	if Mission.k and t == Mission.k + 100 then P.capture(Mission.JapHQs[1], 0); P.capture(Mission.JapHQs[2], 0); if not NOCAP then P.capture(Mission.JapHQs[3], 0) end end
	if P.is("primary", 5) == "open" and not Mission.r then Mission.r = t end
	if Mission.r and t == Mission.r + 60 then P.sink(Mission.FinalTrgs) end
end
