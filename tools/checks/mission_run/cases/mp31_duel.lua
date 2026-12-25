-- MP31_Duel: the clock runs out while the winning side has no ship: the last picture needs one of its class, whichever class is played, and the match has to end
return function()
	if P.t() == 30 then
		for _, n in ipairs({ "Fletcher", "Fubuki", "Northampton", "Mogami", "Cleveland", "Agano", "NewYork", "Fuso", "ElcoPT", "JapPT", "Narwhal", "TypeB", "Wildcat", "Zero" }) do
			local u = GenerateObject("Duel - " .. n); P.check(u ~= nil, "the last picture can show Duel - " .. n); if u then Kill(u, true) end
		end
		Mission.AlliedRoundWon, Mission.JapaneseRoundWon = 1, 0; Mission.USEndUnit = luaFindHidden("Duel - Northampton"); if Mission.Allied then for _, u in pairs(Mission.Allied) do P.kill(u) end end
		Mission.Allied = {}; luaQADMissionEnd()
	end
	if P.t() == 60 then P.check(P.ended() ~= nil, "ended: " .. tostring(P.ended())) end
end
