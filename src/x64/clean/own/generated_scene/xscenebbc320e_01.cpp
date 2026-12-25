// xscenebbc320e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscenebbc320e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscenebbc320e {
namespace {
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

// ---- functions whose arguments come in registers
void enter_BD6D50(Cpu& c) { enterPrivate(c, 0, [&] { return stdio_stream_close_block_compact(incoming<StdioFileStream*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::Atmosphere_DestructBody), "auto_scene", "Atmosphere_DestructBody", GAME_MEMBER(Atmosphere_DestructBody)},
    {EXE_ROW(fn::scene::GeneratedModel_ScalarDeletingDestructor), "auto_scene", "GeneratedModel_ScalarDeletingDestructor", GAME_MEMBER(GeneratedModel_ScalarDeletingDestructor)},
    {EXE_ROW(fn::other::BSP_Event_Create), "auto_scene", "Event_Create", GAME_MEMBER(Event_Create)},
    {s32(game::exe::fn::files::stdio_stream_close_block_compact_00bd6d50), "auto_scene", "stdio_stream_close_block_compact", enter_BD6D50},
    {EXE_ROW(fn::scene::function_BD8FF0), "auto_scene", "function_BD8FF0", GAME_MEMBER(function_BD8FF0)},
};
extern "C" const x32::Fn k3a_00BD1970 = GAME_MEMBER(Event_Create); extern "C" void k3_00BD1970(x32::Cpu& c) { k3a_00BD1970(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
