-- ==== STRIKE flight (test package only): USNFJ (us_fiji.lua). Phase 2 starts at 25 s instead of when the LST reaches USS Maine (about 35 km), then
-- every 5 s one line per bomber squadron of the three Japanese airfields: what it is sent at, how far, its track against the bearing to the target
-- and to the nearest carrier. Judge: tools/tactics/fiji_strike_judge.py.
FJ = { last = 0, jumped = false, at = {}, said = false }
local function fjBearing(a, b) return math.deg(math.atan2(b.x - a.x, b.z - a.z)) end
local function fjOff(a, b) local d = math.abs(a - b); while d > 360 do d = d - 360 end; if d > 180 then d = 360 - d end; return d end
function FJTick()
	local t = GameTime()
	if not FJ.jumped then
		if Mission.MissionPhase == 1 and t > 25 then FJ.jumped = true; print(string.format("FJ t %.0f phase 2 now", t)); luaPh1FadeOut() end
		return
	end
	if Mission.MissionPhase ~= 2 or t - FJ.last < 5 then return end
	FJ.last = t
	for _, base in pairs(Mission.JapAirfields) do
		if base and not base.Dead then
			for _, slot in pairs(GetProperty(base, "slots")) do
				local s = slot.squadron and thisTable[tostring(slot.squadron)]
				if s and not s.Dead and s.Class.Type ~= "Fighter" then
					local p, to = GetPosition(s), UnitGetAttackTarget(s)
					local q = FJ.at[s.ID]; FJ.at[s.ID] = { x = p.x, z = p.z }
					local moved = q and math.sqrt((p.x - q.x) ^ 2 + (p.z - q.z) ^ 2) or 0
					local cv, near = nil, 1e9
					for _, c in pairs(luaRemoveDeadsFromTable(Mission.USCV)) do local d = luaGetDistance(base, c); if d < near then cv, near = c, d end end
					local track = moved > 100 and fjBearing(q, p)
					print(string.format("FJ t %.0f sq %s class %s base %s target %s type %s dist %.0f y %.0f moved %.0f offtarget %.0f offcarrier %.0f", t, tostring(s.ID), tostring(s.Class.ID),
						string.gsub(base.Name, " ", "_"), to and string.gsub(to.Name, " ", "_") or "none", to and to.Class.Type or "none", to and luaGetDistance(s, to) or -1, p.y, moved,
						track and to and fjOff(track, fjBearing(p, GetPosition(to))) or -1, track and cv and fjOff(track, fjBearing(p, GetPosition(cv))) or -1))
				end
			end
		end
	end
end
FJ_old_think = lua_Think
function lua_Think(this, msg)
	local ok, e = pcall(FJTick); if not ok and not FJ.said then FJ.said = true; print("FJ ERROR " .. tostring(e)) end
	return FJ_old_think(this, msg)
end
