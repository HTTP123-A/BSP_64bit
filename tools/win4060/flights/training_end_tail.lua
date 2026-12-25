-- ==== TRAINING flight (test package only, carrier4 24.12): appended to TrainingGrounds/community_japan.lua (range 14, TRN10). 40 s after the range's think starts
-- the range ends the way it ends by itself after its last wave (luaSTEndScene -> TraingingGroundEndScene). That skips the rewards screen
-- (exe 4D7970, argument 1) and goes to the main menu, the same as a quit from the pause menu (exe 58F560). ====
TRE_t0 = nil
TRE_old_think = luaIJN_SeaTraining_think
function luaIJN_SeaTraining_think(this, msg)
	local t = GameTime()
	if not TRE_t0 then TRE_t0 = t; print("TRE start " .. t) end
	if t - TRE_t0 >= 40 and not TRE_done then TRE_done = true; print("TRE end of the range at " .. t); luaSTEndScene(); return end
	return TRE_old_think(this, msg)
end
