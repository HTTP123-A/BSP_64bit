"""JM06 Hunt for the Hornet: Submarine Squadron 5 in its real number, and boats that go on attacking (layer ijnwin)."""
WHAT = 'four more boats of the real patrol line (I-159, I-162, I-165, I-166) wait on the convoy route; the boats under AI command take a new target when theirs is gone, and those four go for the carrier when she comes'
HISTORY = '''The attack on this convoy and on Hornet is invented; no Japanese submarine fired at Hornet at Midway. Real: Submarine Squadron 5 had SEVEN boats in patrol line B
(I-156, I-157, I-158, I-159, I-162, I-165, I-166), 28-20 N 162-20 W to 26-00 N 165-00 W, line A of Squadron 3 had I-169, I-171, I-174, I-175; due 1 June 1942
(Bates, The Battle of Midway, 1948, archive.org; Japanese Monograph 93, ibiblio.org/hyperwar). They came late and the US carriers had already passed. I-156 saw the oiler Guadalupe
with two destroyers on 5 June and got no firing position (combinedfleet.com, I-156). I-168 sank Yorktown and Hammann with four torpedoes on 6 June (combinedfleet.com, I-168).
The mission had three boats of the seven; now all seven are there. That they lie where the convoy passes is plausible, not confirmed: it is the 'what if' of the mission. The scene uses the hull of
the B type for the older KD boats: I-159, I-162, I-165 and I-166 carried fewer torpedoes than that hull. Yamato was hundreds of miles astern (combinedfleet.com, Yamato); her arrival is the
mission's own invention and is unchanged. Not changed: every US ship, their number, skill and course.'''
S = 'scripts/missions/cotp-ijn/prcpijn/jm06.lua'
C = 'universe/scenes/missions/cotp-ijn/prcpijn/ijn_06_prelude_to_midway.scn'
LINE = 'the second line of the scene, hidden until now: boats of SubRon 5 in their patrol line across the route'
SCENE = {C: [op for n, x, z in (('04', 1700, -2300), ('05', 4300, -1200), ('07', 3000, 900), ('08', 5600, 1500)) for op in (
    ('move', 'Submarine TypeB w Jake ' + n, x, z, LINE), ('set', 'Submarine TypeB w Jake ' + n, 'Hidden', 'B false', LINE))]}
LUA = {S: [
 ('''		table.insert(Mission.IJNSubsGrp1, FindEntity("PlayerSub 03"))
''', '''		table.insert(Mission.IJNSubsGrp1, FindEntity("PlayerSub 03"))
		for idx,num in ipairs({"04", "05", "07", "08"}) do	-- ijnwin: the line had seven boats of Submarine Squadron 5, not three
			local boat = FindEntity("Submarine TypeB w Jake "..num)
			boat.InLine = true
			table.insert(Mission.IJNSubsGrp1, boat)
		end
'''),
 ('''		table.insert(Mission.JAPSubs, FindEntity("PlayerSub 03"))
''', '''		table.insert(Mission.JAPSubs, FindEntity("PlayerSub 03"))
		for idx = 4,7 do table.insert(Mission.JAPSubs, Mission.IJNSubsGrp1[idx]) end	-- ijnwin
'''),
 ('''				table.insert(Mission.Names.JAP.Subs, {"ingame.shipnames_i|.158"})
''', '''				table.insert(Mission.Names.JAP.Subs, {"ingame.shipnames_i|.158"})
				for idx,num in ipairs({"159", "162", "165", "166"}) do	-- ijnwin
					table.insert(Mission.Names.JAP.Subs, {"ingame.shipnames_i|."..num})
				end
'''),
 ('''		if idx ~= 1 then
			NavigatorMoveOnPath(unit, FindEntity("IJNSubPath1"), PATH_FM_SIMPLE, PATH_SM_JOIN)
''', '''		if idx ~= 1 and not unit.InLine then	-- ijnwin: the boats of the line wait where they are
			NavigatorMoveOnPath(unit, FindEntity("IJNSubPath1"), PATH_FM_SIMPLE, PATH_SM_JOIN)
'''),
 ('''	local trgTbl
	Mission.IJNSubsGrp1 = luaRemoveDeadsFromTable(Mission.IJNSubsGrp1)
	if Mission.PathEnd then
		for idx,unit in pairs(Mission.IJNSubsGrp1) do
			if idx ~= 1 and not unit.Dead and (luaGetScriptTarget(unit) == nil or luaGetScriptTarget(unit).Dead) then
				trgTbl = luaRemoveDeadsFromTable(Mission.Cargos)
			end
			trg = luaSortByDistance2(unit, trgTbl, true)
			if trg and not trg.Dead then
				NavigatorAttackMove(unit, trg, {})
				luaSetScriptTarget(unit, trg)
			else
				--luaLog("nincse celpont subgrp1")
			end
		end
	end
''', '''	-- ijnwin: waited for Mission.PathEnd, which nothing sets: a boat stopped for good when its first target was gone
	Mission.IJNSubsGrp1 = luaRemoveDeadsFromTable(Mission.IJNSubsGrp1)
	if Mission.FleetSpotted then
		local hunt = Mission.MissionPhase > 1	-- first the convoy, then the escorts
		local trgTbl = hunt and luaRemoveDeadsFromTable(luaSumTablesIndex(Mission.CargoEscort, Mission.Escorts)) or luaRemoveDeadsFromTable(luaSumTablesIndex(Mission.CargoTargets, Mission.Cargos))
		local carrier = Mission.MissionPhase == 3 and Mission.Lex and not Mission.Lex.Dead	-- the line was laid for the carriers: its boats go for her, she comes towards them
		for idx,unit in pairs(Mission.IJNSubsGrp1) do
			local list, order = trgTbl, hunt and 1 or 0
			if carrier and unit.InLine then list, order = {Mission.Lex}, 2 end
			if unit.ID ~= Mission.PlayerUnit.ID and table.getn(list) > 0 then
				local old = luaGetScriptTarget(unit)
				if old == nil or old.Dead or unit.Hunt ~= order then
					local trg = luaSortByDistance(unit, list, true)
					unit.Hunt = order
					NavigatorAttackMove(unit, trg, {})
					luaSetScriptTarget(unit, trg)
				end
			end
		end
	end
'''),
]}
