-- IJN25: phase 1: all 16 squadrons are used up, one carrier still floats
P.last(function() local n = 0; for _, u in ipairs(P.alive(1)) do n = n + 1 end; P.check(P.ended() ~= nil, "phase " .. Mission.MissionPhase .. ", player units " .. n .. ", carriers " .. table.getn(luaRemoveDeadsFromTable(Mission.CVTrgs)) .. ", ended " .. tostring(P.ended())) end)
return function()
	if P.t() == 90 then for i = 1, 3 do P.kill(Mission.CVTrgs[i]) end; P.sink(Mission.FunryuGrp) end
end
