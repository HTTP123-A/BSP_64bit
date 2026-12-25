-- ==== P_CONTINUE flights (JM05, behind the game's own jm05.lua): the player takes the radar station, and the MISSION saves its checkpoint 1 by its own rules (jm05.lua luaJM5Checkpoint1).
-- "CONT ..." says at the save and 10 s after a load where the battle stands: is it the same stage, and does the player have a unit that lives? ====
CONT = {}
function CONTStage()
	local s = "phase " .. tostring(Mission.MissionPhase) .. ", radar station of side " .. tostring(Mission.RadarStation and Mission.RadarStation.Party) .. ", won:"
	for _, kind in ipairs({ "primary", "secondary" }) do
		for i = 1, 9 do local o = Mission.Objectives[kind] and Mission.Objectives[kind][i]; if o and o.Active and o.Success then s = s .. " " .. kind .. i end end
	end
	return s
end
CONT.save = SaveCheckpoint
function SaveCheckpoint(t)
	t.CONT = { stage = CONTStage() }
	local r = CONT.save(t)
	if not r then print("CONT the checkpoint was NOT saved") return r end
	print("CONT saved checkpoint " .. tostring(t.CheckPoint and t.CheckPoint.Num and t.CheckPoint.Num[1]) .. ": " .. t.CONT.stage)
	return r
end
function CONTLoaded()
	local was, is = Mission.Checkpoint and Mission.Checkpoint.CONT and Mission.Checkpoint.CONT.stage, CONTStage()
	print("CONT loaded: " .. is .. " | same stage as saved " .. tostring(was == is))
	local u = GetSelectedUnit()
	print("CONT the player's unit " .. tostring(u and u.Name) .. " lives " .. tostring(u ~= nil and not u.Dead))
end
CONT.load = luaLoadCheckpoint
function luaLoadCheckpoint()
	CONT.load()
	if Mission.CheckpointLoaded then luaDelay(CONTLoaded, 10) end
end
CONT.think = luaJM5_think
function luaJM5_think(this, msg)
	if not CONT.first and Mission.MissionPhase and Mission.RadarStation then
		CONT.first = GameTime()
		if not Mission.CheckpointLoaded then print("CONT from the beginning: " .. CONTStage()) end
	end
	-- only in the first mission of a start (the clock runs on over a new mission): begun anew after NO, nothing is saved again, so the empty checkpoint file shows that NO threw the old one away
	if CONT.first and CONT.first < 200 and not CONT.taken and not Mission.CheckpointLoaded and GameTime() > CONT.first + 10 and luaObj_IsActive("primary", 4) and luaObj_GetSuccess("primary", 4) == nil then
		CONT.taken = true
		SetParty(Mission.RadarStation, PARTY_JAPANESE)
		print("CONT the radar station is taken")
	end
	return CONT.think(this, msg)
end
