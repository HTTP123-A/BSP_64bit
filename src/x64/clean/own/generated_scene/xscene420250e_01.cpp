// xscene420250e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscene420250e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene420250e {
namespace {
// 420250
void function_420250() {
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

// 4202C0
void function_4202C0() {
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

// 420330
void function_420330() {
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

// BF4F50
s32 PhysicalStream_Write(PhysicalStream* self, s32 arg1, s32 arg2, s32* to) {
    Object_2& local = argumentObject<Object_2>(2);
    call(imported(kImport_WriteFile), 0, {self->physical, arg1, local.field_0, &local, 0});
    const s32 value_0 = local.field_0;
    const u32 adoptedSubstreams = self->adoptedSubstreams;
    const u32 value = s32(adoptedSubstreams) + value_0;
    self->adoptedSubstreams = value;
    auto* child_4 = local.field_4.get();
    self->actualFileTypeIds0109db58 = self->actualFileTypeIds0109db58 + (value < adoptedSubstreams);
    if (child_4) *child_4 = value_0;
    return value_0;
}

// BF4F90
u64 PhysicalStream_GetSize(PhysicalStream* self) {
    return self->field_18;
}

// BF5020
bool PhysicalStream_IsValid(PhysicalStream* self) {
    return self->physical != -1;
}

// BF50D0
PhysicalStream* PhysicalStream_Construct(PhysicalStream* self) {
    self->vtable = kTable_LogicalTextureBase;
    self->references = 1;
    self->vtable = kTable_PhysicalStream;
    self->physical = -1;
    self->adoptedSubstreams = 0u;
    self->actualFileTypeIds0109db58 = 0;
    part<s32>(self->field_18, 0) = 0;
    part<s32>(self->field_18, 4) = 0;
    return self;
}

// BF5590
void PhysicalStream_OpenThunk(PhysicalStream* self, s32 arg1, s32 arg2) {
    exe::PhysicalStream_Open(self, arg1, arg2);
}

// C37F60
void function_C37F60(Object_3* self, Vec3* to, Vec3* to2) {
    auto* child_4 = self->field_4.get();
    auto* p = as<Vec3>(&child_4->field_38);
    p->x = child_4->field_38 + to->x;
    p->y += to->y;
    p->z += to->z;
    auto* p2 = &self->field_4->field_44;
    const float z = to->z;
    const float x = to2->y - self->field_30;
    const float y = to->y;
    const float x2 = to2->z - self->field_34;
    const float x3 = to->x;
    const float x4 = to2->x - self->field_2C;
    p2->x = p2->x + z * x - y * x2;
    p2->y = p2->y + x2 * x3 - z * x4;
    p2->z = p2->z + x4 * y - x3 * x;
    self->field_50 &= 0xFFFFFFEDu;
}

// CD39A0
s32 EntityRegistry_InitializePendingInitOwner() {
    g_F899D0 = exe::STL_list_BuySentinelNode();
    g_F899D4 = 0;
    return exe::function_BF6FF5(kFunction_EntityRegistry_DestroyPendingInitOwner);
}

// CD3A70
s32 EntityRegistry_InitializeIdPair() {
    exe::EntityIdTable_Construct(game::exe::var::mission::entityIds, 0, 4096);
    exe::EntityIdTable_Construct(game::exe::var::mission::otherEntityIds, 4096, 4096);
    return exe::function_BF6FF5(kFunction_EntityRegistry_DestroyIdPair);
}

// CE0C50
s32 Static_DestroyHardwareLayoutTree() {
    auto* global_108D534 = g_108D534.get();
    u32 local[2]{};
    exe::HardwareLayoutTree_EraseRange(game::exe::var::render::vertexLayouts, local, game::exe::var::render::vertexLayouts, *global_108D534, game::exe::var::render::vertexLayouts, global_108D534);
    exe::free(g_108D534);
    g_108D534.address = 0;
    g_108D538 = 0;
    return 0;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::fn_420250), "auto_scene", "function_420250", GAME_STDCALL(function_420250)},
    {EXE_ROW(fn::scene::function_4202C0), "auto_scene", "function_4202C0", GAME_STDCALL(function_4202C0)},
    {EXE_ROW(fn::script::fn_420330), "auto_scene", "function_420330", GAME_STDCALL(function_420330)},
    {EXE_ROW(fn::scene::PhysicalStream_Write), "auto_scene", "PhysicalStream_Write", GAME_MEMBER(PhysicalStream_Write)},
    {EXE_ROW(fn::scene::PhysicalStream_GetSize), "auto_scene", "PhysicalStream_GetSize", GAME_MEMBER(PhysicalStream_GetSize)},
    {EXE_ROW(fn::scene::PhysicalStream_IsValid), "auto_scene", "PhysicalStream_IsValid", GAME_MEMBER(PhysicalStream_IsValid)},
    {EXE_ROW(fn::scene::PhysicalStream_Construct), "auto_scene", "PhysicalStream_Construct", GAME_MEMBER(PhysicalStream_Construct)},
    {EXE_ROW(fn::scene::PhysicalStream_OpenThunk), "auto_scene", "PhysicalStream_OpenThunk", GAME_MEMBER(PhysicalStream_OpenThunk)},
    {EXE_ROW(fn::scene::function_C37F60), "auto_scene", "function_C37F60", GAME_MEMBER(function_C37F60)},
    {EXE_ROW(fn::scene::EntityRegistry_InitializePendingInitOwner), "auto_scene", "EntityRegistry_InitializePendingInitOwner", GAME_STDCALL(EntityRegistry_InitializePendingInitOwner)},
    {EXE_ROW(fn::scene::EntityRegistry_InitializeIdPair), "auto_scene", "EntityRegistry_InitializeIdPair", GAME_STDCALL(EntityRegistry_InitializeIdPair)},
    {EXE_ROW(fn::other::BSP_Static_DestroyHardwareLayoutTree), "auto_scene", "Static_DestroyHardwareLayoutTree", GAME_STDCALL(Static_DestroyHardwareLayoutTree)},
};
extern "C" const x32::Fn k3a_00420250 = GAME_STDCALL(function_420250); extern "C" void k3_00420250(x32::Cpu& c) { k3a_00420250(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00420330 = GAME_STDCALL(function_420330); extern "C" void k3_00420330(x32::Cpu& c) { k3a_00420330(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
