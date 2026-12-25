"""BSM08 Strike on Tulagi (US): the player's B-17s. The film looks from them to the Yorktown and back over 32 km, so the shots turn by 3.5 degrees only."""
WHAT = "the player's three B-17s start at 2250 m (4500 on the altimeter) instead of 300 and go home at that height"
HISTORY = ('B-17s against ships and bases in the Solomons in 1942 bombed from 3000-4900 m (first raid on Guadalcanal 4270 m, AAF in WW II WW-3; transports in November 1942 4880 m, '
           'HISTORY_AIR.md); 600 m, as the stock mission has it, is inside every light gun.')
SCENE = {'universe/scenes/missions/bsm/bsm_08_strike_on_tulagi.scn': [('B-17', 300, 2250)]}
LUA = {'scripts/missions/bsm/bsm_08_strike_on_tulagi.lua': [
    ('Mission.B17RetreatPoint = {["x"] = -9500, ["y"] = 1423, ["z"] = 0}', '	Mission.B17RetreatPoint = {["x"] = -9500, ["y"] = 2250, ["z"] = 0}		-- altmis'),
    ('SquadronSetTravelAlt(Mission.B17, GetPosition(Mission.B17).y)', '''
	SquadronSetTravelAlt(Mission.B17, GetPosition(Mission.B17).y, true)
	SquadronSetAttackAlt(Mission.B17, GetPosition(Mission.B17).y, true)		-- altmis: they bomb from the height they start at; true = the height stays when the player or the AI gives a new target
''')]}
HEIGHT = {2250: 'FlyingFortress'}
