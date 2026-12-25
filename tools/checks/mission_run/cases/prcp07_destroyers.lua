-- PRCP07: the last destroyer that hunts the submarine is sunk: the pursuit ends once, not with an error at every step
return function()
	local t = P.t()
	local function once(k) if not Mission[k] then Mission[k] = t; return true end end
	if t == 1 then GetSquadTorpedoes = function() return {} end end		-- the game gives a table, the stub nothing
	if P.is("primary",1) == "open" and once("a") then P.sink(Mission.AK) end
	if P.is("primary",2) == "open" and once("b") then local m = GetPosition(Mission.AP[1]); P.put(Mission.PlayerSub, m.x + 1000, m.z) end
	if t == 1 then Mission.calls = 0; local old = PickDD2; PickDD2 = function() Mission.calls = Mission.calls + 1; return old() end end
	if Mission.b and t == Mission.b + 10 then P.sink(Mission.DD) end
	if Mission.b and t == Mission.b + 40 then P.check(Mission.calls == 1, "PickDD2 called " .. Mission.calls .. " times"); P.stop() end
end
