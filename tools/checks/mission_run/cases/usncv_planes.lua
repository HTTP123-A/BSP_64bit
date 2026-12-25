-- USNCV: all planes of the first part are lost: the mission is lost
return function()
	local t = P.t()
	if P.is("primary",1) == "open" and not Mission.a then Mission.a = t; P.sink(Mission.AD2Grp) end
	if Mission.a and t == Mission.a + 100 then P.check(P.ends() == "lost", "ended: " .. P.ends()); P.stop() end
end
