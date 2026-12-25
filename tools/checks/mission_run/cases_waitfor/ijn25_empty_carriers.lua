-- IJN25: the last missiles are gone, a few empty squadrons stay in the air, a carrier is afloat: the mission is lost two minutes later, not before
local at
return function()
	local M, t = Mission, P.t()
	if not at and M.MissionPhase == 1 and P.is("primary", 1) == "open" and M.FunryuGrp then at = t; for i, u in pairs(M.FunryuGrp) do if i <= 13 then P.kill(u) else P.empty(u) end end end
	if at and t == at + 90 then P.check(not P.ended(), "the last missiles still fly") end
	if at and t == at + 160 then P.check(P.ended() == "lost", "lost with empty squadrons left: " .. tostring(P.ended())); P.stop() end
end
