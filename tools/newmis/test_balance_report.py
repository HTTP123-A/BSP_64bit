"""Run with python -B tools/newmis/test_balance_report.py. No game assets needed."""
import io
import unittest
from unittest.mock import patch

import balance_report as report


def fleet(japanese, allied, reserve=False):
    def ship(name, party, hidden=False):
        return f'''entity "{name}" (DestroyerGen) {{
    Party = E Party : {party} ;
    Type = E ShipClasses : TestShip ;
    Hidden = B {str(hidden).lower()} ;
}}
'''
    data = ''.join(ship(str(i), report.J) for i in range(japanese))
    data += ''.join(ship(f'a{i}', report.A) for i in range(allied))
    if reserve:
        data += ship('reserve', report.J, True)
    return report.scene(data, 'function arrival() GenerateObject("reserve") end',
                        {'testship': ('DD', 2000, 100, 8)})


class BalanceTest(unittest.TestCase):
    def check(self, forces, side=report.J):
        result = report.row('test', side, forces)
        with patch.object(report, 'rows', return_value=[result]), \
                patch('sys.argv', ['balance_report.py', '--check']), \
                patch('sys.stdout', io.TextIOWrapper(io.BytesIO())):
            return report.main()

    def test_plant(self):
        self.assertEqual(self.check(fleet(2, 3)), 0)
        self.assertEqual(self.check(fleet(1, 3)), 1)
        self.assertEqual(self.check(fleet(1, 3, reserve=True)), 0)
        self.assertEqual(self.check(fleet(3, 1), report.A), 0)
        forces = fleet(1, 3)
        forces[report.J].support = 1
        self.assertEqual(self.check(forces), 0)

    def test_flights_and_menu(self):
        forces = fleet(1, 3)
        good = {'digest': 'x', 'flights': '3', 'wins': '2'}
        flag = lambda **k: report.row('t', report.J, forces, **k)
        self.assertFalse(flag(proof=good, now='x')[1])
        for bad in ({**good, 'digest': 'y'}, {**good, 'wins': '1'}, {**good, 'flights': '2'}):      # edited since, lost, too few
            self.assertTrue(flag(proof=bad, now='x')[1])
        line, flagged = flag(menu=False)
        self.assertFalse(flagged)
        self.assertIn('off menu', line)
        self.assertNotEqual(report.digest('a', 'b'), report.digest('a', 'c'))
        self.assertEqual(report.digest('a\r\nb'), report.digest('a\nb'))
        tree = '--[[ ["sceneFile"] = p.."IJN/old.scn" ]]\n["sceneFile"] = p.."IJN/New.scn", -- ["sceneFile"] = p.."x.scn"'
        self.assertEqual(report.menu_scenes(tree), {'ijn/new'})

    def test_loop_wave(self):
        data = 'entity "Nachi" (DestroyerGen) {\n Party = E Party : Japanese ;\n Type = E ShipClasses : TestShip ;\n Hidden = B true ;\n}\n'
        script = 'function init() table.insert(Mission.Second, luaFindHidden("Nachi")) end\nfunction spawn() for i, unit in pairs(%s) do GenerateObject(unit.Name) end end'
        db = {'testship': ('DD', 2000, 100, 8)}
        self.assertTrue(report.scene(data, script % 'Mission.Second', db)[report.J].waves)
        self.assertFalse(report.scene(data, script % 'Mission.Other', db)[report.J].waves)

    def test_brief(self):
        forces = fleet(8, 6)
        forces[report.A].ships['CA/CL'] = 5
        brief = 'Eight destroyers against five cruisers and six destroyers.'
        self.assertFalse(list(report.discrepancies('WW2TASS', forces, brief)))
        self.assertTrue(list(report.discrepancies('WW2TASS', forces, brief.replace('six', 'seven'))))


if __name__ == '__main__':
    unittest.main()
