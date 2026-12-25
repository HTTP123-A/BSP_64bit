-- LOMP11: the Laffey is sunk 15 seconds before the attackers turn back: lost, and not won after it
local real = SetSelectedUnit
ForceSelectUnit = function(u) if u then real(u) end end      -- the stub wants a unit, the game takes the marked one
return function()
	local t = P.t()
	if t == 1 then W.tmax = 2000; P.last(function() P.check(P.ends() == "lost", "ended: " .. P.ends()) end) end
	if t == 1285 then SetInvincible(Mission.Laffey, false); P.kill(Mission.Laffey) elseif t < 1285 then SetInvincible(Mission.Laffey, true) end
end
