-- USNC2: the Fuso is sunk before the Midway comes near her goal
return function()
	local t = P.t()
	if t == 40 then P.kill("Fuso") end
	if t == 60 then P.put("Midway", 0, -7000) end
	if t == 90 then P.check(P.is("primary", 2) == "open" and GetSelectedUnit() == Mission.Cavalla, "Fuso sunk early: primary 2 " .. P.is("primary", 2) .. ", the submarine is " .. (Mission.Cavalla and "there" or "missing")); P.stop() end
end
