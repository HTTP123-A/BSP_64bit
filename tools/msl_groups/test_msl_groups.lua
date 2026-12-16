-- test_msl_groups.lua - offline test of msl_groups.lua on Lua 5.1 (no game). Run: lua51 test_msl_groups.lua <dir of msl_groups.lua>
local dir = arg and arg[1] or "."
local fails, checks = 0, 0
local function eq(got, want, what)
	checks = checks + 1
	if got ~= want then
		fails = fails + 1
		print("FAIL " .. what .. ": got " .. tostring(got) .. ", want " .. tostring(want))
	end
end

-- the game's tables, cut down to the rows used (values copied from smartweapons.lua 16/12)
SmartMissile = {
	[970] = { name = "Harpoon", range = 9000 },
	[972] = { name = "Tomahawk", range = 14000, land = true },
	[980] = { name = "P-1000", range = 12000 },
	[983] = { name = "P-700", range = 12000 },
}
SmartSamProfiles = { [973] = { name = "SM" }, [997] = { name = "V55R" } }
SmartAuto = { slots = {
	[969] = { { 6, 972 }, { 4, 970 } },                                 -- Burke
	[984] = { { 14, 972 }, { 15, 972 }, { 18, 970 }, { 19, 970 } },     -- Iowa 1984
	[977] = { { 4, 980 }, { 6, 980 } },                                 -- Slava
	[1012] = { { 4, 970 } },                                            -- Kongo
} }
SmartStandardAuto = { slots = { [969] = 5, [977] = 5 }, launchClass = { [977] = 997 } }

-- fake engine
local selected
local dead = {}            -- ["969/6"] = true: launcher gone
local fired, hud, mode = {}, nil, 0
MslGroups = { env = {
	selected = function() return selected end,
	ready = function(ship, slot, cls) return not dead[ship.Class.ID .. "/" .. slot] end,
	fire = function(ship, slot, cls, group) table.insert(fired, slot .. ":" .. cls); return true end,
	hud = function(text) hud = text end,
	enter = function(ship, group) mode = group end,
	leave = function() mode = 0 end,
} }
dofile(dir .. "/msl_groups.lua")

local burke = { Class = { ID = 969 }, Party = 1, Name = "DDG-51" }
local iowa = { Class = { ID = 984 }, Party = 1, Name = "BB-61" }
local slava = { Class = { ID = 977 }, Party = 2, Name = "Moskva" }
local kongo = { Class = { ID = 1012 }, Party = 1, Name = "Kongo" }

-- type lists
local t = MslGroupsTypes(969)
eq(table.getn(t[5]), 2, "burke asm count"); eq(t[5][1].key, 972, "burke asm 1 = Tomahawk (SmartAuto order)")
eq(t[5][2].key, 970, "burke asm 2 = Harpoon"); eq(table.getn(t[6]), 1, "burke sam count"); eq(t[6][1].key, 973, "burke sam = SM")
t = MslGroupsTypes(984)
eq(table.getn(t[5]), 2, "iowa merges slots per type"); eq(table.getn(t[5][1].slots), 2, "iowa tomahawk 2 launchers")
eq(table.getn(t[6]), 0, "iowa no sam")
eq(MslGroupsTypes(977)[6][1].key, 997, "slava sam = launchClass 997")

-- Burke: 5 enters, 5 again cycles, G cycles, 6 switches group, 1..4 leave
selected = burke
eq(MslGroupsKey(5), "ANTI-SHIP  TOMAHAWK  1/2", "5 enters group 5 with first type"); eq(mode, 5, "stock group parked")
eq(MslGroupsKey(5), "ANTI-SHIP  HARPOON  2/2", "5 again = next type")
eq(MslGroupsCycle(), "ANTI-SHIP  TOMAHAWK  1/2", "G = next type, wraps")
eq(MslGroupsFire(), true, "click fires"); eq(fired[1], "6:972", "fired Tomahawk from slot 6")
eq(MslGroupsKey(6), "SAM  SM  1/1", "6 = SAM group"); eq(MslGroupsKey(6), "SAM  SM  1/1", "6 again, one type stays")
eq(MslGroupsKey(5), "ANTI-SHIP  TOMAHAWK  1/2", "back to 5 keeps the last pick")
MslGroupsLeave(); eq(mode, 0, "1..4 leave"); eq(hud, nil, "hud line cleared")
eq(MslGroupsFire(), false, "click outside missile groups = stock path, nothing here")

-- dead launcher skipped while cycling; all dead = EMPTY
dead["969/6"] = true
eq(MslGroupsKey(5), "ANTI-SHIP  HARPOON  2/2", "entering skips a pick whose launchers are gone")
eq(MslGroupsKey(5), "ANTI-SHIP  HARPOON  2/2", "only ready type: stays")
dead["969/4"] = true
eq(MslGroupsHudText(burke), "ANTI-SHIP  HARPOON  2/2  EMPTY", "all gone: EMPTY")
eq(MslGroupsFire(), false, "nothing ready: no shot")
dead = {}

-- per-ship state; G outside a group enters 5; ships with one group
MslGroupsLeave()
selected = iowa
eq(MslGroupsCycle(), "ANTI-SHIP  TOMAHAWK  1/2", "G outside group enters 5")
eq(MslGroupsKey(6), nil, "Iowa has no SAM: key 6 does nothing")
fired = {}; dead["984/14"] = true
eq(MslGroupsFire(), true, "second launcher of the same type fires"); eq(fired[1], "15:972", "slot 15")
dead = {}
selected = burke
eq(MslGroupsHudText(burke), nil, "Burke left its group, no line")
selected = kongo
eq(MslGroupsKey(5), "ANTI-SHIP  HARPOON  1/1", "Kongo single type")
selected = slava
eq(MslGroupsCycle(), "ANTI-SHIP  P-1000  1/1", "Slava two launchers one type")
eq(MslGroupsKey(6), "SAM  V55R  1/1", "Slava SAM")
selected = nil
eq(MslGroupsKey(5), nil, "no selected unit")

print(string.format("msl_groups: %d checks, %d failed", checks, fails))
if fails > 0 then os.exit(1) end
