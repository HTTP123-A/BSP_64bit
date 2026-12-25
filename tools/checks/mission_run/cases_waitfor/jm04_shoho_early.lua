-- JM04: the Shoho is sunk while the Neosho still sails: lost, not a standstill
local at
P.last(function() P.check(P.ends() == "lost", "ended " .. (P.ends() == "" and "never" or P.ends())) end)
return function()
	local t = P.t()
	if not at and P.is("primary", 1) == "open" then at = t; P.kill(Mission.Shoho) end
	if at and t == at + 10 then P.kill(Mission.Neosho) end
	if at and t == at + 120 then P.stop() end
end
