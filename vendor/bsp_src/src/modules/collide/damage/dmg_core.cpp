// dmg_core.cpp - xem dmg_core.h
#include "dmg_core.h"
#include <cfloat>

namespace dmg {

float hull_damage(const Legacy32_HitRecord& r, float armour_scaled, const HitContext& c) {
    // (b * ownerMod - armourScaled) * s ; khong kep o 0
    const float b = c.owner_mod_dmg * r.hull_base;   // 0x470598: fld mod; fmul b (chi khi co chu; *1 la dung bit)
    const float d = b - armour_scaled;
    return d * c.weapon_scale;
}

float part_damage(const Legacy32_HitRecord& r, const Legacy32_PartHit& e, float armour_scaled, const HitContext& c) {
    // 0x4705C0: bm = mod*b (chi khi co chu); f = 1 - d/R (fdiv, fsubr); bo qua suy giam: f > 0 -> 1
    // v = f*bm - giap; NaN / <= 0 -> +0 (jbe); tra v*s
    const float bm = c.owner_mod_dmg * r.part_base;
    const float q = e.distance / r.radius;
    float f = 1.0f - q;
    if (r.ignore_falloff && f > 0.0f) f = 1.0f;
    const float fb = f * bm;
    float v = fb - armour_scaled;
    if (!(v > 0.0f)) v = 0.0f;
    return v * c.weapon_scale;
}

HandleResult handle_hit(Legacy32_HitRecord& r, const Legacy32_PartHit* parts, const UnitArmour& u, const HitContext& c) {
    HandleResult o;
    if (r.hull_segment != -1) {
        const float armour = (u.has_alt && r.pos[1] < 0.0f) ? u.alt_armour : u.armour;   // 0x8777F8: +0Ch < 0
        o.hull = hull_damage(r, armour * u.armour_mod, c);
        if (0.0f < o.hull) { r.applied = o.hull; o.hull_applied = true; ++o.add_damage_calls; o.applied += o.hull; }
    }
    float best = -FLT_MAX;                              // 0xD7A244
    int idx = -1;
    for (int i = 0; parts && i < r.part_count; ++i) {
        if (parts[i].part == -1) continue;
        const float armour = parts[i].kind == 4 ? u.alt_armour : u.armour;
        const float v = part_damage(r, parts[i], armour * u.armour_mod, c);
        if (v > best) { best = v; idx = i; }
    }
    o.best_part = idx; o.best = idx >= 0 ? best : 0.0f;
    if (idx >= 0 && best > 0.0f) { r.applied = best; o.part_applied = true; ++o.add_damage_calls; o.applied += best; }
    return o;
}

}  // namespace dmg

// C API cho harness (ctypes) va adapter. DMG_NO_CAPI: bo (hook dmgq gop file nay vao bsp_ultra.dll, khong export)
#ifndef DMG_NO_CAPI
extern "C" {
#ifdef _WIN32
#define DMG_API __declspec(dllexport)
#else
#define DMG_API __attribute__((visibility("default")))
#endif
DMG_API float dmg_hull_470510(const Legacy32_HitRecord* r, float armour, float s, float mod) {
    dmg::HitContext c; c.weapon_scale = s; c.owner_mod_dmg = mod; return dmg::hull_damage(*r, armour, c);
}
DMG_API float dmg_part_4705c0(const Legacy32_HitRecord* r, const Legacy32_PartHit* e, float armour, float s, float mod) {
    dmg::HitContext c; c.weapon_scale = s; c.owner_mod_dmg = mod; return dmg::part_damage(*r, *e, armour, c);
}
DMG_API unsigned dmg_sizeof_record() { return sizeof(Legacy32_HitRecord); }
}
extern "C" DMG_API int dmg_handle_8777d0(Legacy32_HitRecord* r, const Legacy32_PartHit* parts, float armour, float alt_armour,
                                         int has_alt, float armour_mod, float s, float owner_mod, float* calls) {
    dmg::UnitArmour u; u.armour = armour; u.alt_armour = alt_armour; u.has_alt = has_alt != 0; u.armour_mod = armour_mod;
    dmg::HitContext c; c.weapon_scale = s; c.owner_mod_dmg = owner_mod;
    const dmg::HandleResult o = dmg::handle_hit(*r, parts, u, c);
    int n = 0;
    if (o.hull_applied) calls[n++] = o.hull;
    if (o.part_applied) calls[n++] = o.best;
    return n;
}
#endif  // DMG_NO_CAPI
