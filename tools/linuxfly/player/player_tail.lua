-- ==== player flights only (player_fly.sh puts this behind the mission script ijn_1_pearl.lua in the flight's own save folder; the game's file stays as it is):
-- PLAYER_FLIGHT = "win" / "lose": the mission is over at mission clock 60 s (80 s with burning ships, fires_tail.lua), by the game's own functions, so that a player's way goes on from there ====
PLAYER_FLIGHT_think = lua_Think
function lua_Think(this, msg)
	if not PLAYER_FLIGHT_done and GameTime() >= (PLAYER_FIRES_THINK and 80 or 60) and Mission and (Mission.PearlObjTwo or GetSelectedUnit()) then
		PLAYER_FLIGHT_done = true
		local PLAYER_FLIGHT_unit = Mission.PearlObjTwo and Mission.PearlObjTwo[2] or GetSelectedUnit()
		print("PLAYER_FLIGHT " .. PLAYER_FLIGHT .. " at " .. string.format("%.1f", GameTime()))
		if PLAYER_FLIGHT == "win" then luaMissionCompletedNew(PLAYER_FLIGHT_unit, "PLAYER_FLIGHT") else luaMissionFailedNew(PLAYER_FLIGHT_unit, "PLAYER_FLIGHT") end
	end
	return PLAYER_FLIGHT_think(this, msg)
end
