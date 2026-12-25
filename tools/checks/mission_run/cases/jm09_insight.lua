-- JM09: the North Carolina is in sight of the Japanese posts from the start; the Takao reaches the nav point: "Recon the area!" is done
P.last(function() P.check(P.is("primary", 1) == "completed", "primary 1 " .. tostring(P.is("primary", 1)) .. ", sighted event " .. tostring(Mission.NCSpotted)) end)
local at
return function()
	if P.is("primary", 1) == "open" and P.t() > 60 and not at then at = P.t(); local g = GetPosition(Mission.IJNGoTo); P.put(Mission.Takao, g.x, g.z) end
	if at and P.t() > at + 60 then P.stop() end
end
