-- USN19: the empty transports are lost after the three bases were taken
local M = "aps"
return function()
	local t = P.t()
	if not Mission.told then Mission.told = 1; P.last(function() P.check(P.ends() == "won", "one task force is there, the bases are ours, the Yamato sinks: ended " .. (P.ends() == "" and "never" or P.ends())) end) end
	if math.mod(t, 1) ~= 0 then return end
	if P.is("primary", 1) == "open" then P.sink(Mission.Bomber); P.sink(Mission.PT)
	elseif P.is("primary", 2) == "open" then
		for i = 1, 3 do local h = Mission.HQs[i]; if h.Party ~= 0 then P.capture(h, 0); break end end
	elseif P.is("primary", 3) == "open" then
		if not Mission.p3 then Mission.p3 = t end
		if M == "tf3" and t == Mission.p3 + 5 then P.sink(Mission.TaskForce3) end
		if M == "aps" and t == Mission.p3 + 5 then P.sink(Mission.APs) end
		if t == Mission.p3 + 22 then P.kill(Mission.Yamato) end
	end
end
