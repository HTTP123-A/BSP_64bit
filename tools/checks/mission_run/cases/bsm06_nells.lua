-- BSM06: the first of the two Nell squadrons is shot down at once
return function()
	local t = P.t()
	if P.is("secondary", 1) == "open" and Mission.JapAttackWaves == 1 then P.sink(Mission.JapAttackerBomberGang); Mission.dn = Mission.dn or t end
	if Mission.dn and t == Mission.dn + 10 then P.check(P.is("secondary", 1) == "open", "the second Nell squadron is still to come: secondary 1 " .. P.is("secondary", 1)) end
	if Mission.JapAttackWaves >= 2 and not Mission.n2 then Mission.n2 = t; P.sink(Mission.JapAttackerBomberGang) end
	if Mission.n2 and t == Mission.n2 + 5 then P.check(P.is("secondary", 1) == "completed", "both squadrons down: secondary 1 " .. P.is("secondary", 1)); P.stop() end
end
