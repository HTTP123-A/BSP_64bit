-- JM04: won by sinking the Sims and the Neosho, then keeping the Shoho alive until she reaches her escape point
return function()
	local t = P.t()
	-- STUB GAPS: every ship of the stub has 1000 HP and the class table of the harness gives the Shoho (class 57, KTS(28)) speed 0. In vehicleclasses.lua she has
	-- 6000 HP, so the 2500 HP the script takes at the end of the film only cripple her, and 14.4 m/s
	if Mission.Shoho and not Mission.JMhull then Mission.JMhull = true; OverrideHP(Mission.Shoho, 6000); SetShipMaxSpeed(Mission.Shoho, 14.4) end
	-- act 1: the cruisers and the planes of the Shoho sink the destroyer first (secondary 1), then the "carrier" Neosho
	if P.is("primary", 1) == "open" then
		if t == 90 then P.kill("USS Sims") elseif t == 120 then P.kill("USS Neosho") end
	end
	-- act 2: the Zeros of the Shokaku and the Zuikaku shoot down what the American carriers send, one squadron every 10 s
	if P.is("primary", 2) == "open" and math.mod(t, 10) == 0 then
		for _, kind in ipairs({ "TorpedoBomber", "DiveBomber", "Fighter", "LargeReconPlane" }) do
			local l = P.alive(0, kind); if l[1] then P.kill(l[1]) break end
		end
	end
	P.last(function()
		P.check(P.ends() == "won", "the mission is won once: " .. P.ends())
		P.check(P.is("primary", 1) == "completed" and P.is("primary", 2) == "completed", "both primary objectives are completed")
		P.check(P.is("secondary", 1) == "completed", "the Sims went down first")
	end)
end
