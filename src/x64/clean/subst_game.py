# Redirect the words of the game object that the translated modules use and that moved into 64-bit owners.
def game_words(path, header, replacements):
    path = path.replace('/', chr(92))
    SUBST.append((path, r'\A', '#include "own/' + header + '"\n'))
    for old, new in replacements: SUBST.append((path, re.escape(old), new))
MAP_EDGE = {'711C': 'west', '7120': 'low', '7124': 'north', '7128': 'east', '712C': 'high', '7130': 'south'}
def edge_floats(owner, offsets): return [('e.rf(%s + 0x%s)' % (owner, o), '::map::edgeOf(%s).%s' % (owner, MAP_EDGE[o])) for o in offsets.split()]

# the box of the mission's map
game_words('game_world/src/gw_world2.h', 'scene/map_edge.h', edge_floats('s', '711C 7124 7128 7130'))
game_words('game_world/src/gw_world3.h', 'scene/map_edge.h', edge_floats('s', '711C 7124 7128 7130') + edge_floats('g', '711C 7124 7128 7130') + [
    ('fbits(e.r32(s + (z == 0 ? 0x7124u : 0x7130u)))', '(z == 0 ? ::map::edgeOf(s).north : ::map::edgeOf(s).south)'),
    ('fbits(e.r32(s + (z == 1 ? 0x7128u : 0x711Cu)))', '(z == 1 ? ::map::edgeOf(s).east : ::map::edgeOf(s).west)'),
])
game_words('game_world/src/gw_world4.h', 'scene/map_edge.h', [('fbits(x87copy(e.r32(g + 0x%s)))' % o, 'fbits(x87copy(std::bit_cast<u32>(::map::edgeOf(g).%s)))' % MAP_EDGE[o]) for o in ('711C', '7124', '7128', '7130')] + [
    ('for (u32 i = 0; i < 6; ++i) e.w32(s + 0x711C + 4 * i, x87copy(e.r32(s + box[m] + 4 * i)));',
     'const u32 from = s + box[m]; float copied[6]; for (u32 i = 0; i < 6; ++i) copied[i] = fbits(x87copy(e.r32(from + 4 * i)));\n        ::map::edgeOf(s) = {copied[0], copied[1], copied[2], copied[3], copied[4], copied[5]};'),
    ('e.w32(s + 0x7120, 0);', ''), ('e.w32(s + 0x712C, 0);', ''),
    ('e.wf(s + 0x711C, a);', ''), ('e.wf(s + 0x7124, b);', ''), ('e.wf(s + 0x7128, c);', ''), ('e.wf(s + 0x7130, d);', '::map::edgeOf(s) = {a, 0.0f, b, c, 0.0f, d};'),
    ('    e.w32(s + 0x7058, 0);\n', '    e.w32(s + 0x7058, 0);\n    ::map::startEdge(x32::gp<void>(s));\n    ::view::startKind(x32::gp<void>(s));\n'),
    ('    call_v(e, ::game::exe::fn::other::fn_BF7C6E, 0, {s + 0x7134, 0x0Cu, 4u,', '    ::map::endEdge(x32::gp<void>(s));\n    ::view::endKind(x32::gp<void>(s));\n    call_v(e, ::game::exe::fn::other::fn_BF7C6E, 0, {s + 0x7134, 0x0Cu, 4u,'),
])
game_words('scene_data/src/scd_port4_rl.h', 'scene/map_edge.h', [
    ('const u32 P = e.r32(::game::exe::var::theGame) + 0x711C;', 'const ::map::Edge& edge = ::map::edgeOf(e.r32(::game::exe::var::theGame));'),
    ('e.w32(s + 0x3C, x87copy(e.r32(P)));', 'e.w32(s + 0x3C, x87copy(std::bit_cast<u32>(edge.west)));'),
    ('e.w32(s + 0x40, x87copy(e.r32(P + 4)));', 'e.w32(s + 0x40, x87copy(std::bit_cast<u32>(edge.low)));'),
    ('e.w32(s + 0x44, x87copy(e.r32(P + 8)));', 'e.w32(s + 0x44, x87copy(std::bit_cast<u32>(edge.north)));'),
    ('const u32 g2 = e.r32(::game::exe::var::theGame);', ''), ('const u32 A = g2 + 0x7124, B = g2 + 0x7130;', ''),
    ('(R)e.rf(A) - (R)e.rf(B)', '(R)edge.north - (R)edge.south'),
    ('const u32 C = e.r32(::game::exe::var::theGame) + 0x7128;', ''),
    ('e.w32(s + 0x54, x87copy(e.r32(C)));', 'e.w32(s + 0x54, x87copy(std::bit_cast<u32>(edge.east)));'),
    ('e.w32(s + 0x58, x87copy(e.r32(C + 4)));', 'e.w32(s + 0x58, x87copy(std::bit_cast<u32>(edge.high)));'),
    ('e.w32(s + 0x5C, x87copy(e.r32(C + 8)));', 'e.w32(s + 0x5C, x87copy(std::bit_cast<u32>(edge.south)));'),
    ('(R)e.rf(C) - (R)e.rf(P)', '(R)edge.east - (R)edge.west'),
    ('const u32 g4 = e.r32(::game::exe::var::theGame);', ''),
    ('(R)e.rf(g4 + 0x7128) - (R)e.rf(g4 + 0x711C)', '(R)edge.east - (R)edge.west'),
])
game_words('gui/library_hints/world_edge.h', 'scene/map_edge.h', [('self->' + a, '::map::edgeOf(self).' + b) for a, b in (('lowX', 'west'), ('highX', 'east'), ('highZ', 'north'), ('lowZ', 'south'))])
game_words('game_world/src/gw_world4.h', 'mission/view_kind.h', [])                                  # the view kind: made and dropped with the game

game_words('game_world/src/gw_world.h', 'scene/world_state.h', [('e.r8(w + 0x4AC)', '::world::stateOf(w).active')])
game_words('mission_rules/src/mr_rules3.h', 'scene/world_state.h', [
    ('e.r8(e.r32(e.r32(G_GAME) + 0x19CC) + 0x4AC)', '::world::stateOf(e.r32(e.r32(G_GAME) + 0x19CC)).active'),
])
game_words('weapon/src/weapon_more5_g.h', 'scene/world_state.h', [
    ('e.r8(e.r32(g + 0x30) + 0x4A4)', '::world::stateOf(e.r32(g + 0x30)).chainMode'),
])
