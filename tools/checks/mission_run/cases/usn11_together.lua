-- USN11: Hiei goes down 4 s after the last transport: the night battle is set up once
local M = "together"
return function()
	local t = P.t()
	if math.mod(t, 1) ~= 0 then return end
	if not Mission.sm then Mission.sm = 1; HieiSmoke = function() end end
	local p = Mission.MissionPhase
	if p == 1 and t > 40 then Mission.SubWasSpotted = true
	elseif p == 2 then if Mission.ReconPlane then Mission.SubDeepLevel = 20 end
	elseif p == 3 and P.is("primary", 5) == "open" then
		if P.is("primary", 4) == "never" then if not Mission.hd then Mission.hd = t; luaHieiDetected() end
		elseif M == "escape" then
			if not Mission.Hiei.Dead then P.kill(Mission.Hiei) end
			if not Mission.kg then Mission.kg = t end
			if t == Mission.kg + 5 then P.put(Mission.Kinugasa, 10000, 0) end
			if t == Mission.kg + 15 then P.check(P.is("secondary", 4) == "failed", "Kinugasa got away: secondary 4 " .. P.is("secondary", 4)) end
		else
			if M == "win" then P.kill(Mission.Hiei) end
			for _, u in pairs(Mission.Convoy) do if not u.Dead and u.State < 2 then P.kill(u) end end
			if P.is("primary", 1) == "completed" and not Mission.c1 then Mission.c1 = t end
			if Mission.c1 and t == Mission.c1 + 4 then P.kill(Mission.Hiei) end
		end
	elseif p == 4 and P.is("primary", 2) == "open" then
		if not Mission.n4 then Mission.n4 = t; Mission.nj = table.getn(Mission.JAP_Units) end
		if t == Mission.n4 + 30 then P.check(table.getn(Mission.JAP_Units) <= Mission.nj and Mission.nj <= 14, "Japanese ships in the last phase " .. Mission.nj .. ", 30 s later " .. table.getn(Mission.JAP_Units)); P.sink(Mission.JAP_Units) end
	end
end
