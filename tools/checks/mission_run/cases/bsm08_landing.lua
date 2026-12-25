-- BSM08: airfield and seaplane hangar are destroyed: one landing of six ships, and the win gives no credit for cargo ships still afloat
return function()
	local t = P.t()
	if t == 40 then P.kill("AirField"); P.kill("Shipyard") end
	if P.is("primary", 4) == "open" and not Mission.l6 then
		Mission.l6 = t; P.check(P.named("LST") == 6 and P.named("Kumano") == 1, P.named("LST") .. " landing ships, " .. P.named("Kumano") .. " Kumano")
	end
end
