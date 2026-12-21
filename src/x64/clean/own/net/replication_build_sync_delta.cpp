// by hand: fix_network, 15.12.2026; the judge: proven
#include "replication_build_sync_delta_calls.h"
#include "own/ships/role_state.h"   // the replication priority of an entity lives in the owner of the role owner layer

namespace game::net_replication_build_sync_delta {
namespace {
// 77B280
// to polish: block left with break, long
bool Replication_BuildSyncDelta(EntityPose* entityPose, Object_2* object, s32 arg3, float x4, s32 arg5, s32 arg6, s32 arg7) {
    Object_6& local2 = argumentObject<Object_6>(6);
    if (!object) return false;
    auto* playerRecord_0 = object->playerRecord_0.get();
    if (!playerRecord_0) return false;
    std::uint8_t& priority = ::units::roleOf(entityPose).syncPriority;     // every caller hands over a unit, plane, land vehicle or gun: all role owners
    const s32 value_C8 = playerRecord_0->field_C8;
    const s32 value = u8(value_C8);
    if (u8(arg3) != 0 && u8(value_C8) == 0) {
        priority = 64;
    }
    else {
        priority = 0;
        if (u8(value_C8) != 0 && !callVirtual<bool>(entityPose, 23, {6}) && u8(arg3) == 0) {
            const s32 result = callVirtual<s32>(entityPose, 87);
            if (u8(result) != g_F87150) return false;
        }
    }
    auto* object_8 = g_E188A8.get();
    auto* child_2078 = object_8->field_2078.get();
    if (!child_2078) child_2078 = object_8->field_207C.get();
    Math math{};
    Object_4 local{};
    Vector3 vector3{};
    bool leave{};
    s32 result2{};
    s32 value2{};
    do {
        local.field_C = callVirtualFloat(child_2078, 5, {object->playerRecord_0->field_50});
        leave = false;
        if (s8(priority) < 64) {
            if (u8(value) != 0) {
                result2 = callVirtual<s32>(entityPose, 87);
                if (u8(result2) == g_F87150) break;
            }
            float interpolateClamped = float(arg5);
            priority = 0;
            local.field_4 = interpolateClamped;
            s32 global_F876B0{};
            if (u8(arg3) == 0) {
                auto* worldPositionRefreshed = exe::EntityPose_GetWorldPositionRefreshed(entityPose);
                vector3.field_C = worldPositionRefreshed->x - playerRecord_0->field_AC;
                vector3.field_10 = worldPositionRefreshed->y - playerRecord_0->field_B0;
                vector3.field_14 = worldPositionRefreshed->z - playerRecord_0->field_B4;
                vector3.field_0 = vector3.field_C;
                vector3.field_4 = vector3.field_10;
                vector3.field_8 = vector3.field_14;
                float lengthFloatThreshold = exe::Vector3_LengthFloatThreshold(&vector3);
                if (lengthFloatThreshold > 1.5e+02f && exe::PlayerRecord_HasRecentCameraState(playerRecord_0)) {
                    exe::Vector3f_DivideByScalarInPlace(&vector3, lengthFloatThreshold);
                    vector3.field_C = playerRecord_0->field_B8;
                    const float x_C4 = playerRecord_0->field_C4;
                    const float x_BC = playerRecord_0->field_BC;
                    local.field_10 = x_C4;
                    vector3.field_10 = x_BC;
                    local.field_0 = x_C4;
                    vector3.field_14 = playerRecord_0->field_C0;
                    math.field_0 = 0.4f;
                    const float x = vector3.field_10 * vector3.field_4 + vector3.field_C * vector3.field_0 + vector3.field_14 * vector3.field_8;
                    local.field_8 = x;
                    local.field_8 = exe::function_7789D0(local.field_8);
                    const float maxFloatByRef = exe::Math_MaxFloatByRef(&math, &local);
                    local.field_8 /= maxFloatByRef;
                    const float x_8 = local.field_8;
                    s32 value_10{};
                    s32 value3{};
                    s32 value4{};
                    float x2{};
                    if (1.2f > x_8) {
                        local.field_10 /= 1.0471976f;
                        local.field_10 *= 0.5f;
                        value_10 = bitsOf(local.field_10);
                        x2 = 0.5f;
                        value3 = floatBits(1.2f);
                        value4 = floatBits(1.2f);
                    }
                    else {
                        x2 = 1.2f;
                        value_10 = floatBits(1.2f);
                        value3 = floatBits(3.0f);
                        value4 = floatBits(6.0f);
                    }
                    lengthFloatThreshold = exe::Math_InterpolateClamped(x2, value_10, value3, value4, x_8) * lengthFloatThreshold;
                }
                global_F876B0 = g_F876B0;
                float x_0 = local2.field_0;
                const bool yes = ::units::roleOf(entityPose).quickSyncUntil >= global_F876B0;
                local.field_8 = x4;
                float x3 = float(local2.field_4);
                math.field_0 = x3;
                local.field_0 = x_0;
                if (local2.field_0 > lengthFloatThreshold) {
                    value2 = 1;
                }
                else {
                    value2 = 1;
                    auto* object2 = &local2;
                    bool leave2 = false;
                    float x_82{};
                    for (;;) {
                        if (yes && value2 >= 3) {
                            leave2 = true;
                            break;
                        }
                        x_82 = object2->field_8;
                        object2 = advance(object2, 8);
                        const s32 value_4 = object2->field_4;
                        ++value2;
                        local.field_4 = x3;
                        local.field_8 = x_0;
                        x3 = float(value_4);
                        if (x_82 > lengthFloatThreshold) break;
                        x_0 = x_82;
                    }
                    if (!leave2) {
                        math.field_0 = x3;
                        local.field_0 = x_82;
                    }
                    else {
                        x_82 = x_0;
                        math.field_0 = x3;
                        local.field_0 = x_82;
                    }
                }
                interpolateClamped = exe::Math_InterpolateClamped(local.field_8, local.field_4, local.field_0, math.field_0, lengthFloatThreshold);
            }
            else {
                global_F876B0 = g_F876B0;
                value2 = 0;
            }
            float x_C = local.field_C;
            local.field_10 = floatOf(global_F876B0 - object->field_4);
            local.field_10 = float(s32(bitsOf(local.field_10))) / interpolateClamped;
            if (!(x_C >= 1.0f)) x_C = exe::Math_InterpolateClamped(1e+01f, local.field_C, 3e+01f, 1.0f, interpolateClamped);
            const s32 value5 = s32(x_C * local.field_10 * -8.0f);
            result2 = -7 - value5;
            if (-7 - value5 >= 0) {
                if (result2 > 64) result2 = 64;
                priority = u8(result2);
                leave = true;
            }
            else {
                priority = 0;
                result2 = 0;
                leave = true;
            }
        }
    } while (false);
    if (!leave) {
        if (u8(value) == 0) {
            value2 = 0;
        }
        else {
            priority = 64;
            value2 = 6;
        }
    }
    const s32 value6 = (result2 & ~0xFFu) | priority;
    if (s8(value6) <= 0) return false;
    const s32 value7 = s8(value6);
    const s32 entry_F1B04C = table_F1B04C[value7];
    const s32 value8 = value7 - 1;
    if (entry_F1B04C >= 768) return false;
    Object_10* object3 = pointer<Object_10>(value8 * 768 + entry_F1B04C);
    table_F57150[s32(addressOf(object3))].address = addressOf(entityPose);
    object3->field_F1B150 = u8(value2);
    table_F1B050[value8] = entry_F1B04C + 1;
    table_F27150[s32(addressOf(object3))].address = addressOf(object);
    return true;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_Replication_BuildSyncDelta), "net_replication_build_sync_delta", "Replication_BuildSyncDelta", GAME_CDECL(Replication_BuildSyncDelta)},
};
const bool installed = install(rows);
}  // namespace
}
