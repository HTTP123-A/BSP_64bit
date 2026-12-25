-- IJN03: the three Val squadrons are shot down before Clark Field falls
local a
P.last(function() P.check(P.ended() ~= nil or P.is("primary", 1) ~= "open", "primary 1 " .. tostring(P.is("primary", 1)) .. ", end " .. tostring(P.ended())) end)
return function()
	if P.t() >= 60 and Mission.ValSquad and not a then a = true; P.sink(Mission.ValSquad) end
end
