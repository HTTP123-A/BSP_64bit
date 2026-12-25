-- USN14: the Albacore is sunk before a torpedo hits the Taiho
local M = "albacore"
return function()
	local t = P.t()
	if not Mission.told then Mission.told = 1; P.last(function() P.check(P.ends() == "lost", "ended " .. (P.ends() == "" and "never" or P.ends())) end) end
	if math.mod(t, 1) ~= 0 then return end
	if IsListenerActive("hit", "TaihoHit") then if M == "albacore" then P.kill("Albacore") else P.damage("Taiho", 0.8) end end
	if Mission.PhOneCanCheck and Mission.MissionPhase == 1 then P.sink(Mission.LvlBmb); P.sink(Mission.FloatPlane) end
	if P.is("primary", 3) == "open" then
		Mission.p3 = (Mission.p3 or 0) + 1
		if M == "shokaku" and Mission.p3 == 200 then P.kill("Shokaku") end
		if Mission.p3 == 500 then local n = 0; for _, u in pairs(P.alive(0, "Submarine")) do n = n + 1 end; P.check(n <= 1, n .. " Cavallas in the sea"); P.sink(Mission.JapCV) end
	end
end
