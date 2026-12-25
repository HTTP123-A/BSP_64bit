-- USN16: lost by the Gambier Bay sunk before she is safe
return function()
	local t = P.t()
	if math.mod(t, 1) ~= 0 then return end
	if t == 5 then for _, u in pairs(Mission.Taffy) do JoinFormation(u, Mission.CVs[1]) end end
	if Mission.CenterForce and not Mission.fo then Mission.fo = 1; for _, u in pairs(Mission.CenterForce) do JoinFormation(u, Mission.CenterForce[1]) end;  end
	if P.is("primary", 1) == "open" then Mission.SqLaunched = 6 end
	if P.is("primary", 3) == "open" then P.kill("Gambier Bay") end
	if P.is("primary", 4) == "open" then P.sink(Mission.KamikazeForce); P.sink(Mission.AttackingKamikazes) end
end
