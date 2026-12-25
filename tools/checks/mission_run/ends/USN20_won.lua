-- USN20: won by the reconnaissance flight, the harbour, the kamikazes
return function()
	local t = P.t()
	if math.mod(t, 1) ~= 0 then return end
	local K = Mission.Kingfisher
	if P.is("primary", 1) == "open" and K and not K.Dead then
		local w = not Mission.p1 and "Recon 1" or not Mission.p2 and "Recon 2" or Mission.Zero2 and "Escape"
		if w then local g = GetPosition(FindEntity(w)); P.put(K, g.x, g.z); if w == "Recon 1" then Mission.p1 = 1 elseif math.mod(t,4) == 0 then Mission.p2 = 1 end end
	end
	if P.is("primary", 2) == "open" then for _, u in pairs(Mission.Targets) do P.damage(u, 0.12) end end
	if P.is("primary", 3) == "open" then P.sink(Mission.Ohka) end
end
