// xai9d4e30e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai9d4e30e_calls.h"
#include "own/ai/path_plan.h"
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

// 9D98C0
void drawTree(const game::ai::PathNode* self) {
    DebugDraw debugDraw{};
    if (self->next) {
        const auto* next = self->next;
        debugDraw.field_C = self->place.x;
        const float x_1C = self->place.y;
        debugDraw.field_10 = 1e+01f;
        debugDraw.field_14 = x_1C;
        debugDraw.field_0 = next->place.x;
        debugDraw.field_4 = 1e+01f;
        debugDraw.field_8 = next->place.y;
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
        if (self->isNextDone == 0) {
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
        drawTree(next);
    }
    if (!self->other) return;
    const auto* other = self->other;
    debugDraw.field_C = self->place.x;
    const float x_1C2 = self->place.y;
    debugDraw.field_10 = 1e+01f;
    debugDraw.field_14 = x_1C2;
    debugDraw.field_0 = other->place.x;
    debugDraw.field_4 = 1e+01f;
    debugDraw.field_8 = other->place.y;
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
    if (self->isOtherDone != 0) {
        if (!(g_F8A6C4 & 1)) {
            global<u32>(game::exe::var::data::data_F8A6C4) |= 1;
            g_F8A6B4 = 0.0f;
            g_F8A6B8 = 1.0f;
            g_F8A6BC = 0.0f;
            g_F8A6C0 = 1.0f;
        }
        exe::DebugDraw_LineRgbaFloatsOneColour(&debugDraw.field_C, &debugDraw, global<s32>(game::exe::var::data::data_F8A6B4), global<s32>(game::exe::var::data::data_F8A6B8), global<s32>(game::exe::var::data::data_F8A6BC), global<s32>(game::exe::var::data::data_F8A6C0));
        drawTree(other);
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
    drawTree(other);
}
void ShipAiDebug_DrawPathTree(game::ai::PathNodeShell* self) { drawTree(game::ai::pathNodeOf(self)); }

x32::Rep rows[] = {
    {EXE_ROW(fn::weapons::BSP_BotTask_MakeTorpedo), "auto_ai", "BotTask_MakeTorpedo", GAME_REGISTERS(BotTask_MakeTorpedo)},
    {EXE_ROW(fn::ai::read_NavigatorBot_parameters), "auto_ai", "read_NavigatorBot_parameters", GAME_MEMBER(read_NavigatorBot_parameters)},
    {EXE_ROW(fn::ships::BSP_ShipAiDebug_ColourRecordA), "auto_ai", "ShipAiDebug_ColourRecordA", GAME_STDCALL(ShipAiDebug_ColourRecordA)},
    {EXE_ROW(fn::ships::BSP_ShipAiPathNode_ObserverDestructBody), "auto_ai", "ShipAiPathNode_ObserverDestructBody", GAME_MEMBER(ShipAiPathNode_ObserverDestructBody)},
    {EXE_ROW(fn::ships::BSP_ShipAiObserverMember_DestructBody), "auto_ai", "ShipAiObserverMember_DestructBody", GAME_MEMBER(ShipAiObserverMember_DestructBody)},
    {EXE_ROW(fn::passSideMessage::construct), "auto_ai", "PassSideMessage_Construct", GAME_MEMBER(PassSideMessage_Construct)},
    {EXE_ROW(fn::ai::ShipAiPathNode_ObserverDestructBody2), "auto_ai", "ShipAiPathNode_ObserverDestructBody2", GAME_MEMBER(ShipAiPathNode_ObserverDestructBody2)},
    {EXE_ROW(fn::render::BSP_ShipAiDebug_DrawPathTree), "auto_ai", "ShipAiDebug_DrawPathTree", GAME_MEMBER(ShipAiDebug_DrawPathTree)},
};
extern "C" const x32::Fn k3a_009D4E30 = GAME_REGISTERS(BotTask_MakeTorpedo); extern "C" void k3_009D4E30(x32::Cpu& c) { k3a_009D4E30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009D5EB0 = GAME_MEMBER(ShipAiPathNode_ObserverDestructBody); extern "C" void k3_009D5EB0(x32::Cpu& c) { k3a_009D5EB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009D60F0 = GAME_MEMBER(ShipAiObserverMember_DestructBody); extern "C" void k3_009D60F0(x32::Cpu& c) { k3a_009D60F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009D66B0 = GAME_MEMBER(PassSideMessage_Construct); extern "C" void k3_009D66B0(x32::Cpu& c) { k3a_009D66B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009D98C0 = GAME_MEMBER(ShipAiDebug_DrawPathTree); extern "C" void k3_009D98C0(x32::Cpu& c) { k3a_009D98C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009D5E10 = GAME_STDCALL(ShipAiDebug_ColourRecordA); extern "C" void k3_009D5E10(x32::Cpu& c) { k3a_009D5E10(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
namespace game::ai { void drawPathTree(const PathNode* node) { return ::game::xai9d4e30e::drawTree(node); } }
