"""CHG08 Periscopes: the ambush of I-15 and I-19 (layer ijnwin, tools/scale_release_stage/ijnwin_layer.py)."""
WHAT = 'every boat counts like I-15 (lost only when all are gone or empty, same torpedoes), I-17 and I-26 of the same patrol line join, escorts hunt the boat they have found and, once New York is sunk, search the place of the last contact instead of running off, and the boats lie in two pairs ahead of the fleet on its course'
HISTORY = '''The battle itself is invented (plausible, not confirmed: no source has USS New York meeting these boats). The boats are real: I-15, I-17, I-19 and I-26
patrolled together between Ndeni and San Cristobal from 10.9. to 20.9.1942; on 15.9. I-19 got inside the screen of Wasp submerged and fired six Type 95 from 985 yards (2-3 hits on Wasp, one each on
North Carolina and O'Brien); the record of I-15 calls her nearby (combinedfleet.com, tabular records of I-15, I-17, I-19 and I-26, Hackett and Kingsepp). A patrol line lies ahead of the target and
waits submerged: a boat of 8 knots under water cannot run after a fleet. The map scaled x3 had put the boats 23 km from the fleet. The enemy is unchanged.'''
S = 'scripts/missions/chg/chg_8_periscope.lua'
LUA = {S: [
 ('''	this.PlayerSub = FindEntity("I-15")
''', '''	this.PlayerSub = FindEntity("I-15")
	this.PlayerSubs = {FindEntity("I-15"), FindEntity("I-19"), FindEntity("I-17"), FindEntity("I-26")}	-- ijnwin: every boat counts, PlayerSub is the one the escorts hunt
'''),
 ('''	RepairEnable(FindEntity("I-15"), false)
	SetCatapultStock(FindEntity("I-15"), 0)
''', '''	for idx,unit in pairs(this.PlayerSubs) do	-- ijnwin: the rules of I-15 hold for all four boats
		RepairEnable(unit, false)
		SetCatapultStock(unit, 0)
		SetSubmarineDepthLevel(unit, 1)	-- ijnwin: they wait at periscope depth
	end
'''),
 ('''				ShipSetTorpedoStock(this.PlayerSub,44)
''', '''				for idx,unit in pairs(this.PlayerSubs) do ShipSetTorpedoStock(unit,44) end	-- ijnwin: every boat
'''),
 ('''				ShipSetTorpedoStock(this.PlayerSub,40)
''', '''				for idx,unit in pairs(this.PlayerSubs) do ShipSetTorpedoStock(unit,40) end	-- ijnwin: every boat
'''),
 ('''				ShipSetTorpedoStock(this.PlayerSub,28)
''', '''				for idx,unit in pairs(this.PlayerSubs) do ShipSetTorpedoStock(unit,28) end	-- ijnwin: every boat
'''),
 ('''	if not Mission.FailedInit and this.MissionPhase == 1 then
		luaPeriscopesCheckGameOver(this)
''', '''	if not Mission.FailedInit and this.MissionPhase == 1 then
		luaPeriscopesPickSub(this)	-- ijnwin
		luaPeriscopesCheckGameOver(this)
'''),
 ('''function luaPeriscopesCheckEnemyCondition(this)
''', '''function luaPeriscopesPickSub(this)	-- ijnwin: the hunted boat = a living one the enemy has found, else a living one
	local found = {}
	for idx,unit in pairs(recon[PARTY_ALLIED].enemy.submarine) do
		if not unit.Dead then found[unit.ID] = true end
	end
	if not this.PlayerSub.Dead and found[this.PlayerSub.ID] then return end
	for idx,unit in ipairs(this.PlayerSubs) do
		if not unit.Dead and (found[unit.ID] or this.PlayerSub.Dead) then this.PlayerSub = unit end
	end
end

function luaPeriscopesCheckEnemyCondition(this)
'''),
 ('''		luaPeriscopesCheckDestroyers(this)
		luaPeriscopesCheckEnemyCondition(this)
''', '''		luaPeriscopesCheckDestroyers(this)
		luaPeriscopesSearch(this)	-- ijnwin
		luaPeriscopesCheckEnemyCondition(this)
'''),
 ('''					NavigatorMoveToRange(Mission.DestroyerAttackOut, this.Evacpoint)
''', '''					-- ijnwin: was a run to the evacuation point, where the last destroyer then lay out of reach: luaPeriscopesSearch
'''),
 ('''function luaPeriscopesCheckCruiser(unit)
''', '''function luaPeriscopesSearch(this)	-- ijnwin: the flagship is gone and the contact lost: the escorts search the place where a boat was found last
	if Mission.Detected then
		if not this.PlayerSub.Dead then this.LastContact = GetPosition(this.PlayerSub) end
	elseif this.NewYork.Dead and this.LastContact then
		for idx,unit in pairs(luaRemoveDeadsFromTable(this.Destroyers)) do
			if IsInFormation(unit) then LeaveFormation(unit) end
			NavigatorMoveToRange(unit, this.LastContact)
		end
	end
end

function luaPeriscopesCheckCruiser(unit)
'''),
 ('''	local torpout = false
	if this.PlayerSub.TorpedoStock == 0 then
		torpout = true
	end
''', '''	local torpout = true	-- ijnwin: out of torpedoes only when every living boat is
	for idx,unit in pairs(this.PlayerSubs) do
		if not unit.Dead and GetProperty(unit, "TorpedoStock") ~= 0 then torpout = false end
	end
'''),
]}
SCENE = {'universe/scenes/missions/chg/chg_8_persicope.scn': [      # two pairs on the course of the fleet, 2.6 and 3.9 km ahead (8.4 and 12.6 km of history), bows on it, 250 m off the track
 ('move', 'I-15', -15427, -6224, 236.5, 'first pair of the patrol line, 2.6 km ahead of New York, 250 m off the track'),
 ('move', 'I-19', -15151, -6642, 236.5, 'first pair of the patrol line, 2.6 km ahead of New York, 250 m off the track'),
 ('clone', 'I-19', 'I-17', -14342, -5506, {'GuiName': 'S "I-17"'}, 'the line of 10.-20.9.1942 was four boats; second pair, 1.3 km behind the first: it meets the fleet while the first pair reloads'),
 ('clone', 'I-19', 'I-26', -14066, -5924, {'GuiName': 'S "I-26"'}, 'the line of 10.-20.9.1942 was four boats; second pair, as I-17'),
]}
