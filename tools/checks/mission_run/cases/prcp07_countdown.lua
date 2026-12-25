-- PRCP07: none of the burning ships is left when the film ends: the countdown still starts, and the next part comes
return function()
	local t = P.t()
	local function once(k) if not Mission[k] then Mission[k] = t; return true end end
	if t == 1 then GetSquadTorpedoes = function() return {} end end		-- the game gives a table, the stub nothing
	if P.is("primary",1) == "open" and once("a") then P.sink(Mission.AK) end
	if P.is("primary",2) == "open" and once("b") then P.sink(Mission.AP) end
	if Mission.b and t == Mission.b + 400 then P.check(P.is("primary", 3) == "completed" and Mission.PlayerSub4, "primary 3 " .. P.is("primary", 3)); P.stop() end
end
