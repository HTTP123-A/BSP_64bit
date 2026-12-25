-- PRCP07: the places where survivors were rescued leave the map; the submarine lost: the objective has failed
return function()
	local t = P.t()
	local function once(k) if not Mission[k] then Mission[k] = t; return true end end
	if t == 1 then GetSquadTorpedoes = function() return {} end; ExplodeToParts = function() end end		-- the game gives a table, the stub nothing
	if P.is("primary",1) == "open" and once("a") then P.sink(Mission.AK) end
	if P.is("primary",2) == "open" and once("b") then P.sink(Mission.AP) end
	if P.is("primary",4) == "open" and once("d") then local m = GetPosition(Mission.Points[1]); P.put(Mission.PlayerSub4, m.x, m.z) end
	if Mission.d and t == Mission.d + 5 then P.check(table.getn(luaRemoveDeadsFromTable(Mission.Points)) == 9 and table.getn(Mission.Objectives.primary[4].Target) == 9, "places left " .. table.getn(luaRemoveDeadsFromTable(Mission.Points)) .. ", marks on the map " .. table.getn(Mission.Objectives.primary[4].Target)) P.kill(Mission.PlayerSub4) end
	if Mission.d and t == Mission.d + 10 then P.check(P.ends() == "lost" and P.is("primary", 4) == "failed", "ended " .. P.ends() .. ", primary 4 " .. P.is("primary", 4)); P.stop() end
end
