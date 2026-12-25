-- USN03: the bombers of the first wave sink Cargo 1 and Cargo 2: the submarines still come for the others
local sunk, wave
P.last(function() P.check(P.is("primary", 2) == "open" and table.getn(Mission.Submarines or {}) == 5, "primary 2 " .. tostring(P.is("primary", 2)) .. ", submarines " .. table.getn(Mission.Submarines or {})) end)
return function()
	local t = P.t()
	if not sunk and P.is("primary", 1) == "open" then sunk = t; P.kill("Cargo 1"); P.kill("Cargo 2") end
	if sunk and not wave and t > sunk + 5 then wave = t; P.sink(Mission.FirstBomberWave) end
	if wave and t == wave + 90 then P.stop() end
end
