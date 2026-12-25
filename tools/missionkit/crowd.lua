-- crowd.lua - a plan for tools/checks/mission_run/world.lua (mk_check.py): nobody is killed; how many units stand on the map at once, when that was most, and when
-- each unit the script makes came and where. Rows: PASS <t> peak ships planes other | PASS <t> born NAME|KIND|SIDE|x|z
local seen, best, at, first = {}, { 0, 0, 0 }, 0, true
local SHIP = { BattleShip = 1, Cruiser = 1, Destroyer = 1, MotherShip = 1, Submarine = 1, TorpedoBoat = 1, Cargo = 1, LandingShip = 1 }
local PLANE = { Fighter = 1, DiveBomber = 1, TorpedoBomber = 1, LevelBomber = 1, SmallReconPlane = 1, LargeReconPlane = 1, Kamikaze = 1 }
P.last(function() P.check(true, "peak " .. at .. " " .. table.concat(best, " ")) end)
return function()
	if P.ended() or math.mod(P.t(), 2) ~= 0 and not first then return end
	local n = { 0, 0, 0 }
	for _, u in ipairs(P.alive()) do
		local k = u.Class and u.Class.Type or u.Type
		local g = SHIP[k] and 1 or PLANE[k] and 2 or 3
		n[g] = n[g] + 1
		if not seen[u.ID] then seen[u.ID] = true; if not first and g < 3 then local p = GetPosition(u); P.check(true, "born " .. tostring(u.Name) .. "|" .. tostring(k) .. "|" .. tostring(u.Party) .. "|" .. math.floor(p.x) .. "|" .. math.floor(p.z)) end end
	end
	first = false
	if n[1] + n[2] > best[1] + best[2] then best, at = n, P.t() end
end
