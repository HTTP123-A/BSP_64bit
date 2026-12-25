-- PRCP03: the mission is lost by the support group; the loss of the carriers in the final film must not end it a second time
return function()
	local t = P.t()
	if t == 1 then Mission.lost = 0; local old = luaMissionFailedNew; luaMissionFailedNew = function(...) Mission.lost = Mission.lost + 1; return old(...) end end
	if P.is("primary", 2) == "open" and not Mission.at then Mission.at = t end
	if Mission.at and t == Mission.at + 10 then P.sink(Mission.Support) end
	if Mission.at and t == Mission.at + 15 then
		P.sink(Mission.Carriers); local mine = luaGetPlanesAroundCoordinate({ x = 0, y = 0, z = 0 }, 150000, PARTY_ALLIED, "own"); if mine then P.sink(mine) end
		P.last(function() P.check(Mission.lost == 1, "the end was called " .. Mission.lost .. " times") end)
	end
end
