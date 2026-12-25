-- IJN31: all four battleships are sunk (allowed), then the first planes are shot down: the film of the blockade has to end and the mission to go on
local s, n = 0, 0
SetSelectedUnit = (function(old) return function(u) if u then n = n + 1 end return old(u) end end)(SetSelectedUnit)
return function()
	if s == 0 and P.is("primary", 1) == "open" then s = 1; P.sink(Mission.JapCapitalShips); P.sink(Mission.InitWave); at = P.t() end
	if s == 1 and Mission.BlockadeShips then s = 2; at = P.t(); n = 0 end
	if s == 2 and P.t() > at + 60 then s = 3; P.check(n > 0, "film of the blockade over, a ship selected " .. n .. " times"); P.stop() end
end
