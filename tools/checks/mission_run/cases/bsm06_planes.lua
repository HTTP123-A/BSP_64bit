-- BSM06: 120 squadrons of the airfield are shot down, then the mission is won
return function()
	local t = P.t()
	if Mission.up and not Mission.up.Dead and Mission.up.discounted then Mission.lost = (Mission.lost or 0) + 1; P.kill(Mission.up) end
	if t >= 20 and t < 80 then local i = LaunchSquadron(Mission.Airfield, 101, 3); local s = i and GetProperty(Mission.Airfield, "slots")[i].squadron; Mission.up = thisTable[tostring(s)] end
	if t == 85 then luaMissionComplete(Mission.JohnDFord) end
	if t == 90 then P.check(P.is("hidden", 1) == "failed", (Mission.lost or 0) .. " squadrons lost: hidden 1 " .. P.is("hidden", 1)) end
end
