// xai9d4e30e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai9d4e30e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai9d4e30e {
namespace {
// 9D4E30
s32 BotTask_MakeTorpedo(BotTask* self, s32 extra) {
    auto* allocate2 = as<BotTaskTorpedo>(allocate(2012u));
    if (!allocate2) return 0;
    return exe::BotTaskTorpedo_Construct(allocate2, self, extra);
}

// 9D53B0
s32 read_NavigatorBot_parameters(NamedObject* self, LuaObject* luaObject, s32 arg2) {
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    auto* byName = exe::LuaObject_GetByName(luaObject, &luaObject2, kText_SubAttackDistMultiplier);
    auto* object = as<Object_4>(self + arg2);
    object->field_C = exe::LuaObject_GetNumber(byName);
    exe::LuaObject_Destruct(&luaObject2, 0);
    struct { LuaObject part; u8 rest[16]; } luaObject3_{};
    LuaObject& luaObject3 = luaObject3_.part;
    object->field_10 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(luaObject, &luaObject3, kText_TorpedoPredict), &luaObject2, 1));
    exe::LuaObject_Destruct(&luaObject3, exe::LuaObject_Destruct(&luaObject2, 0));
    object->field_14 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_TorpedoPredict), &luaObject3, 2));
    exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Destruct(&luaObject3, 0));
    object->field_1C = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_TorpedoObservation), &luaObject3, 1), 1.0f);
    exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Destruct(&luaObject3, 0));
    object->field_20 = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_TorpedoObservation), &luaObject3, 2), 4.0f);
    exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Destruct(&luaObject3, 0));
    object->field_24 = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(luaObject, &luaObject3, kText_TorpedoObservationSubAddon), 2.0f);
    exe::LuaObject_Destruct(&luaObject3, 0);
    object->field_28 = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_TorpedoSpdErr), &luaObject3, 1), 0);
    exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Destruct(&luaObject3, 0));
    object->field_2C = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_TorpedoSpdErr), &luaObject3, 2), 0);
    exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Destruct(&luaObject3, 0));
    struct { LuaObject part; u8 rest[16]; } luaObject4_{};
    LuaObject& luaObject4 = luaObject4_.part;
    object->field_18 = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(luaObject, &luaObject4, kText_TorpedoPredictReferenceLength), 1e+02f);
    return exe::LuaObject_Destruct(&luaObject4, 0);
}

// 9D5E10
s32 ShipAiDebug_ColourRecordA() {
    if (g_F8A69C & 1) return s32(game::exe::var::data::data_F8A68C);
    global<u32>(game::exe::var::data::data_F8A69C) |= 1;
    g_F8A68C = 0.5f;
    g_F8A690 = 0.5f;
    g_F8A694 = 0.5f;
    g_F8A698 = 1.0f;
    return s32(game::exe::var::data::data_F8A68C);
}

// 9D5EB0
void ShipAiPathNode_ObserverDestructBody(ShipAiPathNode* self) {
    self->table = kTable_ShipAiPathNode;
    auto* side = self->side.get();
    if (side) exe::Observer_UnregisterPair(side, self);
    exe::CallbackOwner_Destroy(self);
}

// 9D60F0
void ShipAiObserverMember_DestructBody(ShipAiObserverMember* self) {
    self->field_0 = kTable_ShipAiObserverMember;
    auto* observer_14 = self->observer_14.get();
    if (observer_14) exe::Observer_UnregisterPair(observer_14, self);
    exe::CallbackOwner_Destroy(self);
}

// 9D66B0
PassSideMessage* PassSideMessage_Construct(PassSideMessage* self, Object_10* object, s32 arg2) {
    exe::SessionMessage_ConstructBase(self, 143);
    self->field_18 = 0;
    self->field_1A = 0;
    self->other = 1;
    self->sender = kTable_SessionMessage;
    self->field_1C = object->field_174;
    self->field_20 = arg2;
    return self;
}

// 9D7040
void ShipAiPathNode_ObserverDestructBody2(ShipAiPathNode* self) {
    exe::ShipAiPathNode_ObserverDestructBody(self);
}

// 9D7AF0
// to polish: block left with break, long
Object_12* ShipAi_ObstacleNodePassCorner(ShipAi* self, Object_12* object, Object_13* object2, u32) {
    if (self->field_68 != 0) {
        object->field_0 = self->field_44;
        object->field_4 = self->field_48;
        return object;
    }
    float x{};
    float x2{};
    float x3{};
    float x4{};
    float x5{};
    float x6{};
    do {
        const float x7 = object2->field_4 - self->field_48;
        const float x8 = object2->field_0 - self->field_44;
        const float x9 = self->field_4C * x8 + self->field_50 * x7;
        const float x10 = x8 * self->field_54 + x7 * self->field_58;
        float x11{};
        float x12{};
        float x13{};
        float x_44{};
        float x14{};
        float x15{};
        float x16{};
        float x_442{};
        float x17{};
        float x18{};
        if (self->field_88 == 1) {
            if (!(x9 >= 0.0f)) {
                if (x10 >= 0.0f) {
                    const float x_5C = self->field_5C;
                    const float x_60 = self->field_60;
                    x5 = self->field_54 * x_60;
                    x2 = x_60 * self->field_58;
                    x = self->field_48 - x_5C * self->field_50;
                    x6 = self->field_44 - x_5C * self->field_4C;
                    if (x_5C >= -x9) break;
                    x4 = x6 - x5;
                    x3 = x - x2;
                    object->field_0 = x4;
                    object->field_4 = x3;
                    return object;
                }
                const float x_602 = self->field_60;
                x5 = self->field_54 * x_602;
                x2 = x_602 * self->field_58;
                const float x_5C2 = self->field_5C;
                x16 = self->field_4C * x_5C2;
                x11 = x_5C2 * self->field_50;
                x_442 = self->field_44;
                if (x_602 >= -x10) {
                    x6 = x_442 - x16;
                    x = self->field_48 - x11;
                    x4 = x6 - x5;
                    x3 = x - x2;
                    object->field_0 = x4;
                    object->field_4 = x3;
                    return object;
                }
                x6 = x_442 + x16;
                x = self->field_48 + x11;
                x4 = x6 - x5;
                x3 = x - x2;
                object->field_0 = x4;
                object->field_4 = x3;
                return object;
            }
            if (!(x10 >= 0.0f)) {
                const float x_5C3 = self->field_5C;
                const float x_603 = self->field_60;
                x5 = self->field_54 * x_603;
                x2 = x_603 * self->field_58;
                x = self->field_48 + x_5C3 * self->field_50;
                x6 = x_5C3 * self->field_4C + self->field_44;
                if (!(x_5C3 >= x9)) break;
                x4 = x6 - x5;
                x3 = x - x2;
                object->field_0 = x4;
                object->field_4 = x3;
                return object;
            }
            const float x_604 = self->field_60;
            x12 = self->field_54 * x_604;
            if (x_604 >= x10) {
                const float x_5C4 = self->field_5C;
                x4 = self->field_44 + x_5C4 * self->field_4C + x12;
                x3 = self->field_48 + x_5C4 * self->field_50 + x_604 * self->field_58;
                object->field_0 = x4;
                object->field_4 = x3;
                return object;
            }
            x14 = x_604 * self->field_58;
            const float x_5C5 = self->field_5C;
            x13 = x_5C5 * self->field_4C;
            x15 = x_5C5 * self->field_50;
            x_44 = self->field_44;
        }
        else {
            if (!(0.0f > x9)) {
                if (x10 >= 0.0f) {
                    const float x_5C6 = self->field_5C;
                    const float x_605 = self->field_60;
                    if (x_5C6 >= x9) {
                        x12 = x_605 * self->field_54;
                        x14 = x_605 * self->field_58;
                        x18 = x_5C6 * self->field_4C + self->field_44;
                        x17 = self->field_48 + x_5C6 * self->field_50;
                        x4 = x18 + x12;
                        x3 = x17 + x14;
                        object->field_0 = x4;
                        object->field_4 = x3;
                        return object;
                    }
                    x5 = self->field_54 * x_605;
                    x2 = x_605 * self->field_58;
                    x16 = x_5C6 * self->field_4C;
                    x11 = x_5C6 * self->field_50;
                }
                else {
                    const float x_606 = self->field_60;
                    x5 = self->field_54 * x_606;
                    x2 = x_606 * self->field_58;
                    const float x_5C7 = self->field_5C;
                    x16 = x_5C7 * self->field_4C;
                    x11 = x_5C7 * self->field_50;
                    if (!(x_606 >= -x10)) {
                        x_442 = self->field_44;
                        x6 = x_442 - x16;
                        x = self->field_48 - x11;
                        x4 = x6 - x5;
                        x3 = x - x2;
                        object->field_0 = x4;
                        object->field_4 = x3;
                        return object;
                    }
                }
                x6 = x16 + self->field_44;
                x = self->field_48 + x11;
                x4 = x6 - x5;
                x3 = x - x2;
                object->field_0 = x4;
                object->field_4 = x3;
                return object;
            }
            if (!(x10 >= 0.0f)) {
                const float x_5C8 = self->field_5C;
                const float x_607 = self->field_60;
                x5 = x_607 * self->field_54;
                x2 = x_607 * self->field_58;
                x = self->field_48 - x_5C8 * self->field_50;
                x6 = self->field_44 - x_5C8 * self->field_4C;
                if (!(x_5C8 >= -x9)) break;
                x4 = x6 - x5;
                x3 = x - x2;
                object->field_0 = x4;
                object->field_4 = x3;
                return object;
            }
            const float x_608 = self->field_60;
            x12 = x_608 * self->field_54;
            x14 = x_608 * self->field_58;
            const float x_5C9 = self->field_5C;
            x13 = self->field_4C * x_5C9;
            x15 = x_5C9 * self->field_50;
            x_44 = self->field_44;
            if (!(x_608 >= x10)) {
                x18 = x_44 + x13;
                x17 = self->field_48 + x15;
                x4 = x18 + x12;
                x3 = x17 + x14;
                object->field_0 = x4;
                object->field_4 = x3;
                return object;
            }
        }
        x18 = x_44 - x13;
        x17 = self->field_48 - x15;
        x4 = x18 + x12;
        x3 = x17 + x14;
        object->field_0 = x4;
        object->field_4 = x3;
        return object;
    } while (false);
    x4 = x6 + x5;
    x3 = x + x2;
    object->field_0 = x4;
    object->field_4 = x3;
    return object;
}

// 9D8860
Object_14* ShipAi_ObstacleNodeSupportPoint(ShipAi* self, Object_14* object, Object_15* object2) {
    if (self->field_68 != 0) {
        object->field_0 = self->field_44;
        object->field_4 = self->field_48;
        return object;
    }
    const float x_4 = object2->field_4;
    const float x_0 = object2->field_0;
    const float x = self->field_4C * x_0 + self->field_50 * x_4;
    const float x2 = x_0 * self->field_54 + x_4 * self->field_58;
    float x3{};
    float x4{};
    float x5{};
    float x6{};
    float x7{};
    float x8{};
    if (x >= 0.0f) {
        const float x_60 = self->field_60;
        x4 = self->field_54 * x_60;
        x5 = x_60 * self->field_58;
        const float x_5C = self->field_5C;
        if (x2 >= 0.0f) {
            x7 = self->field_44 + self->field_4C * x_5C + x4;
            x3 = x5 + self->field_48 + x_5C * self->field_50;
            object->field_0 = x7;
            object->field_4 = x3;
            return object;
        }
        x8 = self->field_44 + x_5C * self->field_4C;
        x6 = self->field_48 + x_5C * self->field_50;
    }
    else {
        const float x_602 = self->field_60;
        x4 = self->field_54 * x_602;
        x5 = x_602 * self->field_58;
        const float x_5C2 = self->field_5C;
        x8 = self->field_44 - self->field_4C * x_5C2;
        x6 = self->field_48 - x_5C2 * self->field_50;
        if (x2 >= 0.0f) {
            x7 = x8 + x4;
            x3 = x6 + x5;
            object->field_0 = x7;
            object->field_4 = x3;
            return object;
        }
    }
    x7 = x8 - x4;
    x3 = x6 - x5;
    object->field_0 = x7;
    object->field_4 = x3;
    return object;
}

// 9D8A30
Object_16* ShipAi_ObstacleNodeClosestPoint(ShipAi* self, Object_16* object, Object_17* object2) {
    if (self->field_68 != 0) {
        object->field_0 = self->field_44;
        object->field_4 = self->field_48;
        return object;
    }
    const float x = -self->field_5C;
    const float x2 = object2->field_4 - self->field_48;
    const float x3 = object2->field_0 - self->field_44;
    float x4 = self->field_50 * x2 + x3 * self->field_4C;
    if (x > x4) {
        x4 = x;
    }
    else {
        const float x_5C = self->field_5C;
        if (x4 > x_5C) x4 = x_5C;
    }
    const float x5 = -self->field_60;
    float x6 = x3 * self->field_54 + x2 * self->field_58;
    if (x5 > x6) {
        x6 = x5;
    }
    else {
        const float x_60 = self->field_60;
        if (x6 > x_60) x6 = x_60;
    }
    const float x7 = self->field_44 + self->field_4C * x4 + self->field_54 * x6;
    const float x8 = self->field_48 + x4 * self->field_50 + x6 * self->field_58;
    object->field_0 = x7;
    object->field_4 = x8;
    return object;
}

// 9D91D0
ShipAiPathNode* function_9D91D0(ShipAiPathNode* self, u32 arg1) {
    auto* next = self->next.get();
    self->table = kTable_ShipAiPathNode_;
    if (next) {
        if (next->field_2C == 0) {
            callVirtual(next, 0, {1});
        }
        else {
            next->field_28 = 0;
        }
        self->next.address = 0;
    }
    auto* other = self->other.get();
    if (other) {
        if (other->field_28 == 0) {
            callVirtual(other, 0, {1});
        }
        else {
            other->field_2C = 0;
        }
        self->other.address = 0;
    }
    if (arg1 & 1) exe::free(self);
    return self;
}

// 9D98C0
void ShipAiDebug_DrawPathTree(ShipAiDebug* self) {
    DebugDraw debugDraw{};
    if (self->shipAiDebug_20) {
        auto* shipAiDebug_20 = self->shipAiDebug_20.get();
        debugDraw.field_C = self->field_18;
        const float x_1C = self->field_1C;
        debugDraw.field_10 = 1e+01f;
        debugDraw.field_14 = x_1C;
        debugDraw.field_0 = shipAiDebug_20->field_18;
        debugDraw.field_4 = 1e+01f;
        debugDraw.field_8 = shipAiDebug_20->field_1C;
        debugDraw.field_18 = 1.0f;
        debugDraw.field_1C = 1.0f;
        debugDraw.field_20 = 1.0f;
        debugDraw.field_24 = 1.0f;
        if (!(g_F8A6C4 & 1)) {
            global<u32>(game::exe::var::data::data_F8A6C4) |= 1;
            g_F8A6B4 = 0.0f;
            g_F8A6B8 = 1.0f;
            g_F8A6BC = 0.0f;
            g_F8A6C0 = 1.0f;
        }
        exe::DebugDraw_WireSphereMarker(&debugDraw, game::exe::var::data::data_F8A6B4, 2e+01f, &debugDraw.field_18, 1);
        if (self->field_31 == 0) {
            const u32 global_F8A6B0 = g_F8A6B0;
            if (!(global_F8A6B0 & 1)) {
                const u32 value = global_F8A6B0 | 1;
                g_F8A6B0 = value;
                g_F8A6A0 = 1.0f;
                g_F8A6A4 = 0.0f;
                g_F8A6A8 = 0.0f;
                g_F8A6AC = 1.0f;
                if (!(value & 1)) {
                    g_F8A6B0 = value | 1;
                    g_F8A6A0 = 1.0f;
                    g_F8A6A4 = 0.0f;
                    g_F8A6A8 = 0.0f;
                    g_F8A6AC = 1.0f;
                }
            }
            const s32 value2 = global<s32>(game::exe::var::data::data_F8A6A0);
            const s32 value3 = global<s32>(game::exe::var::data::data_F8A6A4);
            const s32 value4 = global<s32>(game::exe::var::data::data_F8A6A8);
            const s32 value5 = global<s32>(game::exe::var::data::data_F8A6AC);
            exe::DebugDraw_LineRgbaFloats(&debugDraw.field_C, &debugDraw, value2, value3, value4, value5, value2, value3, value4, value5);
        }
        else {
            if (!(g_F8A6C4 & 1)) {
                global<u32>(game::exe::var::data::data_F8A6C4) |= 1;
                g_F8A6B4 = 0.0f;
                g_F8A6B8 = 1.0f;
                g_F8A6BC = 0.0f;
                g_F8A6C0 = 1.0f;
            }
            exe::DebugDraw_LineRgbaFloatsOneColour(&debugDraw.field_C, &debugDraw, global<s32>(game::exe::var::data::data_F8A6B4), global<s32>(game::exe::var::data::data_F8A6B8), global<s32>(game::exe::var::data::data_F8A6BC), global<s32>(game::exe::var::data::data_F8A6C0));
        }
        exe::ShipAiDebug_DrawPathTree(self->shipAiDebug_20);
    }
    if (!self->shipAiDebug_24) return;
    auto* shipAiDebug_24 = self->shipAiDebug_24.get();
    debugDraw.field_C = self->field_18;
    const float x_1C2 = self->field_1C;
    debugDraw.field_10 = 1e+01f;
    debugDraw.field_14 = x_1C2;
    debugDraw.field_0 = shipAiDebug_24->field_18;
    debugDraw.field_4 = 1e+01f;
    debugDraw.field_8 = shipAiDebug_24->field_1C;
    debugDraw.field_18 = 1.0f;
    debugDraw.field_1C = 1.0f;
    debugDraw.field_20 = 1.0f;
    debugDraw.field_24 = 1.0f;
    if (!(g_F8A6C4 & 1)) {
        global<u32>(game::exe::var::data::data_F8A6C4) |= 1;
        g_F8A6B4 = 0.0f;
        g_F8A6B8 = 1.0f;
        g_F8A6BC = 0.0f;
        g_F8A6C0 = 1.0f;
    }
    exe::DebugDraw_WireSphereMarker(&debugDraw, game::exe::var::data::data_F8A6B4, 2e+01f, &debugDraw.field_18, 1);
    if (self->field_32 != 0) {
        if (!(g_F8A6C4 & 1)) {
            global<u32>(game::exe::var::data::data_F8A6C4) |= 1;
            g_F8A6B4 = 0.0f;
            g_F8A6B8 = 1.0f;
            g_F8A6BC = 0.0f;
            g_F8A6C0 = 1.0f;
        }
        exe::DebugDraw_LineRgbaFloatsOneColour(&debugDraw.field_C, &debugDraw, global<s32>(game::exe::var::data::data_F8A6B4), global<s32>(game::exe::var::data::data_F8A6B8), global<s32>(game::exe::var::data::data_F8A6BC), global<s32>(game::exe::var::data::data_F8A6C0));
        exe::ShipAiDebug_DrawPathTree(self->shipAiDebug_24);
        return;
    }
    const u32 global_F8A6B02 = g_F8A6B0;
    if (!(global_F8A6B02 & 1)) {
        const u32 value6 = global_F8A6B02 | 1;
        g_F8A6B0 = value6;
        g_F8A6A0 = 1.0f;
        g_F8A6A4 = 0.0f;
        g_F8A6A8 = 0.0f;
        g_F8A6AC = 1.0f;
        if (!(value6 & 1)) {
            g_F8A6B0 = value6 | 1;
            g_F8A6A0 = 1.0f;
            g_F8A6A4 = 0.0f;
            g_F8A6A8 = 0.0f;
            g_F8A6AC = 1.0f;
        }
    }
    const s32 value7 = global<s32>(game::exe::var::data::data_F8A6A0);
    const s32 value8 = global<s32>(game::exe::var::data::data_F8A6A4);
    const s32 value9 = global<s32>(game::exe::var::data::data_F8A6A8);
    const s32 value10 = global<s32>(game::exe::var::data::data_F8A6AC);
    exe::DebugDraw_LineRgbaFloats(&debugDraw.field_C, &debugDraw, value7, value8, value9, value10, value7, value8, value9, value10);
    exe::ShipAiDebug_DrawPathTree(self->shipAiDebug_24);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::weapons::BSP_BotTask_MakeTorpedo), "auto_ai", "BotTask_MakeTorpedo", GAME_REGISTERS(BotTask_MakeTorpedo)},
    {EXE_ROW(fn::ai::read_NavigatorBot_parameters), "auto_ai", "read_NavigatorBot_parameters", GAME_MEMBER(read_NavigatorBot_parameters)},
    {EXE_ROW(fn::ships::BSP_ShipAiDebug_ColourRecordA), "auto_ai", "ShipAiDebug_ColourRecordA", GAME_STDCALL(ShipAiDebug_ColourRecordA)},
    {EXE_ROW(fn::ships::BSP_ShipAiPathNode_ObserverDestructBody), "auto_ai", "ShipAiPathNode_ObserverDestructBody", GAME_MEMBER(ShipAiPathNode_ObserverDestructBody)},
    {EXE_ROW(fn::ships::BSP_ShipAiObserverMember_DestructBody), "auto_ai", "ShipAiObserverMember_DestructBody", GAME_MEMBER(ShipAiObserverMember_DestructBody)},
    {EXE_ROW(fn::passSideMessage::construct), "auto_ai", "PassSideMessage_Construct", GAME_MEMBER(PassSideMessage_Construct)},
    {EXE_ROW(fn::ai::ShipAiPathNode_ObserverDestructBody2), "auto_ai", "ShipAiPathNode_ObserverDestructBody2", GAME_MEMBER(ShipAiPathNode_ObserverDestructBody2)},
    {EXE_ROW(fn::ships::BSP_ShipAi_ObstacleNodePassCorner), "auto_ai", "ShipAi_ObstacleNodePassCorner", GAME_MEMBER(ShipAi_ObstacleNodePassCorner)},
    {EXE_ROW(fn::ships::BSP_ShipAi_ObstacleNodeSupportPoint), "auto_ai", "ShipAi_ObstacleNodeSupportPoint", GAME_MEMBER(ShipAi_ObstacleNodeSupportPoint)},
    {EXE_ROW(fn::ships::BSP_ShipAi_ObstacleNodeClosestPoint), "auto_ai", "ShipAi_ObstacleNodeClosestPoint", GAME_MEMBER(ShipAi_ObstacleNodeClosestPoint)},
    {EXE_ROW(fn::ai::function_9D91D0), "auto_ai", "function_9D91D0", GAME_MEMBER(function_9D91D0)},
    {EXE_ROW(fn::render::BSP_ShipAiDebug_DrawPathTree), "auto_ai", "ShipAiDebug_DrawPathTree", GAME_MEMBER(ShipAiDebug_DrawPathTree)},
};
extern "C" const x32::Fn k3a_009D7AF0 = GAME_MEMBER(ShipAi_ObstacleNodePassCorner); extern "C" void k3_009D7AF0(x32::Cpu& c) { k3a_009D7AF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009D4E30 = GAME_REGISTERS(BotTask_MakeTorpedo); extern "C" void k3_009D4E30(x32::Cpu& c) { k3a_009D4E30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009D5EB0 = GAME_MEMBER(ShipAiPathNode_ObserverDestructBody); extern "C" void k3_009D5EB0(x32::Cpu& c) { k3a_009D5EB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009D60F0 = GAME_MEMBER(ShipAiObserverMember_DestructBody); extern "C" void k3_009D60F0(x32::Cpu& c) { k3a_009D60F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009D66B0 = GAME_MEMBER(PassSideMessage_Construct); extern "C" void k3_009D66B0(x32::Cpu& c) { k3a_009D66B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009D98C0 = GAME_MEMBER(ShipAiDebug_DrawPathTree); extern "C" void k3_009D98C0(x32::Cpu& c) { k3a_009D98C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009D5E10 = GAME_STDCALL(ShipAiDebug_ColourRecordA); extern "C" void k3_009D5E10(x32::Cpu& c) { k3a_009D5E10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009D8860 = GAME_MEMBER(ShipAi_ObstacleNodeSupportPoint); extern "C" void k3_009D8860(x32::Cpu& c) { k3a_009D8860(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009D8A30 = GAME_MEMBER(ShipAi_ObstacleNodeClosestPoint); extern "C" void k3_009D8A30(x32::Cpu& c) { k3a_009D8A30(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
