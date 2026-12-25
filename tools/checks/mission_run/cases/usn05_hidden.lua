-- USN05: the Enterprise is hit by a bomb: "Enterprise and Hornet cannot get hit!" is failed
local s = 0
return function()
	if P.is("primary", 1) == "open" then P.sink(Mission.PhOnePlanes) end
	if s == 0 and P.is("hidden", 1) == "open" and IsListenerActive("hit", "HiddenListener") then s = 1; at = P.t(); P.damage(Mission.Enterprise, 900) end
	if s == 1 and P.t() > at + 10 then s = 2; P.check(P.is("hidden", 1) == "failed", "Enterprise hit, hidden1 " .. P.is("hidden", 1)); P.stop() end
end
