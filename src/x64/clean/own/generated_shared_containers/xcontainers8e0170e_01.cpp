// xcontainers8e0170e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xcontainers8e0170e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xlayout8e0170e {
namespace {
// 8E07D0
// to polish: 16 places without a name
String* Receive28Range_Copy(String* string, String* string2, String* string3) {
    if (string != string2) {
        auto* object = as<Object_14>(advance(string3, 24));
        auto* object2 = as<Object_15>(advance(string, 24));
        for (;;) {
            if (string3 != string) {
                exe::NativeString_Resize(string3, string->length, 1);
                if (string->length != 0) {
                    std::memcpy(pointer<void>(at<s32>(object, -20)), pointer<void>(at<s32>(object2, -20)), u32(string3->length));
                }
            }
            at<u8>(object, -16) = at<u8>(object2, -16);
            at<u16>(object, -14) = at<u16>(object2, -14);
            at<s32>(object, -12) = at<s32>(object2, -12);
            at<float>(object, -8) = at<float>(object2, -8);
            string = advance(string, 28);
            string3 = advance(string3, 28);
            at<float>(object, -4) = at<float>(object2, -4);
            object = advance(object, 28);
            auto* object3 = advance(object2, 28);
            at<float>(object, -28) = object2->field_0;
            if (string == string2) break;
            object2 = object3;
        }
    }
    return string3;
}

// 8E0860
// to polish: 14 places without a name
String* Receive28Range_CopyBackward(String* string, String* string2, String* string3) {
    if (string != string2) {
        auto* object = as<Object_16>(advance(string3, 24));
        auto* object2 = as<Object_17>(advance(string2, 24));
        do {
            string2 = advance(string2, -28);
            string3 = advance(string3, -28);
            object2 += -7;
            object += -7;
            if (string3 != string2) {
                exe::NativeString_Resize(string3, string2->length, 1);
                if (string2->length != 0) {
                    std::memcpy(pointer<void>(at<s32>(object, -20)), pointer<void>(at<s32>(object2, -20)), u32(string3->length));
                }
            }
            at<u8>(object, -16) = at<u8>(object2, -16);
            at<u16>(object, -14) = at<u16>(object2, -14);
            at<s32>(object, -12) = at<s32>(object2, -12);
            at<float>(object, -8) = at<float>(object2, -8);
            at<float>(object, -4) = at<float>(object2, -4);
            object->field_0 = object2->field_0;
        } while (string2 != string);
    }
    return string3;
}

// 8E09C0
void* Receive28Range_CopyAndAdvance(String* string, String* string2, String* string3) {
    exe::function_8E07D0(string, string2, string3);
    const s32 value = s32(addressOf(string2) - addressOf(string));
    const s32 value2 = value / 28;
    return as<void>(advance(string3, value2 * 28));
}

// 8E0A20
// to polish: 14 places without a name
void Receive28Range_Fill(String* string, String* string2, String* string3) {
    auto* object = as<Object_21>(advance(string, 24));
    while (string != string2) {
        if (string != string3) {
            exe::NativeString_Resize(string, string3->length, 1);
            if (string3->length != 0) std::memcpy(pointer<void>(at<s32>(object, -20)), string3->characters.get(), u32(string->length));
        }
        at<u8>(object, -16) = at<u8>(string3, 8);
        at<u16>(object, -14) = at<u16>(string3, 10);
        at<s32>(object, -12) = at<s32>(string3, 12);
        at<float>(object, -8) = at<float>(string3, 16);
        string = advance(string, 28);
        object = advance(object, 28);
        at<float>(object, -32) = at<float>(string3, 20);
        at<float>(object, -28) = at<float>(string3, 24);
    }
}

// 8E0AA0
s32 Receive28Range_CopyAndRetreat(String* string, String* string2, String* string3) {
    exe::function_8E0860(string, string2, string3);
    const s32 value = s32(addressOf(string2) - addressOf(string));
    const s32 value2 = value / 28;
    return s32(addressOf(string3)) - value2 * 28;
}

// 8E0DA0
void DwordList_InsertN(s32 value, u32, Object_22* object, s32 arg3, s32 arg4) {
    for (;;) {
        if (arg3 == 0) return;
        auto* buyNode4 = exe::STL_List_BuyNode4(object, object->field_4, arg4);
        exe::STL_List_CheckedSizeAdd(value, 1);
        object->field_4.address = addressOf(buyNode4);
        --arg3;
        (*buyNode4->field_4.get()).address = addressOf(buyNode4);
    }
}


x32::Rep rows[] = {
    {EXE_ROW(fn::network::fn_8E07D0), "auto_shared_containers", "Receive28Range_Copy", GAME_CDECL(Receive28Range_Copy)},
    {EXE_ROW(fn::network::fn_8E0860), "auto_shared_containers", "Receive28Range_CopyBackward", GAME_CDECL(Receive28Range_CopyBackward)},
    {EXE_ROW(fn::network::fn_8E09C0), "auto_shared_containers", "Receive28Range_CopyAndAdvance", GAME_CDECL(Receive28Range_CopyAndAdvance)},
    {EXE_ROW(fn::network::fn_8E0A20), "auto_shared_containers", "Receive28Range_Fill", GAME_CDECL(Receive28Range_Fill)},
    {EXE_ROW(fn::network::function_8E0AA0), "auto_shared_containers", "Receive28Range_CopyAndRetreat", GAME_CDECL(Receive28Range_CopyAndRetreat)},
    {EXE_ROW(fn::network::fn_8E0DA0), "auto_shared_containers", "DwordList_InsertN", GAME_MEMBER(DwordList_InsertN)},
};
extern "C" const x32::Fn k3a_008E07D0 = GAME_CDECL(Receive28Range_Copy); extern "C" void k3_008E07D0(x32::Cpu& c) { k3a_008E07D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008E0860 = GAME_CDECL(Receive28Range_CopyBackward); extern "C" void k3_008E0860(x32::Cpu& c) { k3a_008E0860(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008E09C0 = GAME_CDECL(Receive28Range_CopyAndAdvance); extern "C" void k3_008E09C0(x32::Cpu& c) { k3a_008E09C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008E0A20 = GAME_CDECL(Receive28Range_Fill); extern "C" void k3_008E0A20(x32::Cpu& c) { k3a_008E0A20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008E0DA0 = GAME_MEMBER(DwordList_InsertN); extern "C" void k3_008E0DA0(x32::Cpu& c) { k3a_008E0DA0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
