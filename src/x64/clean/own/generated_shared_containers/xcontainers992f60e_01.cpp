// xcontainers992f60e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xcontainers992f60e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xlayout992f60e {
namespace {
// 992F60
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list); moved to tools/_retired/laneF_gen
void enter_992F60(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    word4 = ebx;
    word8 = ebp;
    wordC = esi;
    esi = arg1;
    eax = memory<u32>(esi);
    ebx = ecx;
    word10 = edi;
    memory<u32>(ebx) = eax;
    ecx = memory<u32>(esi + 4);
    edi = esi + 8;
    ebp = ebx + 8;
    { const u32 left = ebp, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(ebx + 4) = ecx;
    if (zero) goto at992FA3;
    edx = memory<u32>(edi);
    word14 = 1;
    word18 = edx;
    ecx = ebp;
    enter(c, entry - 0x18, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::network::BSP_XLiveStatRecord_Assign + 0x2A);  // NativeString_Resize
    if (memory<u32>(edi) == 0) goto at992FA3;
    eax = memory<u32>(ebp);
    ecx = memory<u32>(edi + 4);
    edx = memory<u32>(ebp + 4);
    word14 = eax;
    word18 = ecx;
    word1C = edx;
    enter(c, entry - 0x1C, game::exe::fn::other::memcpy, game::exe::fn::network::BSP_XLiveStatRecord_Assign + 0x40);  // _memcpy
at992FA3:
    eax = memory<u32>(esi + 0x10);
    memory<u32>(ebx + 0x10) = eax;
    esi += 0x18u;
    edi = ebx + 0x18;
    ecx = 0xEu;
    for (; ecx; --ecx) { memory<u32>(edi) = memory<u32>(esi); edi += 4; esi += 4; }
    edi = word10;
    esi = wordC;
    ebp = word8;
    eax = ebx;
    ebx = word4;
    c.esp = entry + 8; return;
}

// 992FC0
// to polish: 8 places without a name
void StatRecordRange_Copy(Object_4* object, Object_4* object2, Object_5* object3) {
    if (object != object2) {
        auto* string = as<String>(advance(object3, 8));
        auto* string2 = as<String>(advance(object, 8));
        for (;;) {
            part<s32>(object3->items_0, 0) = object->field_0;
            part<s32>(object3->items_0, 4) = object->field_4;
            string->assign(*string2);
            object3 = advance(object3, 80);
            at<s32>(string, 8) = at<s32>(string2, 8);
            object = advance(object, 80);
            auto* string3 = advance(string, 80);
            auto* string4 = advance(string2, 80);
            std::memcpy(advance(string, 16), advance(string2, 16), 56u);
            if (object == object2) break;
            string = string3;
            string2 = string4;
        }
    }
}

// 9930A0
// to polish: 7 places without a name
void StatRecordRange_CopyBackward(Object_6* object, Object_6* object2, Object_7* object3) {
    if (object != object2) {
        auto* string = as<String>(advance(object3, 8));
        auto* string2 = as<String>(advance(object2, 8));
        for (;;) {
            auto* object4 = advance(object2, -80);
            object3 += -10;
            string2 += -10;
            string += -10;
            object3->field_0 = at<s32>(object2, -80);
            object3->field_4 = object4->field_4;
            string->assign(*string2);
            at<s32>(string, 8) = at<s32>(string2, 8);
            std::memcpy(advance(string, 16), advance(string2, 16), 56u);
            if (object4 == object) break;
            object2 = object4;
        }
    }
}

// 9934D0
XLiveStatRecord* XLiveStatRecord_CopyConstruct(XLiveStatRecord* self, Object_17* object) {
    self->key00 = object->field_0;
    auto* string = &self->field_8;
    auto* string2 = &object->field_8;
    self->field_4 = object->field_4;
    string->length = 0;
    string->characters.address = 0;
    string->assign(*string2);
    self->field_10 = object->field_10;
    std::memcpy(&self->field_18, &object->field_18, 56u);
    return self;
}

// 993540
void* StatRecordRange_CopyAndAdvance(Object_4* object, Object_4* object2, Object_5* object3) {
    exe::function_992FC0(object, object2, object3);
    const s32 value = s32(addressOf(object2) - addressOf(object)) / 80;
    return as<void>(advance(object3, value * 80));
}

// 9935A0
// to polish: 4 places without a name
void StatRecordRange_Fill(Object_18* object, Object_18* object2, Object_19* object3) {
    if (object != object2) {
        auto* string = as<String>(advance(object, 8));
        for (;;) {
            object->field_0 = object3->field_0;
            auto* string2 = &object3->field_8;
            object->field_4 = object3->field_4;
            string->assign(*string2);
            at<s32>(string, 8) = object3->field_10;
            object = advance(object, 80);
            auto* string3 = advance(string, 80);
            std::memcpy(advance(string, 16), &object3->field_18, 56u);
            if (object == object2) break;
            string = string3;
        }
    }
}

// 993850
void StatRecordVector_ThrowLengthError() {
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

// 993AE0
s32 StatRecordRange_FillAndAdvance(u32 value, s32 arg1, s32 arg2, s32 arg3) {
    exe::function_9938F0(arg1, arg2, arg3, value, arg3, value & 0xFFFFFF00u);
    return arg2 * 80 + arg1;
}


x32::Rep rows[] = {
    {EXE_ROW(fn::network::BSP_XLiveStatRecord_Assign), "auto_shared_containers", "XLiveStatRecord_Assign", enter_992F60},
    {EXE_ROW(fn::network::fn_992FC0), "auto_shared_containers", "StatRecordRange_Copy", GAME_CDECL(StatRecordRange_Copy)},
    {EXE_ROW(fn::network::fn_9930A0), "auto_shared_containers", "StatRecordRange_CopyBackward", GAME_CDECL(StatRecordRange_CopyBackward)},
    {EXE_ROW(fn::network::BSP_XLiveStatRecord_CopyConstruct), "auto_shared_containers", "XLiveStatRecord_CopyConstruct", GAME_MEMBER(XLiveStatRecord_CopyConstruct)},
    {EXE_ROW(fn::network::fn_993540), "auto_shared_containers", "StatRecordRange_CopyAndAdvance", GAME_CDECL(StatRecordRange_CopyAndAdvance)},
    {EXE_ROW(fn::network::fn_9935A0), "auto_shared_containers", "StatRecordRange_Fill", GAME_CDECL(StatRecordRange_Fill)},
    {EXE_ROW(fn::network::fn_993850), "auto_shared_containers", "StatRecordVector_ThrowLengthError", GAME_STDCALL(StatRecordVector_ThrowLengthError)},
    {EXE_ROW(fn::network::fn_993AE0), "auto_shared_containers", "StatRecordRange_FillAndAdvance", GAME_MEMBER(StatRecordRange_FillAndAdvance)},
};
extern "C" const x32::Fn k3a_00992F60 = enter_992F60; extern "C" void k3_00992F60(x32::Cpu& c) { k3a_00992F60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00992FC0 = GAME_CDECL(StatRecordRange_Copy); extern "C" void k3_00992FC0(x32::Cpu& c) { k3a_00992FC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009930A0 = GAME_CDECL(StatRecordRange_CopyBackward); extern "C" void k3_009930A0(x32::Cpu& c) { k3a_009930A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009934D0 = GAME_MEMBER(XLiveStatRecord_CopyConstruct); extern "C" void k3_009934D0(x32::Cpu& c) { k3a_009934D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00993540 = GAME_CDECL(StatRecordRange_CopyAndAdvance); extern "C" void k3_00993540(x32::Cpu& c) { k3a_00993540(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009935A0 = GAME_CDECL(StatRecordRange_Fill); extern "C" void k3_009935A0(x32::Cpu& c) { k3a_009935A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00993850 = GAME_STDCALL(StatRecordVector_ThrowLengthError); extern "C" void k3_00993850(x32::Cpu& c) { k3a_00993850(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00993AE0 = GAME_MEMBER(StatRecordRange_FillAndAdvance); extern "C" void k3_00993AE0(x32::Cpu& c) { k3a_00993AE0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
