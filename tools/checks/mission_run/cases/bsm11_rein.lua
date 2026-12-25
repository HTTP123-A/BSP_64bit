-- BSM11: one strike hits the fleet and sinks both carriers within 100 s: no reinforcements are made after the victory
P.last(function() local n = P.named("Mogami"); P.check(P.ends() == "won" and n <= 1, "end: " .. P.ends() .. ", cruisers called Mogami: " .. n) end)
return function()
	if P.t() == 60 then P.damage(Mission.JapCVs[1], Mission.JapCVs[1].Class.HP / 2) end
	if P.t() == 150 then P.sink(Mission.JapCVs) end
end
