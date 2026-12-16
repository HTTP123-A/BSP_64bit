// xsave410730e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsave410730e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xsave410730e {
namespace {
// 410730
s32 ArchiveReaderRef_ForwardSlot14(ArchiveReaderRef* self, s32 arg1, s32 arg2) {
    return callVirtual<s32>(self->field_8.get(), 5, {arg1, arg2});
}

// 410750
// to be polished: plain form, because: jump at the end, arguments unknown
void enter_410750(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    ecx = memory<u32>(ecx + 8);
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x18);
    { leaveTo(c, entry, eax); return; }
}

// 410790
PlayerProfile* function_410790(PlayerProfile* self, u32 arg1) {
    self->field_0 = kTable_PlayerProfile;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 4107B0
void ArchiveWriterRef_Destroy(ArchiveWriterRef* self) {
    self->field_0 = kTable_ArchiveWriterRef;
    auto* child_4 = self->field_4.get();
    --*child_4;
    auto* child_42 = self->field_4.get();
    if (*child_42 == 0) {
        exe::free(child_42);
        callVirtual(self->field_8.get(), 2);
    }
    self->field_0 = kTable_PlayerProfile;
}

// 410850
s32 ArchiveWriterRef_ForwardSlot0C(ArchiveWriterRef* self, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    return callVirtual<s32>(self->field_8.get(), 3, {arg1, arg2, arg3, arg4});
}

// 435750
void ProfileManagerOwner_DestructSingletonBase(ProfileManagerOwner* self) {
    g_E17680 = 0;
    self->luaObject04 = kText_A;
}

// 4358C0
void ProfileManager_Destruct(ProfileManager* self) {
    self->field_0 = kTable_ProfileManager;
    exe::LuaObject_Destruct(&self->field_4, 0);
    g_E17680 = 0;
    self->field_0 = kText_A;
}

// 435CC0
ProfileManager* ProfileManager_Construct(ProfileManager* self) {
    self->field_0 = kTable_ProfileManager;
    exe::LuaObject_Construct(&self->field_4);
    return self;
}

// 436690
ProfileCheckpointRecord* ProfileCheckpointRecord_Construct(ProfileCheckpointRecord* self) {
    auto* string = &self->field_C;
    string->length = 0;
    string->characters.address = 0;
    self->words = 0;
    self->field_4 = -1;
    self->field_8 = -1;
    exe::NativeString_Resize(string, 0, 0);
    auto* characters = string->characters.get();
    if (characters) std::memcpy(characters, pointer<void>(0xCE3A0Cu), u32(string->length));
    return self;
}

// 436710
ProfileManager* ProfileManager_ConstructEmptySaveName(ProfileManager* self) {
    exe::NativeString_Assign(self, 0xce3a0c);
    return self;
}

// 437490
ProfileCheckpointRecord* ProfileCheckpointRecord_CopyConstruct(ProfileCheckpointRecord* self, Object_9* object) {
    self->words = object->field_0;
    self->field_4 = object->field_4;
    auto* string = &self->field_C;
    auto* string2 = &object->field_C;
    self->field_8 = object->field_8;
    string->length = 0;
    string->characters.address = 0;
    string->assign(*string2);
    return self;
}

// 437E10
VehicleClassRegistry* VehicleClassRegistry_Construct(VehicleClassRegistry* self) {
    self->slots = kTable_VehicleClassRegistry;
    self->remap = 0;
    self->field_8 = 0;
    self->field_C = 0;
    auto* vehicleClassPartyRows = &self->field_4010;
    vehicleClassPartyRows->field_0 = 0;
    vehicleClassPartyRows->field_4 = 0;
    vehicleClassPartyRows->field_8 = 0;
    auto* object = &self->field_2010;
    u32 value = 0u;
    for (;;) {
        at<s32>(object, -8192) = value;
        object->field_0 = value;
        ++value;
        object = advance(object, 4);
        if (value >= 2048u) {
            exe::VehicleClassPartyRows_Reserve(vehicleClassPartyRows, 1024);
            return self;
        }
    }
}

x32::Rep rows[] = {
    {0x410730, "auto_save", "ArchiveReaderRef_ForwardSlot14", GAME_MEMBER(ArchiveReaderRef_ForwardSlot14)},
    {0x410750, "auto_save", "ArchiveReaderRef_ForwardSlot18", enter_410750},
    {0x410790, "auto_save", "function_410790", GAME_MEMBER(function_410790)},
    {0x4107B0, "auto_save", "ArchiveWriterRef_Destroy", GAME_MEMBER(ArchiveWriterRef_Destroy)},
    {0x410850, "auto_save", "ArchiveWriterRef_ForwardSlot0C", GAME_MEMBER(ArchiveWriterRef_ForwardSlot0C)},
    {0x435750, "auto_save", "ProfileManagerOwner_DestructSingletonBase", GAME_MEMBER(ProfileManagerOwner_DestructSingletonBase)},
    {0x4358C0, "auto_save", "ProfileManager_Destruct", GAME_MEMBER(ProfileManager_Destruct)},
    {0x435CC0, "auto_save", "ProfileManager_Construct", GAME_MEMBER(ProfileManager_Construct)},
    {0x436690, "auto_save", "ProfileCheckpointRecord_Construct", GAME_MEMBER(ProfileCheckpointRecord_Construct)},
    {0x436710, "auto_save", "ProfileManager_ConstructEmptySaveName", GAME_MEMBER(ProfileManager_ConstructEmptySaveName)},
    {0x437490, "auto_save", "ProfileCheckpointRecord_CopyConstruct", GAME_MEMBER(ProfileCheckpointRecord_CopyConstruct)},
    {0x437E10, "auto_save", "VehicleClassRegistry_Construct", GAME_MEMBER(VehicleClassRegistry_Construct)},
};
extern "C" const x32::Fn k3a_004107B0 = GAME_MEMBER(ArchiveWriterRef_Destroy); extern "C" void k3_004107B0(x32::Cpu& c) { k3a_004107B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00437490 = GAME_MEMBER(ProfileCheckpointRecord_CopyConstruct); extern "C" void k3_00437490(x32::Cpu& c) { k3a_00437490(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
