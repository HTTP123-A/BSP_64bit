-- IJN04: the second strike is shot down, too: lost, and no third one comes
local n, left = 0, 0
P.last(function() P.check(n == 2 and P.ended() == "lost", "strikes " .. n .. ", end " .. tostring(P.ended())) end)
return function()
	if P.t() < 60 or not Mission or Mission.MissionPhase ~= 1 or P.ended() then return end
	local now = table.getn(P.alive(1)); if now > 0 then n = n + 1; P.sink(P.alive(1)) end
end
