-- EVERY USN14: the Enterprise is sunk before the Taiho is hit: the air battle begins with its objectives
local at
P.last(function() P.check(P.is("primary", 2) == "open" and Mission.LvlBmb ~= nil, "primary 2 " .. tostring(P.is("primary", 2))) end)
return function()
	local t = P.t()
	if not at and IsListenerActive("hit", "TaihoHit") then at = t; P.kill("Enterprise"); P.damage(Mission.Taiho, 0.8, "TORPEDO") end
	if at and t == at + 60 then P.stop() end
end
