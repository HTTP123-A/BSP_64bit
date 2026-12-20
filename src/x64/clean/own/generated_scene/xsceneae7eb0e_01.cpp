// xsceneae7eb0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xsceneae7eb0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsceneae7eb0e {
namespace {
// AE7EB0
FoliageTypeRecordVector* function_AE7EB0(Object_1* self, FoliageTypeRecordVector* foliageTypeRecordVector, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    ::game::checked::checkIteratorOwner(arg2, arg4);
    if (arg3 != arg5) {
        auto* result = exe::function_AE7AE0(arg5, self->foliageTypeRecordVector_8, arg3);
        exe::FoliageTypeRecordVector_EraseAll(result, self->foliageTypeRecordVector_8, self, foliageTypeRecordVector);
        self->foliageTypeRecordVector_8.address = addressOf(result);
    }
    foliageTypeRecordVector->field_0 = arg2;
    foliageTypeRecordVector->field_4 = arg3;
    return foliageTypeRecordVector;
}

// AE8070
// to polish: 7 places without a name
void function_AE8070(Object_1* self, u32, FoliageTypeRecordVector* foliageTypeRecordVector, u32 arg3, s32 arg4) {
    struct { FoliageTypeGroup part; u8 rest[4]; } foliageTypeGroup_{};
    FoliageTypeGroup& foliageTypeGroup = foliageTypeGroup_.part;
    foliageTypeGroup.field_1C.address = addressOf(self);
    exe::FoliageTypeGroup_CopyConstruct(&foliageTypeGroup, arg4);
    auto* foliageTypeRecordVector_4 = self->foliageTypeRecordVector_4.get();
    u32 value{};
    if (!foliageTypeRecordVector_4) {
        value = 0u;
    }
    else {
        const u32 value2 = s32(self->foliageTypeRecordVector_C.address - addressOf(foliageTypeRecordVector_4)) / 24;
        value = value2;
    }
    if (arg3 != 0u) {
        s32 value3{};
        if (!foliageTypeRecordVector_4) {
            value3 = 0;
        }
        else {
            const s32 value4 = s32(self->foliageTypeRecordVector_8.address - addressOf(foliageTypeRecordVector_4)) / 24;
            value3 = value4;
        }
        if (u32(s32(maxItems(24)) - value3) < arg3) exe::function_AD83D0();
        s32 value5{};
        if (!foliageTypeRecordVector_4) {
            value5 = 0;
        }
        else {
            const s32 value6 = s32(self->foliageTypeRecordVector_8.address - addressOf(foliageTypeRecordVector_4)) / 24;
            value5 = value6;
        }
        if (value >= u32(value5 + s32(arg3))) {
            auto* foliageTypeRecordVector_8 = self->foliageTypeRecordVector_8.get();
            const u32 value7 = s32(addressOf(foliageTypeRecordVector_8) - addressOf(foliageTypeRecordVector)) / 24;
            if (value7 >= arg3) {
                const s32 value8 = arg3 * 24;
                FoliageTypeRecordVector* foliageTypeRecordVector2 = pointer<FoliageTypeRecordVector>(s32(addressOf(foliageTypeRecordVector_8)) - value8);
                self->foliageTypeRecordVector_8.address = addressOf(exe::function_AE7F10(self, foliageTypeRecordVector2, foliageTypeRecordVector_8, foliageTypeRecordVector_8));
                exe::function_AE7C90(foliageTypeRecordVector, foliageTypeRecordVector2, foliageTypeRecordVector_8);
                exe::function_AE7A20(foliageTypeRecordVector, advance(foliageTypeRecordVector, value8), &foliageTypeGroup);
            }
            else {
                const s32 value9 = arg3 * 24;
                exe::function_AE7F10(self, foliageTypeRecordVector, foliageTypeRecordVector_8, advance(foliageTypeRecordVector, value9));
                auto* foliageTypeRecordVector_82 = self->foliageTypeRecordVector_8.get();
                const s32 value10 = s32(addressOf(foliageTypeRecordVector_82) - addressOf(foliageTypeRecordVector)) / 24;
                exe::function_AE7E40(self, foliageTypeRecordVector_82, s32(arg3) - value10, &foliageTypeGroup);
                self->foliageTypeRecordVector_8.address = addressOf(advance(self->foliageTypeRecordVector_8.get(), value9));
                exe::function_AE7A20(foliageTypeRecordVector, s32(self->foliageTypeRecordVector_8.address) - value9, &foliageTypeGroup);
            }
        }
        else {
            const s32 value11 = value >> 1;
            u32 value12 = u32(s32(maxItems(24)) - value11) >= value ? u32(s32(value) + value11) : 0u;
            s32 value13{};
            if (!foliageTypeRecordVector_4) {
                value13 = 0;
            }
            else {
                const s32 value14 = s32(self->foliageTypeRecordVector_8.address - addressOf(foliageTypeRecordVector_4)) / 24;
                value13 = value14;
            }
            if (value12 < u32(value13 + s32(arg3))) value12 = exe::function_AE5DE0(self) + s32(arg3);
            auto* allocate18hElements = exe::STL_Allocate18hElements(value12);
            auto* foliageTypeRecordVector_42 = self->foliageTypeRecordVector_4.get();
            foliageTypeGroup.field_18 = 0;
            auto* result = exe::function_AE7E40(self, exe::function_AE7C00(foliageTypeRecordVector_42, foliageTypeRecordVector, allocate18hElements, self, allocate18hElements, at<s32>(&foliageTypeGroup, 24)), arg3, &foliageTypeGroup);
            auto* foliageTypeRecordVector_83 = self->foliageTypeRecordVector_8.get();
            foliageTypeGroup.field_18 = 0;
            exe::function_AE7C00(foliageTypeRecordVector, foliageTypeRecordVector_83, result, self, result, at<s32>(&foliageTypeGroup, 24));
            auto* foliageTypeRecordVector_43 = self->foliageTypeRecordVector_4.get();
            s32 value15{};
            if (!foliageTypeRecordVector_43) {
                value15 = 0;
            }
            else {
                const s32 value16 = s32(self->foliageTypeRecordVector_8.address - addressOf(foliageTypeRecordVector_43)) / 24;
                value15 = value16;
            }
            const s32 value17 = s32(arg3) + value15;
            if (foliageTypeRecordVector_43) {
                exe::FoliageTypeRecordVector_EraseAll(foliageTypeRecordVector_43, self->foliageTypeRecordVector_8, self, result);
                exe::free(self->foliageTypeRecordVector_4);
            }
            self->foliageTypeRecordVector_C.address = addressOf(advance(allocate18hElements, s32(value12) * 24));
            self->foliageTypeRecordVector_8.address = addressOf(advance(allocate18hElements, value17 * 24));
            self->foliageTypeRecordVector_4.address = addressOf(allocate18hElements);
        }
    }
    exe::FoliageTypeRecordVector_Destroy(&foliageTypeGroup);
}

// AE9870
TerrainWeakLink* TerrainWeakLink_Construct(TerrainWeakLink* self, Object_5* manager) {
    exe::WeakOwner_Construct(self);
    self->field_0 = kTable_TerrainWeakLink;
    self->field_C.address = 0;
    auto* child_C = self->field_C.get();
    if (child_C != manager) {
        self->field_C.address = addressOf(manager);
        hold(manager);
        if (child_C && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_C->field_4}) == 0) callVirtual(child_C, 0);
    }
    self->field_10 = -1e+03f;
    self->field_14 = 1e+10f;
    self->field_18 = 3e+02f;
    self->field_1C = 9.375f;
    return self;
}

// AE9930
void TerrainWeakLink_Destruct(TerrainWeakLink* self) {
    self->field_0 = kTable_TerrainWeakLink;
    auto* child_C = self->field_C.get();
    if (child_C) {
        letGo(child_C);
        self->field_C.address = 0;
    }
    exe::WeakOwner_Destroy(self);
}

// AEAAA0
bool vsub_cross(float* self, float x1, float x2, float x3, float x4) {
    if (x2 > x1 && x4 > x3) return false;
    if (!(x1 > x2)) {
        *self = (x2 - x1) / (x3 - x1 - (x4 - x2));
        return true;
    }
    *self = 0.0f;
    return true;
}

// AEADE0
Object_6* function_AEADE0(Object_6* self, Object_7* source) {
    self->field_0 = source->field_0;
    self->field_4 = source->field_4;
    self->field_8 = source->field_8;
    self->field_C = source->field_C;
    self->field_10 = source->field_10;
    self->field_14 = source->field_14;
    self->field_18 = source->field_18;
    self->field_1C = source->field_1C;
    self->field_20 = source->field_20;
    self->field_24 = source->field_24;
    self->field_28 = source->field_28;
    self->field_2C = source->field_2C;
    self->field_30 = source->field_30;
    self->field_34 = source->field_34;
    self->field_38 = source->field_38;
    self->field_3C = source->field_3C;
    self->field_40 = source->field_40;
    self->field_44 = source->field_44;
    self->field_48 = source->field_48;
    self->field_4C = source->field_4C;
    self->field_50 = source->field_50;
    return self;
}

// AEAE70
Object_8* function_AEAE70(Object_8* self, Object_9* source) {
    self->field_0 = source->field_0;
    self->field_4 = source->field_4;
    self->field_8 = source->field_8;
    self->field_C = source->field_C;
    self->field_10 = source->field_10;
    self->field_14 = source->field_14;
    self->field_18 = source->field_18;
    self->field_1C = source->field_1C;
    self->field_20 = source->field_20;
    self->field_24 = source->field_24;
    self->field_28 = source->field_28;
    self->field_2C = source->field_2C;
    self->field_30 = source->field_30;
    self->field_34 = source->field_34;
    self->field_38 = source->field_38;
    self->field_3C = source->field_3C;
    self->field_40 = source->field_40;
    self->field_44 = source->field_44;
    return self;
}

// AEB0B0
s32 vsub_iter_step_xz(Object_10* self) {
    const float x_3C = self->field_3C;
    float x_38 = self->field_38;
    if (x_3C > x_38) x_38 = x_3C;
    ++self->field_44;
    ++self->field_40;
    self->field_34 = x_38;
    const float x = self->field_1C * float(self->field_44) + self->field_24;
    self->field_3C = x;
    const float x2 = self->field_18 * float(self->field_40) + self->field_20;
    self->field_38 = x2;
    self->field_50 = self->field_0 + self->field_28 * x_38;
    self->field_54 = self->field_4 + x_38 * self->field_2C;
    self->field_50 = float(s32(self->field_50 + 0.5f));
    self->field_54 = float(s32(self->field_54 + 0.5f));
    const s32 value = s32(self->field_50 + 0.5f);
    self->field_6C = s32(self->field_54 + 0.5f);
    self->field_68 = value;
    self->field_60 = value;
    self->field_64 = self->field_6C;
    const s32 value2 = s32(self->field_54 + 0.5f);
    s32 value3 = s32(self->field_4C);
    const s32 value4 = s32(0.5f + self->field_50);
    s32 value5 = s32(self->field_48);
    if (value3 >= value2) value3 = value2;
    if (value5 >= value4) value5 = value4;
    self->field_5C = value3;
    self->field_58 = value5;
    return value5;
}

// AEB430
void vsub_iter_init(Object_11* self) {
    auto* vector2f = as<Vector2f>(advance(self, 16));
    const float x = self->field_C - self->field_4;
    vector2f->field_0 = self->field_8 - self->field_0;
    vector2f->field_4 = x;
    const float x_4 = vector2f->field_4;
    const float x_0 = vector2f->field_0;
    self->field_30 = std::sqrt(x_0 * x_0 + x_4 * x_4);
    const float reciprocalLength = exe::Vector2f_ReciprocalLength(vector2f);
    const float x2 = reciprocalLength * vector2f->field_4;
    self->field_28 = vector2f->field_0 * reciprocalLength;
    self->field_2C = x2;
    const float x_28 = self->field_28;
    float x3{};
    if (std::fabs(x_28) > 0.001f) {
        const float x4 = self->field_2C / x_28;
        const float x5 = std::sqrt(x4 * x4 + 1.0f);
        self->field_18 = x5;
        float x6 = std::fmod(self->field_0, 1.0f);
        if (!(0.0f > x_28)) x6 = 1.0f - x6;
        x3 = x6 * x5;
    }
    else {
        const float x_30 = self->field_30;
        x3 = x_30 + x_30;
        self->field_18 = x3;
    }
    const float x_2C = self->field_2C;
    self->field_20 = x3;
    if (!(std::fabs(x_2C) > 0.001f)) {
        const float x_302 = self->field_30;
        const float x7 = x_302 + x_302;
        self->field_1C = x7;
        self->field_24 = x7;
        return;
    }
    const float x8 = x_28 / x_2C;
    const float x9 = std::sqrt(x8 * x8 + 1.0f);
    self->field_1C = x9;
    float x10 = std::fmod(self->field_4, 1.0f);
    if (!(0.0f > x_2C)) x10 = 1.0f - x10;
    self->field_24 = x10 * x9;
}

// AEB680
bool vsub_iter_crosses(Object_13* self) {
    const float x_38 = self->field_38;
    float x_3C = self->field_3C;
    if (x_3C > x_38) x_3C = x_38;
    if (!(self->field_30 >= x_3C)) return false;
    return true;
}

// AEB6D0
void vsub_iter_step(Object_10* self) {
    const float x_38 = self->field_38;
    const float x_3C = self->field_3C;
    if (0.001 > std::fabs(x_38 - x_3C)) {
        exe::vsub_iter_step_xz(self);
        return;
    }
    if (!(x_3C > x_38)) {
        exe::vsub_iter_step_z(self);
        return;
    }
    exe::vsub_iter_step_x(self);
}

// AEB770
Object_14* function_AEB770(Object_14* self, Object_15* field) {
    self->field_0.address = addressOf(field);
    const s32 result = exe::function_ADAC30(field);
    const s32 result2 = exe::function_ADAC40(self->field_0);
    self->field_4 = result;
    self->field_8 = result2;
    auto* result3 = callVirtual<Transform*>(self->field_0.get(), 16);
    if (!(result3->flags & 2)) exe::Transform_RefreshWorldMatrix(result3);
    self->field_C = result3->field_124;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::fn_AE7EB0), "auto_scene", "function_AE7EB0", GAME_MEMBER(function_AE7EB0)},
    {EXE_ROW(fn::scene::function_AE8070), "auto_scene", "function_AE8070", GAME_MEMBER(function_AE8070)},
    {EXE_ROW(fn::ocean::BSP_TerrainWeakLink_Construct), "auto_scene", "TerrainWeakLink_Construct", GAME_MEMBER(TerrainWeakLink_Construct)},
    {EXE_ROW(fn::ocean::BSP_TerrainWeakLink_Destruct), "auto_scene", "TerrainWeakLink_Destruct", GAME_MEMBER(TerrainWeakLink_Destruct)},
    {EXE_ROW(fn::other::vsub_cross_00aeaaa0), "auto_scene", "vsub_cross", GAME_MEMBER(vsub_cross)},
    {EXE_ROW(fn::scene::fn_AEADE0), "auto_scene", "function_AEADE0", GAME_MEMBER(function_AEADE0)},
    {EXE_ROW(fn::scene::function_AEAE70), "auto_scene", "function_AEAE70", GAME_MEMBER(function_AEAE70)},
    {EXE_ROW(fn::other::vsub_iter_step_xz_00aeb0b0), "auto_scene", "vsub_iter_step_xz", GAME_MEMBER(vsub_iter_step_xz)},
    {EXE_ROW(fn::scene::vsub_iter_init), "auto_scene", "vsub_iter_init", GAME_MEMBER(vsub_iter_init)},
    {EXE_ROW(fn::scene::vsub_iter_crosses), "auto_scene", "vsub_iter_crosses", GAME_MEMBER(vsub_iter_crosses)},
    {EXE_ROW(fn::scene::vsub_iter_step), "auto_scene", "vsub_iter_step", GAME_MEMBER(vsub_iter_step)},
    {EXE_ROW(fn::scene::fn_AEB770), "auto_scene", "function_AEB770", GAME_MEMBER(function_AEB770)},
};
extern "C" const x32::Fn k3a_00AE7EB0 = GAME_MEMBER(function_AE7EB0); extern "C" void k3_00AE7EB0(x32::Cpu& c) { k3a_00AE7EB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AE9870 = GAME_MEMBER(TerrainWeakLink_Construct); extern "C" void k3_00AE9870(x32::Cpu& c) { k3a_00AE9870(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AE9930 = GAME_MEMBER(TerrainWeakLink_Destruct); extern "C" void k3_00AE9930(x32::Cpu& c) { k3a_00AE9930(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AEB770 = GAME_MEMBER(function_AEB770); extern "C" void k3_00AEB770(x32::Cpu& c) { k3a_00AEB770(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AEAAA0 = GAME_MEMBER(vsub_cross); extern "C" void k3_00AEAAA0(x32::Cpu& c) { k3a_00AEAAA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AEADE0 = GAME_MEMBER(function_AEADE0); extern "C" void k3_00AEADE0(x32::Cpu& c) { k3a_00AEADE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AEB0B0 = GAME_MEMBER(vsub_iter_step_xz); extern "C" void k3_00AEB0B0(x32::Cpu& c) { k3a_00AEB0B0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
