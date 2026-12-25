-- PRCP03: the guns fall after the landing ships were stopped: they get their speed back when they are sent in
return function()
	local t = P.t()
	local function once(k) if not Mission[k] then Mission[k] = t; return true end end
	local function at(u, p) p = GetPosition(FindEntity(p)); P.put(u, p.x, p.z) end
	if t == 1 then Mission.limit = {}; local old = SetShipSpeed; SetShipSpeed = function(u, n) Mission.limit[u.Name] = n; return old(u, n) end end
	if P.is("primary",1)=="open" and once("q1") then at("Aylwin", "CarrierPoint") end
	if P.is("primary",2)=="open" and once("q2") then at(Mission.Portland, "SupportPoint") end
	if P.is("primary",3)=="open" and once("q3") then at(Mission.Ringgold, "DDPoint"); at(Mission.Schroeder, "DDPoint") end
	if P.is("primary",4)=="open" then once("q4"); if t == Mission.q4 + 340 then P.sink(Mission.Guns) end end
	if P.is("primary",5)=="open" and once("q5") then P.capture("HQ", 2) end
	if P.is("primary",6)=="open" and once("q6") then
		local n, stopped = 0, 0
		for name, v in pairs(Mission.limit) do n = n + 1; if v == 0 and name ~= Mission.Nassau.Name then stopped = stopped + 1 end end
		P.check(n > 0 and stopped == 0, "landing ships still held at speed 0: " .. stopped .. " of " .. n); P.stop()
	end
end
