-- ==== flights of the kind "fires" (two missions in one start of the game, M_...): from clock 40 s on up to eight ships and the player's own burn,
-- two of the others sink. Our smoke and oil effects (own/fx/fire_fx.cpp, its line "puffs alive N") are then in the world when the mission is left; the next
-- mission of the same start read them after they were gone (crash of 25.12, BSM 6 -> BSM 7). ====
PLAYER_FIRES_n, PLAYER_FIRES_t, PLAYER_FIRES_u, PLAYER_FIRES_has = 0, 40, {}, {}
for _, name in ipairs({ "lua_Think", "luaJM5_think", "luaUSN04Think", "US08Think" }) do   -- what the mission calls its own Think
	if not PLAYER_FIRES_THINK and type(_G[name]) == "function" then PLAYER_FIRES_THINK = name end
end
PLAYER_FIRES_inner = _G[PLAYER_FIRES_THINK]
function PLAYER_FIRES_step(now)
	local before = table.getn(PLAYER_FIRES_u)
	if before < 8 then                                       -- some missions bring their ships later
		local mine = GetSelectedUnit()
		for _, party in ipairs({ PARTY_ALLIED, PARTY_JAPANESE }) do
			for _, kind in ipairs({ "battleship", "cruiser", "destroyer", "cargo", "mothership" }) do
				for _, u in pairs(recon[party].own[kind] or {}) do
					if table.getn(PLAYER_FIRES_u) < 8 and u and not u.Dead and not (mine and mine.ID == u.ID) and not PLAYER_FIRES_has[u.ID] then
						PLAYER_FIRES_has[u.ID] = true
						table.insert(PLAYER_FIRES_u, u)
					end
				end
			end
		end
		if before == 0 and mine then PLAYER_FIRES_has[mine.ID] = true; PLAYER_FIRES_mine = mine end   -- next to the camera: only there our smoke and the hoses are kept
		if table.getn(PLAYER_FIRES_u) > before then print("PLAYER_FIRES " .. table.getn(PLAYER_FIRES_u) .. " ships at " .. string.format("%.1f", now)) end
	end
	if PLAYER_FIRES_mine and not PLAYER_FIRES_mine.Dead then pcall(SetFireDamage, PLAYER_FIRES_mine, 60) end   -- (a plane has no fire)
	for i, u in ipairs(PLAYER_FIRES_u) do
		if not u.Dead then
			SetFireDamage(u, 120)
			if i <= 2 and now >= 60 and not CIWST then Kill(u) end   -- (with ciws_tail.lua the convoy has to live: BSM03 is lost with its first ship)
		end
	end
end
_G[PLAYER_FIRES_THINK] = function(this, msg)
	local now = GameTime()
	if now >= PLAYER_FIRES_t then
		PLAYER_FIRES_t = now + 5
		local ok, err = pcall(PLAYER_FIRES_step, now)
		if not ok then print("PLAYER_FIRES ERROR " .. tostring(err)) end
	end
	return PLAYER_FIRES_inner(this, msg)
end
