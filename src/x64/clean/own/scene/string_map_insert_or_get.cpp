// by hand: fix_network, 15.12.2026; the judge: proven
#include "string_map_insert_or_get_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::scene_string_map_insert_or_get {
namespace {
// A9FC30
// to polish: 6 places without a name
void* StringMap_InsertOrGet(StringMap* self, Object_2* object) {
    const u32 value_0 = object->field_0;
    u32 value{};
    if (value_0 == 0u) {
        value = 0u;
    }
    else {
        auto* child_4 = object->field_4.get();
        u32 value2 = 0u;
        value = 0u;
        u32 value3{};
        do {
            u32 value4 = (value3 & 0xFFFFFF00u) | child_4[s32(value2)];
            if (u8(u8(value4) - 65) <= 25) value4 = (value4 & 0xFFFFFF00u) | u8(u8(value4) + 32);
            value3 = s8(value4);
            ++value2;
            value = value * 131 + value3;
        } while (value2 < value_0);
    }
    const s32 value5 = value & 0xFFFu;
    Object_3* child_14 = pointer<Object_3>(at<s32>(self, value5 * 4));
    while (child_14) {
        const u32 value_02 = child_14->field_0;
        const u32 value_03 = object->field_0;
        if (value_02 == value_03) {
            s32 stricmp{};
            if (value_02 == 0u) {
                stricmp = value_03 != 0u ? -1 : 0;
            }
            else if (value_03 == 0u) {
                stricmp = 1;
            }
            else {
                stricmp = exe::stricmp(child_14->field_4, object->field_4);
            }
            if (stricmp == 0) return &child_14->field_8;
        }
        child_14 = child_14->field_14.get();
    }
    ++self->field_4000;
    auto* allocate2 = exe::StringMapNodePool_Allocate(game::exe::var::data::data_E1768C);
    Object_3* copyConstruct{};
    if (!allocate2) {
        copyConstruct = nullptr;
    }
    else {
        copyConstruct = exe::NativeString_CopyConstruct(allocate2, object);
    }
    copyConstruct->field_14.address = at<s32>(self, value5 * 4);
    copyConstruct->field_10.address = 0;
    Object_3* object2 = pointer<Object_3>(at<s32>(self, value5 * 4));
    if (object2) object2->field_10.address = addressOf(copyConstruct);
    at<s32>(self, value5 * 4) = addressOf(copyConstruct);
    return &copyConstruct->field_8;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_StringMap_InsertOrGet), "scene_string_map_insert_or_get", "StringMap_InsertOrGet", GAME_MEMBER(StringMap_InsertOrGet)},
};
extern "C" const x32::Fn k3a_00A9FC30 = GAME_MEMBER(StringMap_InsertOrGet); extern "C" void k3_00A9FC30(x32::Cpu& c) { k3a_00A9FC30(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
