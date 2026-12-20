// xmenu504f80e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu504f80e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xmenu504f80e {
namespace {
// 504F80
void function_504F80() {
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

// 504FF0
void function_504FF0() {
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

// 505060
void function_505060() {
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

// 5050D0
void function_5050D0() {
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

// 505AA0
void function_505AA0(TacticalLibraryEntry* tacticalLibraryEntry, TacticalLibraryEntry* tacticalLibraryEntry2) {
    for (; tacticalLibraryEntry != tacticalLibraryEntry2; tacticalLibraryEntry += 27) {
        exe::TacticalLibraryEntry_Destruct(tacticalLibraryEntry);
    }
}

// 505DE0
Object_5* function_505DE0(Object_4* self, Object_5* object, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    checked::checkIteratorOwner(arg2, arg4);
    if (arg3 != arg5) {
        auto* n6C = exe::TMPL_Copy_N6C(arg5, self->tacticalLibraryEntry_8, arg3);
        auto* tacticalLibraryEntry_8 = self->tacticalLibraryEntry_8.get();
        for (auto* tacticalLibraryEntry = n6C; tacticalLibraryEntry != tacticalLibraryEntry_8; tacticalLibraryEntry += 27) {
            exe::TacticalLibraryEntry_Destruct(tacticalLibraryEntry);
        }
        self->tacticalLibraryEntry_8.address = addressOf(n6C);
    }
    object->field_0 = arg2;
    object->field_4 = arg3;
    return object;
}

// 505E60
void function_505E60(Object_6* self) {
    auto* tacticalLibraryEntry_4 = self->tacticalLibraryEntry_4.get();
    if (tacticalLibraryEntry_4) {
        auto* tacticalLibraryEntry_8 = self->tacticalLibraryEntry_8.get();
        for (; tacticalLibraryEntry_4 != tacticalLibraryEntry_8; tacticalLibraryEntry_4 += 27) {
            exe::TacticalLibraryEntry_Destruct(tacticalLibraryEntry_4);
        }
        exe::free(self->tacticalLibraryEntry_4);
    }
    self->tacticalLibraryEntry_4.address = 0;
    self->tacticalLibraryEntry_8.address = 0;
    self->field_C = 0;
}

// 505EB0
s32 function_505EB0(u32 value, s32 arg1, s32 arg2, s32 arg3) {
    exe::function_505220(arg1, arg2, arg3, value, arg3, value & 0xFFFFFF00u);
    return arg2 * 108 + arg1;
}

// 505F10
Object_7* TMPL_Rec2C_CopyConstruct(Object_7* self, Object_9* object) {
    self->field_0 = object->field_0;
    self->field_4 = object->field_4;
    self->field_8 = object->field_8;
    self->field_C = object->field_C;
    auto* string = &self->field_10;
    auto* string2 = &object->field_10;
    self->field_D = object->field_D;
    string->length = 0;
    string->characters.address = 0;
    string->assign(*string2);
    exe::STL_CheckedDwordVector_CopyConstruct(&self->field_18, &object->field_18);
    self->field_28 = object->field_28;
    return self;
}

// 506140
Object_10* TMPL_Rec2C_Assign(Object_10* self, Object_11* object) {
    self->field_0 = object->field_0;
    self->field_4 = object->field_4;
    self->field_8 = object->field_8;
    self->field_C = object->field_C;
    auto* string = &object->field_10;
    auto* string2 = &self->field_10;
    self->field_D = object->field_D;
    string2->assign(*string);
    exe::function_4F60E0(&self->field_18, &object->field_18);
    self->field_28 = object->field_28;
    return self;
}

// 506270
AwardRecord* AwardRecord_Construct(AwardRecord* self) {
    self->text00 = 0;
    self->field_4 = 0;
    self->field_C = 0;
    self->field_10 = 0;
    self->field_14 = 0;
    self->field_18 = 0;
    self->field_1C = 0;
    self->field_20 = 0;
    exe::AwardRecord_ConstructList(advance(self, 40));
    self->field_48 = 0;
    self->field_4C = 0;
    self->field_50 = 0;
    return self;
}

// 506550
// to be polished: plain form, because: plain form asked for
void enter_506550(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    word4 = esi;
    esi = ecx;
    eax = memory<u32>(esi + 0x448);
    { const u32 result = u32(eax); zero = result == 0; }
    word8 = edi;
    edi = memory<u32>(esi + 0x434);
    if (zero) goto at506581;
    ecx = memory<u32>(esi + 0x44C);
    ecx -= eax;
    eax = 0x4BDA12F7u;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 5);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    if (edi < eax) goto at506586;
at506581:
    enter(c, entry - 8, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_TacticalLibraryScreen_ShowCurrentEntryDetail + 0x36);  // LIBCRT_unmatched_00bf6713
at506586:
    eax = memory<u32>(esi + 0x448);
    edi = edi * 0x6Cu;
    ecx = memory<u32>(edi + eax + 0x48);
    memory<u32>(esi + 0x4B0) = ecx;
    ecx = memory<u32>(esi + 0xB8);
    enter(c, entry - 8, game::exe::fn::other::fn_A9CA00, game::exe::fn::other::BSP_TacticalLibraryScreen_ShowCurrentEntryDetail + 0x54);
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x28);
    enter(c, entry - 8, eax, game::exe::fn::other::BSP_TacticalLibraryScreen_ShowCurrentEntryDetail + 0x5D);
    eax = memory<u32>(eax + 4);
    if (eax != 0) goto at5065B9;
    eax = game::exe::var::data::emptyText;
at5065B9:
    wordC = eax;
    enter(c, entry - 0xC, game::exe::fn::other::fn_BF8417, game::exe::fn::other::BSP_TacticalLibraryScreen_ShowCurrentEntryDetail + 0x6F);
    edi = eax;
    eax = memory<u32>(esi + 0x460);
    if (eax == 0) goto at5065EB;
    ecx = memory<u32>(esi + 0x464);
    ecx -= eax;
    eax = 0x2E8BA2E9u;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 3);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    if (edi < eax) goto at5065F0;
at5065EB:
    enter(c, entry - 8, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_TacticalLibraryScreen_ShowCurrentEntryDetail + 0xA0);  // LIBCRT_unmatched_00bf6713
at5065F0:
    eax = memory<u32>(esi + 0x4B0);
    edi = edi * 0x2Cu;
    { const u32 left = eax, right = memory<u32>(esi + 0x134), result = u32(left - right); zero = result == 0; }
    ecx = memory<u32>(esi + 0x460);
    edi = memory<u32>(edi + ecx);
    if (zero) goto at50665C;
    wordC = eax;
    ecx = esi;
    enter(c, entry - 0xC, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshUnlockRows, game::exe::fn::other::BSP_TacticalLibraryScreen_ShowCurrentEntryDetail + 0xC2);  // TacticalLibraryScreen_RefreshUnlockRows
    edx = memory<u32>(esi + 0x4B0);
    memory<u32>(esi + 0x134) = edx;
    enter(c, entry - 8, game::exe::fn::mission::unitClasses, game::exe::fn::other::BSP_TacticalLibraryScreen_ShowCurrentEntryDetail + 0xD3);  // VehicleClassRegistry_GetSingleton
    ecx = 0;
    eax += 0x2010u;
    ebx = ebx;
at506630:
    memory<u32>(eax - 0x2000) = ecx;
    memory<u32>(eax) = ecx;
    ecx += 1;
    eax += 4;
    if (ecx < 0x800u) goto at506630;
    enter(c, entry - 8, game::exe::fn::mission::unitClasses, game::exe::fn::other::BSP_TacticalLibraryScreen_ShowCurrentEntryDetail + 0xFB);  // VehicleClassRegistry_GetSingleton
    esi = memory<u32>(esi + 0x4B0);
    memory<u32>(eax + edi * 4 + 0x10) = esi;
    memory<u32>(eax + esi * 4 + 0x2010) = edi;
at50665C:
    edi = word8;
    esi = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::fn_504F80), "auto_menu", "function_504F80", GAME_STDCALL(function_504F80)},
    {EXE_ROW(fn::menu::fn_504FF0), "auto_menu", "function_504FF0", GAME_STDCALL(function_504FF0)},
    {EXE_ROW(fn::menu::function_505060), "auto_menu", "function_505060", GAME_STDCALL(function_505060)},
    {EXE_ROW(fn::menu::function_5050D0), "auto_menu", "function_5050D0", GAME_STDCALL(function_5050D0)},
    {EXE_ROW(fn::menu::fn_505AA0), "auto_menu", "function_505AA0", GAME_STDCALL(function_505AA0)},
    {EXE_ROW(fn::menu::fn_505DE0), "auto_menu", "function_505DE0", GAME_MEMBER(function_505DE0)},
    {EXE_ROW(fn::menu::function_505E60), "auto_menu", "function_505E60", GAME_MEMBER(function_505E60)},
    {EXE_ROW(fn::menu::fn_505EB0), "auto_menu", "function_505EB0", GAME_MEMBER(function_505EB0)},
    {EXE_ROW(fn::other::TMPL_Rec2C_CopyConstruct_00505f10), "auto_menu", "TMPL_Rec2C_CopyConstruct", GAME_MEMBER(TMPL_Rec2C_CopyConstruct)},
    {EXE_ROW(fn::other::TMPL_Rec2C_Assign_00506140), "auto_menu", "TMPL_Rec2C_Assign", GAME_MEMBER(TMPL_Rec2C_Assign)},
    {EXE_ROW(fn::other::BSP_AwardRecord_Construct), "auto_menu", "AwardRecord_Construct", GAME_MEMBER(AwardRecord_Construct)},
    {s32(game::exe::fn::other::BSP_TacticalLibraryScreen_ShowCurrentEntryDetail), "auto_menu", "TacticalLibraryScreen_ShowCurrentEntryDetail", enter_506550},
};
extern "C" const x32::Fn k3a_00504F80 = GAME_STDCALL(function_504F80); extern "C" void k3_00504F80(x32::Cpu& c) { k3a_00504F80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00504FF0 = GAME_STDCALL(function_504FF0); extern "C" void k3_00504FF0(x32::Cpu& c) { k3a_00504FF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00505AA0 = GAME_STDCALL(function_505AA0); extern "C" void k3_00505AA0(x32::Cpu& c) { k3a_00505AA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00505DE0 = GAME_MEMBER(function_505DE0); extern "C" void k3_00505DE0(x32::Cpu& c) { k3a_00505DE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00505EB0 = GAME_MEMBER(function_505EB0); extern "C" void k3_00505EB0(x32::Cpu& c) { k3a_00505EB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00505F10 = GAME_MEMBER(TMPL_Rec2C_CopyConstruct); extern "C" void k3_00505F10(x32::Cpu& c) { k3a_00505F10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00506140 = GAME_MEMBER(TMPL_Rec2C_Assign); extern "C" void k3_00506140(x32::Cpu& c) { k3a_00506140(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00506270 = GAME_MEMBER(AwardRecord_Construct); extern "C" void k3_00506270(x32::Cpu& c) { k3a_00506270(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00506550 = &::game::xmenu504f80e::enter_506550; extern "C" void k3_00506550(x32::Cpu& c) { k3a_00506550(c); }   // K3 direct target (batch 6: adapter of this module)
