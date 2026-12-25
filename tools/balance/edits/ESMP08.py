"""ESMP08 Cape Engano (ijn/esmp/08_engano): land-based air fleets from Luzon help Ozawa's decoy force."""
HISTORY = """25 October 1944. Ozawa (Zuikaku, Zuiho, Chitose, Chiyoda, Ise, Hyuga, 3 light cruisers, destroyers) against Task Force 38. All from Wikipedia, Battle of Leyte Gulf
(https://en.wikipedia.org/wiki/Battle_of_Leyte_Gulf) unless marked:
Halsey: at 11:15 he turned Task Force 34 south for Samar when Lee's battleships were almost in gun range of Ozawa; four cruisers and nine destroyers under DuBose were
detached and went on after Ozawa (they sank Chiyoda and Hatsuzuki). The scene has just that: 3 battleships, 4 cruisers, 8 destroyers. In the old script the battleships came on
until every Japanese ship was sunk. Now they leave 25 minutes into the mission; the cruisers and destroyers stay the task. Ozawa then sent Ise and Hyuga south to look for DuBose.
Air: Task Force 38 flew 527 sorties against Ozawa that day; the old script sent waves without end, now they end after 527 planes,
in five strikes with pauses between them ("TF 38 launches 527 sorties in five strikes against the Northern Force", http://www.combinedfleet.com/Ise.htm: 0820, 1005, .. 1726), and a squadron
that has dropped its load flies back. The first strike had 180 planes (Wikipedia), at 1005 ten dive bombers went for Ise, the third strike was "a big one" (combinedfleet.com/Zuikak.htm),
at 1726 about 85 dive bombers attacked Ise: so 180, 36, 180, 36 and 108 planes here (in groups of 36; the sizes of strikes 2 to 5 and the pauses of 7 minutes are our estimate).
"The U.S. aircraft flew about 530 sorties, of which some 200 were fighter sorties" (https://warhistory.org/2020/10/17/battle-off-cape-engano-i/): so 5 of the 12 squadrons of a group are
fighters; in the old script all 12 had bombs, torpedoes or rockets. Of the 5, 3 are Hellcats without bombs that fight the Japanese planes, 2 are the Corsairs with rockets of the old script (this
split is ours). One destroyer, Akizuki, was lost to aircraft that day (combinedfleet.com/akizuk_t.htm, Hatsuzuki to DuBose's ships); in the old flights five or six were.
Land-based: the First and Second Air Fleets stood on Luzon; on 24 October three waves of 50-60 planes each went at Task Group 38.3 (Princeton sunk by one D4Y), on the 25th the
first special attack units flew from Luzon and Davao. That they also strike Halsey's northern group off Cape Engano on the 25th is our 'what if': plausible, not confirmed.
Three waves of 54 planes, as on the 24th. Not changed: every US ship, gun and skill."""
WHAT = 'land-based bombers and Special Attack planes from Luzon; US strikes with fighters and pauses; the US battleships turn south after 25 minutes'
_L = 'scripts/missions/ijn/esmp/08_engano.lua'
LUA = {_L: [
    ('	PrepareClass(159) 	-- Judy', '''	PrepareClass(159) 	-- Judy
	PrepareClass(45)	-- ijnwin: Zero of the Special Attack units, land-based
	PrepareClass(167)	-- ijnwin: G4M Betty, land-based air fleet'''),
    ('	luaDelay(luaSpawnBombers,2*60)', '''	luaDelay(luaSpawnBombers,2*60)
	luaDelay(luaLandAirWave,3*60)	-- ijnwin: 1st and 2nd Air Fleet, from the fields on Luzon
	luaDelay(luaHalseyTurnsSouth,25*60)	-- ijnwin: 18 minutes after the call of the Seventh Fleet'''),
    ('''	for i = 1, 4*Mission.WingCount do
		table.insert(wavetbl, luaPickRnd(planetbl))
	end''', '''	local fighters = math.floor(4*Mission.WingCount * 200/530 + 0.5)	-- ijnwin: about 200 of the 530 sorties were fighters: 3 of 5 Hellcats without bombs, the others Corsairs with rockets; before, every squadron had a load
	local hellcats = math.ceil(fighters * 0.6)
	for i = 1, 4*Mission.WingCount do
		table.insert(wavetbl, i <= hellcats and {
			["Type"] = 26,
			["Name"] = "F6F Hellcat",
			["Crew"] = Mission.SkillLevel,
			["Race"] = USA,
			["WingCount"] = 3,
		} or planetbl[i <= fighters and 4 or luaRnd(1, 3)])
	end'''),
    ('''		table.insert(Mission.Bombers, unit)
''', '''		table.insert(Mission.Bombers, unit)
		unit.strikeGroup = Mission.USWaves or 0	-- ijnwin: who flies together: the Hellcats stay as long as a squadron of their group has its load
'''),
    ('	luaDelay(luaSpawnBombers,Mission.BomberDelay)', '''	Mission.USWaves = (Mission.USWaves or 0) + 1
	local planes, group = Mission.USWaves * 12 * Mission.WingCount, 12 * Mission.WingCount
	if planes < 527 then	-- ijnwin: Task Force 38 flew 527 sorties in five strikes against Ozawa that day, not endless waves
		local pause = false	-- does the next group belong to the next strike? The first strike had 180 planes, the second was small, the third big, the fourth small, the last about 100
		for i, strike in ipairs({ 180, 216, 396, 432 }) do
			pause = pause or planes >= strike and planes - group < strike
		end
		luaDelay(luaSpawnBombers, pause and 7*60 or Mission.BomberDelay / 2)
	end'''),
    ('function luaTaffySOS()', '''-- ijnwin: 25 October, 10:55-11:15: Halsey turned the fast battleships of Task Force 34 south to help the Seventh Fleet, just before they had Ozawa in
-- gun range; DuBose's four cruisers with destroyers went on after the carriers. The battleships leave the group that has to be sunk.
function luaHalseyTurnsSouth()
	if Mission.MissionEndCalled then
		return
	end
	local rest = {}
	for idx, unit in pairs(luaRemoveDeadsFromTable(Mission.USNFleet)) do
		if unit.Class.Type == "BattleShip" then
			if IsInFormation(unit) then
				LeaveFormation(unit)
			end
			NavigatorMoveToPos(unit, {["x"] = -9000, ["y"] = 0, ["z"] = -30000})
		else
			table.insert(rest, unit)
		end
	end
	Mission.USNFleet = rest
	DisplayUnitHP(Mission.USNFleet,"Lure out and destroy the US force")	-- the same line on the screen, now without the battleships
	luaDelay(luaDuBoseForms, 5)
	if luaObj_IsActive("secondary",1) and luaObj_GetSuccess("secondary",1) == nil and table.getn(luaRemoveDeadsFromTable(Mission.USNBattleships)) > 0 then
		luaObj_Failed("secondary",1,true)
	end
end

-- the ships that lost their leader form up again on the first cruiser
function luaDuBoseForms()
	local ships = luaRemoveDeadsFromTable(Mission.USNFleet)
	for idx, unit in ipairs(ships) do
		if idx > 1 and not IsInFormation(unit) then
			JoinFormation(unit, ships[1])
		end
	end
end

function luaTaffySOS()'''),
    ('''		local leader = aliveships[1] and GetFormationLeader(aliveships[1])
		if leader ~= nil then
			local target = luaGetClosestShip(leader)
			NavigatorAttackMove(leader, target, {})
		end''', '''		for idx, unit in pairs(aliveships) do	-- ijnwin: every ship that leads a group or sails alone gets the order; before, only the group of the first ship went on
			if not IsInFormation(unit) or GetFormationLeader(unit) == unit then
				local target = luaGetClosestShip(unit)
				if target then
					NavigatorAttackMove(unit, target, {})
				end
			end
		end'''),
    ('''				if GetProperty(unit, "ammotype") ~= 0 then''', '''				local charge = unit.ClassID == 26 and loaded[unit.strikeGroup]	-- ijnwin: escort: at the Japanese planes within 8 km, else with the bombers
				if charge then
					if UnitGetAttackTarget(unit) == nil then
						local foe, near = nil, 8000
						for idx2, plane in pairs(zeros) do
							if not plane.Dead and luaGetDistance(unit, plane) < near then
								foe, near = plane, luaGetDistance(unit, plane)
							end
						end
						if foe then
							PilotSetTarget(unit, foe)
						else
							PilotMoveToRange(unit, charge)
						end
					end
				elseif GetProperty(unit, "ammotype") == 0 and not unit.wentHome then	-- ijnwin: back to the carriers after the drop; before, 45 squadrons stayed over the fleet for half an hour
					unit.wentHome = true
					PilotRetreat(unit)
				end
				if GetProperty(unit, "ammotype") ~= 0 then'''),
    ('''		for idx, unit in pairs(luaRemoveDeadsFromTable(Mission.Bombers)) do
''', '''		local loaded, zeros = {}, luaGetOwnUnits("plane", PARTY_JAPANESE)	-- ijnwin: per group one squadron that still has its load
		for idx, unit in pairs(luaRemoveDeadsFromTable(Mission.Bombers)) do
			if GetProperty(unit, "ammotype") ~= 0 then
				loaded[unit.strikeGroup] = unit
			end
		end
		for idx, unit in pairs(luaRemoveDeadsFromTable(Mission.Bombers)) do
'''),
    ('function luaBombersSpawned(...)', '''-- ijnwin: land-based planes from Luzon (west), three waves of 54, as on the day before; the player may give them other orders
function luaLandAirWave()
	if Mission.MissionEndCalled then
		return
	end
	Mission.LandAirWaves = (Mission.LandAirWaves or 0) + 1
	local wave = {}
	for i, class in ipairs({ 167, 167, 167, 167, 167, 167, 159, 45, 159, 45, 159, 45, 159, 45, 159, 45, 159, 45 }) do
		table.insert(wave, {
			["Type"] = class,
			["Name"] = VehicleClass[class].Name or "",
			["Crew"] = SKILL_SPVETERAN,
			["Race"] = JAPAN,
			["WingCount"] = 3,
			["Equipment"] = (class == 167) and 2 or 1,	-- G4M: torpedo, D4Y: bomb
		})
	end
	SpawnNew({
	["party"] = PARTY_JAPANESE,
	["groupMembers"] = wave,
	["area"] = {
		["refPos"] = {["x"] = -20000, ["y"] = 1000, ["z"] = -8000},
		["angleRange"] = { DEG(-10),DEG(10)},
		["lookAt"] = GetPosition(luaRemoveDeadsFromTable(Mission.USNFleet)[1]),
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
	if Mission.LandAirWaves < 3 then
		luaDelay(luaLandAirWave, 12*60)
	end
end

function luaLandAirSpawned(...)
	local big, others = {}, {}
	for idx, unit in pairs(luaRemoveDeadsFromTable(Mission.USNFleet)) do
		table.insert(unit.Class.Type == "BattleShip" and big or others, unit)
	end
	for idx, unit in ipairs(arg) do
		local targets = (table.getn(others) == 0 or idx <= 6 and table.getn(big) > 0) and big or others	-- the G4M at the battleships, the rest at the cruisers
		local pair = math.ceil((idx <= 6 and idx or idx - 6) / 2)	-- two squadrons on one ship
		if table.getn(targets) > 0 then
			PilotSetTarget(unit, targets[math.mod(pair - 1, table.getn(targets)) + 1])
		end
	end
end

function luaBombersSpawned(...)'''),
]}
