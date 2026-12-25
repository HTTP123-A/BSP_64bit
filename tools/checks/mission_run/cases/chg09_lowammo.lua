-- CHG09: both submarines fire their last torpedoes at t=100, the salvo sinks the Enterprise 50 s later
local a, b
P.last(function() P.check(P.ends() == "lost" or P.ends() == "won", "ends: " .. P.ends()) end)
return function()
	local M = Mission
	if P.t() >= 100 and not a then a = true; M.PlayerUnit1.TorpedoStock = 0; M.PlayerUnit2.TorpedoStock = 0 end
	if P.t() >= 150 and not b then b = true; P.kill(M.Enterprise) end
end
