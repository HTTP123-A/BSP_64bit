
-------------------------------------------------------------------
-- MSLTEST tour hook (msl_groups, 16/12/2026). TEST ONLY: appended by make_tour_overlay.py to a copy of
-- community_allied.lua (mission TRN9) that goes into the package overlay user\scripts. Never into assets.
-- 5 s after the start: an allied Arleigh Burke (969) at "Replenish"; the mission's own "generate" listener
-- (luaSpawnedPlayer) gives it to PLAYER_1 and its think puts the player in it (luaSetPlayerUnit).
-- Every second: one "MSLTEST" line (print -> engine.log [lua]) when the selected class or GetPlayerActWeapon changes.
-------------------------------------------------------------------
local MslTestInit = luaUSN_SeaTraining
function luaUSN_SeaTraining(this)
	MslTestInit(this)
	print("MSLTEST hook loaded")
	luaDelay(luaMslTestSpawn, 5)
	luaDelay(luaMslTestWatch, 1)
end

function luaMslTestSpawn()
	local at = Mission.Replenish or Mission.SY
	local ok, err = pcall(SpawnNew, {
		["party"] = PARTY_ALLIED,
		["groupMembers"] = { { ["Type"] = 969, ["Name"] = "MSLTEST Burke", ["Crew"] = 1, ["Race"] = USA, }, },
		["area"] = { ["refPos"] = GetPosition(at), ["angleRange"] = { DEG(0), DEG(360) }, ["lookAt"] = GetPosition(Mission.NavLookat) },
		["callback"] = "luaMslTestSpawned",
		["excludeRadiusOverride"] = { ["ownHorizontal"] = 5, ["enemyHorizontal"] = 5, ["ownVertical"] = 5, ["enemyVertical"] = 5, ["formationHorizontal"] = 100, },
	})
	print("MSLTEST spawn asked "..tostring(ok).." "..tostring(err))
end

function luaMslTestSpawned(unit)
	local u = FindEntity(unit) or unit
	print("MSLTEST spawned "..tostring(type(u) == "table" and u.Class and u.Class.ID))
	if type(u) == "table" then
		pcall(SetRoleAvailable, u, EROLF_ALL, PLAYER_1)
		pcall(SetSelectedUnit, u)
		pcall(ForceSelectUnit)
	end
end

function luaMslTestWatch()
	local okS, sel = pcall(GetSelectedUnit)
	local okW, w = pcall(GetPlayerActWeapon)
	local now = tostring(okS and type(sel) == "table" and sel.Class and sel.Class.ID).." "..tostring(okW and w)
	if now ~= MslTestLast then
		MslTestLast = now
		print("MSLTEST selected "..now)
	end
	luaDelay(luaMslTestWatch, 1)
end
