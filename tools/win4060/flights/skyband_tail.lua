-- ==== SKYBAND flight (test package only): the owner's picture of 23.12 (J7W1 Shinden at ~1,300 m, an F4U Corsair 0.2 km away, B-17s far
-- away, IJN20 Fiji, overcast sky_080): a band straight across the sky. Appended to IJN20. At mission clock 15 s a J7W1 group is spawned
-- SKB.alt m over the player's first unit and becomes the selected unit; F4U Corsairs (enemy) come in at SKB.fAlt m (below 1,000 m: the wing
-- vapour gate), B-17s ~15 km away. At SKB.hiAt s a second J7W1 + F4U pair is spawned at 8,000 m (contrail gate 7,500 m) and selected.
-- Pictures come from the renderer (ShotClock); this tail prints "SKB ..." lines (engine.log). The dive from 8 km sweeps the view over the horizon:
-- where the fog skirt (bsp_r4host.cpp fogSkirtPatch) showed its underwater colour past the sea (skirt_check.py).
-- Judge: tools/win4060/flights/SKYBAND.sh ====
PrepareClass(189)   -- J7W1 Shinden
PrepareClass(102)   -- F4U Corsair
PrepareClass(116)   -- B-17
SKB = { step = 0, alt = 1300, fAlt = 900, hiAt = 150, last = 0, units = {} }
function luaSKBSpawned(unit)
	print("SKB spawned " .. tostring(unit and unit.Name) .. " class " .. tostring(unit and unit.Class and unit.Class.ID))
	table.insert(SKB.units, unit)
	if unit and unit.Name and string.find(unit.Name, "SKB Shinden") then
		SKB.pick = unit
		pcall(SetInvincible, unit, 0.6)
		local ok, e = pcall(SetSelectedUnit, unit)
		print("SKB selected " .. tostring(ok) .. " " .. tostring(e))
	end
end
local function spawn(party, race, typ, name, count, x, y, z)
	local ok, e = pcall(SpawnNew, {
		["party"] = party,
		["groupMembers"] = { { ["Type"] = typ, ["Name"] = name, ["Crew"] = 2, ["Race"] = race, ["WingCount"] = count, ["Equipment"] = 0 } },
		["area"] = { ["refPos"] = { ["x"] = x, ["y"] = y, ["z"] = z }, ["angleRange"] = { 0, DEG(10) } },
		["callback"] = "luaSKBSpawned",
	})
	print("SKB spawn " .. name .. string.format(" at %.0f %.0f %.0f", x, y, z) .. ": " .. tostring(ok) .. " " .. tostring(e))
end
function SKBTick()
	local t = GameTime()
	if t < 15 then return end
	if SKB.step == 0 then
		SKB.step = 1
		local okU, u = pcall(GetSelectedUnit)
		local p = okU and u and GetPosition(u) or { x = 0, y = 0, z = 0 }
		SKB.x, SKB.z = p.x, p.z
		spawn(PARTY_JAPANESE, JAPAN, 189, "SKB Shinden", 3, p.x, SKB.alt, p.z)
		spawn(PARTY_ALLIED, USA, 102, "SKB Corsair", 4, p.x + 900, SKB.fAlt, p.z + 600)
		spawn(PARTY_ALLIED, USA, 116, "SKB Fortress", 3, p.x + 15000, 3500, p.z + 6000)
		return
	end
	if SKB.step == 1 and t >= SKB.hiAt then
		SKB.step = 2
		spawn(PARTY_JAPANESE, JAPAN, 189, "SKB Shinden high", 3, SKB.x - 2000, 8000, SKB.z)
		spawn(PARTY_ALLIED, USA, 102, "SKB Corsair high", 4, SKB.x - 1200, 8000, SKB.z + 700)
		return
	end
	if t - SKB.last >= 5 then
		SKB.last = t
		local okS, s = pcall(GetSelectedUnit)
		if SKB.pick and not SKB.pick.Dead and not (s and s.Name == SKB.pick.Name) then   -- the mission's own script takes the selection back: the camera must stay on the J7W1
			pcall(SetSelectedUnit, SKB.pick)
			okS, s = pcall(GetSelectedUnit)
		end
		local p = okS and s and GetPosition(s)
		print(string.format("SKB t %.0f selected %s at %s", t, tostring(okS and s and s.Name),
			p and string.format("%.0f %.0f %.0f", p.x, p.y, p.z) or "-"))
	end
end
SKB_old_think = lua_Think
function lua_Think(this, msg)
	local ok, e = pcall(SKBTick)
	if not ok then print("SKB ERROR " .. tostring(e)) end
	return SKB_old_think(this, msg)
end
