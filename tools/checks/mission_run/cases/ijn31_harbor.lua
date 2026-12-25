-- IJN31: all four headquarters are taken by the landed troops (Japanese, not neutral): the harbor is captured
P.last(function() P.check(P.is("primary", 2) == "completed", "four headquarters Japanese, primary2 " .. tostring(P.is("primary", 2)) .. ", phase " .. tostring(Mission.MissionPhase)) end)
local s = 0
return function()
	if s == 0 and P.is("primary", 2) == "open" then s = 1; at = P.t(); for _, u in pairs(Mission.HQs) do P.capture(u, 1) end end
	if s == 1 and P.t() > at + 60 then s = 2; P.stop() end
end
