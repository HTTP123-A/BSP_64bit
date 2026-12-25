-- JM14: a save during "Rendezvous with your submarines" (20 minutes on the clock), loaded and played on: the convoy phase has to come
local begun, saved
return function()
	local t = P.t()
	if t == 45 and not begun then begun = true; Mission.JakeLanded = true; luaObj_Completed("primary", 2, true); luaJM12StartEmovie() end
	if P.is("primary", 3) == "open" and not saved then saved = t; P.save() end
	if saved and t == saved + 10 then local g = GetPosition(Mission.GroupPoint); P.put(Mission.PlayerUnit, g.x, g.z) end
	if saved and t == saved + 120 then P.check(P.is("primary", 4) == "open" or P.is("primary", 4) == "completed", "primary 3 " .. P.is("primary", 3) .. ", primary 4 " .. tostring(P.is("primary", 4))) end
	if t == 1500 and not saved then P.check(false, "the rendezvous never came") end
end
