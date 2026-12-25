-- USN15: nobody stops the Japanese: no ship may leave the map and count as sunk; they get through in the north and the mission is lost
local told
return function()
	if P.t() < 5 or told then return end
	for _, u in pairs(Mission.IJNKeyTrgs or {}) do if u.KillReason == "exitzone" then told = true; P.check(false, u.Name .. " left the map and counts as sunk") return end end
	if P.ended() then told = true; P.check(P.ended() == "lost", "ended " .. P.ended()) elseif P.t() == 3000 then P.check(false, "no end") end
end
