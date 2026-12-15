// xships49f6a0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships49f6a0_calls.h"

namespace game::xships49f6a0 {
namespace {
// 4A7110
bool function_4A7110() {
    return true;
}

// 4AB010
bool function_4AB010() {
    return true;
}

// 4ACFA0
void ShipPart_Destruct(ShipPart* self, s32 extra) {
    self->field_0 = kTable_ShipPart;
    self->field_10 = kTable_ShipPart_;
    self->field_24 = kTable_ShipPart__;
    auto* pointEffect_188 = self->pointEffect_188.get();
    if (pointEffect_188) {
        exe::PointEffect_StopChildren(pointEffect_188);
        pointEffect_188->field_9 = 1;
    }
    auto* pointEffect_1882 = self->pointEffect_188.get();
    if (pointEffect_1882) {
        letGo(pointEffect_1882);
        self->pointEffect_188.address = 0;
    }
    exe::ClassEntity37_DestructBase(self, extra);
}

// 4AF520
bool SoldierClass_ReturnTrue() {
    return true;
}

// 4AF820
ClassEntity37* function_4AF820(Soldier* self, s32 extra, u32 arg1) {
    auto* classEntity37 = as<ClassEntity37>(advance(self, -16));
    exe::ClassEntity37_DestructBase(classEntity37, extra);
    if (arg1 & 1) exe::free_BF6989(classEntity37);
    return classEntity37;
}

// 4AF830
ClassEntity37* function_4AF830(Soldier* self, s32 extra, u32 arg1) {
    auto* classEntity37 = as<ClassEntity37>(advance(self, -36));
    exe::ClassEntity37_DestructBase(classEntity37, extra);
    if (arg1 & 1) exe::free_BF6989(classEntity37);
    return classEntity37;
}

// 4B15F0
bool function_4B15F0() {
    return true;
}

// 4B4630
void InputStartup_DevicesChangedNoop() {

}

// 4B5070
void world_view_job_empty_callback(u32) {

}

// 4B5FF0
void SessionMessage12_Write(SessionMessage83* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->field_10, 8);
}

// 4B6010
void SessionMessage12_Read(SessionMessage83* self, s32 arg1) {
    exe::BitCursor_ReadUnsignedByte(arg1 + 4, &self->field_10, 8);
}

// 4B6030
SessionMessage83* SessionMessage12_ScalarDelete(SessionMessage83* self, u32 arg1) {
    self->field_0 = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 4B60F0
SessionMessage19* SessionMessage19_ScalarDelete(SessionMessage19* self, u32 arg1) {
    self->field_0 = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 4B8450
void FormatString4092(s32 arg1, s32 arg2, s32 arg3) {
    s32 local{};
    local = arg3;
    exe::function_BF7289(arg1, 4092, arg2, &local);
}

// 4BA0D0
PointerSlot* PointerSlot_ConstructNull(PointerSlot* self) {
    self->field_0 = 0;
    return self;
}

// 4BD550
SessionMessage83* SessionMessage83_ScalarDelete(SessionMessage83* self, u32 arg1) {
    self->field_0 = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 4BFAA0
void FrameJobPool_OptionalCallback(u32) {

}

// 4C23A0
Object_14* function_4C23A0(s32 arg1, s32 arg2, s32* to) {
    auto* allocate2 = as<Object_14>(allocate(12u));
    if (allocate2) allocate2->field_0 = arg1;
    auto* p = &allocate2->field_4;
    if (p) *p = arg2;
    auto* p2 = &allocate2->field_8;
    if (p2) *p2 = *to;
    return allocate2;
}

// 4C2D30
void ParentList_DestroyRawHeaderCallback(ParentList* self) {
    exe::ParentList_ClearRawHeaderStorage(self);
}

// 4C2D90
void ObserverSlot_ReleaseIfSubject(ObserverHandleDerived* self, Object_17* object) {
    auto* result = callVirtual<Observer*>(object, 1);
    if (result == self->observer_14.get()) {
        self->observer_14.address = 0;
        exe::Observer_UnregisterPair(result, self);
    }
}

// 4C4600
s32 thunk_BSP_GameList_DestroyStorage(GameList* self) {
    return exe::GameList_DestroyStorage(self);
}

// 4C53C0
Object_20* STL_StringAt4_InitEmpty(Object_20* self) {
    self->field_18 = 15;
    self->field_14 = 0;
    self->field_4 = 0;
    return self;
}

// 4C8140
Object_21* STL_GameList0c_ConstructEmpty(Object_21* self) {
    self->field_4 = exe::STL_GameList0c_AllocateSentinel();
    self->field_8 = 0;
    return self;
}

// 4C8BF0
void thunk_BSP_GameParticipantPairs_DestroyStorage(GameParticipantPairs* self) {
    exe::GameParticipantPairs_DestroyStorage(self);
}

// ---- functions whose arguments come in registers
void enter_4ACFA0(Cpu& c) { enterPrivate(c, 0, [&] { return ShipPart_Destruct(incoming<ShipPart*>(c.ecx), incoming<s32>(c.ebx)); }); }
void enter_4AF820(Cpu& c) { enterPrivate(c, 1, [&] { return function_4AF820(incoming<Soldier*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<u32>(c, 0)); }); }
void enter_4AF830(Cpu& c) { enterPrivate(c, 1, [&] { return function_4AF830(incoming<Soldier*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<u32>(c, 0)); }); }

x32::Rep rows[] = {
    {0x4A7110, "lanec_shared", "function_4A7110", GAME_STDCALL(function_4A7110)},
    {0x4AB010, "lanec_shared", "function_4AB010", GAME_STDCALL(function_4AB010)},
    {0x4ACFA0, "lanec_shared", "ShipPart_Destruct", enter_4ACFA0},
    {0x4AF520, "lanec_shared", "SoldierClass_ReturnTrue", GAME_STDCALL(SoldierClass_ReturnTrue)},
    {0x4AF820, "lanec_shared", "function_4AF820", enter_4AF820},
    {0x4AF830, "lanec_shared", "function_4AF830", enter_4AF830},
    {0x4B15F0, "lanec_shared", "function_4B15F0", GAME_STDCALL(function_4B15F0)},
    {0x4B4630, "lanec_shared", "InputStartup_DevicesChangedNoop", GAME_STDCALL(InputStartup_DevicesChangedNoop)},
    {0x4B5070, "lanec_shared", "world_view_job_empty_callback", GAME_STDCALL(world_view_job_empty_callback)},
    {0x4B5FF0, "lanec_shared", "SessionMessage12_Write", GAME_MEMBER(SessionMessage12_Write)},
    {0x4B6010, "lanec_shared", "SessionMessage12_Read", GAME_MEMBER(SessionMessage12_Read)},
    {0x4B6030, "lanec_shared", "SessionMessage12_ScalarDelete", GAME_MEMBER(SessionMessage12_ScalarDelete)},
    {0x4B60F0, "lanec_shared", "SessionMessage19_ScalarDelete", GAME_MEMBER(SessionMessage19_ScalarDelete)},
    {0x4B8450, "lanec_shared", "FormatString4092", GAME_CDECL(FormatString4092)},
    {0x4BA0D0, "lanec_shared", "PointerSlot_ConstructNull", GAME_MEMBER(PointerSlot_ConstructNull)},
    {0x4BD550, "lanec_shared", "SessionMessage83_ScalarDelete", GAME_MEMBER(SessionMessage83_ScalarDelete)},
    {0x4BFAA0, "lanec_shared", "FrameJobPool_OptionalCallback", GAME_STDCALL(FrameJobPool_OptionalCallback)},
    {0x4C23A0, "lanec_shared", "function_4C23A0", GAME_STDCALL(function_4C23A0)},
    {0x4C2D30, "lanec_shared", "ParentList_DestroyRawHeaderCallback", GAME_MEMBER(ParentList_DestroyRawHeaderCallback)},
    {0x4C2D90, "lanec_shared", "ObserverSlot_ReleaseIfSubject", GAME_MEMBER(ObserverSlot_ReleaseIfSubject)},
    {0x4C4600, "lanec_shared", "thunk_BSP_GameList_DestroyStorage", GAME_MEMBER(thunk_BSP_GameList_DestroyStorage)},
    {0x4C53C0, "lanec_shared", "STL_StringAt4_InitEmpty", GAME_MEMBER(STL_StringAt4_InitEmpty)},
    {0x4C8140, "lanec_shared", "STL_GameList0c_ConstructEmpty", GAME_MEMBER(STL_GameList0c_ConstructEmpty)},
    {0x4C8BF0, "lanec_shared", "thunk_BSP_GameParticipantPairs_DestroyStorage", GAME_MEMBER(thunk_BSP_GameParticipantPairs_DestroyStorage)},
};
const bool installed = install(rows);
}  // namespace
}
