-- JM14: won by the rendezvous with the submarines, the convoy sunk, the escape to the Siegfried and the hunters sunk
-- STUB GAP: the seaplane never lands next to the submarine, so its landing is told by hand
P.last(function() P.check(P.ends() == "won", "ended " .. P.ends()) end)
local begun
return function()
	local t = P.t()
	if t == 45 and not begun then begun = true; Mission.JakeLanded = true; luaObj_Completed("primary", 2, true); luaJM12StartEmovie() end
	if P.is("primary", 3) == "open" then local g = GetPosition(Mission.GroupPoint); P.put(Mission.PlayerUnit, g.x, g.z) end
	if P.is("primary", 6) == "open" and P.unit("Siegfried") then local g = GetPosition(P.unit("Siegfried")); P.put(Mission.PlayerUnit, g.x + 200, g.z) end
	if P.is("primary", 4) == "open" or P.is("primary", 7) == "open" then for _, u in pairs(P.goals("primary")) do if u.ID and u.Party == 0 and not u.Dead then P.kill(u) return end end end
end
