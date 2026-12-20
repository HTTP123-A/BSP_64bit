// xaia1f5e0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xaia1f5e0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xaia1f5e0 {
namespace {
// A1F5E0
bool AiPlanner_Duel_IsType(s32 arg1) {
    return arg1 == 4;
}

// A1F700
s32 function_A1F700() {
    return 5;
}

// A1F710
bool AiPlanner_Escort_IsType(s32 arg1) {
    return arg1 == 5;
}

// A1F830
s32 function_A1F830() {
    return 6;
}

// A1F840
bool AiPlanner_Siege_IsType(s32 arg1) {
    return arg1 == 6;
}

// A1F960
s32 function_A1F960() {
    return 7;
}

// A1F970
bool AiPlanner_Competitive_IsType(s32 arg1) {
    return arg1 == 7;
}

// A1FE30
void function_A1FE30(s32 value, s32 extra, s32 arg1) {
    s32 value2 = extra - value >> 3;
    Object_1 local{};
    if (value2 <= 32) {
        if (value2 <= 1) return;
    }
    else {
        bool leave = false;
        do {
            if (arg1 <= 0) {
                leave = true;
                break;
            }
            exe::function_A1DCE0(&local, value, extra);
            const s32 value_4 = local.field_4;
            const s32 value3 = arg1 - (arg1 >> 31) >> 1;
            const s32 value_0 = local.field_0;
            arg1 = value3 + (value3 - (value3 >> 31) >> 1);
            if (s32((value_0 - value) & 0xFFFFFFF8u) >= s32((extra - value_4) & 0xFFFFFFF8u)) {
                exe::function_A1FE30(value_4, extra, arg1);
                extra = local.field_0;
            }
            else {
                exe::function_A1FE30(value, value_0, arg1);
                value = value_4;
            }
            value2 = extra - value >> 3;
        } while (value2 > 32);
        if (!leave) {
            if (value2 <= 1) return;
        }
        else {
            if (value2 > 32) {
                if (s32((extra - value) & 0xFFFFFFF8u) > 8) exe::function_A1C740(value, extra, 0, 0);
                exe::function_A1EE00(value, extra);
                return;
            }
            if (value2 <= 1) return;
        }
    }
    exe::function_A1C790(value, extra, 0);
}

// A21CA0
void function_A21CA0(s32 value, Object_2* object) {
    if (object->field_1D == 0) {
        Object_3* child_02{};
        for (;;) {
            exe::function_A21CA0(value, object->field_8);
            auto* child_14 = object->field_14.get();
            auto* child_0 = child_14->field_0.get();
            auto* child_03 = object->field_0.get();
            child_14->field_0.address = addressOf(child_14);
            auto* child_142 = object->field_14.get();
            child_142->field_4.address = addressOf(child_142);
            object->field_18 = 0;
            if (child_0 != object->field_14.get()) {
                for (;;) {
                    child_02 = child_0->field_0.get();
                    exe::free(child_0);
                    if (child_02 == object->field_14.get()) break;
                    child_0 = child_02;
                }
            }
            exe::free(object->field_14);
            object->field_14.address = 0;
            exe::free(object);
            if (child_03->field_1D != 0) break;
            object = child_03;
        }
    }
}

// A24BD0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_A24BD0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    u32 &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    u32 &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24);
    u32 &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C);
    edx = arg3;
    wordC = ebx;
    ebx = arg1;
    word10 = esi;
    esi = arg2;
    word14 = edi;
    edi = arg3;
    setLow(eax, 0);
    part<u8>(word4, 0) = u8(u8(eax));
    ecx = word4;
    part<u8>(word8, 0) = u8(u8(eax));
    eax = word8;
    word18 = eax;
    word1C = ecx;
    word20 = edx;
    word24 = edi;
    word28 = esi;
    word2C = ebx;
    enter(c, entry - 0x2C, game::exe::fn::AI::fn_A233F0, game::exe::fn::shared::fn_A24BD0 + 0x33);
    esi -= ebx;
    eax = 0x4EC4EC4Fu;
    { const int64_t product = int64_t(s32(eax)) * s32(esi); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 4);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    ecx = eax;
    ecx = ecx * 0x34u;
    eax = edi;
    edi = word14;
    esi = word10;
    eax -= ecx;
    ebx = wordC;
    c.esp = entry + 4; return;
}

// A26BC0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_A26BC0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    const Fpu fpu{c};
    const u32 entry = c.esp;
    u32 &arg5 = memory<u32>(entry + 0x14), &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8);
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    eax = arg1;
    edx = arg3;
    word4 = esi;
    esi = ecx;
    ecx = arg2;
    memory<u32>(esi) = eax;
    eax = arg4;
    memory<u32>(esi + 4) = ecx;
    memory<u32>(esi + 8) = edx;
    ecx = memory<u32>(eax);
    memory<u32>(esi + 0xC) = ecx;
    edx = memory<u32>(eax + 4);
    memory<u32>(esi + 0x10) = edx;
    fpu.push(memory<float>(eax + 8));
    memory<float>(esi + 0x14) = float(fpu.pop());
    ecx = memory<u32>(eax + 0xC);
    memory<u32>(esi + 0x18) = ecx;
    edx = memory<u32>(eax + 0x10);
    memory<u32>(esi + 0x1C) = edx;
    fpu.push(memory<float>(eax + 0x14));
    eax += 0x18u;
    memory<float>(esi + 0x20) = float(fpu.pop());
    word8 = eax;
    ecx = esi + 0x24;
    enter(c, entry - 8, game::exe::fn::other::fn_A23060, game::exe::fn::shared::fn_A26BC0 + 0x4A);
    setLow(eax, part<u8>(arg5, 0));
    memory<u8>(esi + 0x30) = u8(u8(eax));
    memory<u8>(esi + 0x31) = u8(0);
    eax = esi;
    esi = word4;
    c.esp = entry + 0x18; return;
}

// A28300
void STL_IntroSortLoop52(s32 value, s32 extra, s32 arg1) {
    const s32 value2 = (extra - value) / 52;
    s32 value3 = value2;
    Object_4 local{};
    if (value3 <= 32) {
        if (value3 <= 1) return;
    }
    else {
        bool leave = false;
        do {
            if (arg1 <= 0) {
                leave = true;
                break;
            }
            exe::function_A26CD0(&local, value, extra);
            const s32 value_4 = local.field_4;
            const s32 value4 = arg1 - (arg1 >> 31) >> 1;
            arg1 = value4 + (value4 - (value4 >> 31) >> 1);
            const s32 value5 = (extra - value_4) / 52;
            const s32 value6 = (local.field_0 - value) / 52;
            if (value6 >= value5) {
                exe::STL_IntroSortLoop52(value_4, extra, arg1);
                extra = local.field_0;
            }
            else {
                exe::STL_IntroSortLoop52(value, local.field_0, arg1);
                value = value_4;
            }
            const s32 value7 = (extra - value) / 52;
            value3 = value7;
        } while (value3 > 32);
        if (!leave) {
            if (value3 <= 1) return;
        }
        else {
            if (value3 > 32) {
                const s32 value8 = (extra - value) / 52;
                if (value8 > 1) exe::function_A256B0(value, extra, 0, 0);
                exe::function_A27350(value, extra);
                return;
            }
            if (value3 <= 1) return;
        }
    }
    exe::function_A25750(value, extra, 0);
}

// A2BD40
// to be polished: plain form, because: jump at the end, arguments unknown
void enter_A2BD40(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 4);
    { leaveTo(c, entry, eax); return; }
}

// A2BD50
void AiGroup_CopyCommandFrom(AiGroup* self, Object_6* object) {
    auto* result = callVirtual<Object_7*>(object->field_564C.get(), 8, {self});
    auto* child_564C = self->field_564C.get();
    if (child_564C) callVirtual(child_564C, 0, {1});
    self->field_564C.address = addressOf(result);
}

// A2BE70
void AiGroup_OrderRetreat(AiGroup* self) {
    if (callVirtual<bool>(self->field_564C.get(), 2, {13})) return;
    auto* allocate2 = as<Object_7>(allocate(8u));
    if (!allocate2) {
        allocate2 = nullptr;
    }
    else {
        allocate2->aiGroup_4.address = addressOf(self);
        allocate2->table = kTable_AiCommand;
    }
    auto* child_564C = self->field_564C.get();
    if (child_564C) callVirtual(child_564C, 0, {1});
    self->field_564C.address = addressOf(allocate2);
}

// A2C050
s32 AiDebug_DefaultTextStyle() {
    if (g_F8AAF8 & 1) return s32(game::exe::var::data::data_F8AAE8);
    global<u32>(game::exe::var::data::data_F8AAF8) |= 1;
    g_F8AAE8 = 0.0f;
    g_F8AAEC = 0.5f;
    g_F8AAF0 = 1.0f;
    g_F8AAF4 = 1.0f;
    return s32(game::exe::var::data::data_F8AAE8);
}

// A2C9F0
bool AiGroup_ShouldRouteCautiously(AiGroup* self, Vec3* to) {
    if (self->field_5638 < 2) {
        auto* activeModeTuning = exe::Ai_ActiveModeTuning();
        const float x_1F0 = activeModeTuning->field_1F0;
        const float x = x_1F0 * x_1F0;
        Vec3* p{};
        if (self->field_5644 == 0) {
            p = pointer<Vec3>(game::exe::var::nowhere);
        }
        else {
            auto* aiGroup_5640 = self->aiGroup_5640.get();
            auto* vtable = aiGroup_5640->vtable.get();
            checked::checkIterator(addressOf(vtable) != addressOf(aiGroup_5640));
            auto* place = vtable->place.get();
            if (place->worldValid == 0) exe::EntityPose_RefreshWorld(place, aiGroup_5640);
            p = &place->field_FC;
        }
        const float x2 = p->z - to->z;
        const float x3 = p->x - to->x;
        if (!(x > x2 * x2 + x3 * x3)) {
            const s32 value_5638 = self->field_5638;
            auto* leaderPoint = exe::AiGroup_LeaderPoint(self);
            const float x4 = leaderPoint->y + to->y;
            const float x5 = leaderPoint->z + to->z;
            Ai ai{};
            ai.field_0 = (to->x + leaderPoint->x) * 0.5f;
            ai.field_4 = x4 * 0.5f;
            ai.field_8 = 0.5f * x5;
            if (!(0.0f >= exe::Ai_NetDangerAtPoint(&ai, value_5638 == 0))) return true;
        }
    }
    return false;
}

// A2CBD0
// to polish: block left with break
void AiGroup_OrderAttackOnGroup(AiGroup* self, AiGroup* aiGroup, float x2) {
    if (self->field_5644 != 0 && (!callVirtual<bool>(self->field_564C.get(), 2, {6}) || self->field_564C->aiGroup_1C.get() != aiGroup)) {
        Object_7* construct{};
        do {
            auto* aiGroup_5640 = self->aiGroup_5640.get();
            auto* vtable = aiGroup_5640->vtable.get();
            checked::checkIterator(addressOf(vtable) != addressOf(aiGroup_5640));
            if (!callVirtual<bool>(vtable->place.get(), 23, {6}) && exe::AiGroup_ShouldRouteCautiously(self, exe::AiGroup_LeaderPoint(aiGroup)) && exe::RandomThreads_DrawUnsignedFraction(1) > x2) {
                auto* allocate2 = as<AiCommand>(allocate(44u));
                if (allocate2) {
                    construct = exe::AiCommand_CautiousAttack_Construct(allocate2, self, aiGroup);
                    break;
                }
            }
            else {
                auto* allocate3 = as<AiCommand>(allocate(32u));
                if (allocate3) {
                    construct = exe::AiCommand_MoveToAttack_Construct(allocate3, self, aiGroup);
                    break;
                }
            }
            construct = nullptr;
        } while (false);
        auto* child_564C = self->field_564C.get();
        if (child_564C) callVirtual(child_564C, 0, {1});
        self->field_564C.address = addressOf(construct);
    }
}

// A2D580
void AiDebug_GroupMembersOverlay(AiDebug* self) {
    const s32 value_5644 = self->field_5644;
    String string{};
    string.length = addressOf(self);
    if (value_5644 == 0) return;
    auto* aiGroup_4 = self->field_563C.aiGroup_4.get();
    auto* object = &self->field_563C;
    auto* vtable = aiGroup_4->vtable.get();
    struct { Object_19 part; u8 rest[4]; } local_{};
    Object_19& local = local_.part;
    local.aiGroup_4.address = addressOf(vtable);
    checked::checkIterator(addressOf(vtable) != addressOf(aiGroup_4));
    auto* vtable2 = vtable->vtable.get();
    for (;;) {
        auto* aiGroup_42 = object->aiGroup_4.get();
        checked::checkIteratorOwner(addressOf(object), addressOf(object));
        if (vtable2 == aiGroup_42) break;
        if (!(g_F8AAA8 & 1)) {
            global<u32>(game::exe::var::data::data_F8AAA8) |= 1;
            g_F8AA98 = 0.5f;
            g_F8AA9C = 0.5f;
            g_F8AAA0 = 0.5f;
            g_F8AAA4 = 1.0f;
        }
        AiDebug* length2 = pointer<AiDebug>(string.length);
        if (length2->field_5644 != 0) {
            auto* aiGroup_43 = object->aiGroup_4.get();
            auto* vtable3 = aiGroup_43->vtable.get();
            checked::checkIterator(addressOf(vtable3) != addressOf(aiGroup_43));
            auto* place = vtable3->place.get();
            if (place->worldValid == 0) length2 = exe::EntityPose_RefreshWorld(place, length2);
        }
        checked::checkIteratorNode(addressOf(object), addressOf(vtable2));
        auto* place2 = vtable2->place.get();
        if (place2->worldValid == 0) exe::EntityPose_RefreshWorld(place2, length2);
        checked::checkIterator(addressOf(vtable2) != object->aiGroup_4.address);
        vtable2 = vtable2->vtable.get();
    }
    auto* vtable4 = object->aiGroup_4->vtable.get();
    auto* isFormationFollower = vtable4;
    for (;;) {
        auto* aiGroup_44 = object->aiGroup_4.get();
        checked::checkIteratorOwner(addressOf(object), addressOf(object));
        if (vtable4 == aiGroup_44) break;
        checked::checkIteratorNode(addressOf(object), addressOf(vtable4));
        auto* place3 = vtable4->place.get();
        if (place3) {
            isFormationFollower = pointer<AiGroup>(exe::Unit_IsFormationFollower(place3));
            if (u8(addressOf(isFormationFollower)) == 0) {
                isFormationFollower = callVirtual<AiGroup*>(place3, 69);
                if (isFormationFollower) {
                    isFormationFollower = exe::EntityCommand_ActiveTargetDescriptor(callVirtual<EntityCommand*>(place3, 69));
                    if (part<u8>(isFormationFollower->vtable, 1) != 0 || part<u8>(isFormationFollower->vtable, 0) != 0) {
                        if (place3->worldValid == 0) exe::EntityPose_RefreshWorld(place3, isFormationFollower);
                        isFormationFollower = exe::TargetDescriptor_ResolvePosition(exe::EntityCommand_ActiveTargetDescriptor(callVirtual<EntityCommand*>(place3, 69)), &local);
                        if (!(g_F8AABC & 1)) {
                            global<u32>(game::exe::var::data::data_F8AABC) |= 1;
                            g_F8AAAC = 0.0f;
                            g_F8AAB0 = 1.0f;
                            g_F8AAB4 = 0.0f;
                            g_F8AAB8 = 1.0f;
                        }
                    }
                }
            }
        }
        checked::checkIterator(addressOf(vtable4) != object->aiGroup_4.address);
        vtable4 = vtable4->vtable.get();
    }
    AiDebug* length3 = pointer<AiDebug>(string.length);
    const s32 value = (addressOf(isFormationFollower) & 0xFFFFFF00u) | length3->field_565C;
    if (s8(value) <= 0) {
        if (g_F8A9E0 == 0) {
            exe::NativeString_FromInt(&string, length3->field_5658);
            if (length3->field_5658 != g_F8A9E4) {
                if (!(g_F8AAE4 & 1)) {
                    global<u32>(game::exe::var::data::data_F8AAE4) |= 1;
                    g_F8AAD4 = 1.0f;
                    g_F8AAD8 = 1.0f;
                    g_F8AADC = 0.0f;
                    g_F8AAE0 = 1.0f;
                }
                if (length3->field_5644 != 0) {
                    auto* aiGroup_45 = object->aiGroup_4.get();
                    auto* vtable5 = aiGroup_45->vtable.get();
                    checked::checkIterator(addressOf(vtable5) != addressOf(aiGroup_45));
                    auto* place4 = vtable5->place.get();
                    if (place4->worldValid == 0) exe::EntityPose_RefreshWorld(place4, aiGroup_45);
                }
            }
            string.destroy();
        }
    }
    else {
        length3->field_565C = u8(u8(value) - 1);
    }
    callVirtual(length3->field_564C.get(), 7);
    if (g_F8A9E0 != 0 && s8(length3->field_565C) <= 0) {
        exe::AiDebug_GroupTargetText(advance(length3, 36));
        return;
    }
    callVirtual(length3->field_564C.get(), 7);
}

// A317C0
void* AiController_TickElement(AiController* self) {
    if (!self) return nullptr;
    return &self->field_170;
}

// A317D0
void function_A317D0() {

}

// A317E0
void function_A317E0(u32) {

}

// A31910
Object_22* function_A31910(Object_22* self) {
    self->field_0 = 0;
    self->field_4 = 0;
    self->field_8 = 0;
    return self;
}

// A31920
void function_A31920(s32* self) {
    const s32 value = *self;
    if (value != 0) exe::free_BF6989(value);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::AiPlanner_Duel_IsType), "lanec_ai", "AiPlanner_Duel_IsType", GAME_STDCALL(AiPlanner_Duel_IsType)},
    {EXE_ROW(fn::ai::function_A1F700), "lanec_ai", "function_A1F700", GAME_STDCALL(function_A1F700)},
    {EXE_ROW(fn::ai::AiPlanner_Escort_IsType), "lanec_ai", "AiPlanner_Escort_IsType", GAME_STDCALL(AiPlanner_Escort_IsType)},
    {EXE_ROW(fn::ai::function_A1F830), "lanec_ai", "function_A1F830", GAME_STDCALL(function_A1F830)},
    {EXE_ROW(fn::ai::AiPlanner_Siege_IsType), "lanec_ai", "AiPlanner_Siege_IsType", GAME_STDCALL(AiPlanner_Siege_IsType)},
    {EXE_ROW(fn::ai::function_A1F960), "lanec_ai", "function_A1F960", GAME_STDCALL(function_A1F960)},
    {EXE_ROW(fn::ai::AiPlanner_Competitive_IsType), "lanec_ai", "AiPlanner_Competitive_IsType", GAME_STDCALL(AiPlanner_Competitive_IsType)},
    {EXE_ROW(fn::AI::fn_A1FE30), "lanec_ai", "function_A1FE30", GAME_REGISTERS(function_A1FE30)},
    {EXE_ROW(fn::AI::fn_A21CA0), "lanec_ai", "function_A21CA0", GAME_MEMBER(function_A21CA0)},
    {s32(game::exe::fn::shared::fn_A24BD0), "lanec_ai", "sub_A24BD0", enter_A24BD0},
    {s32(game::exe::fn::shared::fn_A26BC0), "lanec_ai", "sub_A26BC0", enter_A26BC0},
    {EXE_ROW(fn::other::STL_IntroSortLoop52_00a28300), "lanec_ai", "STL_IntroSortLoop52", GAME_REGISTERS(STL_IntroSortLoop52)},
    {s32(game::exe::fn::other::BSP_AiGroup_ForwardSlot04_00a2bd40), "lanec_ai", "AiGroup_ForwardSlot04", enter_A2BD40},
    {EXE_ROW(fn::ai::AiGroup_CopyCommandFrom), "lanec_ai", "AiGroup_CopyCommandFrom", GAME_MEMBER(AiGroup_CopyCommandFrom)},
    {EXE_ROW(fn::ai::AiGroup_OrderRetreat), "lanec_ai", "AiGroup_OrderRetreat", GAME_MEMBER(AiGroup_OrderRetreat)},
    {EXE_ROW(fn::hud::BSP_AiDebug_DefaultTextStyle), "lanec_ai", "AiDebug_DefaultTextStyle", GAME_STDCALL(AiDebug_DefaultTextStyle)},
    {EXE_ROW(fn::aiGroup::shouldRouteCautiously), "lanec_ai", "AiGroup_ShouldRouteCautiously", GAME_MEMBER(AiGroup_ShouldRouteCautiously)},
    {EXE_ROW(fn::aiGroup::orderAttackOnGroup), "lanec_ai", "AiGroup_OrderAttackOnGroup", GAME_MEMBER(AiGroup_OrderAttackOnGroup)},
    {EXE_ROW(fn::ai::AiDebug_GroupMembersOverlay), "lanec_ai", "AiDebug_GroupMembersOverlay", GAME_MEMBER(AiDebug_GroupMembersOverlay)},
    {EXE_ROW(fn::ai::AiController_TickElement), "lanec_ai", "AiController_TickElement", GAME_MEMBER(AiController_TickElement)},
    {EXE_ROW(fn::ai::function_A317D0), "lanec_ai", "function_A317D0", GAME_STDCALL(function_A317D0)},
    {EXE_ROW(fn::ai::function_A317E0), "lanec_ai", "function_A317E0", GAME_STDCALL(function_A317E0)},
    {EXE_ROW(fn::shared::fn_A31910), "lanec_ai", "function_A31910", GAME_MEMBER(function_A31910)},
    {EXE_ROW(fn::shared::fn_A31920), "lanec_ai", "function_A31920", GAME_MEMBER(function_A31920)},
};
extern "C" const x32::Fn k3a_00A1FE30 = GAME_REGISTERS(function_A1FE30); extern "C" void k3_00A1FE30(x32::Cpu& c) { k3a_00A1FE30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A21CA0 = GAME_MEMBER(function_A21CA0); extern "C" void k3_00A21CA0(x32::Cpu& c) { k3a_00A21CA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A28300 = GAME_REGISTERS(STL_IntroSortLoop52); extern "C" void k3_00A28300(x32::Cpu& c) { k3a_00A28300(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A2C050 = GAME_STDCALL(AiDebug_DefaultTextStyle); extern "C" void k3_00A2C050(x32::Cpu& c) { k3a_00A2C050(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00A26BC0 = &::game::xaia1f5e0::enter_A26BC0; extern "C" void k3_00A26BC0(x32::Cpu& c) { k3a_00A26BC0(c); }   // K3 direct target (batch 6: adapter of this module)
