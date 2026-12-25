-- JM13: lost by the headquarters taken by the Americans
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
P.last(function() P.check(P.ends() == "lost", "ended " .. P.ends()) end)
return function() if P.is("primary", 1) == "open" and P.t() > 100 then P.capture(Mission.HQ, 0) end end
