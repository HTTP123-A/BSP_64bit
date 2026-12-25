-- PRCP03: the guns and the headquarters fall within 330 s: the landing ships are not stopped on their way in
return function()
	local t = P.t()
	local function once(k) if not Mission[k] then Mission[k] = t; return true end end
	local function at(u, p) p = GetPosition(FindEntity(p)); P.put(u, p.x, p.z) end
	if t == 1 then local old = SetShipSpeed; SetShipSpeed = function(u, n) if n == 0 then Mission.halt = (Mission.halt or 0) + 1 end return old(u, n) end end
	if P.is("primary",1)=="open" and once("q1") then at("Aylwin", "CarrierPoint") end
	if P.is("primary",2)=="open" and once("q2") then at(Mission.Portland, "SupportPoint") end
	if P.is("primary",3)=="open" and once("q3") then at(Mission.Ringgold, "DDPoint"); at(Mission.Schroeder, "DDPoint") end
	if P.is("primary",4)=="open" and once("q4") then P.sink(Mission.Guns) end
	if P.is("primary",5)=="open" and once("q5") then P.capture("HQ", 2) end
	if Mission.q4 and t == Mission.q4 + 335 then P.check(P.is("primary",6) == "open" and not Mission.halt, "halts ordered after the start: " .. (Mission.halt or 0)); P.stop() end
end
