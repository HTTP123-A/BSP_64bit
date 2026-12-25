"""JM02 Force Z (Japan): the player's five squadrons of G4Ms with bombs; the G3Ms they look for carry torpedoes and stay at 500 m, the Buffalos too."""
WHAT = ('the G4Ms with bombs look for Force Z and attack it at 1750 m (3500 on the altimeter) instead of 500. Until the Buffalos are shot down they stay at 500 beside the G3Ms: '
        'flown at 1750 from the start their gunners could not help, all five G3M squadrons were lost and Force Z was not found in time')
HISTORY = ('10 December 1941: the level bombers had orders for 2500 m, the ships reported them at 3050-3660 m; torpedoes from 45-60 m; the Buffalos of 453 Squadron came after the '
           'battle (Admiralty Battle Summary no. 14).')
LUA = {'scripts/missions/COTP-IJN/PRCPIJN/prcpjm02.lua': [('''
function PreparePhase3()
''', '''
function PreparePhase3()
	for idx,unit in pairs(Mission.G4M) do		-- altmis: they carry bombs; the picture is black here, nobody sees them jump up
		if not unit.Dead then
			local pos = GetPosition(unit)
				pos.y = 1750
			PutTo(unit, pos)
			SquadronSetTravelAlt(unit, 1750, true)
			SquadronSetAttackAlt(unit, 1750, true)
		end
	end
''')]}
HEIGHT = {1750: 'Betty'}
