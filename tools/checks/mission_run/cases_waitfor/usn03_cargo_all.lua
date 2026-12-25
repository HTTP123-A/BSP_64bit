-- USN03: no cargo ship is left when the convoy phase begins: lost, not a standstill
local sunk, wave
P.last(function() P.check(P.ends() == "lost", "ended " .. P.ends()) end)
return function()
	local t = P.t()
	if not sunk and P.is("primary", 1) == "open" then sunk = t; P.sink(Mission.Cargo) end
	if sunk and not wave and t > sunk + 5 then wave = t; P.sink(Mission.FirstBomberWave) end
	if wave and t == wave + 200 then P.stop() end
end
