-- ESMP01: the two waves are shot down and Shoho lives: the US carriers still have to come
return function() local t = P.t(); local n = 0
	if t == 60 then luaControlShoho() end
	if t == 80 then for _, u in ipairs(P.alive(0)) do if u.Class.ID == 108 or u.Class.ID == 112 then P.kill(u); n = n + 1 end end P.check(n >= 6, "squadrons shot down: " .. n) end
	if t == 230 then P.check(P.is("primary", 3) == "open", "Locate the US carrier force: " .. tostring(P.is("primary", 3))) P.stop() end
end
