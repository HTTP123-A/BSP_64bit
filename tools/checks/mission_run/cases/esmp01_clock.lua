-- ESMP01: Neosho sunk three seconds before the time is up: not lost during the dialogue
P.last(function() P.check(P.ends() == "", "ends: " .. P.ends()) end)
return function() local t = P.t()
	if t == 60 then luaObj_Add("primary", 1); Countdown("Locate and destroy the US carrier", 1, 3, "luaMissionFailed"); luaNeoshoSunk() end
	if t == 66 then P.stop() end
end
