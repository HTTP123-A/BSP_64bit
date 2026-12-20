# patch_luapad.py SRC_DIR (ora_fs31 -> ora_fs36), LUA-G 19.12: dead Lua memory is not a result: (1) the dead half of a collectable TValue, (2) Lua stack slots above L->top and
# CallInfo entries above L->ci.  Part (2) is at the end of this header; part (1) first.
# Found on the LUA-G01/G02 rows (about 20 of 44: GetFirepower 0088DC10, Message, GetBounding, GetRotation, KillDialog, SetSkipMovie, Scoring_SetFinalScoringFunctionName,
# LuaObjectives_Completed ...): "memory allocated memory +146FAB4: before 0, exe FFFFFFFF (or 0E46FEE8, 0E45EF50), C++ 0; the exe writes it last in block A6FB26".
# What the word is (traced on big, case 7 of 0088DC10, watch on the word):
#   - Every Lua wrapper starts with the LuaObject ctor B66C00: lua_pushcclosure(B69E00) + lua_setfield(L, LUA_GLOBALSINDEX, D62C04) = a new node in the globals table.
#   - lua_setfield (A67E40) builds its key as a LOCAL TValue: setsvalue writes only the pointer (+0) and tt (+8); the high dword of the value union (+4) is stack garbage.
#     luaH_newkey (A6FA60, copy at A6FB26) copies the whole 12 bytes into the node: node+0x14 gets whatever the exe's own frame held there. FFFFFFFF = edi of the exe
#     wrapper (88DC76 'or edi, -1'), 0E46FEE8 / 0E45EF50 = a heap pointer / this left in a dead frame. The C++ calls the same lifted lua_setfield on ANOTHER frame: 0.
#   - The word is never read as a number: Lua reads the value union of a TValue by its tt (luaV_equalval, luaH_get, lua_tonumber ... use the double only when tt == 3); for
#     tt 4 string / 5 table / 6 function / 7 userdata / 8 thread only the pointer in +0 counts. The half is copied around (setobj) but never interpreted.
# Rule (o4fs36): a differing word w is skipped when, on BOTH sides, it is the +4 half of a TValue { +0 pointer, +4 w, +8 tt } whose tt is 4..8 (collectable, not a number),
#   tt is the same on both sides, and the pointer in +0 points at a Lua GC object whose header byte (+4, CommonHeader tt) is that same tt. Numbers (tt 3), nil, booleans and
#   every other word stay compared. ORA_LUAPAD=0 gives the o4fs31 rule back (the plant: the rows fail again). The verdict text gets " |luapad N" (N = words skipped).
# (2) Rows GetSquadronPlanes 0089CC50, PilotMoveOnPath 008A3E70, AddProximityTrigger 008C9730, GetGuns 008CF7E0, GetPayloads 008CECC0, Lua_MW_AddMatrixInterpolator 008ADE00 ...:
#     "memory allocated memory +145F108: before 0E46C540, exe 0E46C500, C++ 0E46C510; the exe writes it last in block A6946C" (a CallInfo field) and "+146C4E8: before 3, exe 2, C++ 0".
#     The exe wrapper fetches / releases its argument refs in another order than our hand-written Call (GetFire, AddMatrixInterpolator: all four refs first, released at the end;
#     AddProximityTrigger: unit last), so a nested script call (a thisTable __index) and the refs sit one stack slot apart. The slots above the final L->top and the CallInfo entries
#     above the final L->ci are dead: luaD_* writes them before it reads them, the GC marks only below top (traversestack), luaD_reallocstack copies only below top.
#     Rule: the wrapper's L = the start ecx (fastcall(L, int)); L is checked as a lua_State (stack <= top <= stack_last, ci in [base_ci, end_ci) on the 0x18 grid, the same on both sides);
#     only when L->top, L->ci, L->stack, L->stack_last, L->end_ci, L->base_ci are the same on both sides, a differing word in [top, stack_last + EXTRA_STACK) or in (ci, end_ci) is skipped.
#     A different top / ci / result (a pushed number that the other side lacks) is below the line and is still reported. ORA_LUAPAD=0 turns both parts off.
import sys
d = sys.argv[1]
def patch(fn, pairs):
    p = d + '/' + fn; t = open(p).read()
    for old, new in pairs:
        assert t.count(old) == 1, (fn, old[:70], t.count(old)); t = t.replace(old, new)
    open(p, 'w').write(t)
patch('cmp.cpp', [
 ('static Fn g_fill_fn = nullptr; static bool fill_dep(u32 w, u32 exe, u32 cpp, bool reg);',
  'static u32 g_luapad = 0;   /* fs32 luapad */\n'
  'static const bool fs_luapad_ = !getenv("ORA_LUAPAD") || atoi(getenv("ORA_LUAPAD")) != 0;\n'
  'static bool lua_pad_(u32 w) {   // fs32: w = the +4 half of a collectable Lua TValue {pointer, w, tt 4..8}: stack garbage of lua_setfield\'s local key, never read\n'
  '    if (!fs_luapad_ || (w & 3) || w < 0x1000) return false; u32 t0 = 0;\n'
  '    for (int s = 1; s <= 2; ++s) { if (!readable(w - 4) || !readable(w + 4)) return false; const u32 lo = word(s, w - 4), tt = word(s, w + 4);\n'
  '        if (tt < 4 || tt > 8 || (s == 2 && tt != t0)) return false; t0 = tt; if ((lo & 3) || lo < 0x1000 || !readable(lo + 4) || (word(s, lo + 4) & 0xFF) != tt) return false; }\n'
  '    ++g_luapad; return true; }\n'
  'static bool lua_dead_(u32 w) {   // fs36: the Lua stack above the final top and the CallInfo entries above the final ci of the wrapper\'s lua_State (start ecx) are dead on both sides\n'
  '    if (!fs_luapad_ || (w & 3) || w < 0x1000 || !readable(g_c0.ecx) || !readable(g_c0.ecx + 0x30)) return false; const u32 L = g_c0.ecx; u32 f[2][6];\n'
  '    for (int s = 1; s <= 2; ++s) { f[s - 1][0] = word(s, L + 8); f[s - 1][1] = word(s, L + 0x14); f[s - 1][2] = word(s, L + 0x1C); f[s - 1][3] = word(s, L + 0x20); f[s - 1][4] = word(s, L + 0x24); f[s - 1][5] = word(s, L + 0x28); }\n'
  '    for (int k = 0; k < 6; ++k) if (f[0][k] != f[1][k]) return false;\n'
  '    const u32 top = f[0][0], ci = f[0][1], last = f[0][2], st = f[0][3], endci = f[0][4], baseci = f[0][5];\n'
  '    if (st < 0x1000 || top < st || top > last || ((top - st) & 15) || last - st > 0x400000 || baseci < 0x1000 || ci < baseci || ci >= endci || (ci - baseci) % 0x18 || endci - baseci > 0x400000) return false;\n'
  '    if ((w >= top && w < last + 0x50) || (w >= ci + 0x18 && w < endci + 0x18)) { ++g_luapad; return true; } return false; }\n'
  'static Fn g_fill_fn = nullptr; static bool fill_dep(u32 w, u32 exe, u32 cpp, bool reg);'),
 ('        if (!skip && x != y && fill_dep(w, x, y, false)) skip = true;   /* the exe copied bytes nobody set (its value moves with the fill) */',
  '        if (!skip && x != y && fill_dep(w, x, y, false)) skip = true;   /* the exe copied bytes nobody set (its value moves with the fill) */\n'
  '        if (!skip && x != y && (lua_pad_(w) || lua_dead_(w))) skip = true;   /* fs32: dead half of a collectable Lua TValue (garbage of lua_setfield\'s local key) */'),
 ('if (g_beside) v.detail += fmt(" |beside %u", g_beside);',
  'if (g_beside) v.detail += fmt(" |beside %u", g_beside); if (g_luapad) v.detail += fmt(" |luapad %u", g_luapad); g_luapad = 0;'),
])
print('patch_luapad: ok')
