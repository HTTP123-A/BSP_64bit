-- IJN15: the first strike wave is shot down (or empty) with an airfield still in use: another wave comes, and the phase can be won with it
local lost, empty
return function()
	local M, t = Mission, P.t()
	if not lost and M.MissionPhase == 1 and P.is("primary", 1) == "open" then lost = t; P.kill(M.PhaseOneTrgs[1]); P.sink(M.JapAttackWave) end
	if lost and t == lost + 100 then
		local n = 0
		for _, u in pairs(M.JapAttackWave) do if not u.Dead then n = n + 1 end end
		P.check(n >= 8, "squadrons of the player a minute and a half after the first wave is lost: " .. n)
		for _, u in pairs(M.JapAttackWave) do P.empty(u) end
		empty = t
	end
	if empty and t == empty + 100 then
		local n, all = 0, 0
		for _, u in pairs(M.JapAttackWave) do if not u.Dead then all = all + 1; if GetProperty(u, "ammoType") ~= 0 then n = n + 1 end end end
		P.check(n == 8 and all == 16, "armed squadrons after the second wave is empty: " .. n .. " of " .. all)
		P.sink(M.PhaseOneTrgs)
	end
	if empty and t == empty + 140 then P.check(M.MissionPhase == 2 and P.is("primary", 1) == "completed", "phase " .. tostring(M.MissionPhase)); P.stop() end
end
