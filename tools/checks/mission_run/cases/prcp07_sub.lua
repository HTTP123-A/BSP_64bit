-- PRCP07: the submarine is lost while survivors are missing: the objective has failed, not succeeded
return function()
	local t = P.t()
	local function once(k) if not Mission[k] then Mission[k] = t; return true end end
	if t == 1 then GetSquadTorpedoes = function() return {} end end		-- the game gives a table, the stub nothing
	if P.is("primary",1) == "open" and once("a") then P.sink(Mission.AK) end
	if P.is("primary",2) == "open" and once("b") then P.sink(Mission.AP) end
	if t == 1 then ExplodeToParts = function() end end
	if P.is("primary",4) == "open" and once("d") then P.kill(Mission.PlayerSub4) end
	if Mission.d and t == Mission.d + 10 then P.check(P.ends() == "lost" and P.is("primary", 4) == "failed", "ended " .. P.ends() .. ", primary 4 " .. P.is("primary", 4)); P.stop() end
end
