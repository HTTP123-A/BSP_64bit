-- IJN14: all Kikkas shot down, the Iowa sunk, the carriers afloat: the mission is lost, not endless; one Kikka in the air is still a chance
local at
return function()
	local M, t = Mission, P.t()
	if t == 60 then M.TransGang = {}; for i = 1, 6 do table.insert(M.TransGang, FindEntity("TroopTrans" .. i)) end M.AliveFighta = {}; M.MissionPhase = 3; luaUSReinHere(); M.USReinSpawned = true end
	if t > 60 and not at and P.is("primary", 5) == "open" then at = t; P.kill("Iowa"); for i = 2, 9 do P.kill(M.KikkaGang[i]) end end
	if at and t == at + 100 then P.check(P.ends() == "", "one Kikka left, end: " .. P.ends()); P.kill(M.KikkaGang[1]) end
	if at and t == at + 110 then P.check(P.ends() == "", "the last bombs still fall, end: " .. P.ends()) end
	if at and t == at + 190 then P.check(P.ends() == "lost", "end: " .. P.ends()); P.stop() end
	if t == 400 then P.check(at ~= nil, "primary 5 was given"); P.stop() end
end
