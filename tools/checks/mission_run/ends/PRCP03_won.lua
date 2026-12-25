-- PRCP03: won by the landing on Tarawa, phase by phase
return function()
	local t = P.t()
	local function once(k) if not Mission[k] then Mission[k] = t; return true end end
	if P.is("primary",1)=="open" and once("q1") then P.put("Aylwin", GetPosition(FindEntity("CarrierPoint")).x, GetPosition(FindEntity("CarrierPoint")).z) end
	if P.is("primary",2)=="open" and once("q2") then P.put(Mission.Portland, GetPosition(FindEntity("SupportPoint")).x, GetPosition(FindEntity("SupportPoint")).z) end
	if P.is("primary",3)=="open" and once("q3") then P.put(Mission.Ringgold, GetPosition(FindEntity("DDPoint")).x, GetPosition(FindEntity("DDPoint")).z) P.put(Mission.Schroeder, GetPosition(FindEntity("DDPoint")).x, GetPosition(FindEntity("DDPoint")).z) end
	if P.is("primary",4)=="open" and once("q4") then P.sink(Mission.Guns) end
	if P.is("primary",5)=="open" and once("q5") then P.capture("HQ", 2) end
	if P.is("primary",6)=="open" and once("q6") then end
	if Mission.q6 and t == Mission.q6 + 100 then P.capture("HQ", 0) end
end
