# patch_gamestates.py SRC_DIR (o4fs49 = o4fs47 + this), gate of B10.104, 20.12: two places where the judge asked about something the game does not have.
# (1) OBJECTS FOR SCRIPTS (rt.cpp): the game hands an entity to a script as a table with the object in its field Ptr (or Pointer); no function of the exe pushes a bare light userdata for a script to
#     keep. The judge's script state gave U[1..3], bare objects, as arguments, and the entity tables answered EVERY field with the object. lua_next / lua_getfield then walked the object's memory as a
#     Lua table in the exe, and stopped at the handle in ours (our scripts hold handles): 008949D0, 008CDD60, 008CE510 "C++ faults at address 0000301D". Now the three are entity tables, too, and an
#     entity table has the object in Ptr and Pointer; its other fields have the plain values of the other tables.
# (2) PADDING (cmp.cpp): the words behind a pointer argument are compared; a word the exe never wrote (EEEEEEEE, the fill) is left out. A bool or a short with padding behind it has its own bytes
#     written and the rest still EE: 0088F3C0 gives its script frame (+10 = a yes or no) to clearFailure, exe EEEEEE00, C++ 60420500. The written bytes are compared as before, the never-written ones not.
# ORA_GAMESTATES=0 gives the o4fs47 behaviour back (the plant).
import sys
d = sys.argv[1]
def rep(path, pairs):
    t = open(path).read()
    for a, b, n in pairs: assert t.count(a) == n, '%s: %d x %r' % (path, t.count(a), a[:70]); t = t.replace(a, b)
    open(path, 'w').write(t)
rep(d + '/rt.cpp', [
    ('"for i = 1, 12 do E[i] = setmetatable({}, {__index = function(t, k) return U[i] end}) end\\n"',
     '"local OLD = %s for i = 1, 12 do E[i] = setmetatable({}, {__index = function(t, k) if OLD or k == \'Ptr\' or k == \'Pointer\' then return U[i] end return M[i % 8 + 1].__index(t, k) end}) end\\n"', 1),
    ('E[12], U[1], U[2], U[3]\\n";', 'E[12], OLD and U[1] or E[1], OLD and U[2] or E[2], OLD and U[3] or E[3]\\n";', 1),
    ('"setmetatable(_G, ', '"setmetatable(_G, ', 0),
    ('text = gmalloc(sizeof LUA_TEXT, true); memcpy(P(text), LUA_TEXT, sizeof LUA_TEXT);',
     'text = gmalloc(sizeof LUA_TEXT + 8, true); { std::string s_ = LUA_TEXT; const char* old_ = getenv("ORA_GAMESTATES"); s_.replace(s_.find("%s"), 2, old_ && !atoi(old_) ? "true" : "false"); memcpy(P(text), s_.c_str(), s_.size() + 1); }   /* patch_gamestates (1) */', 1),
])
rep(d + '/cmp.cpp', [
    ('struct Call { u64 txt[2]; u32 t,', '''static bool unwritten_(u32 exe, u32 cpp) {   /* patch_gamestates (2): the exe wrote the low one or two bytes of the word, the same as ours; the rest is the fill */
    static const bool on = !getenv("ORA_GAMESTATES") || atoi(getenv("ORA_GAMESTATES")) != 0; if (!on) return false;
    return (exe >> 8 == 0xEEEEEEu && !((exe ^ cpp) & 0xFFu)) || (exe >> 16 == 0xEEEEu && !((exe ^ cpp) & 0xFFFFu)); }
struct Call { u64 txt[2]; u32 t,''', 1),
    ('if (x.behind[i][z] == 0xEEEEEEEEu || fnear(', 'if (x.behind[i][z] == 0xEEEEEEEEu || unwritten_(x.behind[i][z], y.behind[i][z]) || fnear(', 1),
])
print('patched gamestates', d)
