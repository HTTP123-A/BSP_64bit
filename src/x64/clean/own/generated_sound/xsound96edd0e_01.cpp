// xsound96edd0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsound96edd0e_calls.h"
#include "own/auto/checked_iterators.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsound96edd0e {
namespace {
// 96EDD0
void function_96EDD0(String* string, String* string2, String* string3) {
    auto* characters = string2->characters.get();
    auto* characters2 = string->characters.get();
    if (characters2 && string->length != 0 && characters) {
        const s32 strcspn = exe::strcspn(characters2, characters);
        if (strcspn != string->length && strcspn != -1) {
            String string7{};
            auto* substring = exe::NativeString_Substring(string, &string7, string2->length + strcspn, 0x7fffffff);
            String string4{};
            String string5{};
            String string6{};
            auto* concat = exe::NativeString_Concat(exe::NativeString_Concat(exe::NativeString_Substring(string, &string6, 0, strcspn), &string5, string3), &string4, substring);
            string->assign(*concat);
            string4.destroy();
            string5.destroy();
            string6.destroy();
            string7.destroy();
        }
    }
}

// 97B5E0
// to polish: 19 places without a name, block left with break
void resolve_message_key(String* string, s32 arg2, s32 arg3, s32 arg4, Object_2* object, s32 arg6, s32 arg7, char* to, Object_3* object2) {
    Object_4& local = argumentObject<Object_4>(2);
    struct { String part; u8 rest[48]; } string2_{};
    String& string2 = string2_.part;
    string2.length = 0;
    string2.characters.address = 0;
    string2.assign(*string);
    auto* child_1C = local.field_1C.get();
    if (exe::NativeStringVector_Size(child_1C) != 0u) {
        at<s32>(&string2, 8) = addressOf(&local.field_8);
        u32 value = 0u;
        Object_2* lowerBound{};
        Object_6* child_4{};
        s32 value2{};
        MessageRecordMap* messageRecordMap{};
        s32 stricmp{};
        Object_6* lowerBound2{};
        Object_8* object3{};
        s32 stricmp2{};
        Object_9* child_21DC{};
        Object_11* object4{};
        Object_12* object5{};
        do {
            do {
                at<s32>(&string2, 44) = local.field_C.address;
                checked::checkIndexShift<3>(child_1C, value);
                value2 = value * 8;
                object4 = pointer<Object_11>(s32(u32(child_1C->field_4) + value2));
                lowerBound = exe::STL_TrafficStringTree_LowerBound(&local.field_8, object4);
                at<s32>(&string2, 12) = addressOf(lowerBound);
                if (lowerBound != local.field_C.get()) {
                    if (object4->field_0 == 0) {
                        stricmp2 = lowerBound->field_C != 0 ? -1 : 0;
                    }
                    else {
                        if (lowerBound->field_C == 0) {
                            object5 = as<Object_12>(advance(&string2, 8));
                            break;
                        }
                        stricmp2 = exe::stricmp(object4->field_4, lowerBound->field_10);
                    }
                    if (stricmp2 >= 0) {
                        object5 = as<Object_12>(advance(&string2, 8));
                        break;
                    }
                }
                at<s32>(&string2, 16) = addressOf(&local.field_8);
                at<s32>(&string2, 20) = local.field_C.address;
                object5 = as<Object_12>(advance(&string2, 16));
            } while (false);
            auto* child_42 = object5->field_4.get();
            checked::checkIteratorOwner(at<u32>(object5, 0), addressOf(&local.field_8));
            if (addressOf(child_42) != u32(at<s32>(&string2, 44))) {
                if (string != &string2) {
                    const s32 length2 = string2.length;
                    exe::NativeString_Resize(string, length2, 1);
                    if (length2 != 0) std::memcpy(string->characters.get(), string2.characters.get(), u32(string->length));
                }
                do {
                    checked::checkIndexShift<3>(child_1C, value);
                    exe::function_96EDD0(string, &local.field_14, exe::TrafficPairMap_LookupOrInsert(&local.field_8, s32(u32(child_1C->field_4) + value2)));
                    child_21DC = g_E188A8->field_21DC.get();
                    messageRecordMap = as<MessageRecordMap>(advance(child_21DC, 4));
                    at<s32>(&string2, 52) = child_21DC->field_8;
                    lowerBound2 = exe::MessageRecordMap_LowerBound(messageRecordMap, string);
                    at<s32>(&string2, 28) = addressOf(lowerBound2);
                    checked::checkIterator(addressOf(messageRecordMap) != 0);
                    child_4 = messageRecordMap->field_4.get();
                    at<s32>(&string2, 24) = addressOf(messageRecordMap);
                    if (lowerBound2 != child_4) {
                        if (string->length == 0) {
                            stricmp = lowerBound2->field_C != 0 ? -1 : 0;
                        }
                        else {
                            if (lowerBound2->field_C == 0) {
                                object3 = as<Object_8>(advance(&string2, 24));
                                break;
                            }
                            stricmp = exe::stricmp(string->characters, lowerBound2->field_10);
                        }
                        if (stricmp >= 0) {
                            object3 = as<Object_8>(advance(&string2, 24));
                            break;
                        }
                    }
                    at<s32>(&string2, 36) = messageRecordMap->field_4.address;
                    at<s32>(&string2, 32) = addressOf(messageRecordMap);
                    object3 = as<Object_8>(advance(&string2, 32));
                } while (false);
                const s32 value_4 = object3->field_4;
                checked::checkIteratorOwner(at<u32>(object3, 0), addressOf(messageRecordMap));
                if (value_4 != at<s32>(&string2, 52)) break;
            }
            ++value;
        } while (value < exe::NativeStringVector_Size(child_1C));
    }
    string2.destroy();
    exe::function_97A190(&local);
    local.field_14.destroy();
}

// 97BD10
// to polish: 2 places without a name
String* function_97BD10(String* self, String* string) {
    self->length = 0;
    self->characters.address = 0;
    self->assign(*string);
    exe::function_979EC0(advance(self, 8), advance(string, 8));
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::sound::fn_96EDD0), "auto_sound", "function_96EDD0", GAME_STDCALL(function_96EDD0)},
    {EXE_ROW(fn::sound::resolve_message_key), "auto_sound", "resolve_message_key", GAME_STDCALL(resolve_message_key)},
    {EXE_ROW(fn::sound::function_97BD10), "auto_sound", "function_97BD10", GAME_MEMBER(function_97BD10)},
};
extern "C" const x32::Fn k3a_0096EDD0 = GAME_STDCALL(function_96EDD0); extern "C" void k3_0096EDD0(x32::Cpu& c) { k3a_0096EDD0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
