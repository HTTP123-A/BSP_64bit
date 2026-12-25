-- IJN26: phase 3: exactly seven carriers left; or (FREE) win with the fast battleships afloat
local s = 0
local FREE = true
return function()
	if P.t() == 130 then P.sink(Mission.IntroCv) end
	if s == 0 and Mission.MissionPhase == 3 and P.is("primary", 3) == "open" then s = 1; at = P.t()
		if FREE then local l = luaRemoveDeadsFromTable(Mission.USCarria); for i = 2, table.getn(l) do P.kill(l[i]) end else local l = luaRemoveDeadsFromTable(Mission.JapCarria); for i = 1, table.getn(l) - 7 do P.kill(l[i]) end end end
	if s == 1 and not FREE and P.t() == at + 20 then s = 2; P.check(Mission.EndMission ~= true, "carriers left " .. table.getn(luaRemoveDeadsFromTable(Mission.JapCarria)) .. ", EndMission " .. tostring(Mission.EndMission)) end
	if s == 1 and FREE and P.is("secondary", 1) == "open" and P.t() % 60 == 0 then P.sink(Mission.USCarria) end
	if s == 1 and FREE and P.ended() then s = 2; local n = 0; for _, u in ipairs(P.alive(0)) do if u.Class.Type == "BattleShip" then n = n + 1 end end; P.check(not (n > 0 and P.is("secondary", 1) == "completed"), "battleships afloat " .. n .. ", secondary1 " .. P.is("secondary", 1)) end
end
