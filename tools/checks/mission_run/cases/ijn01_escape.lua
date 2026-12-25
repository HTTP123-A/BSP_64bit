-- IJN01: phase 3: Iowa and Massachusetts flee from the harbour; nobody attacks them, they must not count as sunk
local ships, left
P.last(function() P.check(ships and not left, "Iowa and Massachusetts are still on the map") end)
return function()
	ships = ships or P.t() == 5 and { P.unit("Iowa"), P.unit("Massachusetts") }
	for n = 1, 2 do if P.is("primary", n) == "open" and P.t() % 30 == 0 then P.sink(P.goals("primary")) end end
	for _, u in ipairs(ships or {}) do if u.KillReason == "exitzone" then left = true; P.check(false, u.Name .. " left the map and counts as sunk") return end end
end
