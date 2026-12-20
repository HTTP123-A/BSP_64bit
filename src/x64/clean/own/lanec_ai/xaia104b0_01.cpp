// xaia104b0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xaia104b0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xaia104b0 {
namespace {
// A104B0
AiCommand* function_A104B0(AiCommand* self, u32 arg1) {
    self->table = kTable_AiCommand;
    if (arg1 & 1) exe::free(self);
    return self;
}

// A104D0
AiCommand* function_A104D0(AiCommand* self, u32 arg1) {
    self->table = kTable_AiCommand;
    if (arg1 & 1) exe::free(self);
    return self;
}

// A10540
Object_2* AiCommand_CautiousMove_CloneForGroup(AiCommand* self, s32 arg1) {
    auto* allocate2 = as<Object_2>(allocate(20u));
    if (!allocate2) return nullptr;
    allocate2->field_8 = self->field_8;
    allocate2->field_4 = arg1;
    const float targetPosition = self->targetPosition;
    allocate2->field_0 = kTable_AiCommand_;
    allocate2->field_C = targetPosition;
    allocate2->field_10 = self->field_10;
    return allocate2;
}

// A10780
bool AiCommand_Attack_IsType(s32 arg1) {
    return arg1 == 6;
}

// A108C0
s32 AiCommand_MoveToAttack_GetType() {
    return 7;
}

// A109F0
s32 AiCommand_CautiousAttack_GetType() {
    return 8;
}

// A10B10
s32 AiCommand_CloseAttack_GetType() {
    return 9;
}

// A12540
Object_3* AiCommand_MoveTo_DebugDrawStripped(AiCommand* self) {
    auto* ownerGroup = self->ownerGroup.get();
    if (ownerGroup->field_5644 != 0) {
        auto* child_5640 = ownerGroup->field_5640.get();
        auto* child_56402 = (*child_5640).get();
        checked::checkIterator(addressOf(child_56402) != addressOf(child_5640));
        auto* entityPose_8 = child_56402->entityPose_8.get();
        if (entityPose_8->worldValid == 0) return exe::EntityPose_RefreshWorld(entityPose_8, ownerGroup);
    }
    return ownerGroup;
}

// A12A50
Object_3* AiCommand_RegroupingMove_DebugDrawStripped(AiCommand* self) {
    auto* ownerGroup = self->ownerGroup.get();
    if (ownerGroup->field_5644 != 0) {
        auto* child_5640 = ownerGroup->field_5640.get();
        auto* child_56402 = (*child_5640).get();
        checked::checkIterator(addressOf(child_56402) != addressOf(child_5640));
        auto* entityPose_8 = child_56402->entityPose_8.get();
        if (entityPose_8->worldValid == 0) return exe::EntityPose_RefreshWorld(entityPose_8, ownerGroup);
    }
    return ownerGroup;
}

// A12CD0
Object_3* AiCommand_MoveToAttack_DebugDrawStripped(AiCommand* self) {
    auto* routeCounter28 = self->routeCounter28.get();
    if (routeCounter28->field_5644 != 0) {
        auto* child_5640 = routeCounter28->field_5640.get();
        auto* child_56402 = (*child_5640).get();
        checked::checkIterator(addressOf(child_56402) != addressOf(child_5640));
        auto* entityPose_8 = child_56402->entityPose_8.get();
        if (entityPose_8->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_8, routeCounter28);
    }
    auto* ownerGroup = self->ownerGroup.get();
    if (ownerGroup->field_5644 != 0) {
        auto* child_56403 = ownerGroup->field_5640.get();
        auto* child_564032 = (*child_56403).get();
        checked::checkIterator(addressOf(child_564032) != addressOf(child_56403));
        auto* entityPose_82 = child_564032->entityPose_8.get();
        if (entityPose_82->worldValid == 0) return exe::EntityPose_RefreshWorld(entityPose_82, ownerGroup);
    }
    return ownerGroup;
}

// A12EA0
Object_3* AiCommand_CloseAttack_DebugDrawStripped(AiCommand* self) {
    auto* routeCounter28 = self->routeCounter28.get();
    if (routeCounter28->field_5644 != 0) {
        auto* child_5640 = routeCounter28->field_5640.get();
        auto* child_56402 = (*child_5640).get();
        checked::checkIterator(addressOf(child_56402) != addressOf(child_5640));
        auto* entityPose_8 = child_56402->entityPose_8.get();
        if (entityPose_8->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_8, routeCounter28);
    }
    auto* ownerGroup = self->ownerGroup.get();
    if (ownerGroup->field_5644 != 0) {
        auto* child_56403 = ownerGroup->field_5640.get();
        auto* child_564032 = (*child_56403).get();
        checked::checkIterator(addressOf(child_564032) != addressOf(child_56403));
        auto* entityPose_82 = child_564032->entityPose_8.get();
        if (entityPose_82->worldValid == 0) return exe::EntityPose_RefreshWorld(entityPose_82, ownerGroup);
    }
    return ownerGroup;
}

// A12F90
Object_3* AiCommand_PatrolTo_DebugDrawStripped(AiCommand* self) {
    auto* ownerGroup = self->ownerGroup.get();
    if (ownerGroup->field_5644 != 0) {
        auto* child_5640 = ownerGroup->field_5640.get();
        auto* child_56402 = (*child_5640).get();
        checked::checkIterator(addressOf(child_56402) != addressOf(child_5640));
        auto* entityPose_8 = child_56402->entityPose_8.get();
        if (entityPose_8->worldValid == 0) return exe::EntityPose_RefreshWorld(entityPose_8, ownerGroup);
    }
    return ownerGroup;
}

// A137D0
String* AiCommand_DescribeString(AiCommand* self, String* string) {
    String string2{};
    string2.construct(pointer<char>(game::exe::var::rdata::rdata_CE4390));
    const s32 result = callVirtual<s32>(self, 1 /* VisitRoutePoints */);
    String string4{};
    exe::NativeString_Assign(&string4, table_E0E308[result]);
    String string3{};
    string3.construct(pointer<char>(kText_command));
    auto* characters = string3.characters.get();
    String string5{};
    exe::NativeString_Concat(exe::NativeString_Concat(&string3, &string5, &string4), string, &string2);
    string5.destroy();
    if (characters) {
        const s32 value = string3.length + 1;
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
    }
    string4.destroy();
    string2.destroy();
    return string;
}

// A15D00
// to be polished: plain form, because: jump at the end, arguments unknown
void enter_A15D00(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    word4 = esi;
    esi = ecx;
    ecx = memory<u32>(game::exe::var::theGame);
    enter(c, entry - 4, game::exe::fn::session::gameMode, game::exe::fn::render::BSP_AiPartyBrain_DebugDrawPlanners + 0xE);  // Game_GetEffectiveGameMode
    if (eax != 4) goto atA15D1E;
    ecx = memory<u32>(esi + 0x10);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x28);
    esi = word4;
    { leaveTo(c, entry, edx); return; }
atA15D1E:
    if (eax != 5) goto atA15D2E;
    ecx = memory<u32>(esi + 0x14);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x28);
    esi = word4;
    { leaveTo(c, entry, edx); return; }
atA15D2E:
    if (eax != 6) goto atA15D3E;
    ecx = memory<u32>(esi + 0x18);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x28);
    esi = word4;
    { leaveTo(c, entry, edx); return; }
atA15D3E:
    if (eax != 7) goto atA15D4E;
    ecx = memory<u32>(esi + 0x1C);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x28);
    esi = word4;
    { leaveTo(c, entry, edx); return; }
atA15D4E:
    ecx = memory<u32>(esi);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x28);
    enter(c, entry - 4, edx, game::exe::fn::render::BSP_AiPartyBrain_DebugDrawPlanners + 0x57);
    ecx = memory<u32>(esi + 4);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x28);
    enter(c, entry - 4, edx, game::exe::fn::render::BSP_AiPartyBrain_DebugDrawPlanners + 0x61);
    ecx = memory<u32>(esi + 8);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x28);
    enter(c, entry - 4, edx, game::exe::fn::render::BSP_AiPartyBrain_DebugDrawPlanners + 0x6B);
    ecx = memory<u32>(esi + 0xC);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x28);
    esi = word4;
    { leaveTo(c, entry, edx); return; }
}

// A15DB0
s32 function_A15DB0(Object_8* self) {
    const s32 value_4 = self->field_4;
    if (value_4 == 0) return value_4;
    const s32 value = self->field_8 - value_4;
    const s32 value2 = value / 28;
    return value2;
}

// A161C0
s32 function_A161C0(Bad_alloc_std* self) {
    if (!self) {
        self = nullptr;
    }
    else if (0xFFFFFFFFu / addressOf(self) < 28u) {
        s32 local{};
        local = 0;
        struct { Exception_std part; u8 rest[8]; } exception_std_{};
        Exception_std& exception_std = exception_std_.part;
        exe::exception(&exception_std, &local);
        exception_std.field_0 = kTable_bad_alloc_std;
        exe::throwException(&exception_std, s32(game::exe::var::rdata::rdata_E03CC0));
        return {};
    }
    return addressOf(allocate(u32(s32(addressOf(self)) * 28)));
}

// A16AB0
Object_11* function_A16AB0(s32 arg1, s32 arg2, s32* to) {
    auto* allocate2 = as<Object_11>(allocate(12u));
    if (allocate2) allocate2->field_0 = arg1;
    auto* p = &allocate2->field_4;
    if (p) *p = arg2;
    auto* p2 = &allocate2->field_8;
    if (p2) *p2 = *to;
    return allocate2;
}

// A16E00
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_A16E00(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    goto atA16E00;
atA16B60:
    word4 = esi;
    esi = ecx;
    ecx = memory<u32>(esi + 4);
    eax = memory<u32>(ecx);
    memory<u32>(ecx) = ecx;
    ecx = memory<u32>(esi + 4);
    memory<u32>(ecx + 4) = ecx;
    { const u32 left = eax, right = memory<u32>(esi + 4), result = u32(left - right); zero = result == 0; }
    memory<u32>(esi + 8) = 0;
    if (zero) goto atA16B93;
    word8 = edi;
    ecx = ecx;
atA16B80:
    edi = memory<u32>(eax);
    wordC = eax;
    enter(c, entry - 0xC, game::exe::fn::ship::deleteSlot, game::exe::fn::ai::BSP_Ai_DestroyPartyBrains + 0x68);  // _free
    { const u32 left = edi, right = memory<u32>(esi + 4), result = u32(left - right); zero = result == 0; }
    eax = edi;
    if (!zero) goto atA16B80;
    edi = word8;
atA16B93:
    eax = memory<u32>(esi + 4);
    word8 = eax;
    enter(c, entry - 8, game::exe::fn::ship::deleteSlot, game::exe::fn::ai::BSP_Ai_DestroyPartyBrains + 0x7C);  // _free
    memory<u32>(esi + 4) = 0;
    esi = word4;
    c.esp = entry + 4; return;
atA16E00:
    goto atA16B60;
}

// A17880
void STL_vector_push_back(Object_12* self, s32 arg1) {
    const s32 value_4 = self->field_4;
    u32 value{};
    if (value_4 == 0) {
        value = 0u;
    }
    else {
        const s32 value2 = self->field_8 - value_4;
        const u32 value3 = value2 / 28;
        value = value3;
    }
    struct { Object_13 part; u8 rest[7]; } local_{};
    Object_13& local = local_.part;
    if (value_4 != 0) {
        const s32 value4 = self->field_C - value_4;
        const u32 value5 = value4 / 28;
        if (value < value5) {
            const s32 value_8 = self->field_8;
            local.field_0 = 0;
            exe::function_A169F0(value_8, 1, arg1, self, arg1, at<s32>(&local, 0));
            self->field_8 = value_8 + 28;
            return;
        }
    }
    const s32 value_82 = self->field_8;
    checked::checkIteratorRange(value_4, value_82);
    exe::function_A176A0(self, &local, self, value_82, arg1);
}

// A17960
Object_14* STL_list_copy_construct(Object_14* self, Object_15* object) {
    auto* result = exe::function_A168A0();
    self->field_4.address = addressOf(result);
    self->field_8 = 0;
    auto* child_4 = object->field_4.get();
    exe::function_A17760(self, self, *result, object, *child_4, object, child_4, object);
    return self;
}

// A185E0
void AiGroup_OrderSelling(AiGroup* aiGroup) {
    if (exe::AiGroup_IsSelling(aiGroup)) return;
    auto* allocate2 = as<Object_17>(allocate(8u));
    if (!allocate2) {
        exe::AiGroup_SetCommand(aiGroup, 0);
        return;
    }
    allocate2->aiGroup_4.address = addressOf(aiGroup);
    allocate2->field_0 = kTable_AiGroup;
    exe::AiGroup_SetCommand(aiGroup, allocate2);
}

// A19DC0
s32 function_A19DC0(Bad_alloc_std* self) {
    if (!self) {
        self = nullptr;
    }
    else if (0xFFFFFFFFu / addressOf(self) < 52u) {
        s32 local{};
        local = 0;
        struct { Exception_std part; u8 rest[8]; } exception_std_{};
        Exception_std& exception_std = exception_std_.part;
        exe::exception(&exception_std, &local);
        exception_std.field_0 = kTable_bad_alloc_std;
        exe::throwException(&exception_std, s32(game::exe::var::rdata::rdata_E03CC0));
        return {};
    }
    return addressOf(allocate(u32(s32(addressOf(self)) * 52)));
}

// A1A5D0
// to polish: 9 places without a name
s32 function_A1A5D0(Object_18* self, s32 extra, s32 arg1, s32 arg2, s32 arg3) {
    const s32 value = extra - 1;
    s32 value2 = value - (value >> 31) >> 1;
    if (arg1 < extra) {
        const float x = floatOf(arg3);
        while (x > at<float>(self, value2 * 8 + 4)) {
            at<s32>(self, extra * 8) = at<s32>(self, value2 * 8);
            at<s32>(self, extra * 8 + 4) = at<s32>(self, value2 * 8 + 4);
            const s32 value3 = value2 - 1;
            const s32 value4 = value3 - (value3 >> 31) >> 1;
            if (arg1 >= value2) {
                at<s32>(self, value2 * 8) = arg2;
                at<s32>(self, value2 * 8 + 4) = arg3;
                return arg3;
            }
            extra = value2;
            value2 = value4;
        }
    }
    value2 = extra;
    at<s32>(self, value2 * 8) = arg2;
    at<s32>(self, value2 * 8 + 4) = arg3;
    return arg3;
}

// A1B8A0
Object_20* function_A1B8A0(Object_19* self, Object_19* object, Object_20* object2, u32, u32, u32) {
    for (; self != object; ++self) {
        if (object2) {
            object2->field_0 = self->field_0;
            object2->field_4 = self->field_4;
            object2->field_8 = self->field_8;
            object2->field_C = self->field_C;
            object2->field_10 = self->field_10;
            object2->field_14 = self->field_14;
            object2->field_18 = self->field_18;
            object2->field_1C = self->field_1C;
        }
        object2 = advance(object2, 32);
    }
    return object2;
}

// A1B980
void function_A1B980(Object_21* self, Object_22* object, Object_23* object2) {
    if (floatOf(self->field_4) > floatOf(object->field_4)) {
        const s32 value_0 = object->field_0;
        const s32 value_4 = object->field_4;
        object->field_0 = self->field_0;
        object->field_4 = self->field_4;
        self->field_0 = value_0;
        self->field_4 = value_4;
    }
    if (floatOf(object->field_4) > floatOf(object2->field_4)) {
        const s32 value_02 = object2->field_0;
        const s32 value_42 = object2->field_4;
        object2->field_0 = object->field_0;
        object2->field_4 = object->field_4;
        object->field_0 = value_02;
        object->field_4 = value_42;
    }
    if (!(floatOf(self->field_4) > floatOf(object->field_4))) return;
    const s32 value_03 = object->field_0;
    const s32 value_43 = object->field_4;
    object->field_0 = self->field_0;
    object->field_4 = self->field_4;
    self->field_0 = value_03;
    self->field_4 = value_43;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::function_A104B0), "lanec_ai", "function_A104B0", GAME_MEMBER(function_A104B0)},
    {EXE_ROW(fn::ai::function_A104D0), "lanec_ai", "function_A104D0", GAME_MEMBER(function_A104D0)},
    {EXE_ROW(fn::ai::AiCommand_CautiousMove_CloneForGroup), "lanec_ai", "AiCommand_CautiousMove_CloneForGroup", GAME_MEMBER(AiCommand_CautiousMove_CloneForGroup)},
    {EXE_ROW(fn::ai::AiCommand_Attack_IsType), "lanec_ai", "AiCommand_Attack_IsType", GAME_STDCALL(AiCommand_Attack_IsType)},
    {EXE_ROW(fn::ai::AiCommand_MoveToAttack_GetType), "lanec_ai", "AiCommand_MoveToAttack_GetType", GAME_STDCALL(AiCommand_MoveToAttack_GetType)},
    {EXE_ROW(fn::ai::AiCommand_CautiousAttack_GetType), "lanec_ai", "AiCommand_CautiousAttack_GetType", GAME_STDCALL(AiCommand_CautiousAttack_GetType)},
    {EXE_ROW(fn::ai::AiCommand_CloseAttack_GetType), "lanec_ai", "AiCommand_CloseAttack_GetType", GAME_STDCALL(AiCommand_CloseAttack_GetType)},
    {EXE_ROW(fn::ai::AiCommand_MoveTo_DebugDrawStripped), "lanec_ai", "AiCommand_MoveTo_DebugDrawStripped", GAME_MEMBER(AiCommand_MoveTo_DebugDrawStripped)},
    {EXE_ROW(fn::ai::AiCommand_RegroupingMove_DebugDrawStripped), "lanec_ai", "AiCommand_RegroupingMove_DebugDrawStripped", GAME_MEMBER(AiCommand_RegroupingMove_DebugDrawStripped)},
    {EXE_ROW(fn::ai::AiCommand_MoveToAttack_DebugDrawStripped), "lanec_ai", "AiCommand_MoveToAttack_DebugDrawStripped", GAME_MEMBER(AiCommand_MoveToAttack_DebugDrawStripped)},
    {EXE_ROW(fn::ai::AiCommand_CloseAttack_DebugDrawStripped), "lanec_ai", "AiCommand_CloseAttack_DebugDrawStripped", GAME_MEMBER(AiCommand_CloseAttack_DebugDrawStripped)},
    {EXE_ROW(fn::ai::AiCommand_PatrolTo_DebugDrawStripped), "lanec_ai", "AiCommand_PatrolTo_DebugDrawStripped", GAME_MEMBER(AiCommand_PatrolTo_DebugDrawStripped)},
    {EXE_ROW(fn::other::BSP_AiCommand_DescribeString), "lanec_ai", "AiCommand_DescribeString", GAME_MEMBER(AiCommand_DescribeString)},
    {s32(game::exe::fn::render::BSP_AiPartyBrain_DebugDrawPlanners), "lanec_ai", "AiPartyBrain_DebugDrawPlanners", enter_A15D00},
    {EXE_ROW(fn::AI::fn_A15DB0), "lanec_ai", "function_A15DB0", GAME_MEMBER(function_A15DB0)},
    {EXE_ROW(fn::AI::fn_A161C0), "lanec_ai", "function_A161C0", GAME_MEMBER(function_A161C0)},
    {EXE_ROW(fn::ai::function_A16AB0), "lanec_ai", "function_A16AB0", GAME_STDCALL(function_A16AB0)},
    {s32(game::exe::fn::shared::fn_A16E00), "lanec_ai", "sub_A16E00", enter_A16E00},
    {EXE_ROW(fn::ai::STL_vector_push_back), "lanec_ai", "STL_vector_push_back", GAME_MEMBER(STL_vector_push_back)},
    {EXE_ROW(fn::other::STL_list_copy_construct_00a17960), "lanec_ai", "STL_list_copy_construct", GAME_MEMBER(STL_list_copy_construct)},
    {EXE_ROW(fn::ai::AiGroup_OrderSelling), "lanec_ai", "AiGroup_OrderSelling", GAME_STDCALL(AiGroup_OrderSelling)},
    {EXE_ROW(fn::AI::fn_A19DC0), "lanec_ai", "function_A19DC0", GAME_MEMBER(function_A19DC0)},
    {EXE_ROW(fn::AI::fn_A1A5D0), "lanec_ai", "function_A1A5D0", GAME_REGISTERS(function_A1A5D0)},
    {EXE_ROW(fn::AI::fn_A1B8A0), "lanec_ai", "function_A1B8A0", GAME_REGISTERS(function_A1B8A0)},
    {EXE_ROW(fn::AI::fn_A1B980), "lanec_ai", "function_A1B980", GAME_REGISTERS(function_A1B980)},
};
extern "C" const x32::Fn k3a_00A15DB0 = GAME_MEMBER(function_A15DB0); extern "C" void k3_00A15DB0(x32::Cpu& c) { k3a_00A15DB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A161C0 = GAME_MEMBER(function_A161C0); extern "C" void k3_00A161C0(x32::Cpu& c) { k3a_00A161C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A17960 = GAME_MEMBER(STL_list_copy_construct); extern "C" void k3_00A17960(x32::Cpu& c) { k3a_00A17960(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A19DC0 = GAME_MEMBER(function_A19DC0); extern "C" void k3_00A19DC0(x32::Cpu& c) { k3a_00A19DC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A1A5D0 = GAME_REGISTERS(function_A1A5D0); extern "C" void k3_00A1A5D0(x32::Cpu& c) { k3a_00A1A5D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A1B8A0 = GAME_REGISTERS(function_A1B8A0); extern "C" void k3_00A1B8A0(x32::Cpu& c) { k3a_00A1B8A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A1B980 = GAME_REGISTERS(function_A1B980); extern "C" void k3_00A1B980(x32::Cpu& c) { k3a_00A1B980(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
