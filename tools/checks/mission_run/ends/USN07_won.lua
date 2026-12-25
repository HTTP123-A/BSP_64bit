-- USN07: won by Ryujo found and sunk, the bombers shot down, Shokaku damaged below 40 %
return function()
	local t = P.t()
	if math.mod(t, 1) ~= 0 then return end
	if Mission.Enterprise and not Mission.hpset then Mission.hpset = 1; OverrideHP(Mission.Enterprise, 10000) end
	if P.is("primary", 1) == "open" then if not Mission.fo then Mission.fo = 1; FadeIn() end
	elseif P.is("primary", 2) == "open" then P.kill("Ryujo")
	elseif P.is("primary", 3) == "open" then P.sink(Mission.AttackPlanes)
	elseif P.is("primary", 5) == "open" then P.damage(Mission.Shokaku, 0.35) end
end
