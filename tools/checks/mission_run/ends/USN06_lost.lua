-- USN06: lost by all transports sunk on their way to the shore
P.last(function() P.check(P.ends() == "lost", "ended " .. P.ends()) end)
return function()
	if P.t() > 20 and P.is("primary", 1) == "open" then P.sink(Mission.IntroTrgs) end
	if P.is("primary", 2) == "open" then P.sink(Mission.USTransports) end
end
