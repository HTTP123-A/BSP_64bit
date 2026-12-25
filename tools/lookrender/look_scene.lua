-- ==== LOOK scene (test package only; look_dlss 24/12): appended to PW02 (day) or WW2SAVO (night) with LKS = { think, ship, hour } set in front by look_lib.py (LOOK_SCENE=day|night).
-- One fixed view for before / after pictures: no fight (only the mission's set-up runs), the player's ships sail along the coast, one of them burns
-- (GiantSmoke + BigFire, the effects the game's own missions attach to hit ships), and a script camera holds each pose for 40 s of game time:
-- 60 s low broadside from one side, 100 s the other side (one of the two has the coast behind the ship), 140 s high quarter, 180 s far astern.
-- fly_look.sh takes a shot every 20 s, so each pose has one in its middle: clocks 80, 120, 160, 200 s. Judge lines: "LOOKSCENE start", "LOOKSCENE camera true".
if LKS.hour then local set = SetDayTime; SetDayTime = function() return set(LKS.hour) end end
function LKSTick()
	local t = GameTime(); local u = FindEntity(LKS.ship); local b = FindEntity(LKS.burning)
	if not LKS.on then
		LKS.on = true
		for _, n in ipairs(LKS.own) do local s = FindEntity(n); if s then pcall(SetInvincible, s, true); pcall(UnitHoldFire, s) end end
		for _, n in ipairs(LKS.foe) do local s = FindEntity(n); if s then pcall(UnitHoldFire, s); pcall(NavigatorStop, s) end end
		pcall(RepairEnable, b, false)
		local a = pcall(Effect, "GiantSmoke", { ["x"] = 0, ["y"] = 8, ["z"] = -10 }, b)
		local c = pcall(Effect, "BigFire", { ["x"] = 0, ["y"] = 8, ["z"] = -10 }, b)
		print("LOOKSCENE start hour " .. tostring(LKS.hour) .. " smoke " .. tostring(a) .. " fire " .. tostring(c))
	end
	if t >= 58 and not LKS.cam then
		LKS.cam = true
		local P = {}
		local function add(target, d, th, rho)
			for _, m in ipairs({ 2, 38 }) do P[#P + 1] = { ["postype"] = "cameraandtarget", ["target"] = target, ["distance"] = d, ["theta"] = th, ["rho"] = rho, ["moveTime"] = m } end
		end
		add(b, 260, 5, 90); add(b, 260, 5, 270); add(b, 420, 14, 215); add(u, 900, 6, 180)
		local ok, e = pcall(luaIngameMovie, P, nil, false)
		pcall(BlackBars, false)      -- the movie's bars go with the game's old-film picture (sepia, scratches): the colours could not be judged (24.12)
		print("LOOKSCENE camera " .. tostring(ok) .. " " .. tostring(e))
	end
end
LKS.inner = _G[LKS.think]
_G[LKS.think] = function(this, msg)
	if not this.Started then return LKS.inner(this, msg) end      -- the first call sets the mission up (orders, selected ship, fade in); the fight after it is left out
	local ok, e = pcall(LKSTick); if not ok and not LKS.said then LKS.said = true; print("LOOKSCENE ERROR " .. tostring(e)) end
end
