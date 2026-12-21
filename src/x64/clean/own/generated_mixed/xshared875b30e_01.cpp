// xshared875b30e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "own/ships/role_state.h"   // the player command of a unit lives in the owner of the role owner layer
#include "xshared875b30e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xshared875b30e {
namespace {
// 875B30
void TickSubnode_BaseCleanup(TickSubnode* self) {
    self->field_0 = kTable_CommandControllerBase;
    if (self->field_8 != 0 || self->field_C != 0) {
        const s32 value_4 = self->field_4;
        auto* get = exe::PendingRegistry_Get(self);
        auto* child_4 = get->field_4.get();
        if (child_4) {
            call(imported(kImport_EnterCriticalSection), 0, {child_4});
            ++child_4->field_18;
        }
        exe::TickSubList_UnlinkNode(value_4 + 28, self);
        self->field_4 = 0;
        if (child_4) {
            --child_4->field_18;
            call(imported(kImport_LeaveCriticalSection), 0, {child_4});
        }
    }
}

// 876710
s32 function_876710(Object_4* self, Object_5* object) {
    checked::checkIterator(at<u32>(self, 0) && at<u32>(self, 0) == at<u32>(object, 0));
    return self->field_4 - object->field_4 >> 2;
}

// 8774C0
Object_6* function_8774C0(Object_6* self, s32 arg1) {
    checked::checkIterator(at<u32>(self, 0) != 0);
    const u32 value = u32(arg1) << 4;
    checked::checkIteratorPoint(pointer<u8>(at<u32>(self, 0)), u32(self->field_4) + value);
    self->field_4 = s32(u32(self->field_4) + value);
    return self;
}

// 877620
// to be polished: plain form, because: jump at the end, arguments unknown
void enter_877620(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4);
    ecx = arg1;
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax);
    arg1 = 0;
    { leaveTo(c, entry, edx); return; }
}

// 877640
s32* LIBINST_opaque_type_copy_word(s32* to, s32* to2) {
    if (to) *to = *to2;
    return to;
}

// 878EF0
void DamageableSection_Destroy(DamageableSection* self) {
    self->vptr = kTable_DamageableSection;
    auto* child_24 = self->field_24.get();
    if (child_24) {
        letGo(child_24);
        self->field_24.address = 0;
    }
}

// 878F30
DamageableSection* function_878F30(DamageableSection* self, u32 arg1) {
    self->vptr = kTable_DamageableSection;
    auto* child_24 = self->field_24.get();
    if (child_24) {
        letGo(child_24);
        self->field_24.address = 0;
    }
    if (arg1 & 1) exe::free(self);
    return self;
}

// 8849D0
MissionLua* variant_construct_number(MissionLua* self, float value) {
    self->vptr = kTable_MissionLua;
    self->tag = 0;
    self->cleanup.length = 0;
    self->cleanup.characters.address = 0;
    self->numVal = value;
    return self;
}

// 884A00
MissionLua* variant_construct_int(MissionLua* self, s32 value) {
    self->vptr = kTable_MissionLua;
    self->tag = 0;
    self->cleanup.length = 0;
    self->cleanup.characters.address = 0;
    self->numVal = float(value);
    return self;
}

// 884A90
MissionLua* variant_construct_entity(MissionLua* self, Object_11* object) {
    self->vptr = kTable_MissionLua;
    self->tag = 3;
    self->cleanup.length = 0;
    self->cleanup.characters.address = 0;
    const s32 value = !object ? 0 : object->field_174;
    part<u16>(self->numVal, 0) = u16(value);
    return self;
}

// 884AF0
void variant_destruct(MissionLua* self) {
    self->vptr = kTable_MissionLua;
    exe::variant_clear(self);
    self->cleanup.destroy();
}

// 888FB0
void owner_clear_byte_290(BSP* self) {
    ::units::roleOf(self).playerCommand = 0;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_TickSubnode_BaseCleanup), "auto_mixed", "TickSubnode_BaseCleanup", GAME_MEMBER(TickSubnode_BaseCleanup)},
    {EXE_ROW(fn::mixed::function_876710), "auto_mixed", "function_876710", GAME_MEMBER(function_876710)},
    {EXE_ROW(fn::mixed::function_8774C0), "auto_mixed", "function_8774C0", GAME_MEMBER(function_8774C0)},
    {s32(game::exe::fn::other::LIBINST_opaque_type_destroy_00877620), "auto_mixed", "LIBINST_opaque_type_destroy", enter_877620},
    {EXE_ROW(fn::mixed::LIBINST_opaque_type_copy_word), "auto_mixed", "LIBINST_opaque_type_copy_word", GAME_STDCALL(LIBINST_opaque_type_copy_word)},
    {EXE_ROW(fn::mixed::DamageableSection_Destroy), "auto_mixed", "DamageableSection_Destroy", GAME_MEMBER(DamageableSection_Destroy)},
    {EXE_ROW(fn::mixed::function_878F30), "auto_mixed", "function_878F30", GAME_MEMBER(function_878F30)},
    {EXE_ROW(fn::mixed::variant_construct_number), "auto_mixed", "variant_construct_number", GAME_MEMBER(variant_construct_number)},
    {EXE_ROW(fn::other::variant_construct_int_00884a00), "auto_mixed", "variant_construct_int", GAME_MEMBER(variant_construct_int)},
    {EXE_ROW(fn::other::variant_construct_entity_00884a90), "auto_mixed", "variant_construct_entity", GAME_MEMBER(variant_construct_entity)},
    {EXE_ROW(fn::other::variant_destruct_00884af0), "auto_mixed", "variant_destruct", GAME_MEMBER(variant_destruct)},
    {EXE_ROW(fn::mixed::owner_clear_byte_290), "auto_mixed", "owner_clear_byte_290", GAME_MEMBER(owner_clear_byte_290)},
};
extern "C" const x32::Fn k3a_00875B30 = GAME_MEMBER(TickSubnode_BaseCleanup); extern "C" void k3_00875B30(x32::Cpu& c) { k3a_00875B30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00884AF0 = GAME_MEMBER(variant_destruct); extern "C" void k3_00884AF0(x32::Cpu& c) { k3a_00884AF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00884A00 = GAME_MEMBER(variant_construct_int); extern "C" void k3_00884A00(x32::Cpu& c) { k3a_00884A00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00884A90 = GAME_MEMBER(variant_construct_entity); extern "C" void k3_00884A90(x32::Cpu& c) { k3a_00884A90(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
