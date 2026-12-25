-- JM09: won by reaching the nav point with the North Carolina in sight, keeping the Takao afloat for 300 s, two capital ships sunk by the Kikkas and the rest by the Izumo group
-- CONDITION, not only a stub gap: phase 1 needs luaNCSpotted, and that listener (prcpijn_solomons.lua:1108, set after the film) wants a CHANGE of the recon level to 2.
-- Two Japanese buildings, Office 01 and DLBarrak 01 (ReconClass 8, vision 6000 m), stand 830 m and 720 m from the North Carolina and see her from the first
-- second on, so no change comes while one of them stands. Here the guns of the North Carolina and of Clemson2 have shot them down by t = 60. The player cannot do this himself.
-- STUB GAP: Static Gekko 01, Static Betty 01 and Static Emily 01 are blind in the game (ReconClass 12), in the stub every unit sees 9 km: they are taken away
local BLIND = { "Static Gekko 01", "Static Betty 01", "Static Emily 01" }
local function first(list) for _, u in ipairs(list or {}) do if u and not u.Dead then return P.kill(u) end end end
return function()
	local t, ph = P.t(), Mission.MissionPhase
	if t == 30 then for _, n in ipairs(BLIND) do local u = FindEntity(n); if u then Kill(u) end end end
	if t == 60 then P.kill("Office 01"); P.kill("DLBarrak 01") end
	if ph == 1 and P.is("primary", 1) == "open" then
		if not Mission.JMsails then Mission.JMsails = true; NavigatorMoveToPos(Mission.Takao, Mission.IJNGoTo) end      -- the player's own helm order
		for i, u in ipairs({ Mission.ReconPlane, Mission.SecObjClem }) do                                              -- both secondaries, when they come into the Takao's range
			if P.is("secondary", i) == "open" and math.mod(t, 10) == 0 and luaGetDistance(Mission.Takao, u) < 8000 then P.kill(u) end
		end
	elseif ph == 2 then                                                       -- flak of the Takao: the attack planes that come every 120 s
		if not Mission.JMflees then Mission.JMflees = true; NavigatorMoveToPos(Mission.Takao, Mission.IJNRetreat) end
		if math.mod(t, 10) == 0 then if not first(P.alive(0, "DiveBomber")) then first(P.alive(0, "Fighter")) end end
	elseif ph == 3 and P.is("primary", 3) == "open" and math.mod(t, 20) == 0 then first(Mission.CapitalShips)           -- the bombs of the Kikkas
	elseif ph == 4 and P.is("primary", 4) == "open" and math.mod(t, 10) == 0 then first(Mission.USShips) end            -- Izumo, Nagato and their cruisers
	P.last(function()
		P.check(P.ends() == "won", "the mission is won once: " .. P.ends())
		for i = 1, 4 do P.check(P.is("primary", i) == "completed", "primary " .. i .. " is completed") end
	end)
end
