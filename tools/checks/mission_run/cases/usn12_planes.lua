-- USN12: the mission is won without one plane shot down by the player
return function()
	local t = P.t()
	if P.is("primary", 3) == "open" and not Mission.p3 then Mission.p3 = t end
	if Mission.p3 and t == Mission.p3 + 5 then luaMissionComplete() end
	if Mission.p3 and t == Mission.p3 + 10 then P.check(P.is("secondary", 1) == "failed", "no plane shot down: secondary 1 " .. P.is("secondary", 1)) end
	if t < 60 or math.mod(t, 5) ~= 0 then return end
	for _, u in pairs(P.goals("primary")) do if u.ID and u.Party == 1 then P.kill(u) end end
end
