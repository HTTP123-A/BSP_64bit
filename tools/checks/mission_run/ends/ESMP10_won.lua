-- ESMP10: won by the headquarters turned neutral
-- ESMP10: the headquarters falls neutral
ForceSelectUnit = function() end
local s = 0
return function()
	if s == 0 and P.is("primary", 1) == "open" and P.t() > 100 then s = 1; at = P.t(); P.capture(Mission.HQ, 2) end
	if s == 1 and P.t() > at + 90 then s = 2; P.check(P.ended() == "won", "ends " .. P.ends()); P.stop() end
end
