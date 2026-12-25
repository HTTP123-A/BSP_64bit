-- JM14: the I-52 is sunk on her way to the meeting point: lost at once, not after the clock of 20 minutes
local begun, at
P.last(function() P.check(P.ends() == "lost", "ended " .. (P.ends() == "" and "never" or P.ends())) end)
return function()
	local t = P.t()
	if t == 45 and not begun then begun = true; Mission.JakeLanded = true; luaObj_Completed("primary", 2, true); luaJM12StartEmovie() end
	if not at and P.is("primary", 3) == "open" then at = t; P.kill(Mission.PlayerUnit) end
	if at and t == at + 60 then P.stop() end
end
