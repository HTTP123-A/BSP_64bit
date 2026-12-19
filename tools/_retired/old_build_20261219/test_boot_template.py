# test_boot_template.py - static checks of the player's boot.ini template (src/start/boot.ini), no build needed:
#   python -B tools/build/test_boot_template.py
# The template goes into every package: it must not hold a folder of a development PC (docs/portability_todo.md item 2).
# game= stays empty; tools/setup/setup.ps1 (Player) or tools/setup/build_game.ps1 fills it in, and the launcher (src/start/start.cpp)
# reports an empty value as "Game folder not found: (empty)" with a hint instead of starting.
import os, re, unittest
REPO = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
TEMPLATE = os.path.join(REPO, 'src', 'start', 'boot.ini'); START = os.path.join(REPO, 'src', 'start', 'start.cpp')
class BootTemplate(unittest.TestCase):
    def setUp(self): self.lines = open(TEMPLATE, encoding='utf-8-sig').read().splitlines()
    def test_game_line_empty(self):
        g = [l for l in self.lines if re.match(r'\s*game\s*=', l)]
        self.assertEqual(len(g), 1, 'exactly one game= line')
        self.assertEqual(g[0].split('=', 1)[1].strip(), '', 'game= must be empty in the template: ' + g[0])
    def test_no_machine_paths(self):
        for l in self.lines:
            if l.lstrip().startswith(';'): continue
            self.assertIsNone(re.search(r'[A-Za-z]:\\|\\\\', l), 'a folder of one PC in a setting: ' + l)
    def test_launcher_reports_empty(self):
        s = open(START, encoding='utf-8').read()
        self.assertIn('get("game", "")', s); self.assertIn('L"(empty)"', s); self.assertIn('set the line game=', s)
if __name__ == '__main__': unittest.main()
