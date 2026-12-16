// xscriptb697d0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscriptb697d0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscriptb697d0e {
namespace {
// B697D0
// to polish: 3 places without a name, block left with break
void function_B697D0(String* self, String* string, u32) {
    if (self != string) {
        struct { String part; u8 rest[4]; } string2_{};
        String& string2 = string2_.part;
        String* string3{};
        String* string4{};
        s32 stricmp{};
        s32 stricmp2{};
        for (auto* string5 = advance(self, 8); string5 != string; ++string5) {
            string2.length = 0;
            string2.characters.address = 0;
            s32 length2{};
            if (&string2 == string5) {
                length2 = 0;
            }
            else {
                exe::NativeString_Resize(&string2, string5->length, 1);
                length2 = string2.length;
                if (string5->length != 0) std::memcpy(string2.characters.get(), string5->characters.get(), u32(length2));
            }
            bool leave = false;
            do {
                if (length2 == 0) {
                    stricmp2 = self->length != 0 ? -1 : 0;
                }
                else {
                    if (self->length == 0) {
                        string4 = string5;
                        break;
                    }
                    stricmp2 = exe::stricmp(string2.characters, self->characters);
                }
                if (stricmp2 < 0) {
                    exe::STL_NativeStringRange_CopyBackward(self, string5, advance(string5, 8));
                    if (self == &string2) {
                        leave = true;
                        break;
                    }
                    exe::NativeString_Resize(self, length2, 1);
                    if (length2 == 0) {
                        leave = true;
                        break;
                    }
                    std::memcpy(self->characters.get(), string2.characters.get(), u32(self->length));
                    leave = true;
                    break;
                }
                string4 = string5;
            } while (false);
            if (!leave) {
                for (;;) {
                    string3 = advance(string4, -8);
                    if (length2 == 0) {
                        stricmp = string3->length != 0 ? -1 : 0;
                    }
                    else {
                        if (string3->length == 0) break;
                        stricmp = exe::stricmp(string2.characters, string3->characters);
                    }
                    if (stricmp >= 0) break;
                    string4->assign(*string3);
                    string4 = string3;
                }
                if (string4 != &string2) {
                    exe::NativeString_Resize(string4, length2, 1);
                    if (length2 != 0) std::memcpy(string4->characters.get(), string2.characters.get(), u32(string4->length));
                }
            }
            auto* characters = string2.characters.get();
            if (characters) {
                auto* singleton = exe::SizedStoragePool_GetSingleton(0);
                exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, length2 + 1, 1);
            }
        }
    }
}

// B69A10
// to polish: 15 places without a name, block left with break, long
void function_B69A10(Object_3* self, String* string, String* string2) {
    const s32 value = s32(addressOf(string2) - addressOf(string)) >> 3;
    auto* string3 = string + (value - (value >> 31) >> 1);
    exe::function_B696C0(string, string3, advance(string2, -8));
    auto* string4 = advance(string3, 8);
    s32 stricmp{};
    s32 stricmp2{};
    for (; string < string3; --string3) {
        bool leave = false;
        bool leave2 = false;
        do {
            if (at<s32>(string3, -8) == 0) {
                stricmp2 = string3->length != 0 ? -1 : 0;
            }
            else {
                if (string3->length == 0) {
                    stricmp = at<s32>(string3, -8) != 0 ? -1 : 0;
                    break;
                }
                stricmp2 = exe::stricmp(at<s32>(string3, -4), string3->characters);
            }
            if (stricmp2 < 0) {
                leave = true;
                break;
            }
            if (string3->length == 0) {
                stricmp = at<s32>(string3, -8) != 0 ? -1 : 0;
            }
            else {
                if (at<s32>(string3, -8) == 0) {
                    leave2 = true;
                    break;
                }
                stricmp = exe::stricmp(string3->characters, at<s32>(string3, -4));
            }
        } while (false);
        if (!leave && !leave2 && stricmp < 0) leave = true;
        if (leave) break;
    }
    s32 stricmp3{};
    s32 stricmp4{};
    for (; string4 < string2; ++string4) {
        bool leave3 = false;
        bool leave4 = false;
        do {
            if (string4->length == 0) {
                stricmp3 = string3->length != 0 ? -1 : 0;
            }
            else {
                if (string3->length == 0) {
                    stricmp4 = string4->length != 0 ? -1 : 0;
                    break;
                }
                stricmp3 = exe::stricmp(string4->characters, string3->characters);
            }
            if (stricmp3 < 0) {
                leave3 = true;
                break;
            }
            if (string3->length == 0) {
                stricmp4 = string4->length != 0 ? -1 : 0;
            }
            else {
                if (string4->length == 0) {
                    leave4 = true;
                    break;
                }
                stricmp4 = exe::stricmp(string3->characters, string4->characters);
            }
        } while (false);
        if (!leave3 && !leave4 && stricmp4 < 0) leave3 = true;
        if (leave3) break;
    }
    auto* string5 = string3;
    auto* string6 = string4;
    auto* string7 = string4;
    bool leave5{};
    bool leave6{};
    bool leave7{};
    s32 stricmp5{};
    bool leave8{};
    bool leave9{};
    String* string8{};
    bool leave10{};
    s32 stricmp6{};
    String* string9{};
    s32 stricmp7{};
    s32 stricmp8{};
    for (;;) {
        if (string4 < string2) {
            do {
                leave10 = false;
                leave8 = false;
                leave6 = false;
                do {
                    if (string3->length == 0) {
                        stricmp7 = string4->length != 0 ? -1 : 0;
                    }
                    else {
                        if (string4->length == 0) {
                            stricmp6 = string3->length != 0 ? -1 : 0;
                            break;
                        }
                        stricmp7 = exe::stricmp(string3->characters, string4->characters);
                    }
                    if (stricmp7 < 0) {
                        leave8 = true;
                        break;
                    }
                    if (string4->length == 0) {
                        stricmp6 = string3->length != 0 ? -1 : 0;
                    }
                    else {
                        if (string3->length == 0) {
                            leave6 = true;
                            break;
                        }
                        stricmp6 = exe::stricmp(string4->characters, string3->characters);
                    }
                } while (false);
                if (!leave8 && !leave6 && stricmp6 < 0) leave10 = true;
                if (!leave8 && !leave10) {
                    string9 = advance(string6, 8);
                    exe::function_B68130(string6, string4);
                    string6 = string9;
                }
                if (leave10) break;
                ++string4;
            } while (string4 < string2);
            string7 = string6;
        }
        bool yes = string5 != string;
        if (string5 > string) {
            for (;;) {
                leave5 = false;
                leave7 = false;
                leave9 = false;
                do {
                    string8 = advance(string5, -8);
                    if (at<s32>(string5, -8) == 0) {
                        stricmp5 = string3->length != 0 ? -1 : 0;
                    }
                    else {
                        if (string3->length == 0) {
                            stricmp8 = string8->length != 0 ? -1 : 0;
                            break;
                        }
                        stricmp5 = exe::stricmp(at<s32>(string5, -4), string3->characters);
                    }
                    if (stricmp5 < 0) {
                        leave7 = true;
                        break;
                    }
                    if (string3->length == 0) {
                        stricmp8 = string8->length != 0 ? -1 : 0;
                    }
                    else {
                        if (string8->length == 0) {
                            leave9 = true;
                            break;
                        }
                        stricmp8 = exe::stricmp(string3->characters, at<s32>(string5, -4));
                    }
                } while (false);
                if (!leave7 && !leave9 && stricmp8 < 0) {
                    string8 = string5;
                    leave5 = true;
                }
                if (!leave7 && !leave5) {
                    --string3;
                    exe::function_B68130(string3, string8);
                }
                if (leave5) break;
                if (string >= string8) break;
                string5 = string8;
            }
            yes = string8 != string;
            string5 = string8;
            string6 = string7;
        }
        if (yes) {
            --string5;
            if (string4 == string2) {
                --string3;
                if (string5 != string3) exe::function_B68130(string5, string3);
                --string6;
                exe::function_B68130(string3, string6);
                string7 = string6;
            }
            else {
                exe::function_B68130(string4, string5);
                ++string4;
            }
        }
        else {
            if (string4 == string2) {
                self->field_0.address = addressOf(string3);
                self->field_4.address = addressOf(string6);
                return;
            }
            if (string6 != string4) exe::function_B68130(string3, string6);
            ++string6;
            auto* string10 = advance(string3, 8);
            auto* string11 = advance(string4, 8);
            exe::function_B68130(string3, string4);
            string4 = string11;
            string3 = string10;
            string7 = string6;
        }
    }
}

// B69CC0
// to polish: 4 places without a name
s32 function_B69CC0(String* self, String* string) {
    const s32 value = s32(addressOf(string) - addressOf(self)) >> 3;
    if (value <= 1) return value;
    const s32 value2 = 8 - s32(addressOf(self));
    auto* string3 = advance(string, -8);
    struct { String part; u8 rest[4]; } string2_{};
    String& string2 = string2_.part;
    for (;;) {
        at<s32>(&string2, 8) = 0;
        string2.length = 0;
        string2.characters.address = 0;
        string2.assign(*string3);
        exe::function_B695E0(self, string3, string3, string2.length, string2.characters, at<s32>(&string2, 8));
        --string3;
        const s32 value3 = s32(addressOf(advance(string3, value2))) >> 3;
        if (value3 <= 1) return value3;
    }
}

// B69F50
void function_B69F50(String* self, String* string, s32 arg1) {
    s32 value = s32(addressOf(string) - addressOf(self)) >> 3;
    Object_3 local{};
    if (value <= 32) {
        if (value <= 1) return;
    }
    else {
        bool leave = false;
        do {
            if (arg1 <= 0) {
                leave = true;
                break;
            }
            exe::function_B69A10(&local, self, string);
            auto* child_4 = local.field_4.get();
            const s32 value2 = arg1 - (arg1 >> 31) >> 1;
            auto* child_0 = local.field_0.get();
            arg1 = value2 + (value2 - (value2 >> 31) >> 1);
            if (s32(s32(addressOf(child_0) - addressOf(self)) & 0xFFFFFFF8u) >= s32(s32(addressOf(string) - addressOf(child_4)) & 0xFFFFFFF8u)) {
                exe::function_B69F50(child_4, string, arg1);
                string = local.field_0.get();
            }
            else {
                exe::function_B69F50(self, child_0, arg1);
                self = child_4;
            }
            value = s32(addressOf(string) - addressOf(self)) >> 3;
        } while (value > 32);
        if (!leave) {
            if (value <= 1) return;
        }
        else {
            if (value > 32) {
                if (s32(s32(addressOf(string) - addressOf(self)) & 0xFFFFFFF8u) > 8) exe::function_B69740(self, string, 0, 0);
                exe::function_B69CC0(self, string);
                return;
            }
            if (value <= 1) return;
        }
    }
    exe::function_B697D0(self, string, 0);
}

// B6CAD0
void function_B6CAD0() {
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

// B6CB90
void function_B6CB90(Object_6* self, u32, s32 arg2, u32 arg3, Object_7* object) {
    const s32 value_4 = object->field_4;
    const s32 value_8 = object->field_8;
    Object_8 local{};
    local.field_0 = object->field_0;
    const s32 value_42 = self->field_4;
    local.field_4 = value_4;
    local.field_8 = value_8;
    u32 value{};
    if (value_42 == 0) {
        value = 0u;
    }
    else {
        const u32 value2 = (self->field_C - value_42) / 12;
        value = value2;
    }
    if (arg3 == 0u) return;
    s32 value3{};
    if (value_42 == 0) {
        value3 = 0;
    }
    else {
        const s32 value4 = (self->field_8 - value_42) / 12;
        value3 = value4;
    }
    if (u32(s32(maxItems(12)) - value3) < arg3) exe::function_B6CAD0();
    s32 value5{};
    if (value_42 == 0) {
        value5 = 0;
    }
    else {
        const s32 value6 = (self->field_8 - value_42) / 12;
        value5 = value6;
    }
    if (value >= u32(value5 + s32(arg3))) {
        const s32 value_82 = self->field_8;
        const u32 value7 = (value_82 - arg2) / 12;
        if (value7 >= arg3) {
            const s32 value8 = arg3 * 12;
            const s32 value9 = value_82 - value8;
            self->field_8 = exe::function_B6CA30(self, value9, value_82, value_82);
            exe::function_B6C780(arg2, value9, value_82);
            exe::function_B6C5D0(arg2, value8 + arg2, &local);
            return;
        }
        const s32 value10 = arg3 * 12;
        exe::function_B6CA30(self, arg2, value_82, value10 + arg2);
        const s32 value_83 = self->field_8;
        const s32 value11 = (value_83 - arg2) / 12;
        exe::function_B6C850(self, value_83, s32(arg3) - value11, &local);
        self->field_8 += value10;
        exe::function_B6C5D0(arg2, self->field_8 - value10, &local);
        return;
    }
    const s32 value12 = value >> 1;
    auto* bad_alloc_std = u32(s32(maxItems(12)) - value12) >= value ? pointer<Bad_alloc_std>(s32(value) + value12) : nullptr;
    s32 value13{};
    if (value_42 == 0) {
        value13 = 0;
    }
    else {
        const s32 value14 = (self->field_8 - value_42) / 12;
        value13 = value14;
    }
    if (addressOf(bad_alloc_std) < u32(value13 + s32(arg3))) {
        bad_alloc_std = pointer<Bad_alloc_std>(exe::STL_Vector_Size(self) + s32(arg3));
    }
    const s32 result = exe::function_B6BF50(bad_alloc_std);
    const u32 value15 = arg3 & 0xFFFFFF00u;
    const s32 result2 = exe::function_B6C850(self, exe::function_B6C4E0(self->field_4, arg2, result, self, result, value15), arg3, &local);
    exe::function_B6C4E0(arg2, self->field_8, result2, self, result, value15 & 0xFFFFFF00u);
    const s32 value_43 = self->field_4;
    s32 value16{};
    if (value_43 == 0) {
        value16 = 0;
    }
    else {
        const s32 value17 = (self->field_8 - value_43) / 12;
        value16 = value17;
    }
    const s32 value18 = s32(arg3) + value16;
    if (value_43 != 0) exe::free(value_43);
    self->field_C = result + s32(addressOf(bad_alloc_std)) * 12;
    self->field_8 = result + value18 * 12;
    self->field_4 = result;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::fn_B697D0), "auto_script", "function_B697D0", GAME_REGISTERS(function_B697D0)},
    {EXE_ROW(fn::script::fn_B69A10), "auto_script", "function_B69A10", GAME_REGISTERS(function_B69A10)},
    {EXE_ROW(fn::script::fn_B69CC0), "auto_script", "function_B69CC0", GAME_REGISTERS(function_B69CC0)},
    {EXE_ROW(fn::script::fn_B69F50), "auto_script", "function_B69F50", GAME_REGISTERS(function_B69F50)},
    {EXE_ROW(fn::script::fn_B6CAD0), "auto_script", "function_B6CAD0", GAME_STDCALL(function_B6CAD0)},
    {EXE_ROW(fn::script::function_B6CB90), "auto_script", "function_B6CB90", GAME_MEMBER(function_B6CB90)},
};
extern "C" const x32::Fn k3a_00B697D0 = GAME_REGISTERS(function_B697D0); extern "C" void k3_00B697D0(x32::Cpu& c) { k3a_00B697D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B69A10 = GAME_REGISTERS(function_B69A10); extern "C" void k3_00B69A10(x32::Cpu& c) { k3a_00B69A10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B69CC0 = GAME_REGISTERS(function_B69CC0); extern "C" void k3_00B69CC0(x32::Cpu& c) { k3a_00B69CC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B69F50 = GAME_REGISTERS(function_B69F50); extern "C" void k3_00B69F50(x32::Cpu& c) { k3a_00B69F50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B6CAD0 = GAME_STDCALL(function_B6CAD0); extern "C" void k3_00B6CAD0(x32::Cpu& c) { k3a_00B6CAD0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
