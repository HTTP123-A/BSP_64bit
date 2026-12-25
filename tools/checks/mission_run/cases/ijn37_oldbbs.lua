-- IJN37: "Sink all 6 old battleships of the US battle line!": the six are sunk, the eight cruisers are not
local s = 0
return function()
	if s == 0 and P.is("primary", 1) == "open" then s = 1; luaRowSighted(); at = P.t() end
	if s == 1 and P.t() > at + 10 then s = 2; P.check(P.is("secondary", 1) == "open", "secondary1 " .. tostring(P.is("secondary", 1))); at = P.t(); for i = 1, 6 do P.kill("BB" .. i) end end
	if s == 2 and P.t() > at + 10 then s = 3; P.check(P.is("secondary", 1) == "completed", "six battleships sunk, cruiser CA1 dead " .. tostring(P.unit("CA1").Dead) .. ", secondary1 " .. P.is("secondary", 1)); P.stop() end
end
