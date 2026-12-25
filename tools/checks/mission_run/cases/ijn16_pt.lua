-- IJN16: one of the nine boats is sunk before the group is sighted
return function()
	if s == nil and P.is("primary", 2) == "open" then s = P.t(); P.kill(Mission.PTGang[3]) end
	if s and P.t() == s + 40 then luaPTSighted() end
	if s and P.t() == s + 90 then P.check(P.is("secondary", 1) == "open", "boats left " .. table.getn(luaRemoveDeadsFromTable(Mission.PTGang)) .. ", secondary1 " .. tostring(P.is("secondary", 1))) end
end
