// xscenebbc320e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscenebbc320e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscenebbc320e {
namespace {
// BBC320
void RawInflateStream_Destroy(RawInflateStream* self) {
    self->field_0 = kTable_RawInflateStream;
    auto* child_C = self->field_C.get();
    if (child_C) {
        letGo(child_C);
        self->field_C.address = 0;
    }
    exe::function_BCACB0(self->field_28);
    exe::free(self->field_28);
    auto* child_1C = self->field_1C.get();
    if (child_1C) {
        exe::free(*child_1C);
        exe::free(child_1C);
    }
    auto* child_20 = self->field_20.get();
    if (child_20) {
        exe::free(*child_20);
        exe::free(child_20);
    }
    self->field_0 = kTable_PhysicalStream;
    exe::RefCounted_DestroyBase(self);
}

// BBE1A0
// to polish: 4 places without a name
void Atmosphere_DestructBody(Atmosphere* self) {
    self->source0c = kTable_Atmosphere;
    auto* skyBox18 = self->skyBox18.get();
    const s32 global_CE2220 = g_CE2220;
    if (skyBox18) {
        if (call<s32>(u32(global_CE2220), 0, {advance(skyBox18, 4)}) == 0) callVirtual(skyBox18, 0);
        self->skyBox18.address = 0;
    }
    auto* child_18 = self->field_18.get();
    if (child_18) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_18, 4)}) == 0) callVirtual(child_18, 0);
        self->field_18.address = 0;
    }
    auto* child_10 = self->field_10.get();
    if (child_10) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_10, 4)}) == 0) callVirtual(child_10, 0);
        self->field_10.address = 0;
    }
    auto* child_3C = self->field_3C.get();
    if (child_3C) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_3C, 4)}) == 0) callVirtual(child_3C, 0);
        self->field_3C.address = 0;
    }
    exe::WeakOwner_Destroy(self);
}

// BC7BE0
GeneratedModel* GeneratedModel_ScalarDeletingDestructor(GeneratedModel* self, u32 arg1) {
    self->vtable = kTable_GeneratedModel;
    exe::Model_Destroy(self);
    if (arg1 & 1) exe::NativeModelPool_ReturnCanonicalSlot(self);
    return self;
}

// BD1970
Object_10* Event_Create(Event* self) {
    const s32 value = u8(addressOf(self));
    auto* allocate2 = as<Object_10>(allocate(8u));
    if (!allocate2) return nullptr;
    allocate2->field_0 = kTable_Event;
    allocate2->field_4 = call<s32>(imported(kImport_CreateEventA), 0, {0, u8(value), 0, 0});
    return allocate2;
}

// BD5CE0
StdioFileStream* StdioFileStream_Construct_BD5CE0(StdioFileStream* self, Object_12* object) {
    self->archiveTextWriter_4.address = 0;
    self->vtable = kTable_StdioFileStream;
    self->field_8 = 0;
    s32 value_4 = object->field_4;
    if (value_4 == 0) value_4 = game::exe::var::data::data_109CEE5;
    self->field_C = exe::fopen(value_4, kText_wb);
    return self;
}

// BD5D60
StdioFileStream* StdioFileStream_Construct_BD5D60(StdioFileStream* self, Object_13* object) {
    self->archiveTextWriter_4.address = 0;
    self->vtable = kTable_StdioFileStream;
    self->field_8 = 0;
    s32 value_4 = object->field_4;
    if (value_4 == 0) value_4 = game::exe::var::data::data_109CEE5;
    self->field_C = exe::fopen(value_4, kText_wb);
    self->vtable = kTable_StdioFileStream_;
    return self;
}

// BD6D50
void stdio_stream_close_block_compact(StdioFileStream* self, s32 extra) {
    g_109CEE4 = 1;
    g_109CEE0 = self->field_C;
    self->archiveTextWriter_4.address = addressOf(advance(self->archiveTextWriter_4.get(), -1));
    exe::ArchiveTextWriter_EmitIndent(self->archiveTextWriter_4);
    String string{};
    exe::NativeString_Assign(&string, s32(game::exe::var::rdata::rdata_CE4CD4));
    exe::ArchiveTextWriter_EmitString(string.length, string.characters);
    exe::ArchiveTextWriter_EmitTerminator(!self->archiveTextWriter_4, extra);
    g_109CEE0 = 0;
    g_109CEE4 = 0;
}

// BD8FF0
VFS* function_BD8FF0(VFS* self, u32 arg1) {
    self->field_0 = kTable_VFS;
    if (arg1 & 1) exe::free(self);
    return self;
}

// BD9130
Object_17* VFS_FlaggedExistsMountCallback(VFS* self, Object_17* object, s32 arg2) {
    if (object->field_C == 0) return object;
    auto* result = callVirtual<Object_17*>(object->field_8.get(), 4, {arg2});
    self->field_4 = addressOf(result);
    return result;
}

// BD91F0
void VFS_ReleaseWholeFileMemory_Provisional(s32 arg1) {
    exe::free_BF6989(arg1);
}

// ---- functions whose arguments come in registers
void enter_BD6D50(Cpu& c) { enterPrivate(c, 0, [&] { return stdio_stream_close_block_compact(incoming<StdioFileStream*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::RawInflateStream_Destroy), "auto_scene", "RawInflateStream_Destroy", GAME_MEMBER(RawInflateStream_Destroy)},
    {EXE_ROW(fn::scene::Atmosphere_DestructBody), "auto_scene", "Atmosphere_DestructBody", GAME_MEMBER(Atmosphere_DestructBody)},
    {EXE_ROW(fn::scene::GeneratedModel_ScalarDeletingDestructor), "auto_scene", "GeneratedModel_ScalarDeletingDestructor", GAME_MEMBER(GeneratedModel_ScalarDeletingDestructor)},
    {EXE_ROW(fn::other::BSP_Event_Create), "auto_scene", "Event_Create", GAME_MEMBER(Event_Create)},
    {EXE_ROW(fn::scene::StdioFileStream_Construct_BD5CE0), "auto_scene", "StdioFileStream_Construct_BD5CE0", GAME_MEMBER(StdioFileStream_Construct_BD5CE0)},
    {EXE_ROW(fn::scene::StdioFileStream_Construct_BD5D60), "auto_scene", "StdioFileStream_Construct_BD5D60", GAME_MEMBER(StdioFileStream_Construct_BD5D60)},
    {s32(game::exe::fn::files::stdio_stream_close_block_compact_00bd6d50), "auto_scene", "stdio_stream_close_block_compact", enter_BD6D50},
    {EXE_ROW(fn::scene::function_BD8FF0), "auto_scene", "function_BD8FF0", GAME_MEMBER(function_BD8FF0)},
    {EXE_ROW(fn::scene::VFS_FlaggedExistsMountCallback), "auto_scene", "VFS_FlaggedExistsMountCallback", GAME_MEMBER(VFS_FlaggedExistsMountCallback)},
    {EXE_ROW(fn::scene::VFS_ReleaseWholeFileMemory_Provisional), "auto_scene", "VFS_ReleaseWholeFileMemory_Provisional", GAME_STDCALL(VFS_ReleaseWholeFileMemory_Provisional)},
};
extern "C" const x32::Fn k3a_00BD1970 = GAME_MEMBER(Event_Create); extern "C" void k3_00BD1970(x32::Cpu& c) { k3a_00BD1970(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
