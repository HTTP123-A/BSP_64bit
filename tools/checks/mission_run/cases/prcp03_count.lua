-- PRCP03: "installations remaining": one bunker destroyed takes one off
local s = 0
return function()
	if s > 0 or P.t() < 20 then return end
	s = 1; GunsRemaining(); local n = Mission.Liveguns
	P.kill("Medium Bunker, Concrete Red2 01"); GunsRemaining()
	P.check(Mission.Liveguns == n - 1, "one bunker destroyed, the display goes from " .. n .. " to " .. Mission.Liveguns); P.stop()
end
