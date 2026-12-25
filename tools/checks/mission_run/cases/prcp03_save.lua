-- PRCP03: Tarawa: a save while the guns of the atoll are being destroyed, loaded and played on: the landing (primary 5, then 6) has to come
local begun, saved, landing
local ships = 0
return function()
	local t = P.t()
	if P.is("primary", 2) == "open" and not begun then begun = true; PreparePhase4() end
	if not saved and P.is("primary", 4) == "open" then saved = t; P.save() end
	if saved and t == saved + 10 then P.sink(Mission.Guns) end
	if saved and P.is("primary", 5) == "open" and Mission.HQ and Mission.HQ.Party ~= 2 then P.capture(Mission.HQ, 2) end
	if saved and not landing and P.is("primary", 6) == "open" then landing = t + 60 end
	if landing and t == landing then for _, u in ipairs(P.alive(Mission.Party or 0)) do if string.find(u.Name, "Transport") then local p = GetPosition(FindEntity("APPoint2")); P.put(u, p.x, p.z); ships = ships + 1 end end end
	if landing and t == landing + 30 then local n = 0; for _, u in ipairs(P.alive(Mission.Party or 0)) do if string.find(u.Name, "Transport") and GetProperty(u, "unitcommand") == "attackmove" then n = n + 1 end end; P.check(n > 0, n .. " of " .. ships .. " transports go ashore"); P.stop() end
	if saved and t == saved + 900 then P.check(false, "primary 4 " .. P.is("primary", 4) .. ", 5 " .. tostring(P.is("primary", 5)) .. ", 6 " .. tostring(P.is("primary", 6))) end
end
