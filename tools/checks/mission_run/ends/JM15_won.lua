-- JM15: won by all five phases, one after the other
-- JM15: walk
GetSquadronPlanes = function(u) return { u.ID } end
ExplodeToParts = function() end
BreakShip = function() end
AddDamage = function(u, v) if v > 5000 then P.kill(u) end end
return function()
	local t = P.t()
	if t > 60 and math.mod(t, 5) == 0 then
		if P.is("primary",1)=="open" then P.sink(Mission.Eagles)
		elseif P.is("primary",2)=="open" then P.sink(Mission.ConvoyTargets)
		elseif P.is("primary",3)=="open" then P.capture(Mission.CB,1)
		elseif P.is("primary",4)=="open" then P.sink(Mission.TBMSquads)
		elseif P.is("primary",5)=="open" then if BBONE then P.kill(Mission.B1) end end
	end
end
