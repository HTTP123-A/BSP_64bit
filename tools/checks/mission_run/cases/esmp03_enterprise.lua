-- ESMP03: Enterprise is hit down to the 20% she is kept at: "Attack the USS Enterprise" is done
return function() local t = P.t()
	if t == 60 then Mission.Enterprise = P.alive(0)[1]; for _, u in ipairs(P.alive(0)) do if u.Class.Type == "MotherShip" then Mission.Enterprise = u end end
		SetInvincible(Mission.Enterprise, 0.2); luaObj_Add("primary", 5, Mission.Enterprise); P.damage(Mission.Enterprise, 0.2)
	end
	if t == 70 then P.check(P.is("primary", 5) == "completed", "Enterprise at " .. GetHpPercentage(Mission.Enterprise) .. ": primary 5 " .. tostring(P.is("primary", 5))) P.stop() end
end
