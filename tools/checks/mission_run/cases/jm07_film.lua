-- JM07: the first fleet is sunk when the film of the carriers ends: "Destroy all American carriers!" still has to come
return function() local t = P.t()
	if t == 60 then P.sink(Mission.KidoButai); Mission.USCV = {}; luaDelay(luaPh2MovieEnd, 1) end
	if t == 65 then P.check(P.is("primary", 3) == "open", "primary 3 " .. tostring(P.is("primary", 3))) P.stop() end
end
