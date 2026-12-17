// xoceanb9dc20y_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xoceanb9dc20y_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xoceanb9dc20y {
namespace {
// B9DC20
// to polish: 3 places without a name
void OceanWaveField_CreateReflectionTargets(OceanWaveField* self, s32 arg1, Object_2* object) {
    const s32 global_CE2220 = g_CE2220;
    auto* child_E4 = self->field_E4.get();
    if (child_E4) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_E4, 4)}) == 0) callVirtual(child_E4, 0);
        self->field_E4.address = 0;
    }
    auto* child_E8 = self->field_E8.get();
    if (child_E8) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_E8, 4)}) == 0) callVirtual(child_E8, 0);
        self->field_E8.address = 0;
    }
    auto* child_288 = self->field_288.get();
    if (child_288) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_288, 4)}) == 0) callVirtual(child_288, 0);
        self->field_288.address = 0;
    }
    const s32 value = arg1 != 23 ? 75 : 80;
    self->field_E4.address = addressOf(callVirtual<Object_4*>(g_F8D394.get(), 34, {object->field_0, object->field_4, 1, arg1, 16}));
    auto* object_7 = g_F8D394.get();
    struct { Object_3 part; u8 rest[4]; } local_{};
    Object_3& local = local_.part;
    auto* result = callVirtual<s32*>(object_7, 32, {&local});
    auto* result2 = callVirtual<Object_8*>(object_7, 32, {&local.field_8});
    self->field_E8.address = addressOf(callVirtual<Object_5*>(object_7, 34, {*result, result2->field_4, 1, 113, 16}));
    auto* object_72 = g_F8D394.get();
    auto* result3 = callVirtual<s32*>(object_72, 32, {&local.field_8});
    auto* result4 = callVirtual<Object_9*>(object_72, 32, {&local});
    self->field_288.address = addressOf(callVirtual<Object_6*>(object_72, 37, {*result3, result4->field_4, value, 0, 0, 1}));
}

// B9E170
bool OceanCoverageRegion_ReadMaskTexture(LogicalTextureBase* logicalTextureBase, Object_11* object) {
    if (!logicalTextureBase) return false;
    u32 result = callVirtual<u32>(logicalTextureBase, 15);
    u32 value{};
    if (result <= 128u) {
        value = 0u;
    }
    else {
        value = 0u;
        do {
            result = result >> 1;
            ++value;
        } while (result > 128u);
    }
    if (result == 0u) {
        auto* nameAddress = exe::LogicalTextureBase_GetNameAddress(logicalTextureBase);
        s32 value_4 = nameAddress->field_4;
        if (value_4 == 0) value_4 = game::exe::var::data::data_1090498;
        exe::function_4254B0(value_4, kText_Invalid_Wave_Damp_texture_s, value_4);
        return false;
    }
    if (value >= exe::NativeTaggedB3_read_dword_14(logicalTextureBase)) {
        auto* nameAddress2 = exe::LogicalTextureBase_GetNameAddress(logicalTextureBase);
        s32 value_42 = nameAddress2->field_4;
        if (value_42 == 0) value_42 = game::exe::var::data::data_1090498;
        exe::function_4254B0(value_42, kText_Invalid_Wave_Damp_texture_MIPLEVELS_NEED, value_42);
        return false;
    }
    auto* result2 = callVirtual<Object_14*>(logicalTextureBase, 12, {value, 0});
    auto* object_7 = g_F8D394.get();
    const s32 result3 = callVirtual<s32>(result2, 8);
    auto* result4 = callVirtual<Object_15*>(object_7, 34, {callVirtual<s32>(result2, 7), result3, 1, 21, 2});
    auto* result5 = callVirtual<Object_16*>(result4, 12, {0, 0});
    callVirtual(result5, 14, {result2, 0, 0});
    const s32 result6 = callVirtual<s32>(result2, 8);
    const s32 value2 = result6 * callVirtual<s32>(result2, 7);
    exe::OceanByteVector_Resize(&object->field_4, value2, value2);
    Object_12 local{};
    local.field_0 = 0;
    local.field_4 = 0;
    callVirtual(result5, 11, {&local, 0, 0});
    const s32 value_43 = local.field_4;
    const s32 result7 = callVirtual<s32>(result2, 8);
    if (result7 * callVirtual<s32>(result2, 7) != 0) {
        Object_17* object2 = pointer<Object_17>(value_43 + 2);
        u32 value3 = 0u;
        s32 result8{};
        do {
            object->field_4.get()[s32(value3)] = object2->field_0;
            object2 = advance(object2, 4);
            ++value3;
            result8 = callVirtual<s32>(result2, 8);
        } while (value3 < u32(result8 * callVirtual<s32>(result2, 7)));
    }
    callVirtual(result5, 12);
    const s32 result9 = callVirtual<s32>(result2, 7);
    float x = float(result9);
    if (result9 < 0) x += 4.2949673e+09f;
    object->field_28 = x;
    const s32 result10 = callVirtual<s32>(result2, 8);
    float x2 = float(result10);
    if (result10 < 0) x2 += 4.2949673e+09f;
    object->field_2C = x2;
    const s32 global_CE2220 = g_CE2220;
    if (call<s32>(u32(global_CE2220), 0, {&result5->field_4}) == 0) callVirtual(result5, 0);
    if (call<s32>(u32(global_CE2220), 0, {&result4->field_4}) == 0) callVirtual(result4, 0);
    if (call<s32>(u32(global_CE2220), 0, {&result2->field_4}) == 0) callVirtual(result2, 0);
    return true;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ocean::createPictures), "auto_ocean", "OceanWaveField_CreateReflectionTargets", GAME_MEMBER(OceanWaveField_CreateReflectionTargets)},
    {EXE_ROW(fn::render::BSP_OceanCoverageRegion_ReadMaskTexture), "auto_ocean", "OceanCoverageRegion_ReadMaskTexture", GAME_STDCALL(OceanCoverageRegion_ReadMaskTexture)},
};
// k3_00B9E170 moved to ocean/coverage.cpp (17/12 lane A: lane E2 made that row the winner, auto text pinned off; was K3_BYPASS)
const bool installed = install(rows);
}  // namespace
}
