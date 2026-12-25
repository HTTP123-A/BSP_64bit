-- IJN29: the three fighter squadrons are shot down with shore guns still standing: they come again, a second time too, and the phase can be won with them
local lost, again
local function living() local n = 0; for _, u in pairs(Mission.Ph2Fightas) do if not u.Dead then n = n + 1 end end return n end
return function()
	local M, t = Mission, P.t()
	if M.MissionPhase == 1 and t > 60 and math.mod(t, 5) == 0 then P.sink(M.InitPlanes); if P.is("primary", 2) == "open" then P.kill(M.Tilman) end end
	if not lost and M.MissionPhase == 2 and P.is("primary", 3) == "open" then lost = t; P.kill(M.ShoreGuns[1]); P.sink(M.Ph2Fightas) end
	if lost and t == lost + 40 then P.check(living() == 0, "no new squadron yet") end
	if lost and t == lost + 90 then P.check(living() == 3, "squadrons a minute and a half after the last was lost: " .. living()); P.sink(M.Ph2Fightas); again = t end
	if again and t == again + 90 then P.check(living() == 3, "squadrons after the second loss: " .. living()); P.sink(M.ShoreGuns) end
	if again and t == again + 130 then P.check(M.MissionPhase == 3 and P.is("primary", 3) == "completed", "phase " .. tostring(M.MissionPhase)); P.stop() end
end
