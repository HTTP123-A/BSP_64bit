# Redirect the vehicle fields used by the translated modules.
def ship_fields(path, replacements, headers=()):
    path = path.replace('/', chr(92))
    if headers:
        prefix = ''.join('#include "own/ships/' + name + '.h"\n' for name in headers)
        SUBST.append((path, r'\A', prefix))
    for old, new in replacements:
        SUBST.append((path, re.escape(old), new))


ship_fields('unit_entity/src/ue_update.h', [
    ('e.r32(s + 0x980)', 'std::bit_cast<u32>(::ships::controlsOf(s).throttle)'),
    ('e.rf(s + (ai ? 0xFDC : 0x984))', 'ai ? ::ships::estimateOf(s).rudder.value : ::ships::controlsOf(s).rudder'),
    ('e.rf(s + (ai ? 0xFC4 : 0x980))', 'ai ? ::ships::estimateOf(s).throttle.value : ::ships::controlsOf(s).throttle'),
])
ship_fields('unit_entity/src/ue_l3_c.h', [
    ('e.w32(s + (e.r32(s + 0x97C) << 5) + 0x838, 0);', '::ships::controlsOf(s).pending().throttle = 0;'),
])
ship_fields('gui/markers_support/steering.h', [
    ('self->unit->throttleOrder', '::ships::controlsOf(self->unit.address).rudder'),
    ('self->unit->rudderOrder', '::ships::controlsOf(self->unit.address).throttle'),
], ['lever_rates'])
ship_fields('b8/b8_patched.cpp', [
    ('M(M(hud + 0x184) + 0x984) = rudder;', '::ships::controlsOf(M(hud + 0x184)).rudder = std::bit_cast<float>(rudder);'),
    ('M(ship + 0x984)', 'std::bit_cast<u32>(::ships::controlsOf(ship).rudder)'),
    ('F(M(hud + 0x184) + 0x984)', '::ships::controlsOf(M(hud + 0x184)).rudder'),
    ('F(ship + 0x984)', '::ships::controlsOf(ship).rudder'),
], ['lever_rates'])
ship_fields('camera_input/src/ci_modes.h', [
    ('e.rf(ship + 0x984)', '::ships::controlsOf(ship).rudder'),
    ('e.rf(ship + 0x980)', '::ships::controlsOf(ship).throttle'),
], ['lever_rates'])
ship_fields('features/camera64_exe_ship.h', [
    ('M<float>(ship + 0x984)', '::ships::controlsOf(ship).rudder'),
    ('M<float>(ship + 0x980)', '::ships::controlsOf(ship).throttle'),
], ['lever_rates'])
ship_fields('weapon/src/weapon_more5_e.h', [
    ('e.rf(tgt + 0x984)', '::ships::controlsOf(tgt).rudder'),
    ('e.r32(tgt + 0x980)', 'std::bit_cast<u32>(::ships::controlsOf(tgt).throttle)'),
], ['lever_rates'])
ship_fields('features/subai.cpp', [
    ('u + 0x844 + 32 * Field<uint32_t>(u, 0x97C)', 'reinterpret_cast<uint8_t*>(&::ships::controlsOf(u).pending().throttleMax)'),
    ('(void)Field<uint32_t>(u, 0x97C);', '(void)::ships::controlsOf(u).newest;'),
], ['lever_rates'])
ship_fields('ai/hook/shipdrive.cpp', [
    ('Field<int>(u, 0x97C)', '::ships::controlsOf(u).newest'),
    ('memcpy(libUnit, u + kUnitLo, sizeof libUnit);', '''memcpy(libUnit, u + kUnitLo, sizeof libUnit);
    memcpy(libUnit + (0x838 - kUnitLo), &::ships::controlsOf(u), 0x150);'''),
    ('u + kUnitLo + ring, 8', '&::ships::controlsOf(u).pending(), 8'),
    ('lib(sd::Mem{nullptr, 0}, Globals(), A(blk), dt);', '''const sd::Overlay orders{A(u) + 0x838, A(u) + 0x988, reinterpret_cast<uint8_t*>(&::ships::controlsOf(u))};
    lib(sd::Mem{nullptr, 0, &orders, 1}, Globals(), A(blk), dt);'''),
], ['lever_rates'])
ship_fields('physics_port/src/phy_port3.h', [
    ('e.rf(unit + 0x980)', '::ships::controlsOf(unit).throttle'),
    ('const i32 slot = (i32)e.r32(unit + 0x97C);', 'const auto& pending = ::ships::controlsOf(unit).pending();'),
    ('e.rf(unit + 0x83C + (u32)slot * 32u)', 'pending.rudder'),
    ('e.rf(unit + 0x838 + (u32)slot * 32u)', 'pending.throttle'),
    ('e.wf(unit + 0x83C + e.r32(unit + 0x97C) * 32u, prevRud);', '::ships::controlsOf(unit).pending().rudder = prevRud;'),
    ('e.wf(unit + 0x838 + e.r32(unit + 0x97C) * 32u, prevThr);', '::ships::controlsOf(unit).pending().throttle = prevThr;'),
], ['lever_rates'])
for header, base, fields in [('phy_port2', 'e.r32(h + 0x184)', '04'), ('phy_port2', 'u', '04'),
                             ('phy_port4', 'u', '0'), ('phy_flight1', 'u', '0')]:
    ship_fields('physics_port/src/' + header + '.h', [
        ('e.rf(' + base + ' + 0x98' + digit + ')', '::ships::controlsOf(' + base + ').' + ('rudder' if digit == '4' else 'throttle'))
        for digit in fields], [] if header == 'phy_port2' and base == 'u' else ['lever_rates'])

ship_fields('physics/hook/shipphys.cpp', [
    ('Field<' + kind + '>(L, 0x' + offset + ')', '::ships::leakState(L).' + member)
    for kind, offset, member in [('int', '14', 'count'), ('float', '08', 'mostPerSecond'), ('float', '0C', 'displacement'),
                                 ('uint8_t', '24', 'hasWater'), ('float', '28', 'waterSum'), ('float', '2C', 'leakSum'),
                                 ('float*', '18', 'leak'), ('float*', '1C', 'water'), ('float*', '20', 'places')]
] + [('fwrite(L + 0x24, 1, 1, g_trace); fwrite(L + 0x28, 4, 2, g_trace);',
      '''const auto& zones = ::ships::leakState(L);
    fwrite(&zones.hasWater, 1, 1, g_trace);
    fwrite(&zones.waterSum, 4, 1, g_trace);
    fwrite(&zones.leakSum, 4, 1, g_trace);''')], ['leak_curve'])

ship_fields('unit_entity/src/ue_more2.h', [
    ('e.r32(u + 0xFAC)', 'std::bit_cast<u32>(::ships::estimateOf(u).heading)'),
    ('e.r32(u + 0xFB0)', 'std::bit_cast<u32>(::ships::estimateOf(u).x)'),
    ('e.r32(u + 0xFB8)', 'std::bit_cast<u32>(::ships::estimateOf(u).z)'),
])

ship_fields('unit_entity/src/ue_l3_c.h', [
    ('if (const u32 cs = e.r32(s + 0xBD4))', 'if (const u32 cs = ::ships::wakeLock(s))'),
])

# The places a shell aims at (magazine, engine, rudder): they live in the repair orders of the ship.
ship_fields('physics_port/src/phy_port6_b81f980.h', [
    ('''    for (u32 j = 0; j < 3; ++j) {
        const u32 o = 0xA68 + 0x10 * j;
        for (u32 q = 0; q < 3; ++q) e.w32(s + o + 4 * q, e.r32(S + 0x34 + 4 * q));
        e.w8(s + o + 0xC, 0);
    }''', '''    auto& crew = ::ships::vehicleRepair(reinterpret_cast<const void*>(uintptr_t(s)));
    crew.resetSpots(e.rf(S + 0x34), e.rf(S + 0x38), e.rf(S + 0x3C));'''),
    ('u32 dst = 0, tmp = 0;', 'auto* const spot = crew.spotFor(i32(typ)); u32 tmp = 0;'),
    ('{ dst = 0xA68; tmp = S + 0x48; }', 'tmp = S + 0x48;'),
    ('{ dst = 0xA88; tmp = S + 0x14; }', 'tmp = S + 0x14;'),
    ('{ dst = 0xA78; tmp = S + 0x34; }', 'tmp = S + 0x34;'),
    ('if (dst) {', 'if (spot) {'),
    ('for (u32 q = 0; q < 3; ++q) e.w32(s + dst + 4 * q, e.r32(p + 4 * q));', '*spot = {e.rf(p), e.rf(p + 4), e.rf(p + 8), 1};'),
    ('e.w8(s + dst + 0xC, 1);', ''),
], ['repair_orders'])

# The small clocks of a unit: its last shots, the spread of the player's salvo, the time outside the map.
ship_fields('guns/src/guns_fire.h', [('e.rf(unit + 0x63C)', '::units::stateOf(unit).fire.spread')], ['unit_state'])
ship_fields('ai/planner/ports_ai_b6.h', [
    ('m.w32(u + 0x700, m.u32(::game::exe::var::gameTime));', 'auto& fire = ::units::stateOf(u).fire; fire.firedAt = m.f32(::game::exe::var::gameTime);'),
    ('m.w32(u + 0x708, x87_pass(m.u32(u + 0x700)));', 'fire.artilleryAt = fire.firedAt;'),
], ['unit_state'])
ship_fields('vfs_asset/src/vfsa_r4_5_arch.h', [('e.r32(s + kTv[k][0])', 'std::bit_cast<u32>(::units::savedTime(::units::stateOf(s), k))')], ['unit_state'])

# A unit that another machine moved smoothed its jump to the place it was sent (words 4A8-4DC). The game has no multiplayer since N1
# (MOD_CHANGES 588A80, 5993A0), so nothing fills those words: the fade, the adding and the stop keep only the copy of the pose at +4E0.
SUBST.append(('unit_entity' + chr(92) + 'src' + chr(92) + 'ue_l3_b.h', r'template <class R, class E> void entity_decay_impulse_952150\(E& e, u32 s, u32 amt\) \{.*?\n\}\n',
    'template <class R, class E> void entity_decay_impulse_952150(E&, u32, u32) {}   // no jump of another machine to fade (N1)\n'))
SUBST.append(('unit_entity' + chr(92) + 'src' + chr(92) + 'ue_l3_b.h', r'template <class R, class E> void entity_apply_impulse_pose_9580e0\(E& e, u32 s\) \{.*?\n\}\n',
    'template <class R, class E> void entity_apply_impulse_pose_9580e0(E& e, u32 s) {   // no jump of another machine to add (N1): the pose stays as it is\n'
    '    call_v(e, kMatrixCopy4x4X87, s + 0x4E0, {s + 0x74});                 // 9580F7\n}\n'))
SUBST.append(('unit_entity' + chr(92) + 'src' + chr(92) + 'ue_more.h', r'template <class E> void entity_reset_impulse_954580\(E& e, u32 s\) \{.*?\r?\n\}\r?\n',
    'template <class E> void entity_reset_impulse_954580(E& e, u32 s) {   // no jump of another machine to stop (N1)\n'
    '    call_v(e, kMatrixCopy4x4X87, s + 0x4E0, {s + 0x74});                // 954594\n}\n'))

# The clocks of a unit's damage (units::Clocks): its age, the look of the damage effects every 0.2 s, and the time after a failure.
ship_fields('app_core/src/appc_unit.h', [
    ('const float v728 = e.rf(s + 0x728);', 'auto& clocks = ::units::stateOf(s).clocks; const float v728 = clocks.failureSeconds;'),
    ('e.wf(s + 0x524, st<R>(dt + (R)e.rf(s + 0x524)));', 'clocks.age = st<R>(dt + (R)clocks.age);'),
    ('if (0.0f > t) e.w32(s + 0x728, 0); else e.wf(s + 0x728, t);', 'if (0.0f > t) clocks.failureSeconds = 0.0f; else clocks.failureSeconds = t;'),
    ('const float t2 = st<R>((R)e.rf(s + 0x6D8) - dt);', 'const float t2 = st<R>((R)clocks.effectCheck - dt);'),
    ('e.wf(s + 0x6D8, t2);', 'clocks.effectCheck = t2;'),
    ('e.w32(s + 0x6D8, ::game::exe::floatBits(0.2f));', 'clocks.effectCheck = 0.2f;'),
    ('if (e.rf(s + 0x364) > hf) {', 'if (clocks.healthSeen > hf) {'),
    ('if (!(e.rf(s + 0x364) > thr)) continue;', 'if (!(clocks.healthSeen > thr)) continue;'),
    ('e.wf(s + 0x364, hf);', 'clocks.healthSeen = hf;'),
], ['unit_state'])
ship_fields('unit_entity/src/ue_l3_b.h', [
    ('e.w32(s + 0x728, x87copy(e.r32(cls() + 0x190)));', '::units::stateOf(s).clocks.failureSeconds = fbits(x87copy(e.r32(cls() + 0x190)));'),
    ('e.w32(s + 0x728, x87copy(e.r32(cls() + 0x18C)));', '::units::stateOf(s).clocks.failureSeconds = fbits(x87copy(e.r32(cls() + 0x18C)));'),
    ('const float t = e.rf(s + 0x728);', 'const float t = ::units::stateOf(s).clocks.failureSeconds;'),
    ('if (e.rf(s + 0x728) > 0.0f) {', 'if (::units::stateOf(s).clocks.failureSeconds > 0.0f) {'),
    ('e.w32(s + 0x728, 0);', '::units::stateOf(s).clocks.failureSeconds = 0.0f;'),
], ['unit_state'])
ship_fields('unit_entity/src/ue_more2.h', [('e.rf(s + 0x728) > 0.0f) return;', '::units::stateOf(s).clocks.failureSeconds > 0.0f) return;')], ['unit_state'])
ship_fields('unit_entity/src/ue_msg.h', [
    ('const u32 f = x87copy(e.r32(s + 0x728));', 'const u32 f = bitsf(::units::stateOf(s).clocks.failureSeconds);'),
    ('        e.w32(s + 0x728, 0);\n        return 1;', '        ::units::stateOf(s).clocks.failureSeconds = 0.0f;\n        return 1;'),
], ['unit_state'])
ship_fields('b8/b8_entry2.cpp', [
    ('A(&s), F(unit + 0x728));', 'A(&s), ::units::stateOf(unit).clocks.failureSeconds);'),
    ('F(unit + 0x728) = 0.0f; break;', '::units::stateOf(unit).clocks.failureSeconds = 0.0f; break;'),
], ['unit_state'])

# The launches of a unit and the guns its captain forbids (units::Launch, UnitState::lockedWeapons).
ship_fields('weapon/src/weapon_more3.h', [
    ('if (eq(::game::exe::var::text::All)) { e.w8(unit + 0x634, 0); return; }', 'auto& locked = ::units::stateOf(unit).lockedWeapons;\n    if (eq(::game::exe::var::text::All)) { locked &= 0xFFFFFF00u; return; }   // the exe clears the low byte only'),
    ('if (eq(names[i])) { e.w32(unit + 0x634, e.r32(unit + 0x634) & masks[i]); return; }', 'if (eq(names[i])) { locked &= masks[i]; return; }'),
], ['unit_state'])
ship_fields('b8/b8_ported.cpp', [
    ('ship && (M(ship + 0x634) & 8)) fire = false;', 'ship && (::units::stateOf(ship).lockedWeapons & 8)) fire = false;'),
    ('fire = !ship || !(B(ship + 0x634) & 1);', 'fire = !ship || !(::units::stateOf(ship).lockedWeapons & 1);'),
], ['unit_state'])
ship_fields('dll/features/weapon64_gunners.h', [('return ship && (U(ship + 0x634) & group); }', 'return ship && (::units::stateOf(ship).lockedWeapons & group); }')], ['unit_state'])

# More readers of the launches and of the guns a captain forbids, in the ports (a gun's +3F0 is its unit; the ship HUD's +184 its unit; ed the player's unit).
ship_fields('weapon/src/weapon_more3.h', [('if (g3f0 != 0 && ((e.r32(g3f0 + 0x634) >> 2) & 1u) != 0)', 'if (g3f0 != 0 && ((::units::stateOf(g3f0).lockedWeapons >> 2) & 1u) != 0)')])
ship_fields('weapon/src/weapon_more5_e.h', [
    ('if (o == 0 || ((e.r32(o + 0x634) >> 3) & 1u) == 0) bl = 1;', 'if (o == 0 || ((::units::stateOf(o).lockedWeapons >> 3) & 1u) == 0) bl = 1;'),
    ('flag = (o != 0 && (e.r8(o + 0x634) & 1) != 0) ? 0u : 1u;', 'flag = (o != 0 && (::units::stateOf(o).lockedWeapons & 1) != 0) ? 0u : 1u;'),
], ['unit_state'])
ship_fields('guns/src/guns_aa.h', [('if (x != 0 && (e.r8(x + 0x634) & 1) != 0) fire = 0;', 'if (x != 0 && (::units::stateOf(x).lockedWeapons & 1) != 0) fire = 0;')], ['unit_state'])
ship_fields('guns/fast/guns_fast_env.h', [('cap = (x != 0 && (e.r8(x + 0x634) & 1) != 0) ? 1 : 0;', 'cap = (x != 0 && (::units::stateOf(x).lockedWeapons & 1) != 0) ? 1 : 0;')], ['unit_state'])
ship_fields('dll/features/weapon64_exe.h', [('if (carries && (B(carries + 0x634) & 1)) fire = false;', 'if (carries && (::units::stateOf(carries).lockedWeapons & 1)) fire = false;')], ['unit_state'])
ship_fields('physics_port/src/phy_port4.h', [
    ('e.w32(ed + 0x630, 0xFFFFFFFFu);', '::units::stateOf(ed).launch.lastSlot = -1;'),
    ('fu((float)(i32)e.r32(e.r32(s + 0x184) + 0x638))', 'fu((float)::units::stateOf(e.r32(s + 0x184)).launch.catapultStock)'),
], ['unit_state'])
ship_fields('lua_bindhot/include/bind_hot_core.h', [('const i32 n = static_cast<i32>(h.U32(e + 0x638));', 'const i32 n = ::units::stateOf(e).launch.catapultStock;')], ['unit_state'])

# The role owner layer (77EED0 .. 77E380) keeps its moved words in units::RoleState: one owner per unit, squadron, bomb or torpedo, made by its constructor.
ship_fields('unit_entity/src/ue_more2.h', [
    ('e.w32(s + 0x300, neg1e10);', 'e.w32(s + 0x300, neg1e10);\n    ::units::startRole(s);                                              // the owner of the moved words, with the values the lines above give them'),
    ('const float x = e.rf(u + 0x308);', 'const float x = ::units::roleOf(u).sellTime;'),
], ['role_state'])
ship_fields('physics_port/src/phy_flight1.h', [('const float v = e.rf(sq + 0x308);', 'const float v = ::units::roleOf(sq).sellTime;')], ['role_state'])
ship_fields('game_world/src/gw_world4.h', [('e.w32(m + 0x108, x87copy(e.r32(ent + 0x304)));', 'e.w32(m + 0x108, x87copy(bitsf(::units::roleOf(ent).cost)));')], ['role_state'])   # 766FC0: the create message carries the cost (77F0E0 sets it back)

# The last hit of a role owner (+2CC..+2EB) lives in units::RoleState::lastHit: written by 77CE60 after a hit with damage, read by the scores, the warnings and the saves.
ship_fields('unit_entity/src/ue_l3_e.h', [                              # 77CE60 Unit_RecordDamageAttribution
    ('e.w32(s + 0x2E4, e.r32(::game::exe::var::gameTime));', '::units::roleOf(s).lastHit.time = e.rf(::game::exe::var::gameTime);'),
    ('e.w32(s + 0x2D4, e.r32(e.r32(pr + 4) + 8));', '::units::roleOf(s).lastHit.weapon = (i32)e.r32(e.r32(pr + 4) + 8);'),
    ('e.w32(s + 0x2D0, e.r32(e.r32(pr + 0xCC) + 0x54));', '::units::roleOf(s).lastHit.attackerSide = (i32)e.r32(e.r32(pr + 0xCC) + 0x54);'),
    ('if ((i32)e.r32(s + 0x2E8) < 0) {\n                    e.w32(s + 0x2E8, 1);', 'if (::units::roleOf(s).lastHit.credit < 0) {\n                    ::units::roleOf(s).lastHit.credit = 1;'),
    ('if (c && c != e.r32(pr + 0xAC)) e.w32(s + 0x2E8, 0);', 'if (c && c != e.r32(pr + 0xAC)) ::units::roleOf(s).lastHit.credit = 0;'),
    ('e.w32(s + 0x2CC, k);', '::units::roleOf(s).lastHit.attackerCategory = (i32)k;'),
    ('e.w32(s + 0x2D8, b);', '::units::roleOf(s).lastHit.player = b;'),
    ('e.w32(s + 0x2DC, e.r32(pr + 0x1C));', '::units::roleOf(s).lastHit.owner = e.r32(pr + 0x1C);'),
    ('e.w32(s + 0x2DC, e.r32(w + cat * 4 + 0x1AC));', '::units::roleOf(s).lastHit.owner = e.r32(w + cat * 4 + 0x1AC);'),
    ('e.w32(s + 0x2DC, loc);', '::units::roleOf(s).lastHit.owner = loc;'),
    ('e.r32(s + 0x2D8) > 7', '::units::roleOf(s).lastHit.player > 7'),
    ('if (r) e.w32(s + 0x2D8, e.r32(r + 0x180));', 'if (r) ::units::roleOf(s).lastHit.player = e.r32(r + 0x180);'),
    ('e.w16(s + 0x2E0, e.r16(e.r32(pr + 0xAC) + 0x174));', '::units::roleOf(s).lastHit.attackerNumber = e.r16(e.r32(pr + 0xAC) + 0x174);'),
    ('e.w32(s + 0x2D8, e.r32(pr + 0x1C));', '::units::roleOf(s).lastHit.player = e.r32(pr + 0x1C);'),
    ('e.w32(s + 0x2CC, 0xC);', '::units::roleOf(s).lastHit.attackerCategory = 0xC;'),
    ('e.w32(t + 0x2D8, e.r32(pr + 0x1C));', '::units::roleOf(t).lastHit.player = e.r32(pr + 0x1C);'),
], ['role_state'])
ship_fields('game_world/src/gw_world4.h', [                             # 77FAD0: the player of the last hit comes from the save through a word of our own
    ('call_v(e, ::game::exe::fn::saved::readField, R, {0u, ::game::exe::var::text::lastBantoPlayerIndex, 1u, s + 0x2D8});',
     '{ const u32 player = e.local(4); e.w32(player, ::units::roleOf(s).lastHit.player);\n        call_v(e, ::game::exe::fn::saved::readField, R, {0u, ::game::exe::var::text::lastBantoPlayerIndex, 1u, player});\n        ::units::roleOf(s).lastHit.player = e.r32(player); }'),
])
ship_fields('mission_rules/src/mr_rules3.h', [('e.r32(u + 0x2D8)', '::units::roleOf(u).lastHit.player')], ['role_state'])   # 9813A0 (twice: the unit, then its attacker)
ship_fields('mission_rules/src/mr_rules5_warn_a.h', [('e.r32(X + 0x2D8)', '::units::roleOf(X).lastHit.player')], ['role_state'])   # 9744C0

# The attacker of the last hit (the TargetWatcher at +2B0: +2C4 the attacker, +2C8 his id) lives in units::RoleState::lastHit with a host watcher of the observer
# registry (DESIGN H1 12 B3, own/ships/role_attacker.cpp). An exe function that wants the watcher itself gets a guest copy that is not registered.
ship_fields('unit_entity/src/ue_l3_e.h', [                              # 77CE60: 77CC80 on the owner, from the shot's watcher (+98)
    ('const u32 c = e.r32(s + 0x2C4);', 'const u32 c = ::units::attackerOf(s);'),
    ('call_v(e, ::game::exe::fn::ships::AttributionRef_Assign, s + 0x2B0, {pr + 0x98});', '::units::takeAttacker(s, pr + 0x98);'),
    ('call_v(e, ::game::exe::fn::ships::AttributionRef_Assign, t + 0x2B0, {pr + 0x98});', '::units::takeAttacker(t, pr + 0x98);'),
], ['role_state'])
ship_fields('game_world/src/gw_world4.h', [                             # 77FAD0: the save's "id" read into a guest watcher, then taken (its own link goes)
    ('call_v(e, ::game::exe::fn::other::BSP_SaveReader_ReadUnitHandle, s + 0x2B0, {R});',
     '{ const u32 w = e.local(0x1C); ::units::attackerWatcherAt(w, s);\n        call_v(e, ::game::exe::fn::other::BSP_SaveReader_ReadUnitHandle, w, {R});\n        ::units::adoptAttacker(s, w); }'),
])
ship_fields('mission_rules/src/mr_rules3.h', [                          # 9813A0: the warning copies the watcher (and registers its copy itself)
    ('call_v(e, ::game::exe::fn::other::BSP_ObserverMember9348_CopyConstruct, O, {u + 0x2B0});', 'const u32 uw = e.local(0x1C); ::units::attackerWatcherAt(uw, u);\n    call_v(e, ::game::exe::fn::other::BSP_ObserverMember9348_CopyConstruct, O, {uw});'),
    ('const u16 oid = e.r16(u + 0x2B0 + 0x18);', 'const u16 oid = ::units::roleOf(u).lastHit.attackerId;'),
    ('const u32 c = e.r32(u + 0x2C4);', 'const u32 c = ::units::attackerOf(u);'),
    ('att = e.r32(u + 0x2C4);', 'att = ::units::attackerOf(u);'),
])
ship_fields('mission_rules/src/mr_rules5_warn_a.h', [                   # 9744C0
    ('const u32 c = e.r32(X + 0x2C4);', 'const u32 c = ::units::attackerOf(X);'),
    ('att = e.r32(X + 0x2C4);', 'att = ::units::attackerOf(X);'),
])

# The spawn request of a role owner (+28C) lives in units::RoleState::spawnRequest: set by the spawn request (9483D0) or the create message (77F0E0).
ship_fields('game_world/src/gw_world4.h', [('e.w32(m + 0x40, e.r32(ent + 0x28C));', 'e.w32(m + 0x40, (u32)::units::roleOf(ent).spawnRequest);')])   # 766FC0: the create message carries it
ship_fields('game_world/src/gw_world3.h', [('if (sm && e.r32(ent + 0x28C) != 0)', 'if (sm && ::units::roleOf(ent).spawnRequest != 0)')], ['role_state'])   # 77EC20

# The player command of a role owner (+290, "hasPlrCmd", a byte) lives in units::RoleState::playerCommand: cleared by the script's SetAiControl (8A91B0), kept by the saves.
ship_fields('game_world/src/gw_world4.h', [                             # 77FAD0: the byte comes from the save through a word of our own (readField kind 3 writes one byte)
    ('call_v(e, ::game::exe::fn::saved::readField, R, {0u, ::game::exe::var::text::hasPlrCmd, 3u, s + 0x290});',
     '{ const u32 command = e.local(4); e.w8(command, ::units::roleOf(s).playerCommand);\n        call_v(e, ::game::exe::fn::saved::readField, R, {0u, ::game::exe::var::text::hasPlrCmd, 3u, command});\n        ::units::roleOf(s).playerCommand = e.r8(command); }'),
])

# The unit group of a role owner (+284, a UnitGroup pointer) lives in units::RoleState::group: set by UnitGroup_InitWithLeader / AddMember / ReadSceneFields
# (70D7B0, 70EF30, 70E620) and the load (77FAD0), cleared by DetachMember / HandOverLeadership (70E4C0, 77BD70). The constructor 77EED0 writes the shell's 0,
# which is the owner's own value at birth.
ship_fields('game_world/src/gw_world4.h', [                             # 77FAD0: the formation of the save, 766FC0: the create message carries it
    ('if (e.r32(s + 0x284) == 0) call_v(e, ::game::exe::fn::other::BSP_UnitGroup_CreateForLeader, s, {});', 'if (::units::roleOf(s).group == 0) call_v(e, ::game::exe::fn::other::BSP_UnitGroup_CreateForLeader, s, {});'),
    ('e.w32(e.r32(s + 0x284) + 0x4FC, e.r8(d + 0xCA));', 'e.w32(::units::roleOf(s).group + 0x4FC, e.r8(d + 0xCA));'),
    ('call_v(e, ::game::exe::fn::unitGroup::applyFormationShape, e.r32(s + 0x284), {(u32)e.r8(d + 0xCB)});', 'call_v(e, ::game::exe::fn::unitGroup::applyFormationShape, ::units::roleOf(s).group, {(u32)e.r8(d + 0xCB)});'),
    ('const u32 rec = call_i(e, ::game::exe::fn::formation::stationOf, e.r32(s + 0x284), {s});', 'const u32 rec = call_i(e, ::game::exe::fn::formation::stationOf, ::units::roleOf(s).group, {s});'),
    ('if (e.r32(e.r32(s + 0x284) + 0x4FC) == 0x18) {', 'if (e.r32(::units::roleOf(s).group + 0x4FC) == 0x18) {'),
    ('e.w32(s + 0x284, call_i(e, ::game::exe::fn::ai::UnitGroup_CreateFromScene, R, {}));', '::units::roleOf(s).group = call_i(e, ::game::exe::fn::ai::UnitGroup_CreateFromScene, R, {});'),
    ('const u32 g = e.r32(ent + 0x284);', 'const u32 g = ::units::roleOf(ent).group;'),
])
ship_fields('unit_entity/src/ue_l3_c.h', [                              # 8196B0: the group's leader and members follow a relocated leader
    ('const u32 grp = e.r32(s + 0x284);', 'const u32 grp = ::units::roleOf(s).group;'),
    ('const i32 n = (i32)e.r32(e.r32(s + 0x284) + 0x4F8);', 'const i32 n = (i32)e.r32(::units::roleOf(s).group + 0x4F8);'),
    ('l3c_ci(e, ::game::exe::fn::unitGroup::memberAt, e.r32(s + 0x284), {(u32)i});', 'l3c_ci(e, ::game::exe::fn::unitGroup::memberAt, ::units::roleOf(s).group, {(u32)i});'),
], ['role_state'])
ship_fields('physics_port/src/phy_port2.h', [('e.r32(e.r32(h + 0x184) + 0x284) == 0', '::units::roleOf(e.r32(h + 0x184)).group == 0')], ['role_state'])   # 64A960: the formation icon of the ship screen
ship_fields('physics_port/src/phy_port3.h', [('e.r32(e.r32(b + 0x3FC) + 0x284)', '::units::roleOf(e.r32(b + 0x3FC)).group')], ['role_state'])   # copy of 9DE5B0 (own/ai/ship_heading.cpp runs there)
ship_fields('planner/ports_ai_core.h', [('uint32_t f = m.u32(t + 0x284);', 'uint32_t f = ::units::roleOf(t).group;')], ['role_state'])   # 7788D0 FormationLeader, 7788B0 IsFormationFollower
ship_fields('lua_binding/include/lua_binding_t4_ent.h', [('h.U32(e + 0x284)', '::units::roleOf(e).group')], ['role_state'])   # copies of 88FFD0, 8AA560 (own lua_cpp.cpp, script/placing.cpp run there)

# The visibility of a role owner (+2F0 forced by the script, +2F4 now, +2F8 the target) lives in units::RoleState: the sight code sets the target (779C60),
# 956600 moves the visibility toward it at 0.5 a second, the draw (6FF270, 6FF2F0) reads it. The constructor 77EED0 writes the shell's 0s, the owner's own values at birth.
ship_fields('app_core/src/appc_unit.h', [                               # 956600 UnitInstance_UpdateTimers
    ('const float a = e.rf(s + 0x2F4);', '::units::RoleState& role = ::units::roleOf(s); const float a = role.visibility;'),
    ('const float b = e.rf(s + 0x2F8);', 'const float b = role.visibilityTarget;'),
    ('e.wf(s + 0x2F4, st<R>((R)a + dt * (R)0.5));', 'role.visibility = st<R>((R)a + dt * (R)0.5);'),
    ('const float v = e.rf(s + 0x2F4);', 'const float v = role.visibility;'),
    ('if (0.0f > v) e.w32(s + 0x2F4, 0);', 'if (0.0f > v) role.visibility = 0.0f;'),
    ('else if (v > e.rf(s + 0x2F8)) e.w32(s + 0x2F4, x87copy(e.r32(s + 0x2F8)));', 'else if (v > role.visibilityTarget) role.visibility = fbits(x87copy(bitsf(role.visibilityTarget)));'),
    ('else e.wf(s + 0x2F4, v);', 'else role.visibility = v;'),
    ('e.wf(s + 0x2F4, st<R>((R)a - dt * (R)0.5));', 'role.visibility = st<R>((R)a - dt * (R)0.5);'),
    ('e.call(::game::exe::fn::other::BSP_Math_ClampInPlace, s + 0x2F4, &one, 1, RET_VOID, s + 0x2F8);',
     'if (role.visibilityTarget > role.visibility) role.visibility = role.visibilityTarget;   // BSP_Math_ClampInPlace 415690 (value, low = the target, high = 1)\n'
     '        else if (role.visibility > fbits(e.r32(one))) role.visibility = fbits(e.r32(one));'),
    ('(e.r8(::game::exe::var::showsAll) || e.r8(s + 0x2F0))', '(e.r8(::game::exe::var::showsAll) || role.forcedVisible)'),
    ('else val = e.rf(s + 0x2F4) > 0.5f ? 0x3F800000u : 0u;', 'else val = role.visibility > 0.5f ? 0x3F800000u : 0u;'),
    ('val = x87copy(e.r32(s + 0x2F4));', 'val = x87copy(bitsf(role.visibility));'),
], ['role_state'])
ship_fields('unit_entity/src/ue_unit.h', [                              # 6FF270 UnitInstance_GetIntensityScale (8255B0 runs it too)
    ('if (e.r8(kForceFullIntensity) != 0 || e.r8(u + 0x2F0) != 0) return 0x3F800000u;', 'if (e.r8(kForceFullIntensity) != 0 || ::units::roleOf(u).forcedVisible != 0) return 0x3F800000u;'),
    ('return e.r32(u + 0x2F4);', 'return bitsf(::units::roleOf(u).visibility);'),
], ['role_state'])
ship_fields('unit_entity/src/ue_l3_e.h', [                              # 6FF2F0 DummyShot_BindOwnerCommand: the shot is seen as the unit that fired it (u, a role owner up its ancestors)
    ('e.w32(s - 0x1C, (e.r8(::game::exe::var::showsAll) || e.r8(u + 0x2F0)) ? 0x3F800000u : e.r32(u + 0x2F4));',     # s - 0x1C / - 0x18: the shot's own +2F4 / +2F8 (s = shot + 0x310)
     '::units::roleOf(s - 0x310).visibility = fbits((e.r8(::game::exe::var::showsAll) || ::units::roleOf(u).forcedVisible) ? 0x3F800000u : bitsf(::units::roleOf(u).visibility));'),
    ('e.w32(s - 0x18, (!e.r8(::game::exe::var::showsAll) && !e.r8(u + 0x2F0)) ? e.r32(u + 0x2F8) : 0x3F800000u);',
     '::units::roleOf(s - 0x310).visibilityTarget = fbits((!e.r8(::game::exe::var::showsAll) && !::units::roleOf(u).forcedVisible) ? bitsf(::units::roleOf(u).visibilityTarget) : 0x3F800000u);'),
], ['role_state'])
ship_fields('unit_entity/src/ue_l3_e.h', [                              # 77B0C0 Unit_SetReconLevel: through the base at +1E4 (s = unit + 0x1E4): s + 0x114 / 0x118 / 0x11C = +2F8 / +2FC / +300
    ('if (slot == e.r32(cur + 0x28)) e.w32(s + 0x114, (i32)lvl >= 2 ? 0x3F800000u : 0u);', 'if (slot == e.r32(cur + 0x28)) ::units::roleOf(unit).visibilityTarget = (i32)lvl >= 2 ? 1.0f : 0.0f;'),
    ('e.w32(s + 0x11C, e.r32(::game::exe::var::gameTime));', '::units::roleOf(unit).bestTime = e.rf(::game::exe::var::gameTime);'),
    ('if ((i32)lvl > 0) e.w32(s + 0x118, lvl);', 'if ((i32)lvl > 0) ::units::roleOf(unit).bestLevel = (i32)lvl;'),
], ['role_state'])
ship_fields('unit_entity/src/ue_more2.h', [                             # 811AB0: through the second base (s = unit + 0x310): the sell time (+308) and the visibility target (s - 0x18 = +2F8)
    ('if ((R)e.rf(::game::exe::var::gameTime) + (R)2.0 > (R)x) e.w32(s - 0x18, 0);', 'if ((R)e.rf(::game::exe::var::gameTime) + (R)2.0 > (R)x) ::units::roleOf(u).visibilityTarget = 0.0f;'),
], ['role_state'])
