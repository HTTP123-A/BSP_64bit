"""crew_scene.py IN.scn OUT.scn peace|alarm|sink|cost - the test ships of the crew flights put into a copy of a mission's scene (test packages only).
The crews of a class are made while the mission loads, and SpawnNew of ships from luaInit ends in a guest fault (24.12): so they stand in the scene.
Names: CrewUS1..5, CrewJP1..5 (crew_tail.lua knows them), CrewC1..20 for the cost scene. All hold fire and stand still."""
import math, sys
US = [('Fletcher', 'Fletcher'), ('Northampton', 'Northampton'), ('NorthCarolina', 'Farragut'), ('Essex', 'Essex'), ('Atlanta', 'Atlanta')]
JP = [('Kagero', 'Kagero'), ('Takao', 'Takao'), ('Nagato', 'Yamato'), ('Zuikaku', 'Zuikaku'), ('Kuma', 'Kuma')]
X, Z = 7000.0, -17000.0                                    # +X the US line, -X the IJN line: 14 km apart, open water of ijn_4_java south of every fleet
CV = {'Essex': 'Hellcat', 'Zuikaku': 'Zero'}


def ship(name, cls, tmpl, jp, x, z):
    cv = cls in CV
    L = ['entity "%s" (%s) {' % (name, 'MotherShipGen' if cv else 'DestroyerGen'), '  localframe 1.0000 0.0000 0.0000 0.0000 0.0000 1.0000 0.0000 0.0000 0.0000 0.0000 1.0000 0.0000 %.4f 0.0000 %.4f 1.0000 ;' % (x, z),
         '  template "%s\\SEA\\%s-class" ;' % ('Japan' if jp else 'USA', tmpl), '', '  properties (Common, %s)  {' % ('GameUnit, Ship, Command, MotherShipPlanes' if cv else 'Command, GameUnit, Ship'),
         '    "Command" {', '    }', '    FireStance = E FireStances : HoldFire  ;', '    GuiName = S "%s" ;' % name, '    OwnerPlayer = E Players :"AI control" ;']
    if cv:
        L += ['    NumSlots = E  NumSlots : 4  ;', '    "PlaneStock 1" {', '      Count = E PlaneCount : 40  ;', '      SquadLimit = E MaxSquadSize : 5  ;', '      Type = E PlaneClasses : %s  ;' % CV[cls], '    }']
        for i in range(1, 9): L += ['    "Slot %d" {' % i, '      Count = E PlaneCount :" 0" ;', '      Type = E PlaneClasses : %s  ;' % CV[cls], '    }']
    L += ['    Party = E Party : %s  ;' % ('Japanese' if jp else 'Allied'), '    Race = E Races : %s  ;' % ('Japan' if jp else 'USA'), '    RepairZoneArea = R "" ;', '    StartSpeed = F 0.0000 ;', '    Type = E ShipClasses : %s  ;' % cls, '  }', '}']
    return '\r\n'.join(L) + '\r\n'


def ships(scn):
    # 20 destroyers close together (all within cull_m = 600 m of one camera) and one enemy 4.5 km off that holds its fire: battle stations, the most men
    if scn == 'cost': return ''.join(ship('CrewC%d' % (i + 1), *(US[0] if (i + i // 5) % 2 else ('Clemson', 'Clemson')), False, X + (i % 5) * 60, Z + i // 5 * 135) for i in range(20)) + ship('CrewJP1', *JP[1], True, X + 4500, Z)
    return ''.join(ship('CrewUS%d' % (i + 1), *c, False, X + i * 160, Z) for i, c in enumerate(US)) + ''.join(ship('CrewJP%d' % (i + 1), *c, True, -X - i * 160, Z) for i, c in enumerate(JP))


t = open(sys.argv[1], encoding='latin-1', newline='').read(); cut = t.rindex('\ntraffic {') + 1
open(sys.argv[2], 'w', encoding='latin-1', newline='').write(t[:cut] + ships(sys.argv[3]) + '\r\n' + t[cut:])
print('crew_scene: %s ships in %s' % (sys.argv[3], sys.argv[2]))
