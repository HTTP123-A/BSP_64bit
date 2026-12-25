-- USN21: the kamikazes sink the Cabot, then the last of them is shot down
local M = "cabot"
return function()
	local t = P.t()
	if not Mission.told then Mission.told = 1; P.last(function() P.check(P.ends() == "won", "ended " .. (P.ends() == "" and "never" or P.ends())) end) end
	if math.mod(t, 1) ~= 0 then return end
	if P.is("primary", 1) == "open" and t > 60 then P.sink(Mission.PhOneTrgs) end
	if P.is("primary", 2) == "open" then for _, u in pairs(Mission.CenterForce) do P.damage(u, 0.5) end end
	if P.is("primary", 3) == "open" then P.kill("Musashi") end
	if P.is("primary", 4) == "open" then
		if M == "cabot" then P.kill("Cabot") end
		Mission.k = (Mission.k or 0) + 1; if Mission.k > 30 then P.sink(Mission.KamikazeWave) end
	end
end
