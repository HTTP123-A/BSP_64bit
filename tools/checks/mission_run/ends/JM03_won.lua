-- JM03: won by the repair order, then sinking the three destroyers, De Ruyter's and the Clemsons' groups and Exeter's group
-- The player: gives the repair order the tutorial asks for, sinks the destroyers that raid the transports, then sails her squadron (flagship "Mogami-class 01") to one
-- group after the other; a ship is sunk only when the flagship is within 6 km and the script has taken its protection (SetInvincible) away.
-- Stub gaps bridged: 1. the engine's "repair" event does not exist in the stub (AddListener "repair" never fires), so the plan calls the listener's function with
-- (ship, 1), as the event does; without it phase 1 never starts. 2. no guns: P.kill is the player's hit. 3. no helm for the player: P.put moves the flagship
-- by her class speed x 0.5 s x 6, the factor all ships of the stub sail with; her two destroyers follow in formation. 4. the engine calls a mission's think every 3 s
-- (929460), the stub every 0.5 s, and then the last film, which begins 1 s later behind a blackout, is started twice: SetWait gives the engine's 3 s.
local STEP = 18.52 * 0.5 * 6
local pressed, last = false, 0
P.last(function()
	P.check(P.ends() == "won", "ends: " .. P.ends())
	for _, n in ipairs({ 1, 2, 5 }) do P.check(P.is("primary", n) == "completed", "primary " .. n .. " " .. tostring(P.is("primary", n))) end
end)
local function far(u) local a, b = GetPosition(Mission.PlayerUnit), GetPosition(u); return math.sqrt((a.x - b.x) ^ 2 + (a.z - b.z) ^ 2), a, b end
local function hunt(list)
	local best, d, a, b
	for _, u in ipairs(list) do if not u.Dead then local e, p, q = far(u); if not best or e < d then best, d, a, b = u, e, p, q end end end
	if not best then return end
	if d > 5000 then P.put(Mission.PlayerUnit, a.x + (b.x - a.x) / d * STEP, a.z + (b.z - a.z) / d * STEP) end
	if d < 6000 and P.t() >= last + 15 and not IsInvincible(best) then P.kill(best); last = P.t() end
end
return function()
	if math.mod(P.t(), 3) == 0 then SetWait(Mission, 3) end
	if P.ended() or Mission.PlayerUnit.Dead then return end
	if not pressed and IsListenerActive("repair", "repairListener") then pressed = true; luaJM3RepairPressed(Mission.PlayerUnit, 1) end
	if P.is("primary", 1) == "open" then hunt(Mission.USNDDGroup)
	elseif P.is("primary", 2) == "open" then hunt(Mission.EnemyShips) end
end
