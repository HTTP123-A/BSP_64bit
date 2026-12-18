// ue_sensor.h - sensor detection of the unit_entity port (port_unit_entity_1211, 11/12/2026). CHUA THU trong game.
// Translated from bsp_vanilla.exe (capstone, asm/lin/00804350.asm).
#pragma once
#include "ue_unit.h"

namespace ue {

constexpr u32 kModifiersOn = ::game::exe::var::modifiersOn;            // byte
constexpr u32 kGameplayModifiers = ::game::exe::var::modifiers;      // GameplayModifiers*
constexpr u32 kModifiersProductForUnit = ::game::exe::fn::sea::modifierProduct;   // thiscall(mods)(kind, unit) ret 8 -> st0
constexpr u32 kCrtAtan2 = ::game::exe::fn::libcrt::atan2;               // _CIatan2: st1 = y, st0 = x -> st0 (port: std::atan2)
constexpr u32 kSubtractWrappedAngle = ::game::exe::fn::math::turnBetween;   // stdcall(a, b) ret 8 -> st0 = wrap(a - b)

// ---------------------------------------------------------------- 00804350 BSP_Unit_SensorsDetectUnit
// ECX = observer, EDX = target, stack mask (bit per sensor kind); al = 1 when a sensor of the observer class table
// ([cls+B4h], 7 x 7 cells of 12 bytes, row stride 60h, each a vector of 1Ch-byte sensors) sees the target:
// (dx^2 + dz^2) / ((m^2 * f) * q^2) / s <= range^2 (s = qq'^2 for row 4, else 1), kind bit set in mask, and either
// omnidirectional ([+18h] == 0) or |wrap(atan2(dx, dz) - heading)| <= half arc [+14h].
// m = gameplay modifier 0Ch for the observer (when enabled), f = target class [+B8h] when the target is kind 5,
// q / q' = [[game+21C4h]+74h / +78h].
template <class R, class E>
u32 unit_sensors_detect_804350(E& e, u32 self, u32 tgt, u32 mask) {
    const u32 cls = e.r32(self + 0x538);
    const u32 tbl = e.r32(cls + 0xB4);
    if (!tbl) return 0;                                                 // 80437D
    const u32 k = call_i(e, vfn(e, tgt, 0x5C), tgt, {5}) & 0xFF;        // 80438C
    const float f = k ? fbits(e.r32(e.r32(tgt + 0x538) + 0xB8)) : 1.0f; // 80439E movss / 8043B4
    float m = 1.0f;                                                     // 8043E0
    if (e.r8(kModifiersOn) != 0 && e.r32(e.r32(kGameplayModifiers) + 0x118) != 0)   // 8043BA / 8043C9
        m = (float)(R)call_d(e, kModifiersProductForUnit, e.r32(kGameplayModifiers), {0x0C, self});   // 8043D5 / fstp
    const u32 sc = e.r32(e.r32(kGame) + 0x21C4);
    const float q = fbits(x87copy(e.r32(sc + 0x74)));                   // 8043F9 fld / fstp
    const float mm = st<R>((R)m * (R)m);                                // 80440A fmulp st2
    const float mmf = st<R>((R)mm * (R)f);                              // 804416
    const float qq = st<R>((R)q * (R)q);                                // 804424
    const float r2 = st<R>((R)mmf * (R)qq);                             // 80442C
    if (e.r8(tgt + 0xC8) == 0) call_v(e, kEntityPoseRefreshWorld, tgt, {});    // 804438
    const u32 tx = e.r32(tgt + 0xFC), tz = e.r32(tgt + 0x104);          // movss
    if (e.r8(self + 0xC8) == 0) call_v(e, kEntityPoseRefreshWorld, self, {});  // 804464
    const float sx = fbits(x87copy(e.r32(self + 0xFC))), sz = fbits(x87copy(e.r32(self + 0x104)));
    const float dx = st<R>((R)fbits(tx) - (R)sx);                      // 804483
    const float dz = st<R>((R)fbits(tz) - (R)sz);                      // 80448F
    const float dzz = st<R>((R)dz * (R)dz);                             // 8044A1
    const float dxx = st<R>((R)dx * (R)dx);                             // 8044AF
    const float d2 = st<R>((R)dzz + (R)dxx);                            // 8044B7
    const float ratio = st<R>((R)d2 / (R)r2);                           // 8044C7
    for (u32 i = 0; i < 7; ++i) {                                       // 8045F8
        for (u32 j = 0; j < 7; ++j) {                                   // 8045E8
            float s = 1.0f;
            if (i == 4) {                                               // 8044DD cmp edx, 4
                const float q2 = fbits(x87copy(e.r32(e.r32(e.r32(kGame) + 0x21C4) + 0x78)));
                s = st<R>((R)q2 * (R)q2);                               // 804517 fmul st0, st0
            }
            const u32 cell = tbl + 0x60 * i + 0xC * j + 8;              // 8044EA edi
            for (u32 el = e.r32(cell); el != e.r32(cell) + e.r32(cell + 4) * 0x1C; el += 0x1C) {   // 80451D / 8045D6
                const double thr = (double)(R)((R)ratio / (R)s);        // 804536 fdiv; fstp qword
                if (thr > (double)e.rf(el + 4)) continue;               // 804549 fcompi; ja
                if (!(mask & (1u << (e.r32(el + 0x10) & 31)))) continue;   // 804557 shl; test
                if (e.r8(el + 0x18) == 0) return 1;                     // 804560
                const float h = (float)(R)call_d(e, vfn(e, self, 0x50), self, {});   // 804573 / fstp
                const float ang = (float)std::atan2((double)dx, (double)dz);        // 804589 _CIatan2 / fstp
                const float d = (float)(R)call_d(e, kSubtractWrappedAngle, 0, {bitsf(ang), x87copy(bitsf(h))});   // 80459A
                const float ad = fbits(bitsf(d) & 0x7FFFFFFFu);         // 8045AA and
                if (!(ad > e.rf(el + 0x14))) return 1;                  // 8045B8 fcompi; jbe
            }
        }
    }
    return 0;
}

}  // namespace ue
