-- IJN14: no fighter is left at the end of the film of phase 3: the fourth objective still comes
return function()
	if P.t() == 60 then P.sink(Mission.TotalFighta); luaPh3MovieEnd() end
	if P.t() == 90 then P.check(P.is("primary", 4) == "open", "no fighters, primary 4 " .. P.is("primary", 4)); P.stop() end
end
