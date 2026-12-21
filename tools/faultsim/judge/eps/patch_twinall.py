# patch_twinall.py SRC_DIR (after patch_twincall.py: o4fs48), W1 20.12: what patch_twincall.py did for guns and shots, for every row and every type with a 64-bit owner.
# 1. A row without a line in a type table (0080E170 sets a lever of a ship, the lever's owner is made on the way) had no export at all: the words it wrote stayed in the owner, "the exe writes it,
#    C++ leaves it". Every row now runs the same way: the owners' words are in the shells while the exe's code runs, and are written back behind the row. Such a row has no import check: an owner
#    is made when our code asks for it, as in the game.
# 2. A run that ends in the middle (throws, ends the program) inside OUR code gives its words back, too. Inside a callee of the exe the shells hold them already (g_twin_crosses == 0).
# 3. ownerStop (own/shared/handles.h) aborts with a reason. The judge said "divides by zero or similar" (7BB110, 7CDC70: a rack that is no object): now it says the reason.
# 4. A row of a type table whose own C++ replace.ini switches off ran the exe's code in the game, on the shell, while the state lives in the owner (A93EC0 clearHistory ... 20.12), and the judge said
#    "nobody", which no gate looks at. It is a diff now.
# 5. The judge varies the globals a row reads (gvars.inc) AFTER the start state. A hand-written start sets a global to what the game can have there (F876B8: 0 or 1, which half of the doubled words counts;
#    the judge made 0..8 of it, and the owner of a plane rightly refuses a bay step of 5). For those starts the variation comes first now: every global is still varied, but the start has the last word.
import sys
p = sys.argv[1] + '/cmp.cpp'; t = open(p).read()
def rep(a, b, what):
    global t
    assert t.count(a) == 1, p + ': anchor for ' + what
    t = t.replace(a, b)
rep('static void twin_stopped_(Fn f) {', '''extern "C" { void fs_twin_export_all() __attribute__((weak)); void fs_twin_leave() __attribute__((weak)); void fs_owner_sink(void (*)(const char*, bool)) __attribute__((weak)); }   /* own/native64/twin.cpp */
static void owner_said_(const char* text, bool fatal) { if (fatal) g_note = std::string("our owner code: ") + text; }
static void any_body_(Cpu& c) { x32::g_twin_crosses = 1; g_twin_body(c); x32::g_twin_crosses = 0; fs_twin_export_all(); }   /* patch_twinall: a row of no type table */
static void twin_words_back_(Fn f, int s) { if ((s == THROWN || s == EXITED) && x32::g_twin_crosses && (f == twin_body_ || f == any_body_) && fs_twin_export_all && !(g_twin && (g_twin->mode & 8))) { x32::g_twin_crosses = 0; fs_twin_export_all(); } }
static void twin_stopped_(Fn f) {''', 'any_body_')
rep('static void twin_stopped_(Fn f); extern', 'static void twin_stopped_(Fn f); static void twin_words_back_(Fn f, int s); extern', 'declaration')
rep('if (s != OK) twin_stopped_(f);', 'if (s != OK) { twin_stopped_(f); twin_words_back_(f, s); }', 'the end of a run')
rep('{ g_twin_body = body; body = twin_body_; }', '{ g_twin_body = body; body = twin_body_; } else if (twin_on_() && fs_twin_export_all) { g_twin_body = body; body = any_body_; } if (fs_owner_sink) fs_owner_sink(owner_said_);', 'check setup')
rep('static std::string how(const End& e, bool cpp) { if (e.status == OK) return "returns";', 'static std::string how(const End& e, bool cpp) { if (e.status == OK) return "returns"; if (cpp && e.status == OTHER && !e.note.empty()) return fmt("stops: %s (near %X)", e.note.c_str(), e.at);', 'how')
open(p, 'w').write(t)
p = sys.argv[1] + '/rt.cpp'; t = open(p).read()
rep('static void fs_game_pick() {', 'bool rep_has(u32 va); static std::set<u32>& rows_off_() { static std::set<u32> s; return s; } bool rep_row_off(u32 va) { return rows_off_().count(va) && !rep_has(va); }   /* patch_twinall */\nstatic void fs_game_pick() {', 'rows that are off')
rep('else { ++(taken.count(r->va) ? behind : off);', 'else { ++(taken.count(r->va) ? behind : off); rows_off_().insert(r->va);', 'a row that is off')
open(p, 'w').write(t)
p = sys.argv[1] + '/batch.cpp'; t = open(p).read()
rep('w.verdict = "nobody"; w.detail = "no C++ body registered";', 'w.verdict = "nobody"; w.detail = "no C++ body registered"; if (fs_twin_find && fs_twin_find(va) && x32::rep_row_off(va)) { w.verdict = "diff"; w.detail = "OFF in replace.ini: the state of this row lives in a 64-bit owner, and the game runs the exe\'s code for it"; }', 'a twin that is off')
i = t.index('\n', t.rindex('#include')) + 1; t = t[:i] + 'struct FsTwinRow; extern "C" const FsTwinRow* fs_twin_find(unsigned) __attribute__((weak)); namespace x32 { bool rep_row_off(u32 va); }   /* patch_twinall */\n' + t[i:]
open(p, 'w').write(t)
p = sys.argv[1] + '/world.cpp'; t = open(p).read()
rep('void world(u32 va, u64 seed, Cpu& c, Setup setup, u16 cw) {', 'void vary_first_(u32 va, u64 seed, Setup setup);   /* patch_twinall, cmp.cpp */\nvoid world(u32 va, u64 seed, Cpu& c, Setup setup, u16 cw) {', 'vary_first_')
rep('if (setup) { R_ = r; setup(c, self); }', 'if (setup) { vary_first_(va, seed, setup); R_ = r; setup(c, self); }', 'the start after the variation')
open(p, 'w').write(t)
p = sys.argv[1] + '/cmp.cpp'; t = open(p).read()
rep('static void new_case(u32 va, u64 seed, Cpu& c, Setup s, u16 cw) {', 'void vary_first_(u32 va, u64 seed, Setup s) { if (is_hand_(s)) vary_globals(va, seed); }   /* patch_twinall */\nstatic void new_case(u32 va, u64 seed, Cpu& c, Setup s, u16 cw) {', 'vary_first_')
rep('vary_globals(va, seed); static const bool off', 'if (!is_hand_(s)) vary_globals(va, seed); static const bool off', 'the variation behind a made-up state')
open(p, 'w').write(t); print('patched twinall', sys.argv[1])
