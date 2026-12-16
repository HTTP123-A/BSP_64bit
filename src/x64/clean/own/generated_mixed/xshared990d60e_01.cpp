// xshared990d60e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared990d60e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xshared990d60e {
namespace {
// 990D60
// to be polished: plain form, because: plain form asked for
void enter_990D60(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    eax = part<u8>(arg1, 0);
    ecx += 8;
    word4 = ecx;
    word8 = eax;
    enter(c, entry - 8, game::exe::fn::other::fn_BF576A, game::exe::fn::other::std_ctype_char_do_tolower_00990d60 + 0xF);
    c.esp = entry + 8; return;
}

// 991730
s32 StdCodecvt_DoOutNoConv(u32, s32 arg2, u32, s32* to, s32 arg5, u32, s32* to2) {
    *to = arg2;
    *to2 = arg5;
    return 3;
}

// 991770
s32 StdCodecvt_DoUnshiftNoConv(u32, s32 arg2, u32, s32* to) {
    *to = arg2;
    return 3;
}

// 991790
u32 StdCodecvt_DoLength(u32, s32 arg2, s32 arg3, u32 arg4) {
    const u32 value = arg3 - arg2;
    if (arg4 >= value) return value;
    return arg4;
}

// 991840
Object_2* function_991840(Vtable_D1D50C* self, u32 arg1) {
    auto* object = as<Object_2>(advance(self, -88));
    auto* vtable_D1D20C = &object->field_58;
    exe::std_basic_ifstream_dtor(vtable_D1D20C);
    vtable_D1D20C->field_0 = kTable_SystemOptions;
    exe::function_BF5EC3(vtable_D1D20C);
    if (arg1 & 1) exe::free(object);
    return object;
}

// 992330
void StdBasicFilebuf_Imbue(StdBasicStreambuf* self, s32 arg1) {
    auto* facet = exe::std_use_facet(arg1);
    if (callVirtual<bool>(facet, 1)) {
        self->field_3C.address = 0;
        return;
    }
    self->field_3C.address = addressOf(facet);
    exe::function_98E250(self);
}

// 994DC0
ContentPackageArray* ContentPackageArray_Assign(ContentPackageArray* self, Object_7* object) {
    exe::ContentPackageArray_Resize(self, 0);
    exe::ContentPackageArray_Reserve(self, object->field_4);
    const s32 value = 0;
    for (s32 i = 0; i < object->field_4; ++i) exe::ContentPackageArray_PushBack(self, object->field_0 + i * 24);
    return self;
}

// 994E10
void ContentPackageList_Destruct(ContentPackageList* self) {
    self->vtable00 = kTable_ContentPackageList;
    auto* contentPackageArray = &self->field_10;
    exe::ContentPackageArray_Resize(contentPackageArray, 0);
    exe::free_BF6989(contentPackageArray->data);
    auto* contentPackageArray2 = &self->field_4;
    exe::ContentPackageArray_Resize(contentPackageArray2, 0);
    exe::free_BF6989(contentPackageArray2->data);
    exe::DownloadManagerBase_Destruct(self);
}

// 9967C0
BotConditionTurnTo* function_9967C0(BotConditionTurnTo* self, u32 arg1) {
    exe::TargetObserver_Destruct(&self->field_4);
    self->field_0 = kTable_BotCondition;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 9AF970
void Vt00D1FDB8_Destruct(Vt00D1FDB8* self) {
    self->field_0 = kTable_BotApproachLand;
}

// 9B33C0
s32 LAND_GetTypeName() {
    return kText_LAND;
}

// 9B33E0
s32 Static00E08FA0_Get() {
    return s32(game::exe::var::ship::moveCommand);
}

x32::Rep rows[] = {
    {s32(game::exe::fn::other::std_ctype_char_do_tolower_00990d60), "auto_mixed", "std_ctype_char_do_tolower", enter_990D60},
    {EXE_ROW(fn::mixed::StdCodecvt_DoOutNoConv), "auto_mixed", "StdCodecvt_DoOutNoConv", GAME_STDCALL(StdCodecvt_DoOutNoConv)},
    {EXE_ROW(fn::mixed::StdCodecvt_DoUnshiftNoConv), "auto_mixed", "StdCodecvt_DoUnshiftNoConv", GAME_STDCALL(StdCodecvt_DoUnshiftNoConv)},
    {EXE_ROW(fn::mixed::StdCodecvt_DoLength), "auto_mixed", "StdCodecvt_DoLength", GAME_STDCALL(StdCodecvt_DoLength)},
    {EXE_ROW(fn::mixed::function_991840), "auto_mixed", "function_991840", GAME_MEMBER(function_991840)},
    {EXE_ROW(fn::mixed::StdBasicFilebuf_Imbue), "auto_mixed", "StdBasicFilebuf_Imbue", GAME_MEMBER(StdBasicFilebuf_Imbue)},
    {EXE_ROW(fn::other::BSP_ContentPackageArray_Assign), "auto_mixed", "ContentPackageArray_Assign", GAME_MEMBER(ContentPackageArray_Assign)},
    {EXE_ROW(fn::other::BSP_ContentPackageList_Destruct), "auto_mixed", "ContentPackageList_Destruct", GAME_MEMBER(ContentPackageList_Destruct)},
    {EXE_ROW(fn::mixed::function_9967C0), "auto_mixed", "function_9967C0", GAME_MEMBER(function_9967C0)},
    {EXE_ROW(fn::mixed::Vt00D1FDB8_Destruct), "auto_mixed", "Vt00D1FDB8_Destruct", GAME_MEMBER(Vt00D1FDB8_Destruct)},
    {EXE_ROW(fn::mixed::LAND_GetTypeName), "auto_mixed", "LAND_GetTypeName", GAME_STDCALL(LAND_GetTypeName)},
    {EXE_ROW(fn::mixed::Static00E08FA0_Get), "auto_mixed", "Static00E08FA0_Get", GAME_STDCALL(Static00E08FA0_Get)},
};
extern "C" const x32::Fn k3a_00994DC0 = GAME_MEMBER(ContentPackageArray_Assign); extern "C" void k3_00994DC0(x32::Cpu& c) { k3a_00994DC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00994E10 = GAME_MEMBER(ContentPackageList_Destruct); extern "C" void k3_00994E10(x32::Cpu& c) { k3a_00994E10(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
