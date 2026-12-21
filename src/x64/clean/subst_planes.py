# Bind the existing C++ ports to the same owners as the plane rows.
def plane_fields(path, header, changes):
    path = path.replace('/', chr(92))
    SUBST.append((path, r'\A', '#include "own/planes/' + header + '.h"\n'))
    for old, new in changes:
        SUBST.append((path, re.escape(old), new))


plane_fields('ai/planner/ports_ai_core.h', 'squadron_record', [
    ('m.u32(t + 0x3D0)', '::game::planes::rosterAt(t).wordAt(0)'),
])
plane_fields('ai/planner/ports_ai_b4.h', 'squadron_record', [
    ('m.u32(u + 0x3D0)', '::game::planes::rosterAt(u).wordAt(0)'),
])
plane_fields('b8/b8_ported.cpp', 'squadron_record', [
    ('M<i32>(self + 0x3CC)', '::game::planes::rosterAt(self).count'),
    ('M(self + 0x3D0 + i * 4)', '::game::planes::rosterAt(self).wordAt(i)'),
])
plane_fields('features/ai_clean_flight.cpp', 'squadron_record', [
    ('links.squadron->followValue3E8 = state->value8C;',
     'links.squadron->followValue3E8 = state->value8C; ::game::planes::recordOf(reinterpret_cast<const ::game::planes::Squadron*>(static_cast<Squadron*>(links.squadron))).roster.setWord(6, std::bit_cast<std::uint32_t>(state->value8C));'),
    ('for (int32_t i = 0; i < squadron->planeCount; ++i) add(squadron->planes[i]);',
     'for (auto* other : ::game::planes::rosterOf(reinterpret_cast<const ::game::planes::Squadron*>(squadron))) add(reinterpret_cast<Plane*>(other));'),
])
plane_fields('physics_port/src/phy_port3.h', 'squadron_record', [
    ('e.r32(s + 0x3CC)', 'static_cast<u32>(::game::planes::rosterAt(s).count)'),
])
plane_fields('physics_port/src/phy_port2.h', 'airframe', [
    ('e.rf(p + 0xC14)', '::game::planes::statusAt(p).wreckSeconds'),
    ('e.wf(p + 0xC14, -1.0f);', '::game::planes::statusAt(p).wreckSeconds = -1.0f;'),
    ('e.r32(p + 0x900)', 'static_cast<u32>(::game::planes::statusAt(p).state)'),
    ('e.r8(p + 0x904)', '::game::planes::statusAt(p).isLanding'),
])
plane_fields('weapon/src/weapon_more5_f.h', 'airframe', [
    ('e.wf(a + 0xE8C, 0.0f);', 'e.wf(a + 0xE8C, 0.0f); ::game::planes::statusAt(a).commandTime = 0.0f;'),
])

# The pose between two steps, the axes of a plane flown elsewhere, the lift-off: angles, samples and speeds come from the owners.
plane_fields('physics_port/src/phy_flight1.h', 'airframe', [
    ('std::cos(e.rf(pl + 0xC64)), s = std::sin(e.rf(pl + 0xC68))',
     'std::cos(::game::planes::airframeAt(pl).attitude.pitch), s = std::sin(::game::planes::airframeAt(pl).attitude.roll)'),
    ('e.w32(p + 0x9E8, e.r32(p + 0x8AC));', 'const auto& h = ::game::planes::samplesAt(p); e.wf(p + 0x9E8, h.pitch.value);'),
    ('e.w32(p + 0x9F0, e.r32(p + 0x8DC));', 'e.wf(p + 0x9F0, h.power.value);'),
    ('e.w32(p + 0x9EC, e.r32(p + 0x8C4));', 'e.wf(p + 0x9EC, h.roll.value);'),
    ('e.w32(p + 0x9E4, e.r32(p + 0x894));', 'e.wf(p + 0x9E4, h.yaw.value);'),
    ('e.w32(s + 0x6D8, x87copy(e.r32(s + 0x59C)));', 'const auto& h = ::game::planes::samplesAt(base); e.wf(s + 0x6D8, h.pitch.value);'),
    ('e.w32(s + 0x6E0, x87copy(e.r32(s + 0x5CC)));', 'e.wf(s + 0x6E0, h.power.value);'),
    ('e.w32(s + 0x6DC, x87copy(e.r32(s + 0x5B4)));', 'e.wf(s + 0x6DC, h.roll.value);'),
    ('e.w32(s + 0x6D4, x87copy(e.r32(s + 0x584)));', 'e.wf(s + 0x6D4, h.yaw.value);'),
    ('const u32 mode = e.r32(s + 0x5F0);', 'const u32 mode = static_cast<u32>(::game::planes::statusAt(base).state);'),
])
SUBST.append(('physics_port\\src\\phy_flight1.h', r'\A', '#include "own/planes/history.h"\n'))
plane_fields('features/plane_law.h', 'airframe', [
    ('M<u8>(unit + 0x904)', '::game::planes::statusAt(unit).isLanding'),
    ('M<float>(unit + 0x908)', '::game::planes::statusAt(unit).stateSeconds'),
    ('M<float>(unit + 0xC64)', '::game::planes::airframeAt(unit).attitude.pitch'),
    ('M<float>(unit + 0xC68)', '::game::planes::airframeAt(unit).attitude.roll'),
])

# 7CDF20: the loadout from the mission and the racks found on the plane go into the owner, too (the word watch found the owner behind).
plane_fields('physics_port/src/phy_port4.h', 'airframe', [
    ('            e.w32(s + 0xC54, cnt);\n', '            ::game::planes::setLoadout(reinterpret_cast<void*>(std::uintptr_t(s)), cnt);\n'),
    ('        e.w32(s + 0xC54, e.r32(r + 0x124));\n', '        ::game::planes::setLoadout(reinterpret_cast<void*>(std::uintptr_t(s)), e.r32(r + 0x124));\n'),
    ('            const u32 i = e.r32(s + 0x994);\n            e.w32(s + i * 4 + 0x974, m);\n            e.w32(s + 0x994, e.r32(s + 0x994) + 1);\n',
     '            ::game::planes::addRack(reinterpret_cast<void*>(std::uintptr_t(s)), reinterpret_cast<void*>(std::uintptr_t(m)));\n'),
])
