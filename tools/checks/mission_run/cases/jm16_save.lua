-- JM16: a save while the first two bombers are on their way; loaded, their target sunk: they have to go for another one
local saved, sunk
return function()
	local t = P.t(); local u = Mission.EttolFuggHogyKuldERepulotAzUSACarrier
	if t == 60 and u and not u.Dead then P.kill(u) end
	if t > 60 and not saved and Mission.B29Spawns == 1 then saved = t; P.save() end
	if not saved then return end
	local b; for _, x in ipairs(P.alive(0)) do if x.Class.ID == 117 then b = x end end
	if t == saved + 30 then sunk = luaGetScriptTarget(b); P.kill(sunk) end
	if t == saved + 90 then local n = luaGetScriptTarget(b); P.check(sunk and n and n ~= sunk and not n.Dead, "target sunk " .. tostring(sunk and sunk.Name) .. ", 60 s later the bomber flies at " .. tostring(n and n.Name)); P.stop() end
end
