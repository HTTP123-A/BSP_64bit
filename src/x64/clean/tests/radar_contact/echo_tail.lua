-- echo_tail.lua - test flight (IJN37 only), added behind scripts/global/smartweapons.lua in the run's own save folder: the cruiser CA4 (Cleveland class, 24 Oct 1944, radar
-- 8.7 km) is put 6.5 km beside the Japanese column, free to attack, at night, where no eye reaches. echo_judge.py reads the lines ECHO.
function Echo_think(this, msg)
	if msg ~= nil then return end
	local u = FindEntity("CA4")
	if not u or u.Dead then if not Echo_over then Echo_over = true; print(string.format("ECHO lost t %.0f", GameTime())) end SetWait(this, 1000); return end
	if not Echo_done then Echo_done = true
		local p = GetPosition(u); p.x, p.z = -7700, -22000; PutTo(u, p); SetSkillLevel(u, 2); UnitFreeAttack(u); print("ECHO put CA4")
	else
		local p, r = GetPosition(u), GetProperty(u, "reconlevel"); print(string.format("ECHO t %.0f at %.0f %.0f speed %.1f known %s", GameTime(), p.x, p.z, GetEntitySpeed(u) or 0, tostring(r and r[PARTY_JAPANESE])))
	end
	SetWait(this, 5)
end
function Echo_init(this) SetThink(this, "Echo_think"); SetWait(this, 20) end
Echo_inner = luaSmartStart
luaSmartStart = function(...) if not Echo_s then Echo_s = CreateScript("Echo_init") end if Echo_inner then return Echo_inner(...) end end
