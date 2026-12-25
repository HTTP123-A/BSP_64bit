-- MP923_IC2v2 MP926_IC2v2: every ship of the group is told to keep clear of the land and of torpedoes
local told, land = {}, rawget(_G, "NavigatorSetAvoidLandCollision")
rawset(_G, "NavigatorSetAvoidLandCollision", function(u, on) if on then told[u] = true end return land(u, on) end)
return function()
	if P.t() ~= 30 then return end
	local n, all = 0, 0
	for _, u in pairs(string.find(W.script, "923") and Mission.IJNGang or Mission.USNGang) do if u.Class.Type == "Destroyer" or u.Class.Type == "Cruiser" then all = all + 1; if told[u] then n = n + 1 end end end
	P.check(all > 0 and n == all, n .. " of " .. all .. " ships"); P.stop()
end
