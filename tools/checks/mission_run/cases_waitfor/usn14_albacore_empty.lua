-- USN14: the Albacore fires her last torpedo and none hits the Taiho: the air battle begins all the same
local at
P.last(function() P.check(P.is("primary", 2) == "open" and Mission.LvlBmb ~= nil, "the enemy planes: objective " .. tostring(P.is("primary", 2))) end)
return function()
	local t = P.t()
	if not at and IsListenerActive("hit", "TaihoHit") then at = t; P.empty(Mission.Albacore) end
	if at and t == at + 130 then P.stop() end
end
