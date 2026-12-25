// xscene418140e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/ai/ranges.h"
#include "own/auto/checked_iterators.h"
#include "xscene418140e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

extern "C" void x64_forget_large_bodies(unsigned grid);
namespace game::xscene418140e {
namespace {
// 418140
s32 function_418140(Object_1* self, s32 arg1) {
    ::game::checked::checkIndex<4>(self, arg1);
    return s32(u32(self->field_4) + u32(arg1) * 4);
}

// 41F870
void function_41F870() {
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

// 41FD60
void function_41FD60() {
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

// 4200D0
void function_4200D0() {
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

// 423960
void TerrainGridLayer_SetDimension(TerrainGridLayer* self, s32 arg1) {
    self->halfExtent = game::ai::ranges::halfMapMetres;
    self->dimension = arg1;
    self->fileScalar = 2.0f;
    auto* object = &self->grid;
    self->cellSize = game::ai::ranges::mapMetres / float(arg1);
    exe::STL_ByteVector_ResizeFill(object, arg1 * arg1, 0);
    const s32 value_8 = object->field_8;
    ::game::checked::checkIteratorRange(object->field_4, value_8);
    const s32 value_4 = object->field_4;
    ::game::checked::checkIteratorRange(value_4, object->field_8);
    if (value_4 != value_8) std::memset(pointer<void>(value_4), 0, u32(value_8 - value_4));
}

// 4239E0
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list); moved to tools/_retired/laneF_gen
void enter_4239E0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    const Fpu fpu{c};
    bool zero = false;
    push(c, 0xFFFFFFFFu);
    push(c, game::exe::fn::eh::BSP_TerrainGridLayer_Deserialize);
    eax = memory<u32>(x32::g_fs);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    esp -= 8;
    push(c, ebx);
    push(c, esi);
    push(c, edi);
    edi = memory<u32>(esp + 0x24);
    esi = ecx;
    ecx = memory<u32>(edi);
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x60);
    push(c, 0);
    edx = esp + 0x10;
    push(c, edx);
    enter(c, esp, eax, game::exe::fn::ocean::BSP_TerrainGridLayer_Deserialize + 0x31);
    ecx = memory<u32>(edi);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x44);
    push(c, 0);
    memory<u32>(esp + 0x20) = 0;
    enter(c, esp, eax, game::exe::fn::ocean::BSP_TerrainGridLayer_Deserialize + 0x44);
    memory<float>(esi + 4) = float(fpu.pop());
    ecx = memory<u32>(edi);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x38);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::ocean::BSP_TerrainGridLayer_Deserialize + 0x52);
    memory<u32>(esi + 8) = eax;
    ecx = memory<u32>(edi);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x44);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::ocean::BSP_TerrainGridLayer_Deserialize + 0x60);
    memory<float>(esi + 0xC) = float(fpu.pop());
    ecx = memory<u32>(edi);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x44);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::ocean::BSP_TerrainGridLayer_Deserialize + 0x6E);
    memory<float>(esi + 0x10) = float(fpu.pop());
    ecx = memory<u32>(edi);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x44);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::ocean::BSP_TerrainGridLayer_Deserialize + 0x7C);
    memory<float>(esi + 0x14) = float(fpu.pop());
    eax = memory<u32>(esi + 8);
    eax *= eax;
    push(c, 0);
    ebx = esi + 0x18;
    push(c, eax);
    ecx = ebx;
    enter(c, esp, game::exe::fn::other::STL_ByteVector_ResizeFill_004219A0, game::exe::fn::ocean::BSP_TerrainGridLayer_Deserialize + 0x92);  // STL_ByteVector_ResizeFill_004219A0
    eax = memory<u32>(ebx + 4);
    { const u32 result = u32(eax); zero = result == 0; }
    edi = memory<u32>(edi);
    if (zero) goto at423A82;
    ecx = memory<u32>(ebx + 8);
    ecx -= eax;
    if (ecx != 0) goto at423A87;
at423A82:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::ocean::BSP_TerrainGridLayer_Deserialize + 0xA7);  // LIBCRT_unmatched_00bf6713
at423A87:
    esi = memory<u32>(esi + 8);
    ecx = memory<u32>(ebx + 4);
    edx = memory<u32>(edi);
    edx = memory<u32>(edx + 0x24);
    eax = esi;
    eax *= esi;
    push(c, 0);
    push(c, eax);
    push(c, ecx);
    ecx = edi;
    enter(c, esp, edx, game::exe::fn::ocean::BSP_TerrainGridLayer_Deserialize + 0xBF);
    eax = memory<u32>(esp + 0x10);
    { const u32 result = u32(eax); zero = result == 0; }
    edi = pop(c);
    esi = pop(c);
    memory<u32>(esp + 0x14) = 0xFFFFFFFFu;
    ebx = pop(c);
    if (zero) goto at423AC8;
    ecx = memory<u32>(esp);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ocean::BSP_TerrainGridLayer_Deserialize + 0xE1);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ocean::BSP_TerrainGridLayer_Deserialize + 0xE8);  // SizedStoragePool_ReturnBlock
at423AC8:
    ecx = memory<u32>(esp + 8);
    memory<u32>(x32::g_fs) = ecx;
    esp += 0x14u;
    c.esp = esp + 8; return;
}

// 424680
TerrainGridLayer* TerrainGridLayer_Construct(TerrainGridLayer* self, float angle) {
    self->vtable = kTable_TerrainGridLayer;
    self->grid.field_4 = 0;
    self->grid.field_8 = 0;
    self->gridEnd = 0;
    exe::TerrainGridLayer_SetDimension(self, game::ai::ranges::emptyLayerSide);
    self->slopeLimit = exe::Math_TangentX87Float(angle);
    return self;
}

// 425560
void AutoTest_SelectMpakClasses(AutoTest* self) {
    self->field_8 = 1;
    self->field_C = 200;
}

// 425570
void AutoTest_SelectMpakScenes(AutoTest* self) {
    self->field_8 = 2;
    self->field_18 = 0;
    self->field_1C = 0;
    self->field_28 = 0;
    self->field_14 = 0;
    self->field_16 = 0;
    if (g_E17659 != 0) self->field_24 = 1;
}

// 426E60
void AutoLog_Group(s32 extra, s32 arg1) {
    struct { StringBuilder part; u8 rest[20]; } stringBuilder_{};
    StringBuilder& stringBuilder = stringBuilder_.part;
    exe::StringBuilder_AppendHeader(exe::StringBuilder_AppendCString(exe::StringBuilder_Construct(&stringBuilder), extra, kText_GROUP), arg1);
    exe::StringBuilder_Destroy(&stringBuilder);
}

// 42B8F0
s32 ClassId00_IsKindOf(Entity* self, s32 arg1) {
    if (arg1 != 0 && arg1 != self->scriptKind) return 0;
    return 1;
}

// 42D450
SpatialIndex* SpatialIndex_Construct(SpatialIndex* self) {
    self->vtable = kTable_SpatialIndex;
    self->field_4 = 0;
    std::memset(&self->cellHead, 0, 90000u);
    self->looseCount = 0;
    self->rootListHead = 0;
    x64_forget_large_bodies(addressOf(self));                               // xscene98a500e_01.cpp: those behind the 30 places
    return self;
}

// ---- functions whose arguments come in registers
void enter_426E60(Cpu& c) { enterPrivate(c, 1, [&] { return AutoLog_Group(incoming<s32>(c.ebx), incomingArgument<s32>(c, 0)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::fn_418140), "auto_scene", "function_418140", GAME_MEMBER(function_418140)},
    {EXE_ROW(fn::scene::fn_41F870), "auto_scene", "function_41F870", GAME_STDCALL(function_41F870)},
    {EXE_ROW(fn::scene::fn_41FD60), "auto_scene", "function_41FD60", GAME_STDCALL(function_41FD60)},
    {EXE_ROW(fn::scene::fn_4200D0), "auto_scene", "function_4200D0", GAME_STDCALL(function_4200D0)},
    {EXE_ROW(fn::ocean::BSP_TerrainGridLayer_SetDimension), "auto_scene", "TerrainGridLayer_SetDimension", GAME_MEMBER(TerrainGridLayer_SetDimension)},
    {EXE_ROW(fn::ocean::BSP_TerrainGridLayer_Deserialize), "auto_scene", "TerrainGridLayer_Deserialize", enter_4239E0},
    {EXE_ROW(fn::ocean::BSP_TerrainGridLayer_Construct), "auto_scene", "TerrainGridLayer_Construct", GAME_MEMBER(TerrainGridLayer_Construct)},
    {EXE_ROW(fn::files::BSP_AutoTest_SelectMpakClasses), "auto_scene", "AutoTest_SelectMpakClasses", GAME_MEMBER(AutoTest_SelectMpakClasses)},
    {EXE_ROW(fn::files::BSP_AutoTest_SelectMpakScenes), "auto_scene", "AutoTest_SelectMpakScenes", GAME_MEMBER(AutoTest_SelectMpakScenes)},
    {s32(game::exe::fn::other::BSP_AutoLog_Group), "auto_scene", "AutoLog_Group", enter_426E60},
    {EXE_ROW(fn::scene::ClassId00_IsKindOf), "auto_scene", "ClassId00_IsKindOf", GAME_MEMBER(ClassId00_IsKindOf)},
    {EXE_ROW(fn::other::BSP_SpatialIndex_Construct), "auto_scene", "SpatialIndex_Construct", GAME_MEMBER(SpatialIndex_Construct)},
};
extern "C" const x32::Fn k3a_00418140 = GAME_MEMBER(function_418140); extern "C" void k3_00418140(x32::Cpu& c) { k3a_00418140(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0041F870 = GAME_STDCALL(function_41F870); extern "C" void k3_0041F870(x32::Cpu& c) { k3a_0041F870(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0041FD60 = GAME_STDCALL(function_41FD60); extern "C" void k3_0041FD60(x32::Cpu& c) { k3a_0041FD60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004200D0 = GAME_STDCALL(function_4200D0); extern "C" void k3_004200D0(x32::Cpu& c) { k3a_004200D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00423960 = GAME_MEMBER(TerrainGridLayer_SetDimension); extern "C" void k3_00423960(x32::Cpu& c) { k3a_00423960(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004239E0 = enter_4239E0; extern "C" void k3_004239E0(x32::Cpu& c) { k3a_004239E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00424680 = GAME_MEMBER(TerrainGridLayer_Construct); extern "C" void k3_00424680(x32::Cpu& c) { k3a_00424680(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0042D450 = GAME_MEMBER(SpatialIndex_Construct); extern "C" void k3_0042D450(x32::Cpu& c) { k3a_0042D450(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00425560 = GAME_MEMBER(AutoTest_SelectMpakClasses); extern "C" void k3_00425560(x32::Cpu& c) { k3a_00425560(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00425570 = GAME_MEMBER(AutoTest_SelectMpakScenes); extern "C" void k3_00425570(x32::Cpu& c) { k3a_00425570(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00426E60 = &::game::xscene418140e::enter_426E60; extern "C" void k3_00426E60(x32::Cpu& c) { k3a_00426E60(c); }   // K3 direct target (batch 6: adapter of this module)
