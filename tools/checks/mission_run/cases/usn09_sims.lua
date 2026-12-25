-- USN09: the destroyer Sims1 is lost before the Hornet has to be scuttled
local M = "sims"
return function()
	local t = P.t()
	if not Mission.told then Mission.told = 1; P.last(function() P.check(P.ends() == "won", "ended " .. (P.ends() == "" and "never" or P.ends())) end) end
	if math.mod(t, 1) ~= 0 then return end
	if Mission.MissionPhase == 1 then
		if t > 30 and not Mission.zz then P.put(Mission.ScoutBomba, -14526, 17000) end
		if IsListenerActive("hit", "ZuihoHit") then Mission.zz = 1; if M == "miss" then P.leave(Mission.ScoutBomba) else P.damage("Zuiho", 0.8) end end
		if IsListenerActive("hit", "HornetHit") then P.damage("Hornet", 0.5) end
		if Mission.CheckPh1Time then
			if M == "sims" then P.kill("Sims1") end
			if M == "early" then P.kill("Shokaku") end
			P.sink(Mission.BigEAttackers)
		end
	elseif Mission.MissionPhase == 2 then
		if IsListenerActive("hit", "HornetSunk") then P.damage("Hornet", 0.1) end
		if Mission.CheckPh2Time then
			Mission.c2 = (Mission.c2 or 0) + 1
			if Mission.c2 == 20 then if M == "sunk" then P.kill("Shokaku") else P.damage("Shokaku", 0.4) end end
		end
	end
end
