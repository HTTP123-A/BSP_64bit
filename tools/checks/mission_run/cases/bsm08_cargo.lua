-- BSM08: the mission is won with the three cargo ships still afloat
return function()
	local t = P.t()
	if t == 40 then P.kill("AirField"); P.kill("Shipyard") end
	if P.is("primary", 4) == "open" then for _, u in pairs(Mission.LSTGang) do P.put(u, u.landingTarget.x, u.landingTarget.z) end end
	if P.ended() and not Mission.w then Mission.w = 1; P.check(P.ended() == "won" and P.is("hidden", 1) == "failed", "ended " .. P.ended() .. ", hidden 1 " .. P.is("hidden", 1)) end
end
