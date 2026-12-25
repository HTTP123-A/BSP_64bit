-- TRN2 TRN4 TRN4_2 TRN4F TRN5 TRN5_2 TRN5F TRN6 TRN7 TRN8 TRN9 TRN10: sea range: the player's first ship is lost in the attack event, the second one sinks all three opponents
-- (the stub has no "entityKilled" listener: its callback is called here by hand)
local s, n = 0, 0
local function ship() local id; for _, u in ipairs(P.alive(0)) do if u.Class.Type == "Destroyer" or u.Class.Type == "Cruiser" then id = u.Class.ID break end end
	SpawnNew({party = Mission.Party, groupMembers = {{Type = id or 75, Name = "mine" .. P.t()}}, area = {refPos = GetPosition(Mission.HQ), angleRange = {0, 1}}, callback = "PlanShip"}) end
function PlanShip(u) Mission.PlayerUnit = u; Mission.PlayerDead = false; Mission.PlayerIsInUnit = true; SetSelectedUnit(u) end
return function()
	if P.t() == 20 then ship() end
	if s == 0 and Mission.DDAttackEvent and Mission.DDAttackPhase == 1 and table.getn(Mission.DDAttackEnemy) > 0 then s = 1; at = P.t(); if true then P.kill(Mission.PlayerUnit); luaDDAttackEndPlayerDead(); ship() end end
	if s == 1 and P.t() > at + 20 and P.t() % 30 == 0 and Mission.DDAttackEnemy then n = n + P.sink(Mission.DDAttackEnemy) end
	if s == 1 and P.ended() then s = 2; P.check(Mission.CurrentPhase == 3, "opponents sunk " .. n .. ", score " .. tostring(Mission.CurrentPhase) .. " / " .. Mission.TargetPhase .. ", phase " .. tostring(Mission.DDAttackPhase)) end
	if s == 1 and P.t() == 700 then P.check(Mission.CurrentPhase == Mission.TargetPhase, "opponents sunk " .. n .. ", score " .. tostring(Mission.CurrentPhase) .. " / " .. Mission.TargetPhase) end
end
