# patch_twinalso.py SRC_DIR (after patch_removednear.py), 21.12: twin_also(address, row) in a start: before the C++ run, the owner of the object at address is
# imported from its shell by the twin row "row" (a row of the owner's type whose self is that object), as the game's birth (77EED0 constructRoleOwner) gives
# every unit its owner. Without it, a row that reaches OTHER objects of an owner type (A2C530 totalCost: roleOf(member).cost for every group member) met
# members without owners, which the game never has, and the C++ adopt from the shell was (rightly) refused. The exe side starts from the same words.
# An import the owner refuses stops the case as for the row's own object ("twin: invalid input"); a row that is not there stops it too.
# Plant (gate/test_rules.py, _rc55): the recipe line and the patched texts; run proof: A2C530 with its start.
import sys
d = sys.argv[1]
p = d + '/cmp.cpp'; t = open(p).read()
def rep(a, b):
    global t
    assert t.count(a) == 1, 'patch_twinalso: %d x %r' % (t.count(a), a[:60]); t = t.replace(a, b)
rep('static u32 twin_self_(const Cpu& c) {',
    'static std::vector<std::array<u32, 2>> g_also;   /* patch_twinalso */\n'
    'extern "C" void fs_twin_also(u32 a, u32 va) { g_also.push_back({a, va}); }\n'
    'static void also_in_() { for (const auto& x : g_also) { const FsTwinRow* r = fs_twin_find ? fs_twin_find(x[1]) : nullptr; char why[240] = "";\n'
    '    if (!r || !r->import_shell) { g_note = "(twin: twin_also names no twin row)"; stop(WILD); }\n'
    '    if (!r->import_shell(x[0], fs_twin_known, why, sizeof why)) { g_note = std::string("(twin: invalid input: ") + why + ")"; stop(WILD); } } }\n'
    'static u32 twin_self_(const Cpu& c) {')
rep('    fs_low_again(); x32::g_twin_crosses = 1; g_twin_body(c);', '    also_in_(); fs_low_again(); x32::g_twin_crosses = 1; g_twin_body(c);')
rep('static void any_body_(Cpu& c) { x32::g_twin_crosses = 1;', 'static void any_body_(Cpu& c) { also_in_(); x32::g_twin_crosses = 1;')
rep('static void new_case(u32 va, u64 seed, Cpu& c, Setup s, u16 cw) { g_fixed.clear();', 'static void new_case(u32 va, u64 seed, Cpu& c, Setup s, u16 cw) { g_also.clear(); g_fixed.clear();')
open(p, 'w').write(t); print('patch_twinalso: ok')
