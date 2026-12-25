-- PRCP03: the ships of the fire support group are all sunk: the mission is lost, and no new bomber comes at every step of the end
return function()
	local t = P.t()
	if t == 1 then Mission.made = 0; local old = GenerateObject; GenerateObject = function(...) Mission.made = Mission.made + 1; return old(...) end end
	if P.is("primary", 2) == "open" and not Mission.at then Mission.at = t end
	if Mission.at and t == Mission.at + 60 then
		P.sink(Mission.Support); Mission.made = 0
		P.last(function() P.check(P.ends() == "lost" and Mission.made <= 8, "ended " .. P.ends() .. ", squadrons made after the loss: " .. Mission.made) end)
	end
end
