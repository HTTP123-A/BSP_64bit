// xplanes6c6b40e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xplanes6c6b40e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xplanes6c6b40e {
namespace {
// 6C6B40
s32 thunk_BSP_AirOpsSquadronKillObserver_OnNotify(AirOpsBlock* self, s32 arg1) {
    return exe::AirOpsSquadronKillObserver_OnNotify(self, arg1);
}

// 6C7030
Object_8* function_6C7030(Object_7* self, Object_8* object, s32 arg2, Object_9* object2, Object_7* object3, Object_9* object4) {
    auto* child_0 = self->field_4->field_0.get();
    checked::checkIteratorOwner(arg2, addressOf(self));
    if (object2 == child_0) {
        auto* child_4 = self->field_4.get();
        checked::checkIteratorOwner(addressOf(object3), addressOf(self));
        if (object4 == child_4) {
            exe::STL_List_Clear(self);
            auto* child_42 = self->field_4.get();
            object->field_0.address = addressOf(self);
            object->field_4.address = addressOf(child_42);
            return object;
        }
    }
    for (;;) {
        checked::checkIteratorOwner(arg2, addressOf(object3));
        if (object2 == object4) {
            object->field_0.address = addressOf(object3);
            object->field_4.address = addressOf(object4);
            return object;
        }
        checked::checkIteratorNode(arg2, addressOf(object2));
        auto* child_02 = object2->field_0.get();
        if (object2 != self->field_4.get()) {
            (*object2->field_4.get()).address = addressOf(child_02);
            object2->field_0->field_4.address = object2->field_4.address;
            exe::free(object2);
            --self->field_8;
        }
        object2 = child_02;
    }
}

// 6C71C0
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list), kept below: still called in this file
void enter_6C71C0(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    word4 = esi;
    esi = ecx;
    ecx = esi + 0x14;
    enter(c, entry - 4, game::exe::fn::other::STL_List_Clear_006c1430, game::exe::fn::planes::AirOpsCallbackList_Destruct + 0xB);  // STL_List_Clear_006c1430
    ecx = esi;
    esi = word4;
    { leaveTo(c, entry, game::exe::fn::observer::end); return; }  // CallbackOwner_Destroy
}


// 6C8A70
void function_6C8A70() {
    CharacterString characterString{};
    characterString.field_18 = 15;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, kText_vector_T_too_long, 18);
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
    logic_error_std.field_0 = kTable_length_error_std;
    exe::throwException(&logic_error_std, s32(game::exe::var::rdata::rdata_D83F98));
    return;
}

// 6C8AE0
void function_6C8AE0() {
    CharacterString characterString{};
    characterString.field_18 = 15;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, kText_vector_T_too_long, 18);
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
    logic_error_std.field_0 = kTable_length_error_std;
    exe::throwException(&logic_error_std, s32(game::exe::var::rdata::rdata_D83F98));
    return;
}

// 6C8B50
void function_6C8B50() {
    CharacterString characterString{};
    characterString.field_18 = 15;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, kText_vector_T_too_long, 18);
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
    logic_error_std.field_0 = kTable_length_error_std;
    exe::throwException(&logic_error_std, s32(game::exe::var::rdata::rdata_D83F98));
    return;
}

// 6C9310
s32 thunk_BSP_AirOpsCallbackList8888_OnNotify(AirOpsCallbackList8888* self, s32 arg1) {
    return exe::AirOpsCallbackList8888_OnNotify(self, arg1);
}

// 6CA010
void function_6CA010(Object_13* self, u32 count, s32 fill0, s32 fill1, s32 fill2) {
    Object_14& local = argumentObject<Object_14>(2);
    const s32 value_4 = self->field_4;
    u32 value{};
    if (value_4 == 0) {
        value = 0u;
    }
    else {
        const u32 value2 = (self->field_8 - value_4) / 12;
        value = value2;
    }
    if (value < count) {
        s32 value3{};
        if (value_4 == 0) {
            value3 = 0;
        }
        else {
            const s32 value4 = (self->field_8 - value_4) / 12;
            value3 = value4;
        }
        const s32 value_8 = self->field_8;
        checked::checkIteratorRange(value_4, value_8);
        exe::STL_Vector_InsertN(self, self, value_8, s32(count) - value3, &local);
        return;
    }
    if (value_4 != 0) {
        const s32 value_82 = self->field_8;
        const u32 value5 = (value_82 - value_4) / 12;
        if (count < value5) {
            checked::checkIteratorRange(value_4, value_82);
            const s32 value_42 = self->field_4;
            checked::checkIteratorRange(value_42, self->field_8);
            const s32 value6 = value_42 + s32(count * 12);
            local.field_4 = value_42;
            checked::checkIteratorPoint(self, value6);
            exe::function_6C6BB0(self, &local, self, value6, self, value_82);
        }
    }
}

// 6CA0F0
u32 function_6CA0F0(Object_15* self, s32 count, s32 fill0, s32 fill1, s32 fill2, s32 fill3, s32 fill4) {
    Object_16& local = argumentObject<Object_16>(2);
    const s32 value_4 = self->field_4;
    u32 value{};
    if (value_4 == 0) {
        value = 0u;
    }
    else {
        const u32 value2 = (self->field_8 - value_4) / 20;
        value = value2;
    }
    if (value < u32(count)) {
        s32 value3{};
        if (value_4 == 0) {
            value3 = 0;
        }
        else {
            const s32 value4 = (self->field_8 - value_4) / 20;
            value3 = value4;
        }
        const s32 value_8 = self->field_8;
        checked::checkIteratorRange(value_4, value_8);
        return exe::STL_Vector_InsertN_6C9A50(self, self, value_8, count - value3, &local);
    }
    if (value_4 == 0) return value;
    const s32 value_82 = self->field_8;
    const u32 value5 = (value_82 - value_4) / 20;
    const u32 value6 = value5;
    if (u32(count) >= value6) return value6;
    checked::checkIteratorRange(value_4, value_82);
    const s32 value_42 = self->field_4;
    checked::checkIteratorRange(value_42, self->field_8);
    const s32 value7 = value_42 + count * 20;
    local.field_4 = value_42;
    checked::checkIteratorPoint(self, value7);
    const u32 result = exe::function_6C6C10(self, &local, self, value7, self, value_82);
    return result;
}

// 6CAC00
AirOpsBlock* AirOpsBlock_ConstructBase(AirOpsBlock* self, s32 arg1) {
    auto* object = &self->field_10;
    self->field_0 = kTable_AirOpsBlock;
    object->field_4 = exe::function_4870F0();
    object->field_8 = 0;
    self->field_1C = 0;
    self->field_1D = 0;
    self->field_20 = 3;
    self->field_28 = 0;
    self->field_2C = 0;
    self->field_30 = 0;
    self->field_38 = 0;
    self->field_34 = 1;
    self->field_24 = kTable_AirOps;
    auto* object2 = &self->field_40;
    self->field_3C = 0;
    object2->field_4 = exe::function_659350();
    object2->field_8 = 0;
    self->field_4C = 0;
    self->field_50 = 0;
    self->field_54 = 0;
    auto* airOpsCallbackList = &self->field_5C;
    self->field_58 = 12;
    exe::AirOpsCallbackList_Construct(airOpsCallbackList);
    airOpsCallbackList->field_0 = kTable_AirOpsCallbackList8888;
    self->field_7C = arg1;
    self->field_80 = 0;
    self->field_88 = 0;
    self->field_8C = 0;
    self->field_90 = 0;
    self->field_94 = 0;
    self->field_98 = 0;
    self->field_9C = 0;
    self->field_A0 = 0;
    self->field_84 = kTable_AirOpsBlock_;
    self->field_A8 = 0;
    self->field_AC = 0;
    self->field_B0 = 0;
    auto* object3 = &self->field_B4;
    object3->field_4 = exe::STL_List_BuyHeadNode();
    object3->field_8 = 0;
    auto* airOpsCallbackList2 = &self->field_C0;
    exe::AirOpsCallbackList_Construct(airOpsCallbackList2);
    airOpsCallbackList2->field_0 = kTable_AirOpsCallbackList8888;
    auto* object4 = &self->field_EC;
    self->field_E0 = 0;
    self->field_E1 = 0;
    self->field_E4 = 0;
    self->field_E8 = 0;
    auto* result = exe::function_6BFD60();
    object4->field_4.address = addressOf(result);
    result->field_15 = 1;
    auto* child_4 = object4->field_4.get();
    child_4->field_4.address = addressOf(child_4);
    auto* child_42 = object4->field_4.get();
    child_42->field_0.address = addressOf(child_42);
    auto* child_43 = object4->field_4.get();
    child_43->field_8.address = addressOf(child_43);
    object4->field_8 = 0;
    self->field_4 = exe::CriticalSection_Create();
    self->field_8 = exe::CriticalSection_Create();
    self->field_C = exe::CriticalSection_Create();
    self->field_F8 = 0.0f;
    return self;
}

// 6CC800
void AirOpsStockSnapshot_Capture(AirOpsStockSnapshot* self, Object_19* sourceStock) {
    self->field_4 = sourceStock->field_58;
    auto* object = &self->field_8;
    exe::function_6CA010(object, sourceStock->field_48, 0, 0, 0);
    auto* child_0 = sourceStock->field_44->field_0.get();
    s32 value = 0;
    s32 value2 = 0;
    while (child_0 != sourceStock->field_44.get()) {
        checked::checkIndex<12>(object, value);
        Object_21* object2 = pointer<Object_21>(object->field_4 + value2);
        checked::checkIterator(addressOf(child_0) != sourceStock->field_44.address);
        object2->field_0 = exe::VehicleClass_GetRegistryId(child_0->vehicleClass_8);
        checked::checkIterator(addressOf(child_0) != sourceStock->field_44.address);
        object2->field_4 = child_0->field_C;
        checked::checkIterator(addressOf(child_0) != sourceStock->field_44.address);
        object2->field_8 = child_0->field_10;
        checked::checkIterator(addressOf(child_0) != sourceStock->field_44.address);
        ++value;
        child_0 = child_0->field_0.get();
        value2 += 12;
    }
    auto* child_C = sourceStock->field_C.get();
    if (child_C) {
        call(imported(kImport_EnterCriticalSection), 0, {child_C});
        ++child_C->field_18;
    }
    const s32 value_50 = sourceStock->field_50;
    if (child_C) {
        --child_C->field_18;
        call(imported(kImport_LeaveCriticalSection), 0, {child_C});
    }
    auto* object3 = &self->field_18;
    exe::function_6CA0F0(object3, value_50, 0, 0, 0, 0, 0);
    s32 value3 = 0;
    s32 value4 = 0;
    s32 value5 = 0;
    for (;;) {
        auto* child_C2 = sourceStock->field_C.get();
        if (child_C2) {
            call(imported(kImport_EnterCriticalSection), 0, {child_C2});
            ++child_C2->field_18;
        }
        const s32 value_502 = sourceStock->field_50;
        if (child_C2) {
            --child_C2->field_18;
            call(imported(kImport_LeaveCriticalSection), 0, {child_C2});
        }
        if (value3 >= value_502) return;
        Object_23* object4 = pointer<Object_23>(sourceStock->field_4C + value4);
        checked::checkIndex<20>(object3, value3);
        Object_24* object5 = pointer<Object_24>(object3->field_4 + value5);
        object5->field_0 = exe::VehicleClass_GetRegistryId(object4->vehicleClass_4);
        object5->field_4 = object4->field_8;
        object5->field_8 = object4->field_10;
        object5->field_C = 0;
        auto* child_28 = object4->field_28.get();
        if (child_28) object5->field_C = child_28->field_174;
        ++value3;
        value4 += 88;
        value5 += 20;
        object5->field_10 = object4->field_2C;
    }
}

// 6CDD40
CG* CG_scalar_deleting_dtor(CG* self, u32 arg1) {
    self->vtable = kTable_CG;
    if (arg1 & 1) exe::free(self);
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::planes::thunk_BSP_AirOpsSquadronKillObserver_OnNotify), "auto_planes", "thunk_BSP_AirOpsSquadronKillObserver_OnNotify", GAME_MEMBER(thunk_BSP_AirOpsSquadronKillObserver_OnNotify)},
    {EXE_ROW(fn::planes::function_6C7030), "auto_planes", "function_6C7030", GAME_MEMBER(function_6C7030)},
    {EXE_ROW(fn::planes::AirOpsCallbackList_Destruct), "auto_planes", "AirOpsCallbackList_Destruct", enter_6C71C0},
    {EXE_ROW(fn::planes::fn_6C8A70), "auto_planes", "function_6C8A70", GAME_STDCALL(function_6C8A70)},
    {EXE_ROW(fn::planes::fn_6C8AE0), "auto_planes", "function_6C8AE0", GAME_STDCALL(function_6C8AE0)},
    {EXE_ROW(fn::planes::fn_6C8B50), "auto_planes", "function_6C8B50", GAME_STDCALL(function_6C8B50)},
    {EXE_ROW(fn::planes::thunk_BSP_AirOpsCallbackList8888_OnNotify), "auto_planes", "thunk_BSP_AirOpsCallbackList8888_OnNotify", GAME_MEMBER(thunk_BSP_AirOpsCallbackList8888_OnNotify)},
    {EXE_ROW(fn::planes::fn_6CA010), "auto_planes", "function_6CA010", GAME_MEMBER(function_6CA010)},
    {EXE_ROW(fn::planes::fn_6CA0F0), "auto_planes", "function_6CA0F0", GAME_MEMBER(function_6CA0F0)},
    {EXE_ROW(fn::unitLife::constructAirBase), "auto_planes", "AirOpsBlock_ConstructBase", GAME_MEMBER(AirOpsBlock_ConstructBase)},
    {EXE_ROW(fn::other::BSP_AirOpsStockSnapshot_Capture), "auto_planes", "AirOpsStockSnapshot_Capture", GAME_MEMBER(AirOpsStockSnapshot_Capture)},
    {EXE_ROW(fn::planes::CG_scalar_deleting_dtor), "auto_planes", "CG_scalar_deleting_dtor", GAME_MEMBER(CG_scalar_deleting_dtor)},
};
extern "C" const x32::Fn k3a_006C8A70 = GAME_STDCALL(function_6C8A70); extern "C" void k3_006C8A70(x32::Cpu& c) { k3a_006C8A70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006C8AE0 = GAME_STDCALL(function_6C8AE0); extern "C" void k3_006C8AE0(x32::Cpu& c) { k3a_006C8AE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006C8B50 = GAME_STDCALL(function_6C8B50); extern "C" void k3_006C8B50(x32::Cpu& c) { k3a_006C8B50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006CA010 = GAME_MEMBER(function_6CA010); extern "C" void k3_006CA010(x32::Cpu& c) { k3a_006CA010(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006CA0F0 = GAME_MEMBER(function_6CA0F0); extern "C" void k3_006CA0F0(x32::Cpu& c) { k3a_006CA0F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006CAC00 = GAME_MEMBER(AirOpsBlock_ConstructBase); extern "C" void k3_006CAC00(x32::Cpu& c) { k3a_006CAC00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006CC800 = GAME_MEMBER(AirOpsStockSnapshot_Capture); extern "C" void k3_006CC800(x32::Cpu& c) { k3a_006CC800(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
