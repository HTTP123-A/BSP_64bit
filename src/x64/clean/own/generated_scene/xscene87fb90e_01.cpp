// xscene87fb90e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xscene87fb90e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene87fb90e {
namespace {
// 87FB90
s32 Landscape_ForwardLocalNormal(Landscape* self, s32 arg1, float x2, float x3) {
    callVirtual(self->field_3D0.get(), 13, {arg1, x2, x3});
    return arg1;
}

// 87FC30
s32 Landscape_ForwardLocalGridToWorldXZ(Landscape* self, s32 out, float a, float b) {
    callVirtual(self->field_3D0.get(), 7, {out, a, b});
    return out;
}

// 87FC60
float Landscape_HeightAtWorldOrDefault(Landscape* self, Object_5* xz) {
    if (!self->field_3D0) return -1.0f;
    return callVirtualFloat(self->field_3D0.get(), 11, {xz->field_0, xz->field_4});
}

// 880CD0
void Landscape_Teardown(Landscape* self) {
    auto* p = !self ? nullptr : &self->field_1E4;
    exe::SpatialIndex_DetachNode(exe::SpatialIndex_GetSingleton(self), p);
    exe::AvoidZoneRegistry_ResetLayers(exe::AvoidZoneRegistry_GetSingleton(0));
    self->field_2DC = 0;
}

// 880D10
void LandscapePatch_EmitInteriorIndices(LandscapePatch* self, s32 res) {
    Object_9 local2{};
    local2.field_0 = res;
    const s32 value_0 = local2.field_0;
    const s32 value = 32 / value_0;
    s32 value_4 = value_0 - 1;
    Object_9 local{};
    local.field_4 = value_4;
    if (value_4 > 1) {
        s32 value2 = value_4 - 1;
        s32 value3 = value;
        s32 value4{};
        s32 value5{};
        s32 value6{};
        for (;;) {
            if (value_4 > 1) {
                const s32 value7 = u16(u16(value3 * 32) + value3);
                const s32 value8 = value3 + value;
                const s32 value9 = u16(u16(value8 * 32) + value8);
                auto* patchIndexList = &self->field_3F4;
                s32 value10 = value_4 - 1;
                s32 value_02 = value;
                for (;;) {
                    local2.field_0 = u16(value7 + value_02);
                    exe::PatchIndexList_Push(patchIndexList, &local2);
                    value5 = value + value_02;
                    local2.field_0 = value5;
                    local.field_0 = u16(u16(value5) + value7);
                    exe::PatchIndexList_Push(patchIndexList, &local);
                    value6 = u16(value_02 + value9);
                    local.field_0 = u16(value6);
                    exe::PatchIndexList_Push(patchIndexList, &local);
                    local.field_0 = u16(value6);
                    exe::PatchIndexList_Push(patchIndexList, &local);
                    value_02 = local2.field_0;
                    local.field_0 = u16(u16(value_02) + value7);
                    exe::PatchIndexList_Push(patchIndexList, &local);
                    local.field_0 = u16(u16(value_02) + value9);
                    exe::PatchIndexList_Push(patchIndexList, &local);
                    value4 = value10 - 1;
                    if (value10 == 1) break;
                    value10 = value4;
                }
                value_4 = local.field_4;
            }
            value3 += value;
            const s32 value11 = value2 - 1;
            if (value2 == 1) break;
            value2 = value11;
        }
    }
}

// 880E50
void LandscapePatch_EmitCol0EdgeIndices(LandscapePatch* self, s32 res, s32 stitch) {
    const s32 value = 32 / res;
    s32 value2 = value * 2;
    auto* patchIndexList = &self->field_3F4;
    s32 value3 = value;
    Object_9 local{};
    for (s32 i = 0; i < res; i += 2) {
        const s32 value4 = value * i;
        local.field_0 = u16(u16(value4 * 32) + value4);
        exe::PatchIndexList_Push(patchIndexList, &local);
        const s32 value5 = u16(u16(value3 * 32) + value3);
        const s32 value6 = u16(value5 + value);
        local.field_0 = u16(value6);
        exe::PatchIndexList_Push(patchIndexList, &local);
        if (u8(stitch) == 0) {
            local.field_0 = u16(value5);
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = u16(value5);
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = u16(value6);
            exe::PatchIndexList_Push(patchIndexList, &local);
        }
        const s32 value7 = u16(u16(value2 * 32) + value2);
        local.field_0 = u16(value7);
        exe::PatchIndexList_Push(patchIndexList, &local);
        if (i < res - 2) {
            local.field_0 = u16(value7);
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = u16(value6);
            exe::PatchIndexList_Push(patchIndexList, &local);
            const s32 value8 = u16(value7 + value);
            local.field_0 = u16(value8);
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = u16(value7);
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = u16(value8);
            exe::PatchIndexList_Push(patchIndexList, &local);
            const s32 value9 = value2 + value;
            local.field_0 = u16(u16(u16(value9 * 32) + value) + value9);
            exe::PatchIndexList_Push(patchIndexList, &local);
        }
        const s32 value10 = value * 2;
        value3 += value10;
        value2 += value10;
    }
}

// 880FF0
void LandscapePatch_EmitRow0EdgeIndices(LandscapePatch* self, s32 res, s32 stitch) {
    const s32 value = 32 / res;
    const s32 value2 = u16(u16(value * 32) + value);
    auto* patchIndexList = &self->field_3F4;
    s32 value3 = u16(value * 2);
    s32 value4 = value;
    Object_9 local{};
    for (s32 i = 0; i < res; i += 2) {
        local.field_0 = u16(value4 + value2);
        exe::PatchIndexList_Push(patchIndexList, &local);
        local.field_0 = u16(value * i);
        exe::PatchIndexList_Push(patchIndexList, &local);
        if (u8(stitch) == 0) {
            local.field_0 = u16(value4);
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = u16(value4 + value2);
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = u16(value4);
            exe::PatchIndexList_Push(patchIndexList, &local);
        }
        local.field_0 = u16(value3);
        exe::PatchIndexList_Push(patchIndexList, &local);
        if (i < res - 2) {
            local.field_0 = u16(value4 + value2);
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = u16(value3);
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = u16(value3 + value2);
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = u16(value3 + value2);
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = u16(value3);
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = u16(u16(value3 + value2) + value);
            exe::PatchIndexList_Push(patchIndexList, &local);
        }
        const s32 value5 = u16(value * 2);
        value4 = u16(value4 + value5);
        value3 = u16(value3 + value5);
    }
}

// 881180
void LandscapePatch_EmitCol32EdgeIndices(LandscapePatch* self, s32 res, s32 stitch) {
    const s32 value = 32 / res;
    const s32 value2 = u16(32 - value);
    s32 value3 = value * 2;
    auto* patchIndexList = &self->field_3F4;
    s32 value4 = value;
    Object_9 local{};
    for (s32 i = 0; i < res; i += 2) {
        const s32 value5 = u16(u16(value4 * 32) + value4);
        const s32 value6 = u16(value5 + value2);
        local.field_0 = u16(value6);
        exe::PatchIndexList_Push(patchIndexList, &local);
        const s32 value7 = value * i;
        local.field_0 = u16(u16(value7 * 32) + value7 + 32);
        exe::PatchIndexList_Push(patchIndexList, &local);
        if (u8(stitch) == 0) {
            const s32 value8 = u16(value5 + 32);
            local.field_0 = u16(value8);
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = u16(value6);
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = u16(value8);
            exe::PatchIndexList_Push(patchIndexList, &local);
        }
        const s32 value9 = u16(u16(value3 * 32) + value3);
        const s32 value10 = u16(value9 + 32);
        local.field_0 = u16(value10);
        exe::PatchIndexList_Push(patchIndexList, &local);
        if (i < res - 2) {
            local.field_0 = u16(value6);
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = u16(value10);
            exe::PatchIndexList_Push(patchIndexList, &local);
            const s32 value11 = u16(value9 + value2);
            local.field_0 = u16(value11);
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = u16(value11);
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = u16(value10);
            exe::PatchIndexList_Push(patchIndexList, &local);
            const s32 value12 = value + value3;
            local.field_0 = u16(u16(u16(value12 * 32) + value2) + value12);
            exe::PatchIndexList_Push(patchIndexList, &local);
        }
        const s32 value13 = value * 2;
        value4 += value13;
        value3 += value13;
    }
}

// 881350
void LandscapePatch_EmitRow32EdgeIndices(LandscapePatch* self, s32 res, s32 stitch) {
    const s32 value = 32 / res;
    const s32 value2 = 32 - value;
    const s32 value3 = u16(u16(value2 * 32) + value2);
    s32 value4 = u16(value * 2);
    auto* patchIndexList = &self->field_3F4;
    s32 value5 = value;
    Object_9 local{};
    for (s32 i = 0; i < res; i += 2) {
        local.field_0 = u16(u16(value * i) + 1056);
        exe::PatchIndexList_Push(patchIndexList, &local);
        const s32 value6 = u16(value3 + value5);
        local.field_0 = u16(value6);
        exe::PatchIndexList_Push(patchIndexList, &local);
        if (u8(stitch) == 0) {
            local.field_0 = u16(value5 + 1056);
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = u16(value5 + 1056);
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = u16(value6);
            exe::PatchIndexList_Push(patchIndexList, &local);
        }
        local.field_0 = u16(value4 + 1056);
        exe::PatchIndexList_Push(patchIndexList, &local);
        if (i < res - 2) {
            local.field_0 = u16(value4 + 1056);
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = u16(value6);
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = u16(value3 + value4);
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = u16(value4 + 1056);
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = u16(value3 + value4);
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = u16(u16(value3 + value4) + value);
            exe::PatchIndexList_Push(patchIndexList, &local);
        }
        const s32 value7 = u16(value * 2);
        value5 = u16(value5 + value7);
        value4 = u16(value4 + value7);
    }
}

// 881A70
// to polish: long
void Landscape_ResetTerrainState(Landscape* self) {
    self->field_40C = 0.0f;
    self->field_3E8.address = 0;
    self->field_3EC = 0;
    self->field_3ED = 0;
    self->field_3E0 = 0;
    Object_9 local{};
    local.field_0 = 0;
    self->field_410 = 3e+02f;
    auto* patchIndexList = &self->field_3F4;
    self->field_3F0 = 9.375f;
    exe::PatchIndexList_Push(patchIndexList, &local);
    local.field_0 = 32;
    exe::PatchIndexList_Push(patchIndexList, &local);
    local.field_0 = 1056;
    exe::PatchIndexList_Push(patchIndexList, &local);
    local.field_0 = 1056;
    exe::PatchIndexList_Push(patchIndexList, &local);
    local.field_0 = 32;
    exe::PatchIndexList_Push(patchIndexList, &local);
    local.field_0 = 1088;
    exe::PatchIndexList_Push(patchIndexList, &local);
    s32 value = 2;
    for (;;) {
        if (value == 1) {
            local.field_0 = 0;
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = 32;
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = 1056;
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = 1056;
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = 32;
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = 1088;
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = 0;
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = 32;
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = 1056;
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = 1056;
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = 32;
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = 1088;
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = 0;
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = 32;
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = 1056;
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = 1056;
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = 32;
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = 1088;
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = 0;
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = 32;
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = 1056;
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = 1056;
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = 32;
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = 1088;
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = 0;
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = 32;
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = 1056;
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = 1056;
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = 32;
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = 1088;
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = 0;
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = 32;
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = 1056;
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = 1056;
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = 32;
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = 1088;
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = 0;
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = 32;
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = 1056;
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = 1056;
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = 32;
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = 1088;
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = 0;
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = 32;
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = 1056;
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = 1056;
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = 32;
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = 1088;
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = 0;
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = 32;
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = 1056;
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = 1056;
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = 32;
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = 1088;
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = 0;
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = 32;
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = 1056;
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = 1056;
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = 32;
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = 1088;
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = 0;
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = 32;
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = 1056;
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = 1056;
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = 32;
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = 1088;
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = 0;
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = 32;
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = 1056;
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = 1056;
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = 32;
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = 1088;
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = 0;
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = 32;
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = 1056;
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = 1056;
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = 32;
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = 1088;
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = 0;
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = 32;
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = 1056;
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = 1056;
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = 32;
            exe::PatchIndexList_Push(patchIndexList, &local);
            local.field_0 = 1088;
            exe::PatchIndexList_Push(patchIndexList, &local);
        }
        else {
            exe::LandscapePatch_EmitInteriorIndices(self, value);
            exe::LandscapePatch_EmitRow0EdgeIndices(self, value, 0);
            exe::LandscapePatch_EmitCol32EdgeIndices(self, value, 0);
            exe::LandscapePatch_EmitRow32EdgeIndices(self, value, 0);
            exe::LandscapePatch_EmitCol0EdgeIndices(self, value, 0);
            exe::LandscapePatch_EmitInteriorIndices(self, value);
            exe::LandscapePatch_EmitRow0EdgeIndices(self, value, 1);
            exe::LandscapePatch_EmitCol32EdgeIndices(self, value, 0);
            exe::LandscapePatch_EmitRow32EdgeIndices(self, value, 0);
            exe::LandscapePatch_EmitCol0EdgeIndices(self, value, 0);
            exe::LandscapePatch_EmitInteriorIndices(self, value);
            exe::LandscapePatch_EmitRow0EdgeIndices(self, value, 0);
            exe::LandscapePatch_EmitCol32EdgeIndices(self, value, 1);
            exe::LandscapePatch_EmitRow32EdgeIndices(self, value, 0);
            exe::LandscapePatch_EmitCol0EdgeIndices(self, value, 0);
            exe::LandscapePatch_EmitInteriorIndices(self, value);
            exe::LandscapePatch_EmitRow0EdgeIndices(self, value, 0);
            exe::LandscapePatch_EmitCol32EdgeIndices(self, value, 0);
            exe::LandscapePatch_EmitRow32EdgeIndices(self, value, 1);
            exe::LandscapePatch_EmitCol0EdgeIndices(self, value, 0);
            exe::LandscapePatch_EmitInteriorIndices(self, value);
            exe::LandscapePatch_EmitRow0EdgeIndices(self, value, 0);
            exe::LandscapePatch_EmitCol32EdgeIndices(self, value, 0);
            exe::LandscapePatch_EmitRow32EdgeIndices(self, value, 0);
            exe::LandscapePatch_EmitCol0EdgeIndices(self, value, 1);
            exe::LandscapePatch_EmitInteriorIndices(self, value);
            exe::LandscapePatch_EmitRow0EdgeIndices(self, value, 1);
            exe::LandscapePatch_EmitCol32EdgeIndices(self, value, 1);
            exe::LandscapePatch_EmitRow32EdgeIndices(self, value, 0);
            exe::LandscapePatch_EmitCol0EdgeIndices(self, value, 0);
            exe::LandscapePatch_EmitInteriorIndices(self, value);
            exe::LandscapePatch_EmitRow0EdgeIndices(self, value, 0);
            exe::LandscapePatch_EmitCol32EdgeIndices(self, value, 1);
            exe::LandscapePatch_EmitRow32EdgeIndices(self, value, 1);
            exe::LandscapePatch_EmitCol0EdgeIndices(self, value, 0);
            exe::LandscapePatch_EmitInteriorIndices(self, value);
            exe::LandscapePatch_EmitRow0EdgeIndices(self, value, 0);
            exe::LandscapePatch_EmitCol32EdgeIndices(self, value, 0);
            exe::LandscapePatch_EmitRow32EdgeIndices(self, value, 1);
            exe::LandscapePatch_EmitCol0EdgeIndices(self, value, 1);
            exe::LandscapePatch_EmitInteriorIndices(self, value);
            exe::LandscapePatch_EmitRow0EdgeIndices(self, value, 1);
            exe::LandscapePatch_EmitCol32EdgeIndices(self, value, 0);
            exe::LandscapePatch_EmitRow32EdgeIndices(self, value, 0);
            exe::LandscapePatch_EmitCol0EdgeIndices(self, value, 1);
            exe::LandscapePatch_EmitInteriorIndices(self, value);
            exe::LandscapePatch_EmitRow0EdgeIndices(self, value, 1);
            exe::LandscapePatch_EmitCol32EdgeIndices(self, value, 1);
            exe::LandscapePatch_EmitRow32EdgeIndices(self, value, 1);
            exe::LandscapePatch_EmitCol0EdgeIndices(self, value, 0);
            exe::LandscapePatch_EmitInteriorIndices(self, value);
            exe::LandscapePatch_EmitRow0EdgeIndices(self, value, 0);
            exe::LandscapePatch_EmitCol32EdgeIndices(self, value, 1);
            exe::LandscapePatch_EmitRow32EdgeIndices(self, value, 1);
            exe::LandscapePatch_EmitCol0EdgeIndices(self, value, 1);
            exe::LandscapePatch_EmitInteriorIndices(self, value);
            exe::LandscapePatch_EmitRow0EdgeIndices(self, value, 1);
            exe::LandscapePatch_EmitCol32EdgeIndices(self, value, 0);
            exe::LandscapePatch_EmitRow32EdgeIndices(self, value, 1);
            exe::LandscapePatch_EmitCol0EdgeIndices(self, value, 1);
            exe::LandscapePatch_EmitInteriorIndices(self, value);
            exe::LandscapePatch_EmitRow0EdgeIndices(self, value, 1);
            exe::LandscapePatch_EmitCol32EdgeIndices(self, value, 1);
            exe::LandscapePatch_EmitRow32EdgeIndices(self, value, 0);
            exe::LandscapePatch_EmitCol0EdgeIndices(self, value, 1);
            exe::LandscapePatch_EmitInteriorIndices(self, value);
            exe::LandscapePatch_EmitRow0EdgeIndices(self, value, 1);
            exe::LandscapePatch_EmitCol32EdgeIndices(self, value, 1);
            exe::LandscapePatch_EmitRow32EdgeIndices(self, value, 1);
            exe::LandscapePatch_EmitCol0EdgeIndices(self, value, 1);
        }
        value *= 2;
        if (value > 32) return;
    }
}

// 8826F0
void Landscape_ReleaseTerrain(Landscape* self) {
    auto* object = &self->field_364;
    u32 value = 0u;
    for (;;) {
        auto* child_4 = object->field_4.get();
        if (!child_4 || value >= u32(object->field_8 - s32(addressOf(child_4)) >> 2)) break;
        ::game::checked::checkIndex<4>(object, value);
        exe::DYN_QueueBodyRelease_Provisional(g_E188A8->dyn_18, *advance(object->field_4.get(), s32(value * 4)));
        ++value;
    }
    exe::function_882620(object, 0, 0);
    auto* object2 = &self->field_374;
    u32 value2 = 0u;
    for (;;) {
        auto* child_42 = object2->field_4.get();
        if (!child_42 || value2 >= u32(object2->field_8 - s32(addressOf(child_42)) >> 2)) break;
        ::game::checked::checkIndex<4>(object2, value2);
        exe::DYN_QueueBodyRelease_Provisional(g_E188A8->dyn_18, *advance(object2->field_4.get(), s32(value2 * 4)));
        ++value2;
    }
    exe::function_882620(object2, 0, 0);
    auto* node_3CC = self->node_3CC.get();
    if (node_3CC) {
        auto* object_10 = g_E188A8.get();
        if (object_10->field_19F0) exe::OceanWaveField_RemoveFloatingObject(object_10->field_19F0->oceanWaveField_A8, value2, node_3CC);
        auto* node_3CC2 = self->node_3CC.get();
        if (node_3CC2) {
            exe::Node_UnlinkAndRelease(node_3CC2);
            self->node_3CC.address = 0;
        }
    }
    const s32 value_42C = self->field_42C;
    if (value_42C != 0) {
        auto* object_102 = g_E188A8.get();
        if (object_102->field_19F0) callVirtual(object_102->field_19F0->oceanWaveField_A8.get(), 7 /* NoOp4 */, {value_42C});
        self->field_42C = 0;
    }
    auto* child_418 = self->field_418.get();
    if (child_418) {
        callVirtual(child_418, 1, {1});
        self->field_418.address = 0;
    }
    auto* child_41C = self->field_41C.get();
    const s32 global_CE2220 = g_CE2220;
    if (child_41C) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_41C, 4)}) == 0) callVirtual(child_41C, 0);
        self->field_41C.address = 0;
    }
    auto* child_3D0 = self->field_3D0.get();
    if (child_3D0) {
        if (call<s32>(u32(global_CE2220), 0, {&child_3D0->field_4}) == 0) callVirtual(child_3D0, 0);
        self->field_3D0.address = 0;
    }
    auto* child_3E8 = self->field_3E8.get();
    if (child_3E8) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_3E8, 4)}) == 0) callVirtual(child_3E8, 0);
        self->field_3E8.address = 0;
    }
    auto* child_3D4 = self->field_3D4.get();
    if (child_3D4) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_3D4, 4)}) == 0) callVirtual(child_3D4, 0);
        self->field_3D4.address = 0;
    }
    auto* child_3D8 = self->field_3D8.get();
    if (child_3D8) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_3D8, 4)}) == 0) callVirtual(child_3D8, 0);
        self->field_3D8.address = 0;
    }
}

// 8828E0
void Landscape_Destruct(Landscape* self, s32 extra) {
    self->vptr00 = kTable_Landscape;
    self->entityMatrix74 = kTable_Landscape_;
    self->field_24 = kTable_Landscape__;
    self->field_170 = kTable_Landscape___;
    self->field_1E4 = kText_eN;
    self->field_344 = kTable_Landscape____;
    exe::Landscape_ReleaseTerrain(self);
    self->field_424.destroy();
    exe::free(self->field_414);
    self->field_414 = 0;
    self->field_3FC = kText_N;
    const s32 value_408 = self->field_408;
    if (value_408 != 0) {
        exe::free(value_408);
        self->field_408 = 0;
    }
    self->field_400 = 0;
    self->field_404 = 0;
    exe::free(self->field_3F8);
    self->field_3F8 = 0;
    exe::free(self->field_3F4.field_0);
    self->field_3F4.field_0 = 0;
    auto* child_3E4 = self->field_3E4.get();
    if (child_3E4) {
        letGo(child_3E4);
        self->field_3E4.address = 0;
    }
    self->field_3C4.destroy();
    auto* child_4 = self->field_374.field_4.get();
    if (child_4) exe::free_BF65AC(child_4);
    self->field_374.field_4.address = 0;
    self->field_374.field_8 = 0;
    self->field_380 = 0;
    auto* child_42 = self->field_364.field_4.get();
    if (child_42) exe::free_BF65AC(child_42);
    self->field_364.field_4.address = 0;
    self->field_364.field_8 = 0;
    self->field_370 = 0;
    self->field_1E4 = kText_eN_;
    if (self->field_2E0 != 0) exe::free(self->field_2E0);
    exe::GameEntity_Destruct(self, extra);
}

// ---- functions whose arguments come in registers
void enter_8828E0(Cpu& c) { enterPrivate(c, 0, [&] { return Landscape_Destruct(incoming<Landscape*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::ocean::BSP_Landscape_ForwardLocalNormal), "auto_scene", "Landscape_ForwardLocalNormal", GAME_MEMBER(Landscape_ForwardLocalNormal)},
    {EXE_ROW(fn::scene::Landscape_ForwardLocalGridToWorldXZ), "auto_scene", "Landscape_ForwardLocalGridToWorldXZ", GAME_MEMBER(Landscape_ForwardLocalGridToWorldXZ)},
    {EXE_ROW(fn::planes::heightOfLand), "auto_scene", "Landscape_HeightAtWorldOrDefault", GAME_MEMBER(Landscape_HeightAtWorldOrDefault)},
    {EXE_ROW(fn::scene::Landscape_Teardown), "auto_scene", "Landscape_Teardown", GAME_MEMBER(Landscape_Teardown)},
    {EXE_ROW(fn::ocean::BSP_LandscapePatch_EmitInteriorIndices), "auto_scene", "LandscapePatch_EmitInteriorIndices", GAME_MEMBER(LandscapePatch_EmitInteriorIndices)},
    {EXE_ROW(fn::ocean::BSP_LandscapePatch_EmitCol0EdgeIndices), "auto_scene", "LandscapePatch_EmitCol0EdgeIndices", GAME_MEMBER(LandscapePatch_EmitCol0EdgeIndices)},
    {EXE_ROW(fn::ocean::BSP_LandscapePatch_EmitRow0EdgeIndices), "auto_scene", "LandscapePatch_EmitRow0EdgeIndices", GAME_MEMBER(LandscapePatch_EmitRow0EdgeIndices)},
    {EXE_ROW(fn::ocean::BSP_LandscapePatch_EmitCol32EdgeIndices), "auto_scene", "LandscapePatch_EmitCol32EdgeIndices", GAME_MEMBER(LandscapePatch_EmitCol32EdgeIndices)},
    {EXE_ROW(fn::ocean::BSP_LandscapePatch_EmitRow32EdgeIndices), "auto_scene", "LandscapePatch_EmitRow32EdgeIndices", GAME_MEMBER(LandscapePatch_EmitRow32EdgeIndices)},
    {EXE_ROW(fn::ocean::BSP_Landscape_ResetTerrainState), "auto_scene", "Landscape_ResetTerrainState", GAME_MEMBER(Landscape_ResetTerrainState)},
    {EXE_ROW(fn::ocean::BSP_Landscape_ReleaseTerrain), "auto_scene", "Landscape_ReleaseTerrain", GAME_MEMBER(Landscape_ReleaseTerrain)},
    {s32(game::exe::fn::ocean::BSP_Landscape_Destruct), "auto_scene", "Landscape_Destruct", enter_8828E0},
};
extern "C" const x32::Fn k3a_00880FF0 = GAME_MEMBER(LandscapePatch_EmitRow0EdgeIndices); extern "C" void k3_00880FF0(x32::Cpu& c) { k3a_00880FF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00881A70 = GAME_MEMBER(Landscape_ResetTerrainState); extern "C" void k3_00881A70(x32::Cpu& c) { k3a_00881A70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0087FB90 = GAME_MEMBER(Landscape_ForwardLocalNormal); extern "C" void k3_0087FB90(x32::Cpu& c) { k3a_0087FB90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00880D10 = GAME_MEMBER(LandscapePatch_EmitInteriorIndices); extern "C" void k3_00880D10(x32::Cpu& c) { k3a_00880D10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00880E50 = GAME_MEMBER(LandscapePatch_EmitCol0EdgeIndices); extern "C" void k3_00880E50(x32::Cpu& c) { k3a_00880E50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00881180 = GAME_MEMBER(LandscapePatch_EmitCol32EdgeIndices); extern "C" void k3_00881180(x32::Cpu& c) { k3a_00881180(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00881350 = GAME_MEMBER(LandscapePatch_EmitRow32EdgeIndices); extern "C" void k3_00881350(x32::Cpu& c) { k3a_00881350(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008826F0 = GAME_MEMBER(Landscape_ReleaseTerrain); extern "C" void k3_008826F0(x32::Cpu& c) { k3a_008826F0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_008828E0 = &::game::xscene87fb90e::enter_8828E0; extern "C" void k3_008828E0(x32::Cpu& c) { k3a_008828E0(c); }   // K3 direct target (batch 6: adapter of this module)
