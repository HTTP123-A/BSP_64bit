// xnetwork605320_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork605320_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xnetwork605320 {
namespace {
// 605320
SessionMessage196* SessionMessage196_ScalarDelete(SessionMessage196* self, u32 arg1) {
    self->field_0 = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 6058A0
float Unknown_Owner168_ComputeWeightedScore(Unknown* self) {
    auto* child_48 = self->entityPose_168->field_48.get();
    float x{};
    if (!child_48) {
        x = 0.0f;
    }
    else {
        bool leave = false;
        do {
            if (callVirtual<bool>(child_48, 23, {37}) && callVirtual<bool>(child_48, 132, {43, 0})) {
                leave = true;
                break;
            }
            child_48 = child_48->field_44.get();
        } while (child_48);
        if (!leave) {
            x = 0.0f;
        }
        else {
            auto* result = callVirtual<Object_6*>(child_48, 136, {0});
            auto* entityPose_168 = self->entityPose_168.get();
            if (entityPose_168->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_168, result);
            x = exe::Math_InterpolateClamped(s32(floatBits(0.9f)), 0, 1.0f, 1.0f, entityPose_168->field_100 / result->field_E0) + 0.0f;
        }
    }
    const float x_B54 = self->entityPose_168->field_B54;
    if (0.0f > x_B54) x = exe::Math_InterpolateClamped(-0x437105CB, 0, s32(floatBits(0.08726647f)), 1.0f, x_B54) + x;
    if (!(callVirtualFloat(self->entityPose_168.get(), 14) > 1.0f)) return x;
    Vec3 place{};
    auto* result2 = callVirtual<Vec3*>(self->entityPose_168.get(), 13, {&place});
    const float x2 = result2->x;
    const float y = result2->y;
    const float z = result2->z;
    const float x3 = std::sqrt(x2 * x2 + y * y + z * z);
    const float x4 = !(x3 > 0.0f) ? 0.0f : 1.0f / x3;
    auto* entityPose_1682 = self->entityPose_168.get();
    const s32 worldValid = entityPose_1682->worldValid;
    place.x = x2 * x4;
    place.y = y * x4;
    place.z = x4 * z;
    if (worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_1682, 0);
    auto* object = &entityPose_1682->world;
    const float x5 = entityPose_1682->world.field_14 * place.y + object->field_10 * place.x + object->field_18 * place.z;
    const float x6 = exe::Math_InterpolateClamped(s32(floatBits(0.01f)), 0, s32(floatBits(0.05f)), 1.0f, x5) + x;
    return x6;
}

// 606230
void HudPlaneEffectsScreen_CollectChildrenNoOp(u32) {

}

// 6065B0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_6065B0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, game::exe::fn::planes::BSP_HudPlaneEffectsScreen_Destruct, game::exe::fn::shared::fn_6065B0 + 0x8);  // HudPlaneEffectsScreen_Destruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at6065C8;
    word8 = esi;
    enter(c, entry - 8, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_6065B0 + 0x15);  // _free
at6065C8:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 60C750
void HudScreenSlot40_Register(HudScreenSlot40* self) {
    exe::FrontEndScreen_Register(self);
}

// 60C760
void HudScreenSlot40_UpdateNoOp(u32) {

}

// 60C770
void HudScreenSlot40_EnterNoOp() {

}

// 60C780
Object_9* HudScreenSlot40_Exit(HudScreenSlot40* self) {
    auto* observer_20 = self->observer_20.get();
    if (observer_20) {
        exe::Observer_UnregisterPair(observer_20, &self->field_8);
        self->observer_20.address = 0;
    }
    auto* child_24 = self->field_24.get();
    if (child_24) {
        child_24 = exe::Observer_UnregisterPair(child_24->observer_7C, &self->field_8);
        self->field_24.address = 0;
    }
    auto* observer_1C = self->observer_1C.get();
    if (!observer_1C) return child_24;
    auto* unregisterPair = exe::Observer_UnregisterPair(observer_1C, &self->field_8);
    self->observer_1C.address = 0;
    return unregisterPair;
}

// 60C960
s32 PlaneSpawnCamera_Slot130_ReturnZero() {
    return 0;
}

// 60C9B0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_60C9B0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, game::exe::fn::camera::BSP_CameraMover_DestructBase, game::exe::fn::shared::fn_60C9B0 + 0x8);  // CameraMover_DestructBase
    if ((part<u8>(arg1, 0) & 1) == 0) goto at60C9C8;
    word8 = esi;
    enter(c, entry - 8, game::exe::fn::crt::free, game::exe::fn::shared::fn_60C9B0 + 0x15);  // _free_00bf6989
at60C9C8:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 60CA00
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_60CA00(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, game::exe::fn::hud::BSP_HudScreenSlot40_Destruct, game::exe::fn::shared::fn_60CA00 + 0x8);  // HudScreenSlot40_Destruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at60CA18;
    word8 = esi;
    enter(c, entry - 8, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_60CA00 + 0x15);  // _free
at60CA18:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 60D1A0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_60D1A0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, game::exe::fn::planes::BSP_HudPlaneSpawnScreen_Destroy, game::exe::fn::shared::fn_60D1A0 + 0x8);  // HudPlaneSpawnScreen_Destroy
    if ((part<u8>(arg1, 0) & 1) == 0) goto at60D1B8;
    word8 = esi;
    enter(c, entry - 8, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_60D1A0 + 0x15);  // _free
at60D1B8:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 60D2C0
bool PleaseWaitScreen_IsSelfManaged() {
    return true;
}

// 60D560
s32 PleaseWaitScreen_CollectChildren(PleaseWaitScreen* self, s32 arg1) {
    return exe::function_4D6790(arg1, &self->background0c);
}

// 60D9F0
s32 HudScoringScreen_OnWidgetFocus0C(Object_11* object) {
    const s32 result = callVirtual<s32>(object, 23);
    if (result != 3) return result;
    const float x = object->field_D4 == 0 ? 1.0f : 0.5f;
    const s32 result2 = callVirtual<s32>(object, 19, {x});
    return result2;
}

// 60F0F0
s32 STL_HudScoreRowVector_CopyForward(s32 i, s32 arg2, s32 arg3) {
    const s32 value = (arg2 - i) / 36;
    const s32 value2 = arg3 + value * 36;
    const s32 value3 = arg3 - i;
    for (; i != arg2; i += 36) exe::HudScoreRow_Assign(value3 + i, i);
    return value2;
}

// 60F170
s32 STL_HudScoreRowVector_CopyBackward(s32 arg1, s32 arg2, s32 arg3) {
    const s32 value = (arg2 - arg1) / 36;
    const s32 value2 = arg3 - value * 36;
    if (arg1 != arg2) {
        const s32 value3 = arg3 - arg2;
        do {
            arg2 -= 36;
            exe::HudScoreRow_Assign(arg2 + value3, arg2);
        } while (arg2 != arg1);
    }
    return value2;
}

// 60F500
void STL_HudScoreRowVector_FillAssign(HudScoreRow* hudScoreRow, HudScoreRow* hudScoreRow2, s32 arg3) {
    for (; hudScoreRow != hudScoreRow2; hudScoreRow += 9) exe::HudScoreRow_Assign(hudScoreRow, arg3);
}

// 60F8C0
s32 STL_HudScoreRowVector_UninitializedFillThunk(u32 value, s32 arg1, s32 arg2, s32 arg3) {
    exe::STL_HudScoreRowVector_UninitializedFill(arg1, arg2, arg3, value, arg3, value & 0xFFFFFF00u);
    return arg1 + arg2 * 36;
}

// 60F900
void STL_HudScoreRowVector_DestroyRange(HudScoreRow* hudScoreRow, HudScoreRow* hudScoreRow2) {
    for (; hudScoreRow != hudScoreRow2; hudScoreRow += 9) exe::HudScoreRow_Destroy(hudScoreRow);
}

// 60F960
Object_14* STL_HudScoreRowVector_Erase(Object_13* self, Object_14* object, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    if (arg3 != arg5) {
        auto* copyForward = exe::STL_HudScoreRowVector_CopyForward(arg5, self->hudScoreRow_8, arg3);
        auto* hudScoreRow_8 = self->hudScoreRow_8.get();
        for (auto* hudScoreRow = copyForward; hudScoreRow != hudScoreRow_8; hudScoreRow += 9) exe::HudScoreRow_Destroy(hudScoreRow);
        self->hudScoreRow_8.address = addressOf(copyForward);
    }
    object->field_0 = arg2;
    object->field_4 = arg3;
    return object;
}

// 60FFA0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_60FFA0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, game::exe::fn::hud::BSP_HudScoringScreen_Destroy, game::exe::fn::shared::fn_60FFA0 + 0x8);  // HudScoringScreen_Destroy
    if ((part<u8>(arg1, 0) & 1) == 0) goto at60FFB8;
    word8 = esi;
    enter(c, entry - 8, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_60FFA0 + 0x15);  // _free
at60FFB8:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 614FF0
// to polish: 3 places without a name
Object_15* STL_Tree_NodeConstruct(Object_15* self, s32 arg1, s32 arg2, s32 arg3, String* string, s32 arg5) {
    auto* string2 = as<String>(advance(self, 12));
    self->field_0 = arg1;
    self->field_4 = arg2;
    self->field_8 = arg3;
    string2->length = 0;
    string2->characters.address = 0;
    string2->assign(*string);
    at<s32>(string2, 8) = at<s32>(string, 8);
    self->field_18 = u8(arg5);
    self->field_19 = 0;
    return self;
}

// 615950
s32 STL_Tree_BuyNode(s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    const s32 allocate2 = addressOf(allocate(28u));
    if (allocate2 != 0) exe::STL_Tree_NodeConstruct(allocate2, arg1, arg2, arg3, arg4, arg5);
    return allocate2;
}

// 6170F0
void* STL_Map_Subscript(Object_17* self, s32* key) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_15 == 0) {
        const s32 key2 = *key;
        do {
            if (child_42->field_C >= key2) {
                auto* child_0 = child_42->field_0.get();
                child_4 = child_42;
                child_42 = child_0;
            }
            else {
                child_42 = child_42->field_8.get();
            }
        } while (child_42->field_15 == 0);
    }
    struct { Object_18 part; u8 rest[4]; } local_{};
    Object_18& local = local_.part;
    if (child_4 == self->field_4.get() || *key < child_4->field_C) {
        local.field_0 = *key;
        local.field_4 = 0;
        auto* result = exe::function_616440(self, &local.field_8, self, child_4, &local);
        self = result->field_0.get();
        child_4 = result->field_4.get();
    }
    return &child_4->field_10;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::SessionMessage196_ScalarDelete), "lanec_network", "SessionMessage196_ScalarDelete", GAME_MEMBER(SessionMessage196_ScalarDelete)},
    {EXE_ROW(fn::network::Unknown_Owner168_ComputeWeightedScore), "lanec_network", "Unknown_Owner168_ComputeWeightedScore", GAME_MEMBER(Unknown_Owner168_ComputeWeightedScore)},
    {EXE_ROW(fn::network::HudPlaneEffectsScreen_CollectChildrenNoOp), "lanec_network", "HudPlaneEffectsScreen_CollectChildrenNoOp", GAME_STDCALL(HudPlaneEffectsScreen_CollectChildrenNoOp)},
    {s32(game::exe::fn::shared::fn_6065B0), "lanec_network", "sub_6065B0", enter_6065B0},
    {EXE_ROW(fn::network::HudScreenSlot40_Register), "lanec_network", "HudScreenSlot40_Register", GAME_MEMBER(HudScreenSlot40_Register)},
    {EXE_ROW(fn::network::HudScreenSlot40_UpdateNoOp), "lanec_network", "HudScreenSlot40_UpdateNoOp", GAME_STDCALL(HudScreenSlot40_UpdateNoOp)},
    {EXE_ROW(fn::network::HudScreenSlot40_EnterNoOp), "lanec_network", "HudScreenSlot40_EnterNoOp", GAME_STDCALL(HudScreenSlot40_EnterNoOp)},
    {EXE_ROW(fn::network::HudScreenSlot40_Exit), "lanec_network", "HudScreenSlot40_Exit", GAME_MEMBER(HudScreenSlot40_Exit)},
    {EXE_ROW(fn::network::PlaneSpawnCamera_Slot130_ReturnZero), "lanec_network", "PlaneSpawnCamera_Slot130_ReturnZero", GAME_STDCALL(PlaneSpawnCamera_Slot130_ReturnZero)},
    {s32(game::exe::fn::shared::fn_60C9B0), "lanec_network", "sub_60C9B0", enter_60C9B0},
    {s32(game::exe::fn::shared::fn_60CA00), "lanec_network", "sub_60CA00", enter_60CA00},
    {s32(game::exe::fn::shared::fn_60D1A0), "lanec_network", "sub_60D1A0", enter_60D1A0},
    {EXE_ROW(fn::network::PleaseWaitScreen_IsSelfManaged), "lanec_network", "PleaseWaitScreen_IsSelfManaged", GAME_STDCALL(PleaseWaitScreen_IsSelfManaged)},
    {EXE_ROW(fn::network::PleaseWaitScreen_CollectChildren), "lanec_network", "PleaseWaitScreen_CollectChildren", GAME_MEMBER(PleaseWaitScreen_CollectChildren)},
    {EXE_ROW(fn::network::HudScoringScreen_OnWidgetFocus0C), "lanec_network", "HudScoringScreen_OnWidgetFocus0C", GAME_STDCALL(HudScoringScreen_OnWidgetFocus0C)},
    {EXE_ROW(fn::hud::STL_HudScoreRowVector_CopyForward), "lanec_network", "STL_HudScoreRowVector_CopyForward", GAME_CDECL(STL_HudScoreRowVector_CopyForward)},
    {EXE_ROW(fn::network::STL_HudScoreRowVector_CopyBackward), "lanec_network", "STL_HudScoreRowVector_CopyBackward", GAME_CDECL(STL_HudScoreRowVector_CopyBackward)},
    {EXE_ROW(fn::network::STL_HudScoreRowVector_FillAssign), "lanec_network", "STL_HudScoreRowVector_FillAssign", GAME_CDECL(STL_HudScoreRowVector_FillAssign)},
    {EXE_ROW(fn::network::STL_HudScoreRowVector_UninitializedFillThunk), "lanec_network", "STL_HudScoreRowVector_UninitializedFillThunk", GAME_MEMBER(STL_HudScoreRowVector_UninitializedFillThunk)},
    {EXE_ROW(fn::network::STL_HudScoreRowVector_DestroyRange), "lanec_network", "STL_HudScoreRowVector_DestroyRange", GAME_STDCALL(STL_HudScoreRowVector_DestroyRange)},
    {EXE_ROW(fn::hud::STL_HudScoreRowVector_Erase), "lanec_network", "STL_HudScoreRowVector_Erase", GAME_MEMBER(STL_HudScoreRowVector_Erase)},
    {s32(game::exe::fn::shared::fn_60FFA0), "lanec_network", "sub_60FFA0", enter_60FFA0},
    {EXE_ROW(fn::other::STL_Tree_NodeConstruct_00614FF0), "lanec_network", "STL_Tree_NodeConstruct", GAME_MEMBER(STL_Tree_NodeConstruct)},
    {EXE_ROW(fn::network::STL_Tree_BuyNode_615950), "lanec_network", "STL_Tree_BuyNode", GAME_STDCALL(STL_Tree_BuyNode)},
    {EXE_ROW(fn::script::STL_Map_Subscript_006170F0), "lanec_network", "STL_Map_Subscript", GAME_MEMBER(STL_Map_Subscript)},
};
extern "C" const x32::Fn k3a_00614FF0 = GAME_MEMBER(STL_Tree_NodeConstruct); extern "C" void k3_00614FF0(x32::Cpu& c) { k3a_00614FF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0060F0F0 = GAME_CDECL(STL_HudScoreRowVector_CopyForward); extern "C" void k3_0060F0F0(x32::Cpu& c) { k3a_0060F0F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006170F0 = GAME_MEMBER(STL_Map_Subscript); extern "C" void k3_006170F0(x32::Cpu& c) { k3a_006170F0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
