"""r3_rpls.py - WW2RPLS: Battle of the River Plate, 13 December 1939, Admiral Graf Spee side (the other side of WW2RPLT, same sea and ships).
Open sea (scene of challenge 8, as WW2RPLT / WW2DMST). German ships run in the japanese party with Race German, as WW2DMST does. The player's
side and party are fixed in the scene, so this side needs a scene of its own. The script here (lua/ww2_river_plate_spee.lua) is a complete
mission; the missionkit layer (tools/missionkit/missions/ww2_river_plate_spee.json) puts its staged version over it when it runs.
Game coords: x east, z north, distances = history x 0.31. What-if: she ran for Montevideo; here the way out to the north is the objective."""
from missions import U, ALLIED, JAPANESE

CLASSES = {}                     # GrafSpee, York, PACK3_Fiji are known to missions.CLASSES already

MISSION = dict(
    id='WW2RPLS', key='rpls', script='newmis/ww2_river_plate_spee', template='missions/chg/chg_8_persicope',
    border=(42000, 42000), title='River Plate: Admiral Graf Spee', side='japanese', group='japan',
    units=[U('GrafSpee', 'GrafSpee', -3050, 6000, 150, JAPANESE, 'German', 'Admiral Graf Spee', player=True, speed=12.0),
           U('Ajax', 'PACK3_Fiji', 6000, -4000, 60, ALLIED, 'GB', 'HMS Ajax', speed=12.0, stance='HoldFire'),
           U('Achilles', 'PACK3_Fiji', 5567, -4250, 60, ALLIED, 'GB', 'HMNZS Achilles', follow='Ajax', speed=12.0, stance='HoldFire'),
           U('Exeter', 'York', 5134, -4500, 60, ALLIED, 'GB', 'HMS Exeter', speed=12.0, stance='HoldFire')],
    paths={},
    points={'OpenSea': (-2000, 14000), 'Montevideo': (-17000, 6000)},
    date=(1939, 12, 13), pos=(2.830, 1.270), picture='fe/missions/WW2RPLS.dds', movie='movies/Footage_IJN07.bik',
    player_classes={870: 1},
)

MENU = {'WW2RPLS': dict(
    name="River Plate: Admiral Graf Spee",
    shortname='Admiral Graf Spee',
    helpline="SIDE MISSION - SURFACE ACTION##Command the pocket battleship Admiral Graf Spee against three British cruisers. (Kriegsmarine, 13 December 1939)",
    background="13 December 1939, off the River Plate. From the bridge of the German raider Admiral Graf Spee, lookouts report three ships. They are the British cruisers Exeter, Ajax and Achilles. Your guns outrange theirs, but all three can overtake you. Drive off Exeter and break out to the north before reinforcements arrive.",
    debriefing="In history the action off the River Plate lasted about eighty minutes. Exeter was driven off with her main guns silenced and Ajax lost two turrets, but Graf Spee had been hit about twenty times. Langsdorff ran for Montevideo, could not repair his ship in the 72 hours allowed and believed that a much stronger British force was waiting outside. He scuttled Graf Spee on 17 December.",
    p=["Sink HMS Exeter or drive her out of the fight", "Admiral Graf Spee must survive", "Reach the open sea in the north"],
    s=["Finish at least 18 km from every British cruiser", "Finish with at least 50% of Graf Spee's hull intact"],
    hints=["Your guns outrange every British ship: hit Exeter before she can answer.",
           "Do not let yourself be taken between two fires: keep all three on one side.",
           "The light cruisers will come in close to fire torpedoes: turn towards them or away.",
           "Harwood breaks off when his light cruisers are badly hurt or short of shells: hold out until then."],
    h=["Sink all three British cruisers"],
    hh=["Turn the hunt around."],
)}

FLIGHT = dict(think='luaPlate_think', own=['GrafSpee'], foe=['Exeter', 'Ajax', 'Achilles'], prio=['Exeter'], stand=5000, nomove=False)
