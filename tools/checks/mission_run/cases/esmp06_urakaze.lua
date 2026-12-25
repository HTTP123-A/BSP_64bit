-- ESMP06: "Do not lose more than 3 ships": three are lost, one of them the Urakaze: not lost; the fourth ends it
local s = 0
return function()
	if s == 0 and P.is("primary", 1) == "open" and P.t() > 60 then s = 1; at = P.t(); P.kill("Urakaze"); P.kill("Asashimo"); P.kill("Naganami") end
	if s == 1 and P.t() > at + 10 then s = 2; at = P.t(); P.check(P.is("primary", 1) == "open", "three ships lost, primary1 " .. P.is("primary", 1) .. ", ships lost by the display " .. tostring(Mission.FleetShipsSunk)); P.kill("Fujinami") end
	if s == 2 and P.t() > at + 10 then s = 3; P.check(P.is("primary", 1) == "failed", "four ships lost, primary1 " .. P.is("primary", 1)); P.stop() end
end
