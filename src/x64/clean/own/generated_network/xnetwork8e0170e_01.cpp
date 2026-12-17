// xnetwork8e0170e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork8e0170e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork8e0170e {
namespace {
// 8E0170
SessionMessage55* SessionMessage55_Construct(SessionMessage55* self) {
    exe::SessionMessage_ConstructBase(self, 55);
    self->field_4 = 1;
    auto* object = &self->field_18;
    self->field_0 = kTable_SessionMessage55;
    object->field_4.address = addressOf(exe::STL_PointerList_AllocateSentinel());
    object->field_8 = 0;
    self->field_28 = 0;
    self->field_2C = 0;
    self->field_30 = 0;
    return self;
}

// 8E0320
s32 SessionMessage55_MatchesType(SessionMessage55* self, s32 arg1) {
    if (arg1 != 55 && arg1 != 54 && arg1 != self->field_10) return 0;
    return 1;
}

// 8E0350
// to polish: 2 places without a name
bool SessionMessage55_ResolveReceivedHandles(SessionMessage55* self) {
    if (g_E188A8->field_21A4 == 0) return false;
    u32 value = 0u;
    s32 value2 = 0;
    for (;;) {
        const s32 value_28 = self->field_28;
        if (value_28 == 0) break;
        const s32 value3 = self->field_2C - value_28;
        const u32 value4 = value3 / 28;
        if (value >= value4) break;
        const s32 value_282 = self->field_28;
        Object_5* object = pointer<Object_5>(self->field_28 + value2);
        if (object->field_8 != 0 && object->field_C == 0) {
            const s32 value_A = object->field_A;
            Object_6* object_6{};
            s32 value5{};
            if (value_A >= g_F89A10) {
                value5 = value_A - g_F89A60;
                object_6 = g_F89AA8.get();
            }
            else {
                value5 = value_A - g_F89A0C;
                object_6 = g_F89A54.get();
            }
            const s32 value6 = at<s32>(object_6, value5 * 16 + 12);
            object->field_C = value6;
            if (value6 == 0) return false;
        }
        ++value;
        value2 += 28;
    }
    return true;
}

// 8E0600
void SessionMessage55_Write(SessionMessage55* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->field_10, 8);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->field_18.field_8, 8);
    auto* child_0 = self->field_18.field_4->field_0.get();
    auto* object = &self->field_18;
    u32 value{};
    bool yes{};
    Object_8* child_82{};
    Object_11* child_4{};
    for (;;) {
        auto* child_42 = object->field_4.get();
        if (child_0 == child_42) return;
        auto* child_8 = child_0->field_8.get();
        exe::BitCursor_WriteOwnedString(bitCursor, advance(child_8, 4));
        exe::BitCursor_WriteOwnedString(bitCursor, advance(child_8, 12));
        exe::BitCursor_WriteUnsignedDwordBits(bitCursor, child_8->field_18, 2);
        exe::BitCursor_WriteUnsignedDwordBits(bitCursor, child_8->field_1C, 2);
        exe::BitCursor_WriteUnsignedDwordBits(bitCursor, child_8->field_28, 8);
        auto* child_02 = child_8->field_20.field_4->field_0.get();
        auto* object2 = &child_8->field_20;
        for (;;) {
            child_4 = object2->field_4.get();
            if (child_02 == child_4) break;
            child_82 = child_02->field_8.get();
            yes = child_82->field_0.address != 0;
            value = (value & 0xFFFFFF00u) | yes;
            exe::BitCursor_WriteBoolean(bitCursor, value);
            if (!yes) {
                exe::BitCursor_WriteNumericFloatArray(bitCursor, &child_82->field_4, 3, 0, 1, 0x7f7fffff, 32);
            }
            else {
                exe::BitCursor_WriteWordBits(bitCursor, child_82->field_0->field_174, 12);
            }
            child_02 = child_02->field_0.get();
        }
        child_0 = child_0->field_0.get();
    }
}

// 8E07D0
// to polish: 16 places without a name
String* function_8E07D0(String* string, String* string2, String* string3) {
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
String* function_8E0860(String* string, String* string2, String* string3) {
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

// 8E08F0
SessionMessage55Entry* SessionMessage55Entry_Construct(SessionMessage55Entry* self) {
    self->vtable = kTable_SessionMessage55Entry;
    self->name = 0;
    self->field_8 = 0;
    self->text = 0;
    self->field_10 = 0;
    auto* object = &self->parts;
    object->field_4 = exe::STL_PointerList_AllocateSentinel_8DB4F0();
    object->field_8 = 0;
    return self;
}

// 8E0950
// to polish: 6 places without a name
SessionMessage55Receive* SessionMessage55Receive_CopyConstruct(SessionMessage55Receive* self, String* string) {
    self->field_0 = 0;
    self->field_4 = 0;
    as<String>(self)->assign(*string);
    self->field_8 = at<u8>(string, 8);
    self->field_A = at<u16>(string, 10);
    self->field_C = at<s32>(string, 12);
    self->field_10 = at<float>(string, 16);
    self->field_14 = at<float>(string, 20);
    self->field_18 = at<float>(string, 24);
    return self;
}

// 8E09C0
void* function_8E09C0(String* string, String* string2, String* string3) {
    exe::function_8E07D0(string, string2, string3);
    const s32 value = s32(addressOf(string2) - addressOf(string));
    const s32 value2 = value / 28;
    return as<void>(advance(string3, value2 * 28));
}

// 8E0A20
// to polish: 14 places without a name
void function_8E0A20(String* string, String* string2, String* string3) {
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
s32 function_8E0AA0(String* string, String* string2, String* string3) {
    exe::function_8E0860(string, string2, string3);
    const s32 value = s32(addressOf(string2) - addressOf(string));
    const s32 value2 = value / 28;
    return s32(addressOf(string3)) - value2 * 28;
}

// 8E0DA0
void function_8E0DA0(s32 value, u32, Object_22* object, s32 arg3, s32 arg4) {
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
    {EXE_ROW(fn::network::BSP_SessionMessage55_Construct), "auto_network", "SessionMessage55_Construct", GAME_MEMBER(SessionMessage55_Construct)},
    {EXE_ROW(fn::network::SessionMessage55_MatchesType), "auto_network", "SessionMessage55_MatchesType", GAME_MEMBER(SessionMessage55_MatchesType)},
    {EXE_ROW(fn::network::SessionMessage55_ResolveReceivedHandles), "auto_network", "SessionMessage55_ResolveReceivedHandles", GAME_MEMBER(SessionMessage55_ResolveReceivedHandles)},
    {EXE_ROW(fn::network::SessionMessage55_Write), "auto_network", "SessionMessage55_Write", GAME_MEMBER(SessionMessage55_Write)},
    {EXE_ROW(fn::network::fn_8E07D0), "auto_network", "function_8E07D0", GAME_CDECL(function_8E07D0)},
    {EXE_ROW(fn::network::fn_8E0860), "auto_network", "function_8E0860", GAME_CDECL(function_8E0860)},
    {EXE_ROW(fn::network::BSP_SessionMessage55Entry_Construct), "auto_network", "SessionMessage55Entry_Construct", GAME_MEMBER(SessionMessage55Entry_Construct)},
    {EXE_ROW(fn::network::BSP_SessionMessage55Receive_CopyConstruct), "auto_network", "SessionMessage55Receive_CopyConstruct", GAME_MEMBER(SessionMessage55Receive_CopyConstruct)},
    {EXE_ROW(fn::network::fn_8E09C0), "auto_network", "function_8E09C0", GAME_CDECL(function_8E09C0)},
    {EXE_ROW(fn::network::fn_8E0A20), "auto_network", "function_8E0A20", GAME_CDECL(function_8E0A20)},
    {EXE_ROW(fn::network::function_8E0AA0), "auto_network", "function_8E0AA0", GAME_CDECL(function_8E0AA0)},
    {EXE_ROW(fn::network::fn_8E0DA0), "auto_network", "function_8E0DA0", GAME_MEMBER(function_8E0DA0)},
};
extern "C" const x32::Fn k3a_008E0950 = GAME_MEMBER(SessionMessage55Receive_CopyConstruct); extern "C" void k3_008E0950(x32::Cpu& c) { k3a_008E0950(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008E0170 = GAME_MEMBER(SessionMessage55_Construct); extern "C" void k3_008E0170(x32::Cpu& c) { k3a_008E0170(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008E07D0 = GAME_CDECL(function_8E07D0); extern "C" void k3_008E07D0(x32::Cpu& c) { k3a_008E07D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008E0860 = GAME_CDECL(function_8E0860); extern "C" void k3_008E0860(x32::Cpu& c) { k3a_008E0860(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008E09C0 = GAME_CDECL(function_8E09C0); extern "C" void k3_008E09C0(x32::Cpu& c) { k3a_008E09C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008E0A20 = GAME_CDECL(function_8E0A20); extern "C" void k3_008E0A20(x32::Cpu& c) { k3a_008E0A20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008E0DA0 = GAME_MEMBER(function_8E0DA0); extern "C" void k3_008E0DA0(x32::Cpu& c) { k3a_008E0DA0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
