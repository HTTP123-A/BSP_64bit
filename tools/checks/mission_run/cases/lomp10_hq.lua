-- LOMP10: the fleet is beaten; the headquarters falls while the last words are spoken: won
return function()
	local t = P.t()
	local function once(k) if not Mission[k] then Mission[k] = t; return true end end
	if P.is("primary",1) == "open" and once("a") then P.put(Mission.AP, GetPosition(FindEntity("Escape")).x, GetPosition(FindEntity("Escape")).z) end
	if Mission.a and t == Mission.a + 200 then P.sink({ Mission.SanJoseForce[1], Mission.SanJoseForce[2], Mission.SanJoseForce[3], Mission.SanJoseForce[4], Mission.SanJoseForce[5] }) end
	if Mission.a and t == Mission.a + 203 then P.capture(Mission.HQ, 1) end
	if t == 1 then P.last(function() P.check(P.ends() == "won", "ended: " .. P.ends()) end) end
end
