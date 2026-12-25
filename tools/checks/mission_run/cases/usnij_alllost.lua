-- USNIJ: every own ship is lost in the second part: the mission is lost, not without an end
local real = AddDamage
AddDamage = function(u, v) if u and u.Class and u.Class.Type == "BattleShip" then return end return real(u, v) end     -- the stub's battleships would die of the damage they start with
return function()
	local t = P.t()
	if P.ended() then return end
	if t == 60 then P.sink(Mission.JapCV) end
	if P.is("primary", 2) == "open" and not Mission.k then Mission.k = t end
	if Mission.k and t >= Mission.k + 60 then P.sink(P.alive(0)) end
	if Mission.k and t == Mission.k + 200 then P.check(false, "no end 140 s after the last ship") end
	if t == 1 then P.last(function() P.check(P.ends() == "lost", "ended: " .. P.ends()) end) end
end
