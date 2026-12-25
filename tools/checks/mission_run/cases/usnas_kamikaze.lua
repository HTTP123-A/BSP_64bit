-- USNAS: the kamikazes have sunk all the transports: the mission is lost, and no plane comes at every step of the end
local function kamikazes() return table.getn(P.alive(1, "Kamikaze")) end
return function()
	local t = P.t()
	if t == 60 then for i, u in pairs(Mission.Transports) do P.put(u, 2500, -4000) end end
	if P.is("primary", 2) == "open" and not Mission.at then Mission.at = t end
	if Mission.at and t == Mission.at + 20 then P.sink(Mission.Transports); Mission.n0 = kamikazes(); P.last(function() P.check(P.ends() == "lost" and kamikazes() <= Mission.n0 + 1, "ended " .. P.ends() .. ", kamikazes " .. Mission.n0 .. " -> " .. kamikazes()) end) end
end
