-- USN17: the Iowa is lost in the first phase; then a normal win
local M = "iowa"
return function()
	local t = P.t()
	if not Mission.told then Mission.told = 1; P.last(function() P.check(P.ends() == "won", "ended " .. (P.ends() == "" and "never" or P.ends())) end) end
	if math.mod(t, 1) ~= 0 then return end
	if P.is("primary", 1) == "open" and t > 60 then if M == "iowa" then P.kill("Iowa") end P.sink(Mission.JapCV) end
	if P.is("primary", 2) == "open" then P.sink(Mission.JapCVEscorts) end
	if P.is("primary", 3) == "open" then
		if M == "kami" then P.sink(Mission.RemainingUSN); P.sink(Mission.Kamikazes) else for _, u in pairs(Mission.RemainingUSN) do P.put(u, 10800, 2250) end end
	end
end
