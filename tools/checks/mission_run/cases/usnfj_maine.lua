-- USNFJ: the Maine is sunk before the landing ship reaches her: the mission is lost
return function()
	local t = P.t()
	if P.is("primary", 1) == "open" and not Mission.at then Mission.at = t; P.sink({ Mission.Maine }) end
	if Mission.at and t == Mission.at + 30 then P.check(P.ends() == "lost", "ended: " .. P.ends()); P.stop() end
end
