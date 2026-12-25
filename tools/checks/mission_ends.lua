-- mission_ends.lua - one step of a mission script in the game's Lua VM (tools/checks/mission_ends.py starts it, one script a run).
-- Real: scripts/global/commandhelpers.lua, shipnames.lua and the mission's own functions. Mocked: the engine's natives (they do nothing and note the call).
-- The engine's rule that matters here: a nil where a native wants a unit is a Lua error, a dead unit is not.
-- T = { helpers, names, script, natives = {...}, case = "..." } is written by the .py
local UNIT = { NavigatorAttackMove = 2, NavigatorMoveToRange = 2, PilotSetTarget = 2, PilotLand = 2, PilotRetreat = 1, PilotMoveTo = 2, PilotMoveToRange = 2, Kill = 1, SetInvincible = 1, DeleteScript = 1,
	GetFormationLeader = 1, SetForcedReconLevel = 1, GetProperty = 1, IsInFormation = 1, JoinFormation = 2, LeaveFormation = 1, Effect = 2, PutTo = 2, UnitSetFireStance = 1, GetHpPercentage = 1, DisbandFormation = 1, SetGuiName = 1 }
local calls, later, ends, nid = {}, {}, {}, 0
local function note(n, ...) table.insert(calls, { n, ... }) end
local natives = {}
for _, n in ipairs(T.natives) do natives[n] = true end
for n, k in pairs(UNIT) do
	local need, name = k, n
	rawset(_G, n, function(...)
		for i = 1, need do if select(i, ...) == nil then error(name .. ": argument " .. i .. " is nil", 2) end end
		note(name, ...)
	end)
end
setmetatable(_G, { __index = function(_, n)
	if natives[n] then return function(...) note(n, ...) end end
	if type(n) == "string" and string.find(n, "^[A-Z][A-Z0-9_]+$") then return 0 end      -- a constant of the exe
end })
PARTY_ALLIED, PARTY_JAPANESE, PARTY_NEUTRAL = 0, 1, 2
function DoFile() end
function random(a, b, c) if c ~= nil then return end if a == nil then return 16383 end if b == nil then return 0 end return a end
function U(name, class, party)
	nid = nid + 1; local u = { ID = tostring(nid), Name = name, Dead = false, Party = party, Class = { Type = class or "Destroyer", ID = 1, HP = 100, Length = 100, Height = 10 }, x = nid * 10, z = 0 }
	thisTable[u.ID] = u; return u
end
thisTable = {}
assert(loadfile(T.names))(); assert(loadfile(T.helpers))()
function GetPosition(u) if u == nil then error("GetPosition: argument 1 is nil", 2) end if u.gone then return nil end return { x = u.x, y = 0, z = u.z } end
function GetHpPercentage(u) return u.hp or 1 end
function GetFormationLeader(u) if u == nil then error("GetFormationLeader: argument 1 is nil", 2) end return u end
function GetProperty(u, p) if p == "ammoType" or p == "ammotype" then return u.ammo or 1 end return u.cmd or "none" end
function GetSelectedUnit() return selected end
function FindEntity(n) found[n] = found[n] or U(n); return found[n] end
function IsInFormation() return formed or false end
found = {}
assert(loadfile(T.script))()
-- after the scripts: the parts of the helpers this test looks at from outside
OBJ, near_planes = {}, nil
function luaDelay(f, t) if f then table.insert(later, f) end end
function luaObj_Add(l, n) OBJ[l .. n] = OBJ[l .. n] or "active" end
function luaObj_Completed(l, n) OBJ[l .. n] = "won" end
function luaObj_Failed(l, n) if OBJ[l .. n] == "active" then OBJ[l .. n] = "lost" end end
function luaObj_IsActive(l, n) return OBJ[l .. n] ~= nil end
function luaObj_GetSuccess(l, n) if OBJ[l .. n] == "won" then return true elseif OBJ[l .. n] == "lost" then return false end end
function luaObj_AddUnit() end
function luaObj_RemoveUnit() end
function luaGetShipsAroundCoordinate() return near_ships end
function luaGetShipsAround() return near_ships end
function luaGetPlanesAroundCoordinate() return near_planes end
function luaGetPlanesAround() return near_planes end
function luaGetDistance(a, b) if a == nil or b == nil then error("luaGetDistance of nil", 2) end return far or 100 end
function luaCheckMusic() end
function luaCheckMusicSetMinLevel() end
function luaStartDialog(n) note("dialog", n) end
function luaIngameMovie(_, f) note("movie", f) end
function luaMissionFailedNew(u, text) Mission.MissionStatus = false; table.insert(ends, { "lost", u, text }) end
function luaMissionCompletedNew(u, text) Mission.MissionStatus = true; table.insert(ends, { "won", u, text }) end
-- the words of the cases
function ticks(n) for _ = 1, n do local q = later; later = {}; for _, f in ipairs(q) do f() end end end
function ended() if table.getn(ends) == 1 then return ends[1][1] end return table.getn(ends) == 0 and "not ended" or "ended " .. table.getn(ends) .. " times" end
function endunit() return ends[1] and ends[1][2] end
function done(n, i, v) local c = 0; for _, a in ipairs(calls) do if a[1] == n and (i == nil or a[i + 1] == v) then c = c + 1 end end return c end
function waiting() return table.getn(later) end
function want(what, got, w) if got ~= w then error(what .. ": " .. tostring(got) .. ", wanted " .. tostring(w), 0) end end
Mission = {}
local f, e = loadstring(T.case); if not f then print("CASE " .. e); os.exit(2) end
local ok, err = pcall(f)
if not ok then print(tostring(err)) end
os.exit(ok and 0 or 1)
