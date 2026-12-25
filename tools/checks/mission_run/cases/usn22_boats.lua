-- USN22: all PT boats and the Avenger are lost in the last phase
local M = "boats"
return function()
	local t = P.t()
	if not Mission.told then Mission.told = 1; P.last(function() P.check(P.ends() == "lost", "ended " .. (P.ends() == "" and "never" or P.ends())) end) end
	if math.mod(t, 1) ~= 0 then return end
	local p = Mission.MissionPhase
	if p == 1 and P.is("primary", 1) == "open" then
		if M == "mitchell" then
			if not Mission.m1 then Mission.m1 = t; P.kill("Mitchell_0") end
			if t == Mission.m1 + 30 then P.check(not Mission.TheMitchell.Dead, "a new B-25 squadron came, left " .. Mission.HMitIndex) end
		else P.sink(Mission.PhOneTrgs) end
	elseif p == 2 and P.is("primary", 2) == "open" then
		if M == "fletcher" then P.sink(Mission.Fletchas) else P.sink(Mission.LandInstallations) end
	elseif p == 3 and P.is("primary", 3) == "open" then
		if M == "allen" then P.sink(Mission.AllenGang) elseif M == "one" then P.kill("Cooper"); P.sink(Mission.Ph3Convoy) else P.sink(Mission.Ph3Convoy) end
	elseif p == 4 and P.is("primary", 5) == "open" then
		if M == "boats" then P.sink(Mission.Elcos); P.kill(Mission.Avenger) else P.sink(Mission.FinConvoy) end
	end
end
