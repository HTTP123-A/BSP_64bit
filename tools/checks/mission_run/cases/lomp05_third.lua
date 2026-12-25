-- LOMP05: a third carrier and the Enterprise go down in the seconds after the win: won, once
local s, at = 0, 0
P.last(function() P.check(P.ends() == "won", "ended " .. P.ends()) end)
return function()
	local t = P.t()
	if s == 0 and t > 60 then s = 1; at = t; P.kill("Shokaku"); P.kill("Zuikaku") end
	if s == 1 and t > at + 3 then s = 2; P.kill("Zuiho"); P.kill("Enterprise") end
end
