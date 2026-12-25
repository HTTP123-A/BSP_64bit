-- USN16: won by 6 squadrons in the air, then the Center Force is damaged below half, then the kamikazes are shot down
return function()
	local t = P.t()
	if math.mod(t, 1) ~= 0 then return end
	if t == 5 then for _, u in pairs(Mission.Taffy) do JoinFormation(u, Mission.CVs[1]) end end
	if Mission.CenterForce and not Mission.fo then Mission.fo = 1; for _, u in pairs(Mission.CenterForce) do JoinFormation(u, Mission.CenterForce[1]) end;  end
	if P.is("primary", 1) == "open" then Mission.SqLaunched = 6 end
	if P.is("primary", 3) == "open" then for _, u in pairs(Mission.CenterForce) do P.damage(u, 0.4) end end
	if P.is("primary", 4) == "open" then P.sink(Mission.KamikazeForce); P.sink(Mission.AttackingKamikazes) end
end
