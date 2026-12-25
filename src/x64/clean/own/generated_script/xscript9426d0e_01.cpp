// xscript9426d0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/scene/map_edge.h"
#include "own/weapons/scale_fire.h"
#include "xscript9426d0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript9426d0e {
namespace {
// 9426D0
// to polish: block left with break, long
LuaSpawn* LuaSpawn_LineSearch(LuaSpawn* self, s32 extra, LuaSpawn* luaSpawn, Vec3* to, u8* to2) {
    struct { Object_3 part; u8 rest[60]; } local2_{};
    Object_3& local2 = local2_.part;
    local2.luaSpawn_40.address = addressOf(self);
    local2.field_18 = floatOf(extra);
    *to2 = 0;
    std::memset(&local2.field_50, 1, 256u);
    local2.field_38 = luaSpawn->field_0;
    const double value = float(double(to->x) - local2.field_38);
    local2.field_28.field_0 = float(value);
    Object_2 local{};
    local.field_0 = luaSpawn->field_4;
    local2.field_34 = float(double(to->y) - local.field_0);
    local2.field_2C = local2.field_34;
    local.field_8 = luaSpawn->field_8;
    local.field_C = float(double(to->z) - local.field_8);
    local2.field_30 = local.field_C;
    local.field_4 = exe::Vector3f_Length(&local2.field_28);
    const double value_4 = local.field_4;
    if (value_4 > 0.0) {
        local.field_4 = float(1.0 / value_4);
    }
    else {
        local.field_4 = float(0.0);
    }
    const double value_42 = local.field_4;
    local2.field_C = float(local2.field_28.field_0 * value_42);
    local2.field_10 = float(local2.field_2C * value_42);
    local2.field_14 = float(value_42 * local2.field_30);
    local2.field_28.field_0 = local2.field_C;
    local2.field_2C = local2.field_10;
    local2.field_30 = local2.field_14;
    local.field_10 = float(value);
    local.field_14 = local2.field_34;
    local.field_18 = local.field_C;
    const double value_14 = local.field_14;
    const double value_10 = local.field_10;
    const double value_18 = local.field_18;
    local.field_C = float(value_14 * value_14 + value_10 * value_10 + value_18 * value_18);
    const double value_C = local.field_C;
    if (value_C > 1e-10) {
        local.field_C = float(std::sqrt(value_C));
        local.field_4 = local.field_C;
    }
    else {
        local.field_4 = float(0.0);
    }
    auto* world = g_E188A8.get();
    local.field_10 = local2.field_38;
    local.field_14 = local.field_0;
    const double value_8 = local.field_8;
    local.field_8 = float(local.field_4 * 0.00390625);
    local.field_18 = float(value_8);
    double value_82 = local.field_8;
    local2.field_0 = float(local2.field_C * value_82);
    local2.field_4 = float(local2.field_10 * value_82);
    local2.field_8 = float(local2.field_14 * value_82);
    s32 value2 = 0;
    for (;;) {
        const double value_102 = local.field_10;
        const double value_182 = local.field_18;
        if (!(::map::edgeOf(world).west > value_102) && !(value_102 > ::map::edgeOf(world).east) && !(value_182 > ::map::edgeOf(world).north) && !(::map::edgeOf(world).south > value_182)) {
            if (10.0 > luaSpawn->field_4) {
                at<double>(&local2, 56) = value_82;
                if (value_82 > 0.0) {
                    double value3 = 0.0;
                    bool leave = false;
                    for (;;) {
                        local2.field_1C = float(local2.field_C * value3);
                        local2.field_20 = float(local2.field_10 * value3);
                        local2.field_24 = float(value3 * local2.field_14);
                        local2.field_44 = float(double(local2.field_1C) + local.field_10);
                        local2.field_48 = float(double(local2.field_20) + local.field_14);
                        local2.field_4C = float(double(local2.field_24) + local.field_18);
                        if (exe::World_GroundHeightAt(world->world_19CC, &local2.field_44, &local) && local.field_0 > -10.0) {
                            world = g_E188A8.get();
                            at<u8>(&local2.field_50, value2) = 0;
                            leave = true;
                            break;
                        }
                        if (at<u8>(&local2.field_50, value2) == 0) break;
                        value3 = float(value3 + 50.0);
                        if (!(at<double>(&local2, 56) > value3)) break;
                        world = g_E188A8.get();
                    }
                    if (!leave) world = g_E188A8.get();
                }
            }
        }
        else {
            at<u8>(&local2.field_50, value2) = 0;
        }
        ++value2;
        local.field_10 = float(double(local2.field_0) + local.field_10);
        local.field_14 = float(double(local2.field_4) + local.field_14);
        local.field_18 = float(double(local2.field_8) + local.field_18);
        if (value2 >= 256) break;
        value_82 = local.field_8;
    }
    auto* commandUnits = world->world_19CC->commandUnits.get();
    s32 value_183{};
    double value4{};
    s32 value_54{};
    double value_43{};
    while (commandUnits) {
        auto* child_8 = commandUnits->field_8.get();
        if (child_8->field_C8 == 0) {
            auto* entityPose_3C = child_8->entityPose_3C.get();
            if (entityPose_3C) exe::EntityPose_RefreshWorld(entityPose_3C, 0);
            auto* entityPose_3C2 = child_8->entityPose_3C.get();
            Matrix* multiply4x4{};
            if (!entityPose_3C2) {
                multiply4x4 = &child_8->field_74;
            }
            else {
                multiply4x4 = exe::Matrix_Multiply4x4(&child_8->field_74, &local2.field_150, &entityPose_3C2->world);
            }
            child_8->field_CC = multiply4x4->row;
            child_8->field_D0 = multiply4x4->field_4;
            child_8->field_D4 = multiply4x4->field_8;
            child_8->field_D8 = multiply4x4->w0;
            child_8->field_DC = multiply4x4->up;
            child_8->field_E0 = multiply4x4->field_14;
            child_8->field_E4 = multiply4x4->field_18;
            child_8->field_E8 = multiply4x4->w1;
            child_8->field_EC = multiply4x4->forward;
            child_8->field_F0 = multiply4x4->field_24;
            child_8->field_F4 = multiply4x4->field_28;
            child_8->field_F8 = multiply4x4->w2;
            child_8->field_FC = multiply4x4->place;
            child_8->field_100 = multiply4x4->field_34;
            child_8->field_104 = multiply4x4->field_38;
            child_8->field_108 = multiply4x4->one;
            child_8->field_C8 = 1;
            child_8->field_10C = 0;
        }
        do {
            value_43 = luaSpawn->field_4;
            value_183 = bitsOf(local2.field_18);
            value_54 = child_8->field_54;
            local2.field_0 = child_8->field_FC;
            local2.field_4 = child_8->field_100;
            local2.field_8 = child_8->field_104;
            local.field_0 = float(value_43 - local2.field_4);
            if (value_54 == value_183) {
                local.field_0 = floatOf(bitsOf(local.field_0) & 0x7FFFFFFFu);
                if (local.field_0 > 100.0) break;
                value4 = 100.0;
            }
            else {
                local.field_0 = floatOf(bitsOf(local.field_0) & 0x7FFFFFFFu);
                if (local.field_0 > 500.0) break;
                value4 = 2000.0;
            }
            local.field_8 = float(value4);
            exe::LuaSpawn_ClearMaskInSphere(luaSpawn, &local2.field_28, local.field_4, &local2, local.field_8, &local2.field_50);
        } while (false);
        commandUnits = commandUnits->field_4.get();
    }
    s32 value5 = 0;
    bool leave2 = false;
    while (at<u8>(&local2.field_50, value5) == 0) {
        if (at<u8>(&local2.field_50, value5 + 1) != 0) {
            ++value5;
            break;
        }
        if (at<u8>(&local2.field_50, value5 + 2) != 0) {
            value5 += 2;
            break;
        }
        if (at<u8>(&local2.field_50, value5 + 3) != 0) {
            value5 += 3;
            break;
        }
        value5 += 4;
        if (value5 >= 256) {
            leave2 = true;
            break;
        }
    }
    if (!leave2 && value5 < 256) *to2 = 1;
    auto* luaSpawn_40 = local2.luaSpawn_40.get();
    const double value_44 = local.field_4;
    local2.field_0 = float(local2.field_C * value_44);
    local2.field_4 = float(local2.field_10 * value_44);
    local2.field_8 = float(value_44 * local2.field_14);
    local2.field_18 = float(double(value5) * 0.00390625);
    const double value_184 = local2.field_18;
    local2.field_1C = float(local2.field_0 * value_184);
    local2.field_20 = float(local2.field_4 * value_184);
    local2.field_24 = float(value_184 * local2.field_8);
    luaSpawn_40->field_0 = float(double(luaSpawn->field_0) + local2.field_1C);
    luaSpawn_40->field_4 = float(double(local2.field_20) + luaSpawn->field_4);
    luaSpawn_40->field_8 = float(double(luaSpawn->field_8) + local2.field_24);
    return luaSpawn_40;
}

// 942CB0
// to polish: 37 places without a name, block left with break, long
LuaSpawn* LuaSpawn_PlaceDirectly(LuaSpawn* self, SpawnRequest* spawnRequest, Vec3* to, float x2, float x3, float x4, float x5, float x6, s32 arg7) {
    struct { Object_15 part; u8 rest[8]; } local5_{};
    Object_15& local5 = local5_.part;
    local5.spawnRequest_50.address = addressOf(spawnRequest);
    LuaSpawn luaSpawn{};
    luaSpawn.luaSpawn_C.address = addressOf(self);
    s32 value = 0;
    Object_11 local{};
    Object_13 local2{};
    Object_14 local3{};
    Object_14 local4{};
    float x_4{};
    float x{};
    Vec3* p{};
    float x_8{};
    float x_82{};
    float x7{};
    float x8{};
    float x_24{};
    LuaSpawn* luaSpawn_C{};
    World* world{};
    float x_0{};
    float x_7128{};
    float x9{};
    float x_4C{};
    float x_30{};
    float x_02{};
    float x10{};
    float x11{};
    float x_03{};
    LuaSpawn* luaSpawn_C2{};
    float z{};
    s32 value2{};
    float x12{};
    float x_242{};
    float x13{};
    s32 value_0{};
    float x14{};
    float x15{};
    float x16{};
    float x_04{};
    float x_1C{};
    World* world2{};
    LuaSpawn* luaSpawn_C3{};
    float x17{};
    float* p2{};
    s32 value3{};
    float x18{};
    float x19{};
    s32 value4{};
    LuaSpawn* luaSpawn_C4{};
    float x_05{};
    float x20{};
    Object_14* object{};
    bool memberPlacementLegal{};
    float x_83{};
    Vec3* p3{};
    float x21{};
    bool leave{};
    float x22{};
    do {
        exe::LuaSpawn_RingPoints(&luaSpawn, &local5.field_34.field_10, to, x2, x3, x4, x5, x6);
        local2.items_0[0] = bitsOf(local5.field_34.field_10 - luaSpawn.field_0);
        local2.items_0[1] = bitsOf(local5.field_34.field_14 - luaSpawn.field_4);
        local2.items_0[2] = bitsOf(local5.field_4C - luaSpawn.field_8);
        float x23 = 0.0f;
        leave = false;
        for (;;) {
            part<float>(local5.items_0, 0) = 1e+02f;
            part<float>(local5.items_0, 8) = 1e+02f;
            local5.field_28 = floatOf(local2.items_0[0]) * x23;
            part<float>(local5.items_0, 12) = 5e+02f;
            local5.field_2C = floatOf(local2.items_0[1]) * x23;
            part<float>(local5.items_0, 16) = 0.0f;
            part<float>(local5.items_0, 20) = 1e+04f;
            local5.field_30 = x23 * floatOf(local2.items_0[2]);
            part<float>(local5.items_0, 4) = 2e+03f;
            at<float>(&local5.field_34, 0) = local5.field_28 + luaSpawn.field_0;
            part<float>(local5.items_0, 24) = 4e+06f;
            local5.field_34.field_4 = local5.field_2C + luaSpawn.field_4;
            local5.field_34.field_8 = local5.field_30 + luaSpawn.field_8;
            if (exe::SpawnRequest_MemberPlacementLegal(spawnRequest, &local5.field_34, arg7, 0, 0, &local5)) {
                leave = true;
                break;
            }
            x23 += 0.25f;
            if (!(1.0f > x23)) {
                if (u8(arg7) != 0) {
                    x17 = 0.0f;
                    do {
                        part<float>(local5.items_0, 0) = 1e+02f;
                        part<float>(local5.items_0, 8) = 1e+02f;
                        local2.items_0[3] = bitsOf(floatOf(local2.items_0[0]) * x17);
                        part<float>(local5.items_0, 12) = 5e+02f;
                        local2.items_0[4] = bitsOf(floatOf(local2.items_0[1]) * x17);
                        part<float>(local5.items_0, 16) = 0.0f;
                        part<float>(local5.items_0, 20) = 1e+04f;
                        local2.items_0[5] = bitsOf(x17 * floatOf(local2.items_0[2]));
                        part<float>(local5.items_0, 4) = 2e+03f;
                        at<float>(&local3, 0) = floatOf(local2.items_0[3]) + luaSpawn.field_0;
                        part<float>(local5.items_0, 24) = 4e+06f;
                        local3.field_4 = floatOf(local2.items_0[4]) + luaSpawn.field_4;
                        local3.field_8 = floatOf(local2.items_0[5]) + luaSpawn.field_8;
                        local3.field_4 += 1e+03f;
                        if (exe::SpawnRequest_MemberPlacementLegal(spawnRequest, &local3, arg7, 0, 0, &local5)) {
                            luaSpawn_C4 = luaSpawn.luaSpawn_C.get();
                            luaSpawn_C4->field_0 = at<float>(&local3, 0);
                            luaSpawn_C4->field_4 = local3.field_4;
                            luaSpawn_C4->field_8 = local3.field_8;
                            return luaSpawn_C4;
                        }
                        x17 += 0.25f;
                    } while (1.0f > x17);
                }
                ++value;
                if (value < 8) break;
                do {
                    x_04 = luaSpawn.field_0;
                    world2 = g_E188A8.get();
                    if (!(::map::edgeOf(world2).west > x_04) && !(x_04 > ::map::edgeOf(world2).east)) {
                        x_83 = luaSpawn.field_8;
                        if (!(x_83 > ::map::edgeOf(world2).north) && !(::map::edgeOf(world2).south > x_83)) {
                            x_0 = floatOf(local2.items_0[0]);
                            x_02 = floatOf(local2.items_0[1]);
                            x_03 = floatOf(local2.items_0[2]);
                            x10 = std::sqrt(x_02 * x_02 + x_0 * x_0 + x_03 * x_03);
                            x12 = !(x10 > 0.0f) ? 0.0f : 1.0f / x10;
                            local2.items_0[3] = bitsOf(x12 * floatOf(local2.items_0[0]));
                            local2.items_0[4] = bitsOf(floatOf(local2.items_0[1]) * x12);
                            local2.items_0[5] = bitsOf(x12 * floatOf(local2.items_0[2]));
                            const float far = ::scale_fire::spawnFar();   // ours [scale_fire] big_map: 300 km (game 40 km: no border found on maps above 80 km)
                            local5.field_28 = floatOf(local2.items_0[3]) * far;
                            local5.field_2C = floatOf(local2.items_0[4]) * far;
                            local5.field_30 = far * floatOf(local2.items_0[5]);
                            local2.items_0[3] = bitsOf(local5.field_28 + luaSpawn.field_0);
                            local2.items_0[4] = bitsOf(local5.field_2C + luaSpawn.field_4);
                            local2.items_0[5] = bitsOf(local5.field_30 + luaSpawn.field_8);
                            local5.field_1C = floatOf(local2.items_0[3]);
                            local5.field_20 = floatOf(local2.items_0[4]);
                            local5.field_24 = floatOf(local2.items_0[5]);
                            break;
                        }
                    }
                    local5.field_1C = to->x;
                    local5.field_20 = to->y;
                    local5.field_24 = to->z;
                } while (false);
                do {
                    exe::World_FirstBoxEdgeCrossing(world2, &luaSpawn, &local5.field_1C, &local4, &local5.field_7C, &local5.field_70, as<Object_12>(local.items_3));
                    world = g_E188A8.get();
                    x_7128 = ::map::edgeOf(world).east;
                    if (s32(local.items_3[0]) == 0) {
                        x14 = to->x;
                        if (!(::map::edgeOf(world).west > x14) && !(x14 > ::map::edgeOf(world).east)) {
                            z = to->z;
                            if (!(z > ::map::edgeOf(world).north) && !(::map::edgeOf(world).south > z)) break;
                        }
                        if (exe::Game_PointOutsideMapBounds(world, &luaSpawn)) {
                            part<float>(local.items_3, 1) = x_7128 - 1.0f;
                            luaSpawn.field_10 = part<float>(local.items_3, 1);
                            x13 = 1.0f - x_7128;
                            x_1C = local5.field_1C;
                            x = !(x13 > x_1C) ? (!(x_1C > luaSpawn.field_10) ? local5.field_1C : luaSpawn.field_10) : x13;
                            local5.field_1C = x;
                            x_242 = part<float>(local.items_3, 1);
                            part<float>(local.items_3, 1) = x13;
                            x_24 = local5.field_24;
                            if (part<float>(local.items_3, 1) > x_24) {
                                x_242 = part<float>(local.items_3, 1);
                            }
                            else if (!(x_24 > x_242)) x_242 = local5.field_24;
                            local5.field_24 = x_242;
                            exe::World_FirstBoxEdgeCrossing(world, &luaSpawn, &local5.field_1C, &local4, &local5.field_7C, &local5.field_70, as<Object_12>(local.items_3));
                        }
                    }
                } while (false);
                x19 = at<float>(&local4, 0);
                local4.field_4 = x4;
                if (x19 + 1.0f >= x_7128) {
                    at<float>(&local3, 0) = 0.0f;
                    local3.field_4 = 0.0f;
                    at<float>(&local4, 0) = x_7128 - 1.0f;
                    local3.field_8 = -1e+02f;
                    local3.field_C = 0.0f;
                    local3.field_10 = 0.0f;
                    local3.field_14 = 1e+02f;
                }
                else {
                    x_82 = local4.field_8;
                    if (x_82 + 1.0f >= x_7128) {
                        at<float>(&local3, 0) = -1e+02f;
                        local3.field_4 = 0.0f;
                        local3.field_8 = 0.0f;
                        local4.field_8 = x_7128 - 1.0f;
                        local3.field_C = 1e+02f;
                        local3.field_10 = 0.0f;
                        local3.field_14 = 0.0f;
                    }
                    else {
                        x9 = -x_7128;
                        if (x9 >= x19 - 1.0f) {
                            at<float>(&local3, 0) = 0.0f;
                            local3.field_4 = 0.0f;
                            local3.field_8 = 1e+02f;
                            local3.field_C = 0.0f;
                            at<float>(&local4, 0) = 1.0f - x_7128;
                            local3.field_10 = 0.0f;
                            local3.field_14 = -1e+02f;
                        }
                        else if (x9 >= x_82 - 1.0f) {
                            at<float>(&local3, 0) = 1e+02f;
                            local3.field_4 = 0.0f;
                            local4.field_8 = 1.0f - x_7128;
                            local3.field_8 = 0.0f;
                            local3.field_C = -1e+02f;
                            local3.field_10 = 0.0f;
                            local3.field_14 = 0.0f;
                        }
                    }
                }
                part<float>(local5.items_0, 16) = 0.0f;
                part<float>(local5.items_0, 0) = 1e+02f;
                part<float>(local5.items_0, 8) = 1e+02f;
                part<float>(local5.items_0, 20) = 1e+04f;
                part<float>(local5.items_0, 4) = 2e+03f;
                part<float>(local5.items_0, 12) = 5e+02f;
                part<float>(local5.items_0, 24) = 4e+06f;
                memberPlacementLegal = exe::SpawnRequest_MemberPlacementLegal(spawnRequest, &local4, arg7, 0, 0, &local5);
                x21 = at<float>(&local4, 0);
                if (memberPlacementLegal) {
                    luaSpawn_C2 = luaSpawn.luaSpawn_C.get();
                    luaSpawn_C2->field_0 = x21;
                    luaSpawn_C2->field_4 = local4.field_4;
                    luaSpawn_C2->field_8 = local4.field_8;
                    return luaSpawn_C2;
                }
                x_4 = local4.field_4;
                x_8 = local4.field_8;
                part<float>(local5.items_0, 12) = x21;
                part<float>(local5.items_0, 16) = x_4;
                part<float>(local5.items_0, 0) = x21;
                part<float>(local5.items_0, 4) = x_4;
                part<float>(local5.items_0, 20) = x_8;
                part<float>(local5.items_0, 8) = x_8;
                local2.items_0[1] = 2;
                local2.items_0[0] = 2;
                while (local2.items_0[0] >= 0 || local2.items_0[1] >= 0) {
                    value2 = 0;
                    do {
                        value_0 = local2.items_0[value2];
                        if (value_0 >= 0) {
                            value3 = value2 * 12;
                            object = as<Object_14>(&local5.items_0[value3]);
                            p = as<Vec3>(advance(&local3, value3));
                            at<float>(object, 0) = at<float>(&local5, value3) + at<float>(&local3, value3);
                            object->field_4 = p->y + object->field_4;
                            object->field_8 = p->z + object->field_8;
                            x16 = at<float>(object, 0);
                            if (x16 > x_7128) {
                                at<float>(object, 0) = x_7128;
                                if (value2 == 0) {
                                    part<float>(local.items_3, 1) = 1.0f;
                                }
                                else {
                                    part<float>(local.items_3, 1) = -1.0f;
                                }
                                x7 = 1e+02f * part<float>(local.items_3, 1);
                                p->x = 0.0f;
                                local5.field_4C = x7;
                                p->y = 0.0f;
                                x_4C = local5.field_4C;
                                local2.items_0[value2] = value_0 - 1;
                                p->z = x_4C;
                            }
                            else {
                                p2 = as<float>(advance(&local5, value3 + 8));
                                x20 = at<float>(&local5, value3 + 8);
                                if (x20 > x_7128) {
                                    *p2 = x_7128;
                                    if (value2 == 0) {
                                        luaSpawn.field_10 = -1.0f;
                                    }
                                    else {
                                        luaSpawn.field_10 = 1.0f;
                                    }
                                    x15 = 1e+02f * luaSpawn.field_10;
                                    p->y = 0.0f;
                                    local2.items_0[3] = bitsOf(x15);
                                    p->z = 0.0f;
                                    x_05 = floatOf(local2.items_0[3]);
                                    local2.items_0[value2] = value_0 - 1;
                                    p->x = x_05;
                                }
                                else {
                                    x22 = -x_7128;
                                    if (x22 > x16) {
                                        at<float>(object, 0) = x22;
                                        if (value2 == 0) {
                                            local5.field_34.field_C = -1.0f;
                                        }
                                        else {
                                            local5.field_34.field_C = 1.0f;
                                        }
                                        x8 = 1e+02f * local5.field_34.field_C;
                                        p->x = 0.0f;
                                        local5.field_30 = x8;
                                        p->y = 0.0f;
                                        x_30 = local5.field_30;
                                        local2.items_0[value2] = value_0 - 1;
                                        p->z = x_30;
                                    }
                                    else if (x22 > x20) {
                                        *p2 = x22;
                                        x11 = value2 == 0 ? 1.0f : -1.0f;
                                        p->y = 0.0f;
                                        at<float>(&local5.field_34, 0) = 1e+02f * x11;
                                        p->z = 0.0f;
                                        x18 = at<float>(&local5.field_34, 0);
                                        local2.items_0[value2] = value_0 - 1;
                                        p->x = x18;
                                    }
                                }
                            }
                            local5.field_54 = 1e+02f;
                            local5.field_5C = 1e+02f;
                            local5.field_60 = 5e+02f;
                            local5.field_68 = 1e+04f;
                            local5.field_58 = 2e+03f;
                            local5.field_64 = 0.0f;
                            local5.field_6C = 4e+06f;
                            if (exe::SpawnRequest_MemberPlacementLegal(local5.spawnRequest_50, object, arg7, 0, 0, &local5.field_54)) {
                                luaSpawn_C3 = luaSpawn.luaSpawn_C.get();
                                value4 = value2 * 3;
                                p3 = as<Vec3>(advance(&local5, value4 * 4));
                                luaSpawn_C3->field_0 = at<float>(&local5, value4 * 4);
                                luaSpawn_C3->field_4 = p3->y;
                                luaSpawn_C3->field_8 = p3->z;
                                return luaSpawn_C3;
                            }
                        }
                        ++value2;
                    } while (value2 < 2);
                }
                luaSpawn_C = luaSpawn.luaSpawn_C.get();
                luaSpawn_C->field_0 = 0.0f;
                luaSpawn_C->field_4 = 1e+01f;
                luaSpawn_C->field_8 = 0.0f;
                return luaSpawn_C;
            }
        }
    } while (!leave);
    auto* luaSpawn_C5 = luaSpawn.luaSpawn_C.get();
    luaSpawn_C5->field_0 = at<float>(&local5.field_34, 0);
    luaSpawn_C5->field_4 = local5.field_34.field_4;
    luaSpawn_C5->field_8 = local5.field_34.field_8;
    return luaSpawn_C5;
}

// 944210
void SpawnMember_ReadLuaTable(SpawnMember* self, s32 extra, LuaTable* luaTable) {
    exe::LuaTable_CopyIntoPropertyBag(luaTable, self->scenePropertyBag_C);
    auto* find = exe::ScenePropertyBag_Find(self->scenePropertyBag_C, kText_Type);
    self->field_0 = !find || find->vehicleClass_C.address == 0 ? 0 : exe::VehicleClass_GetOrCreate(find->vehicleClass_C, 1, extra);   // memreview: no Type, no class: LuaSpawnNew refuses it
    const s32 stringValue = exe::SceneProperty_GetStringValue(exe::ScenePropertyBag_Find(self->scenePropertyBag_C, kText_Name));
    auto* string = &self->field_4;
    s32 value{};
    if (stringValue == 0) {
        value = 0;
    }
    else {
        value = s32(std::strlen(as<char>(pointer<void>(stringValue))));
    }
    exe::NativeString_Resize(string, value, 0);
    auto* characters = string->characters.get();
    if (characters) std::memcpy(characters, pointer<void>(stringValue), u32(string->length));
}

// ---- functions whose arguments come in registers
void enter_944210(Cpu& c) { enterPrivate(c, 1, [&] { return SpawnMember_ReadLuaTable(incoming<SpawnMember*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<LuaTable*>(c, 0)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::script::LuaSpawn_LineSearch), "auto_script", "LuaSpawn_LineSearch", GAME_REGISTERS(LuaSpawn_LineSearch)},
    {EXE_ROW(fn::script::LuaSpawn_PlaceDirectly), "auto_script", "LuaSpawn_PlaceDirectly", GAME_REGISTERS(LuaSpawn_PlaceDirectly)},
    {s32(game::exe::fn::script::BSP_SpawnMember_ReadLuaTable), "auto_script", "SpawnMember_ReadLuaTable", enter_944210},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00944210 = &::game::xscript9426d0e::enter_944210; extern "C" void k3_00944210(x32::Cpu& c) { k3a_00944210(c); }   // K3 direct target (batch 6: adapter of this module)
