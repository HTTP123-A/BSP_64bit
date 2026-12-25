-- JM13: won by shooting down the four bomber waves, sinking the two escort carriers and then the six landing ships
-- STUB GAP: the engine calls the spawn callback with the heaviest class first (the bombers, then their P-51 escort), the stub in the order of the list
-- (escort first, and jm16.lua:444 then has no bomber to follow). The four callbacks get their units in the engine's order here, nothing else is changed
local ESCORT = 392
for _, name in ipairs({ "luaBomberWaveSpawned", "luaBomberWaveSpawned2", "luaBomberWaveSpawned3", "luaBomberWaveSpawned4" }) do
	local f = _G[name]
	_G[name] = function(...)
		local o = {}
		for _, u in ipairs(arg) do if u.Class.ID ~= ESCORT then table.insert(o, u) end end
		for _, u in ipairs(arg) do if u.Class.ID == ESCORT then table.insert(o, u) end end
		return f(unpack(o))
	end
end
local function first(list) for _, u in ipairs(list or {}) do if not u.Dead then return P.kill(u) end end end
return function()
	local t = P.t()
	if math.mod(t, 15) == 0 then
		if P.is("primary", 1) == "open" then                              -- Zeros of the airfield and the flak: a squadron every 15 s
			if not first(Mission.Bomber) then first(P.alive(0, "Fighter")) end
		elseif P.is("primary", 2) == "open" then                          -- the carriers' planes are kept off, Vals and Kates sink the carriers
			if not (math.mod(t, 60) ~= 0 and (first(P.alive(0, "DiveBomber")) or first(P.alive(0, "Fighter")))) then first({ Mission.CV1, Mission.CV2 }) end
		elseif P.is("primary", 3) == "open" then                          -- the oiler (secondary), then the landing ships
			if not Mission.USTanker.Dead then P.kill(Mission.USTanker) else first(Mission.LandShips) end
		end
	end
	P.last(function()
		P.check(P.ends() == "won", "the mission is won once: " .. P.ends())
		for i = 1, 3 do P.check(P.is("primary", i) == "completed", "primary " .. i .. " is completed") end
	end)
end
