// xmission876120e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmission876120e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmission876120e {
namespace {
// 876120
void TickSubnode_Requeue(TickSubnode* self, Object_3* subnode) {
    if (self->field_24 <= 1) return;
    auto* get = exe::PendingRegistry_Get(self);
    auto* child_4 = get->field_4.get();
    if (child_4) {
        call(imported(kImport_EnterCriticalSection), 0, {child_4});
        ++child_4->field_18;
    }
    exe::TickSubList_UnlinkNode(&self->field_1C, subnode);
    subnode->field_4 = 0;
    if (child_4) {
        --child_4->field_18;
        call(imported(kImport_LeaveCriticalSection), 0, {child_4});
    }
    exe::TickSubnode_Reparent(self, subnode);
}

// 884A30
MissionLua* variant_construct_bool(MissionLua* self, s32 value) {
    self->vptr = kTable_MissionLua;
    self->tag = 2;
    self->cleanup = 0;
    self->profile = 0;
    self->numVal = u8(value);
    return self;
}

// 884AC0
MissionLua* variant_construct_entity_record(MissionLua* self, Object_7* record) {
    self->vptr = kTable_MissionLua;
    self->tag = 3;
    self->cleanup = 0;
    self->profile = 0;
    at<u16>(self, 8) = record->field_18;
    return self;
}

// 8DBBA0
Object_9* function_8DBBA0(Object_8* self, Object_9* outRange, u32* keyPtr) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_11 == 0) {
        const u32 keyPtr2 = *keyPtr;
        do {
            if (keyPtr2 >= child_42->field_C) {
                child_42 = child_42->field_8.get();
            }
            else {
                auto* child_0 = child_42->field_0.get();
                child_4 = child_42;
                child_42 = child_0;
            }
        } while (child_42->field_11 == 0);
    }
    auto* child_43 = self->field_4.get();
    auto* child_44 = child_43->field_4.get();
    if (child_44->field_11 == 0) {
        const u32 keyPtr3 = *keyPtr;
        do {
            if (child_44->field_C >= keyPtr3) {
                auto* child_02 = child_44->field_0.get();
                child_43 = child_44;
                child_44 = child_02;
            }
            else {
                child_44 = child_44->field_8.get();
            }
        } while (child_44->field_11 == 0);
    }
    outRange->field_4.address = addressOf(child_43);
    outRange->field_0.address = addressOf(self);
    outRange->field_8.address = addressOf(self);
    outRange->field_C.address = addressOf(child_4);
    return outRange;
}

// 8DF8A0
void function_8DF8A0(Object_11* self, s32 arg1, s32 arg2, s32 arg3, s32 arg4, u32) {
    auto* child_4 = self->field_4.get();
    auto* child_0 = child_4->field_0.get();
    child_4->field_0.address = addressOf(child_4);
    auto* child_42 = self->field_4.get();
    child_42->field_4.address = addressOf(child_42);
    self->field_8 = 0;
    if (child_0 != self->field_4.get()) {
        for (;;) {
            auto* child_02 = child_0->field_0.get();
            exe::free(child_0);
            if (child_02 == self->field_4.get()) break;
            child_0 = child_02;
        }
    }
    exe::function_8DE960(self, self, self->field_4->field_0, arg1, arg2, arg3, arg4, arg3);
}

// 8E3570
bool PowerupModifier_MatchesMessage68(PowerupModifier* self, Object_14* msg68) {
    if (self->category == msg68->field_18 && self->multiplier == msg68->field_20 && self->unitId == msg68->field_24 && self->centreId == msg68->field_26 && self->slot == msg68->field_28 && self->party == msg68->field_30) {
        if (self->endTime == msg68->field_34) return true;
    }
    return false;
}

// 8E3EB0
Object_15* function_8E3EB0(Object_15* self) {
    auto* child_8 = self->field_8.get();
    if (child_8->field_F9 != 0) return self;
    for (;;) {
        auto* child_82 = child_8->field_8.get();
        if (child_82->field_F9 != 0) return child_8;
        child_8 = child_82;
    }
}

// 8E4E10
// to polish: 6 places without a name
void TMPL_Array12_Reserve(Object_16* self, s32 arg1) {
    if (arg1 < 1) arg1 = 1;
    if (self->field_8 >= arg1) return;
    auto* new_ = exe::operator_new(arg1 * 12);
    auto* object = new_;
    const s32 value = 0;
    for (s32 i = 0; i < self->field_4; ++i) {
        if (object) {
            auto* child_0 = self->field_0.get();
            auto* object2 = as<Object_19>(advance(child_0, i * 12));
            at<s32>(object, i * 12) = at<s32>(child_0, i * 12);
            at<s32>(object, i * 12 + 4) = object2->field_4;
            at<s32>(object, i * 12 + 8) = object2->field_8;
        }
    }
    exe::free_BF6989(self->field_0);
    self->field_0.address = addressOf(new_);
    self->field_8 = arg1;
}

// 8E5170
void TMPL_Array12_Resize(Object_16* self, s32 newCount) {
    if (newCount > self->field_8) exe::TMPL_Array12_Reserve(self, newCount);
    const s32 value_4 = self->field_4;
    if (value_4 < newCount) {
        s32 value = value_4 * 12;
        s32 value2 = newCount - value_4;
        for (;;) {
            auto* object = as<Object_18>(&self->field_0->items_0[value]);
            if (object) {
                object->field_0 = -1;
                object->field_4 = 0;
                object->field_8 = 0;
            }
            value += 12;
            const s32 value3 = value2 - 1;
            if (value2 == 1) break;
            value2 = value3;
        }
    }
    while (newCount < self->field_4) --self->field_4;
    self->field_4 = newCount;
}

// 8E5670
void TMPL_Array12_PushBack(Object_16* self, Object_20* elem12) {
    const s32 value_8 = self->field_8;
    if (self->field_4 == value_8) {
        s32 value = value_8 * 2;
        if (value <= 1) value = 1;
        exe::TMPL_Array12_Reserve(self, value);
    }
    auto* object = as<Object_21>(advance(self->field_0.get(), self->field_4 * 12));
    if (object) {
        object->field_0 = elem12->field_0;
        object->field_4 = elem12->field_4;
        object->field_8 = elem12->field_8;
    }
    ++self->field_4;
}

// 8E6400
void NativeString_ReleaseStorage(String* self) {
    self->length = 0;
    advance(self, 32)->destroy();
}

// 8E64A0
void NativeString_InsertAt(String* self, Object_23* insert, s32 pos) {
    const s32 value_0 = insert->field_0;
    const s32 length2 = self->length;
    const s32 value = u32(pos) > u32(length2) ? length2 : pos;
    exe::NativeString_Resize(self, value_0 + length2, 1);
    auto* characters = self->characters.get();
    exe::memmove(advance(characters, value_0 + value), characters + value, length2 - value);
    s32 value_4 = insert->field_4;
    if (value_4 == 0) value_4 = game::exe::var::data::data_F88C34;
    std::memcpy(self->characters.get() + value, pointer<void>(value_4), u32(value_0));
}

x32::Rep rows[] = {
    {EXE_ROW(fn::mission::TickSubnode_Requeue), "auto_mission", "TickSubnode_Requeue", GAME_MEMBER(TickSubnode_Requeue)},
    {EXE_ROW(fn::other::variant_construct_bool_00884a30), "auto_mission", "variant_construct_bool", GAME_MEMBER(variant_construct_bool)},
    {EXE_ROW(fn::mission::variant_construct_entity_record), "auto_mission", "variant_construct_entity_record", GAME_MEMBER(variant_construct_entity_record)},
    {EXE_ROW(fn::mission::function_8DBBA0), "auto_mission", "function_8DBBA0", GAME_MEMBER(function_8DBBA0)},
    {EXE_ROW(fn::mission::function_8DF8A0), "auto_mission", "function_8DF8A0", GAME_MEMBER(function_8DF8A0)},
    {EXE_ROW(fn::other::BSP_PowerupModifier_MatchesMessage68), "auto_mission", "PowerupModifier_MatchesMessage68", GAME_MEMBER(PowerupModifier_MatchesMessage68)},
    {EXE_ROW(fn::mission::fn_8E3EB0), "auto_mission", "function_8E3EB0", GAME_MEMBER(function_8E3EB0)},
    {EXE_ROW(fn::other::TMPL_Array12_Reserve_008E4E10), "auto_mission", "TMPL_Array12_Reserve", GAME_MEMBER(TMPL_Array12_Reserve)},
    {EXE_ROW(fn::tmpl::array12Resize), "auto_mission", "TMPL_Array12_Resize", GAME_MEMBER(TMPL_Array12_Resize)},
    {EXE_ROW(fn::other::TMPL_Array12_PushBack_008E5670), "auto_mission", "TMPL_Array12_PushBack", GAME_MEMBER(TMPL_Array12_PushBack)},
    {EXE_ROW(fn::mission::NativeString_ReleaseStorage), "auto_mission", "NativeString_ReleaseStorage", GAME_MEMBER(NativeString_ReleaseStorage)},
    {EXE_ROW(fn::mission::NativeString_InsertAt), "auto_mission", "NativeString_InsertAt", GAME_MEMBER(NativeString_InsertAt)},
};
extern "C" const x32::Fn k3a_008E4E10 = GAME_MEMBER(TMPL_Array12_Reserve); extern "C" void k3_008E4E10(x32::Cpu& c) { k3a_008E4E10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008E5170 = GAME_MEMBER(TMPL_Array12_Resize); extern "C" void k3_008E5170(x32::Cpu& c) { k3a_008E5170(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008E5670 = GAME_MEMBER(TMPL_Array12_PushBack); extern "C" void k3_008E5670(x32::Cpu& c) { k3a_008E5670(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00884A30 = GAME_MEMBER(variant_construct_bool); extern "C" void k3_00884A30(x32::Cpu& c) { k3a_00884A30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008E3570 = GAME_MEMBER(PowerupModifier_MatchesMessage68); extern "C" void k3_008E3570(x32::Cpu& c) { k3a_008E3570(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008E3EB0 = GAME_MEMBER(function_8E3EB0); extern "C" void k3_008E3EB0(x32::Cpu& c) { k3a_008E3EB0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
