-- IJN12: the 29 merchants are sunk (primary 3 has to complete)
local a
return function()
	if P.t() == 60 then P.sink(Mission.CargoTable) end
	if P.t() == 90 then P.check(P.is("primary", 3) == "completed", "29 merchants sunk: primary 3 " .. P.is("primary", 3)) end
end
