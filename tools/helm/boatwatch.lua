
-- ==== BOATWATCH (tools/helm, test flights only, never shipped): writes down where the ships of an UNTOUCHED mission go; it leads nothing.
-- Appended behind scripts/global/smartweapons.lua (range.sh NAME boats MISSION=...): luaSmartTick runs in every mission ten times a second.
-- BW P id class type length width party name                      once per ship
-- BW R t id x z heading command target distance leader selected   a torpedo boat every second, any other moving ship every 2 s (boats.py reads both)
BW = { next = 0, seen = {}, lines = 0, half = false }
local BW_oldTick = luaSmartTick
local BW_ships = { TorpedoBoat = 1, Destroyer = 1, Cruiser = 1, BattleShip = 1, MotherShip = 1, Cargo = 1, LandingShip = 1, Submarine = 1 }
local function BW_ask(f, ...) if not f then return nil end local ok, r = pcall(f, unpack(arg)); if ok then return r end return nil end
local function BW_one(u, now, side)
	local c = u.Class; if not c or not BW_ships[c.Type or ""] or u.Dead then return end
	local id = u.ID or 0
	if not BW.seen[id] then
		BW.seen[id] = {}
		print(string.format("BW P %s %s %s %.0f %.0f %s %s", tostring(id), tostring(c.ID), c.Type, c.Length or 0, c.Width or 0, tostring(side), string.gsub(tostring(u.Name), " ", "_")))
	end
	local s = BW.seen[id]; local boat = c.Type == "TorpedoBoat"
	if not boat and BW.half then return end
	local p = BW_ask(GetPosition, u); local r = BW_ask(GetRotation, u); if not p or not r then return end
	local moved = not s.x or (p.x - s.x) ^ 2 + (p.z - s.z) ^ 2 > 1
	if not boat and not moved then return end
	s.x, s.z = p.x, p.z
	local t = BW_ask(UnitGetAttackTarget, u); if t and t.Dead then t = nil end
	local tp = t and BW_ask(GetPosition, t); local far = tp and math.sqrt((tp.x - p.x) ^ 2 + (tp.z - p.z) ^ 2) or -1
	local l = BW_ask(IsInFormation, u) and BW_ask(GetFormationLeader, u) or nil
	BW.lines = BW.lines + 1; if BW.lines > 400000 then return end
	print(string.format("BW R %.1f %s %.1f %.1f %.1f %s %s %.0f %s %d", now, tostring(id), p.x, p.z, r.y or 0, tostring(BW_ask(GetProperty, u, "unitcommand") or "-"),
		t and (t.Class and t.Class.Type or t.Type or "?") or "-", far, l and tostring(l.ID) or "-", GetSelectedUnit() == u and 1 or 0))
end
function BW_tick()
	local now = GameTime(); if now < BW.next and now > BW.next - 5 then return end
	BW.next = now + 1; BW.half = not BW.half
	for _, side in ipairs({ PARTY_ALLIED, PARTY_JAPANESE }) do
		local own = recon and recon[side] and recon[side].own
		if own then for _, list in pairs(own) do if type(list) == "table" then for _, u in pairs(list) do if type(u) == "table" then BW_one(u, now, side) end end end end end
	end
end
-- EARLY (range.sh EARLY=1, BSM03 only): the two harbour boats get at BW_EARLY seconds the very order the mission gives them when the player comes within 6000 m
-- (bsm_03 lines 561-568, about t 2390). PutTo's angle is 360 - bearing. BW_HEAD = headings they have then: a boat at its pier turns slowly by itself, 78 deg at t 60, 164 / 161 deg at t 2390
function BW_early(now)
	local M = Mission; if not BW_EARLY or BW.early or now < BW_EARLY or not M or M.weezer or not M.Henry or not M.ICantEvenGang or table.getn(M.ICantEvenGang) == 0 then return end
	BW.early = true
	local way = FindEntity("ptbase_exit"); local path = FillPathPoints(way)
	for i, unit in pairs(M.ICantEvenGang) do
		if BW_HEAD and BW_HEAD[i] then PutTo(unit, GetPosition(unit), 360 - BW_HEAD[i]) end
		luaSetScriptTarget(unit, M.Henry)
		unit.lastpoint = path[table.getn(path)]
		NavigatorMoveOnPath(unit, way)
		print(string.format("BW EARLY %s %s t %.1f heading %.1f", tostring(unit.ID), string.gsub(tostring(unit.Name), " ", "_"), now, GetRotation(unit).y or 0))
	end
	M.weezer = true
end
luaSmartTick = function(...)
	local early, why = pcall(BW_early, GameTime()); if not early and not BW.toldEarly then BW.toldEarly = true; print("BW ERROR early " .. tostring(why)) end
	local ok, e = pcall(BW_tick); if not ok and not BW.told then BW.told = true; print("BW ERROR " .. tostring(e)) end
	return BW_oldTick(unpack(arg))
end
