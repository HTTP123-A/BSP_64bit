-- LOMP08: both flights of the player are shot down while Yamamoto's planes are in the air: "One of your planes must survive" has failed
return function()
	if P.t() == 1 then local old = GetSquadronPlanes; GetSquadronPlanes = function(u) local l = old(u); return l[1] and { l[1].ID } or {} end end		-- the game gives the names of the planes, the stub the planes
	local t = P.t()
	if t == 50 then P.put(Mission.KillerFlight, 0, 11990) end
	if Mission.Stage == 2 and not Mission.at then Mission.at = t end
	if Mission.at and t == Mission.at + 15 then P.kill(Mission.KillerFlight); P.kill(Mission.BackupFlight) end
	if Mission.at and t == Mission.at + 20 then P.check(P.ends() == "lost" and P.is("primary", 2) == "failed", "all planes lost: ended " .. (P.ends() == "" and "not yet" or P.ends()) .. ", primary 2 " .. P.is("primary", 2)); P.stop() end
end
