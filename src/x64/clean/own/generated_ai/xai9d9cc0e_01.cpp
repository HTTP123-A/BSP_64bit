// xai9d9cc0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai9d9cc0e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai9d9cc0e {
namespace {
// 9D9CC0
ShipAiPathPlan* ShipAiPathPlan_Init(ShipAiPathPlan* self) {
    self->value250 = 0.5f;
    self->limit254 = 0.0f;
    self->slack = 0.0f;
    self->count248 = 1.6e+03f;
    self->roomRight = 2e+01f;
    self->roomLeft = 2e+01f;
    self->pathObject244 = kTable_ShipAiPathPlan;
    self->current = 0;
    self->first = 0;
    self->state = 0;
    self->value2c4 = 0;
    self->field_3C = 0;
    self->index258 = 2.5e+03f;
    self->field_38 = 0;
    self->field_48 = 0;
    self->best = 1e+07f;
    return self;
}

// 9DA6E0
// to polish: block left with break
void ShipAi_RefreshAvoidZoneSearchers(ShipAi* self, u32) {
    s32 value{};
    do {
        if (self->field_3F4 != 0) {
            auto* weaponDirectorDirect = exe::UnitInstance_WeaponDirectorDirect(self->unitInstance_3FC);
            if (weaponDirectorDirect->field_242 != 0) {
                value = 1;
                break;
            }
        }
        value = 0;
    } while (false);
    auto* shipAiAvoidZoneSearcher = &self->field_A24;
    if (self->field_A24.enabled != u8(value)) {
        shipAiAvoidZoneSearcher->enabled = u8(value);
        if (u8(value) == 0) {
            exe::AvoidZoneSegmentList_Clear(&shipAiAvoidZoneSearcher->field_18);
            shipAiAvoidZoneSearcher->layerKey = -1;
        }
    }
    s32 value2{};
    do {
        if (self->field_3F4 != 0) {
            auto* weaponDirectorDirect2 = exe::UnitInstance_WeaponDirectorDirect(self->unitInstance_3FC);
            if (weaponDirectorDirect2->field_242 != 0) {
                value2 = 1;
                break;
            }
        }
        value2 = 0;
    } while (false);
    if (self->field_A44 != u8(value2)) {
        self->field_A44 = u8(value2);
        if (u8(value2) == 0) {
            exe::AvoidZoneSegmentList_Clear(&self->field_A5C);
            self->field_A58 = -1;
        }
    }
    s32 value3{};
    do {
        if (self->field_3F4 != 0) {
            auto* weaponDirectorDirect3 = exe::UnitInstance_WeaponDirectorDirect(self->unitInstance_3FC);
            if (weaponDirectorDirect3->field_242 != 0) {
                value3 = 1;
                break;
            }
        }
        value3 = 0;
    } while (false);
    if (self->field_A64 != u8(value3)) {
        self->field_A64 = u8(value3);
        if (u8(value3) == 0) {
            exe::AvoidZoneSegmentList_Clear(&self->field_A7C);
            self->field_A78 = -1;
        }
    }
    if (self->field_3F4 != 0) {
        auto* weaponDirectorDirect4 = exe::UnitInstance_WeaponDirectorDirect(self->unitInstance_3FC);
        if (weaponDirectorDirect4->field_242 != 0) {
            float x = self->field_3C8 * 3.0f;
            if (3e+02f > x) x = 3e+02f;
            const s32 value_168 = self->field_168;
            Object_5 local{};
            local.field_0 = self->field_184;
            local.field_4 = self->field_188;
            local.field_C = x;
            local.field_8 = x;
            local.field_10 = value_168;
            exe::ShipAiAvoidZoneSearcher_RefreshCachedQuery(shipAiAvoidZoneSearcher, &local);
        }
    }
}

// 9DA880
void ShipAiPathNode_Destroy(ShipAiPathNode* self) {
    exe::ObservedOwnerBase_Destroy(&self->nextPenalty);
    exe::ShipAiPathNode_ObserverDestructBody(advance(self, 52));
}

// 9DAB10
bool ShipAiState_GoalReachedThunk(ShipAi* self, s32 arg1) {
    return exe::ShipAi_GoalReachedTest(advance(self->field_4.get(), 8), arg1);
}

// 9DAC30
float VirtualReturnTwo() {
    return 2.0f;
}

// 9DAC70
void ShipAiStop_Enter(ShipAi* self) {
    self->navigation = 1;
}

// 9DAF60
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3), kept below: still called in this file
void enter_9DAF60(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1];
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    eax = 1;
    { const u8 result = u8(memory<u8>(game::exe::var::data::data_F8A700) & u8(eax)); zero = result == 0; }
    word8 = edi;
    edi = ecx;
    if (!zero) goto at9DAFA2;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    x1 = {};
    memory<u32>(game::exe::var::data::data_F8A700) |= eax;
    memory<u32>(game::exe::var::data::data_F8A6F0) = x0.u[0];
    memory<u32>(game::exe::var::data::data_F8A6F4) = x0.u[0];
    memory<u32>(game::exe::var::data::data_F8A6F8) = x1.u[0];
    memory<u32>(game::exe::var::data::data_F8A6FC) = x0.u[0];
at9DAFA2:
    eax = memory<u32>(edi + 4);
    esi = memory<u32>(eax + 0xAA8);
    if (memory<u8>(esi + 0xC8) != 0) goto at9DAFBB;
    ecx = esi;
    enter(c, entry - 8, game::exe::fn::entity::refreshWorld, game::exe::fn::ai::ShipAiLand_DebugDraw + 0x5B);  // EntityPose_RefreshWorld
at9DAFBB:
    ecx = memory<u32>(game::exe::var::data::data_F8A6F0);
    edx = memory<u32>(game::exe::var::data::data_F8A6F4);
    eax = (entry - 0x18);
    memory<u32>(eax) = ecx;
    ecx = memory<u32>(game::exe::var::data::data_F8A6F8);
    memory<u32>(eax + 4) = edx;
    edx = memory<u32>(game::exe::var::data::data_F8A6FC);
    memory<u32>(eax + 8) = ecx;
    memory<u32>(eax + 0xC) = edx;
    edx = edi + 0x18;
    ecx = esi + 0xFC;
    enter(c, entry - 0x18, game::exe::fn::render::BSP_DebugDraw_ArrowRgbaFloatsOneColour, game::exe::fn::ai::ShipAiLand_DebugDraw + 0x91);  // DebugDraw_ArrowRgbaFloatsOneColour
    edi = word8;
    esi = word4;
    c.esp = entry + 0xC; return;
}


// 9DB060
s32 ShipAiDebug_DrawCommandPath(ShipAi* self, u32, u32) {
    auto* commandPathCursor = exe::WeaponDirector_CommandPathCursor(self->field_4->weaponDirector_AB8, 0);
    auto* p = as<Ref<Object_14>>(&commandPathCursor->field_4);
    const s32 value = commandPathCursor->field_4 != 0 ? -1 : 0;
    if (!(value & 0xE19B95u)) return value;
    auto* commandPathCursor2 = exe::WeaponDirector_CommandPathCursor(self->field_4->weaponDirector_AB8, 0);
    s32 value_8 = commandPathCursor2->field_8;
    struct { Object_12 part; u8 rest[4]; } local_{};
    Object_12& local = local_.part;
    callVirtual((*p).get(), 2, {&local, value_8});
    local.field_4 = 0.0f;
    if (!(g_F8A700 & 1)) {
        global<u32>(game::exe::var::data::data_F8A700) |= 1;
        g_F8A6F0 = 1.0f;
        g_F8A6F4 = 1.0f;
        g_F8A6F8 = 0.0f;
        g_F8A6FC = 1.0f;
    }
    if (!(g_F8A6D8 & 1)) {
        global<u32>(game::exe::var::data::data_F8A6D8) |= 1;
        g_F8A6C8 = 0.0f;
        g_F8A6CC = 0.0f;
        g_F8A6D0 = 1.0f;
        g_F8A6D4 = 1.0f;
    }
    auto* child_4 = self->field_4.get();
    auto* entityPose_AA8 = child_4->entityPose_AA8.get();
    if (entityPose_AA8->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_AA8, child_4);
    const s32 value2 = global<s32>(game::exe::var::data::data_F8A6D0);
    const s32 value3 = global<s32>(game::exe::var::data::data_F8A6D4);
    auto* debugDraw2 = &entityPose_AA8->field_FC;
    exe::DebugDraw_LineRgbaFloats(debugDraw2, &local, global<s32>(game::exe::var::data::data_F8A6C8), global<s32>(game::exe::var::data::data_F8A6CC), value2, value3, global<s32>(game::exe::var::data::data_F8A6F0), global<s32>(game::exe::var::data::data_F8A6F4), global<s32>(game::exe::var::data::data_F8A6F8), global<s32>(game::exe::var::data::data_F8A6FC));
    const s32 value4 = callVirtual<s32>((*p).get(), 3) - 1;
    if (value_8 >= value4) return value4;
    struct { Object_12 part; u8 rest[4]; } local2_{};
    Object_12& local2 = local2_.part;
    struct { DebugDraw part; u8 rest[4]; } debugDraw_{};
    DebugDraw& debugDraw = debugDraw_.part;
    for (;;) {
        callVirtual((*p).get(), 2, {&debugDraw, value_8});
        auto* p2 = (*p).get();
        debugDraw.field_4 = 0.0f;
        ++value_8;
        callVirtual(p2, 2, {&local2, value_8});
        const u32 value5 = global<u32>(game::exe::var::data::data_F8A700);
        local2.field_4 = 0.0f;
        if (!(value5 & 1)) {
            const u32 value6 = value5 | 1;
            global<u32>(game::exe::var::data::data_F8A700) = value6;
            g_F8A6F0 = 1.0f;
            g_F8A6F4 = 1.0f;
            g_F8A6F8 = 0.0f;
            g_F8A6FC = 1.0f;
            if (!(value6 & 1)) {
                global<u32>(game::exe::var::data::data_F8A700) = value6 | 1;
                g_F8A6F0 = 1.0f;
                g_F8A6F4 = 1.0f;
                g_F8A6F8 = 0.0f;
                g_F8A6FC = 1.0f;
            }
        }
        const s32 value7 = global<s32>(game::exe::var::data::data_F8A6F0);
        const s32 value8 = global<s32>(game::exe::var::data::data_F8A6F4);
        const s32 value9 = global<s32>(game::exe::var::data::data_F8A6F8);
        const s32 value10 = global<s32>(game::exe::var::data::data_F8A6FC);
        exe::DebugDraw_LineRgbaFloats(&debugDraw, &local2, value7, value8, value9, value10, value7, value8, value9, value10);
        const s32 value11 = callVirtual<s32>((*p).get(), 3) - 1;
        if (value_8 >= value11) return value11;
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::BSP_ShipAiPathPlan_Init), "auto_ai", "ShipAiPathPlan_Init", GAME_MEMBER(ShipAiPathPlan_Init)},
    {EXE_ROW(fn::ships::BSP_ShipAi_RefreshAvoidZoneSearchers), "auto_ai", "ShipAi_RefreshAvoidZoneSearchers", GAME_MEMBER(ShipAi_RefreshAvoidZoneSearchers)},
    {EXE_ROW(fn::ai::ShipAiPathNode_Destroy), "auto_ai", "ShipAiPathNode_Destroy", GAME_MEMBER(ShipAiPathNode_Destroy)},
    {EXE_ROW(fn::ai::ShipAiState_GoalReachedThunk), "auto_ai", "ShipAiState_GoalReachedThunk", GAME_MEMBER(ShipAiState_GoalReachedThunk)},
    {EXE_ROW(fn::ai::VirtualReturnTwo), "auto_ai", "VirtualReturnTwo", GAME_STDCALL(VirtualReturnTwo)},
    {EXE_ROW(fn::ai::ShipAiStop_Enter), "auto_ai", "ShipAiStop_Enter", GAME_MEMBER(ShipAiStop_Enter)},
    {EXE_ROW(fn::ai::ShipAiLand_DebugDraw), "auto_ai", "ShipAiLand_DebugDraw", enter_9DAF60},
    {EXE_ROW(fn::ai::ShipAiDebug_DrawCommandPath), "auto_ai", "ShipAiDebug_DrawCommandPath", GAME_MEMBER(ShipAiDebug_DrawCommandPath)},
};
extern "C" const x32::Fn k3a_009DA6E0 = GAME_MEMBER(ShipAi_RefreshAvoidZoneSearchers); extern "C" void k3_009DA6E0(x32::Cpu& c) { k3a_009DA6E0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
