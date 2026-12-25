-- ESMP03: Hornet is hit down to the 20% she is kept at: "Attack the USS Hornet" is done
return function() local t = P.t()
	if t == 60 then
		Mission.Hornet = FindEntity("Hornet"); SetInvincible(Mission.Hornet, 0.2)
		luaObj_Add("primary", 4, Mission.Hornet); P.damage(Mission.Hornet, 0.2)
	end
	if t == 70 then P.check(P.is("primary", 4) == "completed", "Hornet at " .. GetHpPercentage(Mission.Hornet) .. ": primary 4 " .. tostring(P.is("primary", 4))) P.stop() end
end
