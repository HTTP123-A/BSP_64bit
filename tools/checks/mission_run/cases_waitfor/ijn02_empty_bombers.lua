-- IJN02: the bombers have dropped everything, some stay in the air, Force Z is afloat: the fleet with the Ise comes all the same
local at
return function()
	local M, t = Mission, P.t()
	if not at and M.MissionPhase == 1 and P.is("primary", 2) == "open" then at = t; P.kill(M.Bomba[1]); P.kill(M.Bomba[2]); for i = 3, 6 do P.empty(M.Bomba[i]) end end
	if at and t == at + 10 then P.check(M.JapFleetA == nil, "the last torpedoes still run") end
	if at and t == at + 90 then P.check(M.JapFleetA ~= nil and P.named("Yamashiro") == 1, "the fleet with the Ise: " .. tostring(M.JapFleetA ~= nil)); P.stop() end
end
