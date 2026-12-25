"""ESMP07 Surigao Strait (ijn/esmp/07_surigao): night torpedo planes of the land-based air fleets join the charge."""
HISTORY = """25 October 1944, 02:00-04:30. Already in the scene and unchanged: Nishimura (Fuso, Yamashiro, Mogami, 4 destroyers) and Shima's Second Striking Force.
Real result: Nishimura's force was wiped out but for Shigure (Mogami sank later), Shima turned back about 04:25 (https://en.wikipedia.org/wiki/Battle_of_Leyte_Gulf, https://en.wikipedia.org/wiki/Kiyohide_Shima).
Air: the First Air Fleet (Onishi) and the Second Air Fleet (Fukudome) stood on Luzon; on 24 October three waves of 50-60 planes each went at Task Group 38.3 and
sank Princeton (Wikipedia, Battle of Leyte Gulf). On the 25th the special attack units flew from Davao and Luzon against the ships off Leyte. Two weeks before, the land-based
torpedo planes under Fukudome had hit the cruisers Canberra (13 October, 18:35) and Houston off Formosa (https://www.historyofwar.org/articles/battles_formosa.html). That such
planes strike the battle line in the strait during the charge is our 'what if': plausible, not confirmed (the types G4M and B6N too). 4 flights of 18 planes = 72, less than half
of what flew on the 24th.
Not changed: every US ship, PT boat and skill. Not used: submarines (I-56 and others were ordered to the sea east of Leyte, not into the strait)."""
WHAT = 'land-based torpedo planes'
_L = 'scripts/missions/ijn/esmp/07_surigao.lua'
LUA = {_L: [
    ('	PrepareClass(25) 	-- Clemson', '''	PrepareClass(25) 	-- Clemson
	PrepareClass(163)	-- ijnwin: B6N Jill, land-based air fleet
	PrepareClass(167)	-- ijnwin: G4M Betty, land-based air fleet'''),
    ('	luaDelay(luaSpawnSecondForce, 180)', '''	luaDelay(luaSpawnSecondForce, 180)
	luaDelay(luaLandAirWave, 240)	-- ijnwin: land-based torpedo planes from Luzon and Cebu'''),
    ('				Mission.Yamashiro = 0', '				Mission.YamashiroState = 0	-- ijnwin: was Mission.Yamashiro = 0, the ship itself'),
    ('function luaSpawnElcos()', '''-- ijnwin: 2nd Air Fleet: four flights, G4M / B6N with torpedoes, one every 4 minutes, at the battle line; the player may give them other orders
function luaLandAirWave()
	if Mission.MissionEndCalled then
		return
	end
	Mission.LandAirWaves = (Mission.LandAirWaves or 0) + 1
	local wave = {}
	for i = 1, 6 do
		table.insert(wave, {
			["Type"] = (i <= 3) and 167 or 163,	-- G4M Betty, B6N Jill
			["Name"] = (i <= 3) and "G4M Betty" or "B6N Jill",
			["Crew"] = SKILL_SPVETERAN,
			["Race"] = JAPAN,
			["WingCount"] = 3,
			["Equipment"] = (i <= 3) and 2 or 1,	-- torpedo
		})
	end
	SpawnNew({
	["party"] = PARTY_JAPANESE,
	["groupMembers"] = wave,
	["area"] = {
		["refPos"] = {["x"] = -8000, ["y"] = 600, ["z"] = -6000},
		["angleRange"] = { DEG(-10),DEG(10)},
		["lookAt"] = GetPosition(Mission.Endpoint),
	},
	["callback"] = "luaLandAirSpawned",
	["excludeRadiusOverride"] = {
		["ownHorizontal"] = 150,
		["enemyHorizontal"] = 150,
		["ownVertical"] = 150,
		["enemyVertical"] = 150,
		["formationHorizontal"] = 100,
	},
	})
	if Mission.LandAirWaves < 4 then
		luaDelay(luaLandAirWave, 240)
	end
end

function luaLandAirSpawned(...)
	local targets = luaRemoveDeadsFromTable(Mission.USNFleet)
	for idx, unit in ipairs(arg) do
		local trg = targets[math.mod(idx - 1, table.getn(targets)) + 1]
		if trg then
			PilotSetTarget(unit, trg)
		end
	end
end

function luaSpawnElcos()'''),
]}
