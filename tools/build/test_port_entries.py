# test_port_entries.py : port.py entries() must find the same ABI rows whatever drive the tree is on.
#   python -B tools/build/test_port_entries.py            synthetic texts (seconds)
#   G2_REAL=1 python -B tools/build/test_port_entries.py  + every src module of the staged player tree (out/player/tree___...):
#                                                          cl /E at idle priority, 8 at a time; new rule on the raw E: text must equal
#                                                          the B10.11 rule (vendor commit 2a162622) on the text with the drive rewritten to C:
import ast, concurrent.futures as F, glob, json, os, re, subprocess, sys, unittest

REPO = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
PORT = REPO + '/vendor/autotrain_x/clean/port.py'
OLD_COMMIT = '2a162622'                                     # G2 vendor commit: port.py exactly as auto/X 207a4e870 (B10.11)


def load_entries(source):
    """entries() and CONV of a port.py text, without running the module (it reads env64.txt and the tree at import)"""
    tree = ast.parse(source); keep = [n for n in tree.body if isinstance(n, ast.FunctionDef) and n.name == 'entries'
                                     or isinstance(n, ast.Assign) and any(getattr(t, 'id', '') == 'CONV' for t in n.targets)]
    space = {'re': re}; exec(compile(ast.Module(body=keep, type_ignores=[]), 'port.py', 'exec'), space)
    return space['entries']


new_entries = load_entries(open(PORT, encoding='utf-8').read())


def old_entries():
    text = subprocess.run(['git', '-C', REPO, 'show', OLD_COMMIT + ':vendor/autotrain_x/clean/port.py'], capture_output=True, check=True).stdout
    return load_entries(text.decode('utf-8'))


def to_c(text):
    """what player.py did before the fix: rewrite the drive of the #line markers to C:"""
    return re.sub(r'(?m)^([ \t]*#(?:line)? ?\d+ ")[A-Za-z]:', r'\1C:', text)


SAMPLE = r'''#line 1 "%(root)s\\clean\\pre_x64.h"
struct Pre { int a; };
#line 1 "%(root)s\\clean\\gen_src\\modules\\ships\\ship.cpp"
namespace ships {
static const char *t = "CAMERA { __fastcall fake(";
static const char *u = "} __cdecl also_fake() {";
extern "C" { int __cdecl c_side(int a) { return a; } }
struct Ship { int __thiscall move(int dx) { return dx; } };
int __fastcall ship_update(Ship *s, int dt)
{ return dt + (t[0] == 'C'); }
float __stdcall ship_speed(Ship *s);
void __cdecl ship_log(const char *f, ...) { }
}
# 40 "%(root)s\\clean\\gen_src\\modules\\ships\\ship.cpp"
int __stdcall top_level(int x) { return x; }
#line 1 "%(root)s\\clean\\inc\\other.h"
int __cdecl not_ours(void) { return 0; }
'''
WANT = [('CC_CDECL', 'ships::c_side'), ('CC_FASTCALL', 'ships::ship_update'), ('CC_CDECL', 'ships::ship_log'), ('CC_STDCALL', 'top_level')]


class Synthetic(unittest.TestCase):
    def rows(self, root):
        return new_entries(SAMPLE % {'root': root})

    def test_c_drive(self):
        self.assertEqual(self.rows(r'C:\\BSP\\tree'), WANT)

    def test_other_drives_and_unc(self):
        for root in (r'E:\\g2_wt\\out\\player\\tree', r'd:\\x', r'\\\\server\\share\\tree'):
            self.assertEqual(self.rows(root), WANT, root)

    def test_old_rule_had_the_bug(self):
        old = old_entries(); plain = SAMPLE.replace('"CAMERA {', '"camera {')
        self.assertEqual(old(plain % {'root': r'C:\\BSP\\tree'}), WANT)
        self.assertEqual(old(plain % {'root': r'E:\\g2_wt\\tree'}), [])           # the bug: 0 rows off C:
        self.assertNotEqual(old(SAMPLE % {'root': r'C:\\BSP\\tree'}), WANT)       # and a literal starting with "C was parsed as code

    def test_line_path_only_at_line_start(self):
        # a string that merely looks like a path is still blanked: its braces must not count
        text = '#line 1 "E:\\\\t\\\\clean\\\\gen_src\\\\a.cpp"\nconst char *p = "E:\\\\x {";\nint __cdecl f(int a) { return a; }\n'
        self.assertEqual(new_entries(text), [('CC_CDECL', 'f')])


@unittest.skipUnless(os.environ.get('G2_REAL'), 'set G2_REAL=1 to preprocess the staged player tree')
class RealModules(unittest.TestCase):
    def test_same_rows_as_b1011_rule(self):
        T = (glob.glob(REPO + '/out/player/tree_*') or [None])[0]
        self.assertTrue(T and os.path.isdir(T + '/clean/gen_src'), 'stage the player tree first (tools/build/player.py)')
        sys.path.insert(0, T + '\\clean'); sys.argv = ['port.py']; os.environ['BSP_SRC'] = (REPO + '/out/player/bsp_src').replace('/', '\\')
        cwd = os.getcwd(); os.chdir(T)
        try:
            import port
        finally:
            os.chdir(cwd)
        old = old_entries(); MOD = port.MOD; names = [n for n, m in MOD.items() if 'src' in m]

        def one(name):
            m = MOD[name]; src = port.G + '\\' + m['src'].replace('/', '\\')
            r = subprocess.run([port.CL] + [x for x in port.flags(m) if x != '/c'] + ['/E', src], env=port.env, capture_output=True, cwd=port.C,
                               creationflags=0x40 | 0x08000000)                 # IDLE_PRIORITY_CLASS, no window
            t = r.stdout.decode('latin1')
            return name, r.returncode, new_entries(t), old(to_c(t)), old(t)
        with F.ThreadPoolExecutor(8) as pool:
            res = list(pool.map(one, names))
        rows = sum(len(a) for _, _, a, _, _ in res)
        print('\n%d src modules, %d rows (old rule on raw %s text: %d rows)' % (len(res), rows, T[:2], sum(len(c) for *_, c in res)))
        for name, code, a, b, _ in res:
            self.assertEqual(code, 0, name)
            self.assertEqual(a, b, name)
        self.assertGreater(rows, 0)


if __name__ == '__main__':
    unittest.main(verbosity=2)
