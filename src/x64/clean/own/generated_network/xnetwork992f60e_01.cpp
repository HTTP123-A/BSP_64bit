// xnetwork992f60e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork992f60e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork992f60e {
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
void function_992FC0(Object_4* object, Object_4* object2, Object_5* object3) {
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
void function_9930A0(Object_6* object, Object_6* object2, Object_7* object3) {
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

// 993140
XLiveStatsField* XLiveStatsField_Construct(XLiveStatsField* self, s32 arg1, s32 arg2, s32 arg3, char* to, s32 arg5) {
    String& string = argumentObject<String>(3);
    auto* string2 = &self->field_8;
    string2->length = 0;
    string2->characters.address = 0;
    const s32 length2 = string.length;
    self->field_0 = arg1;
    self->field_4 = arg2;
    if (string2 != &string) {
        exe::NativeString_Resize(string2, length2, 1);
        if (length2 != 0) std::memcpy(string2->characters.get(), string.characters.get(), u32(string2->length));
    }
    auto* characters = string.characters.get();
    self->field_10 = at<s32>(&string, 8);
    self->field_18 = 0;
    self->field_20 = 0;
    self->field_24 = 0;
    self->field_28 = 0;
    self->field_2C = 0;
    self->field_30 = 0;
    self->field_34 = 0;
    self->field_38 = 0;
    self->field_3C = 0;
    self->field_40 = 0;
    self->field_44 = 0;
    self->field_48 = 0;
    if (characters) {
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, length2 + 1, 1);
    }
    return self;
}

// 993220
// to polish: block left with break
void XLiveStatsBlock_FillFromGame(XLiveStatsBlock* self) {
    auto* game2 = g_E188A8.get();
    const s32 value = game2->scoring + 4;
    const s32 effectiveGameMode = exe::Game_GetEffectiveGameMode(game2);
    u32 value2 = 0u;
    s32 value3 = 0;
    u32 value4 = 0u;
    String string{};
    String string2{};
    Object_11 local{};
    void* p{};
    char* characters{};
    s32 value5{};
    s32 length2{};
    String* string3{};
    Object_13* child_0{};
    SizedStoragePool* singleton{};
    Game* game3{};
    Object_15* object2{};
    s32 stricmp{};
    s32 value7{};
    Object_13* child_4{};
    s32 value_4{};
    for (;;) {
        const s32 value_68 = self->field_68;
        if (value_68 == 0) break;
        const u32 value8 = (self->field_6C - value_68) / 80;
        if (value2 >= value8) break;
        const s32 value_682 = self->field_68;
        Object_16* object3 = pointer<Object_16>(self->field_68 + value3);
        Object_14* object = pointer<Object_14>(value + 108);
        s32 value6 = 6348;
        do {
            do {
                game3 = g_E188A8.get();
                object2 = pointer<Object_15>(at<s32>(game3, value6));
                if (object2 && object2->field_9 == 0 && object3->field_0 == object2->field_80) {
                    value_4 = object3->field_4;
                    if (value_4 == object2->field_84) {
                        p = &object2->field_58;
                        string2.length = 0;
                        string2.characters.address = 0;
                        exe::NativeString_Resize(&string2, s32(std::strlen(as<char>(p))), 1);
                        characters = string2.characters.get();
                        length2 = string2.length;
                        if (characters) std::memcpy(characters, p, u32(length2 + 1));
                        value4 = u8(value4 | 1);
                        if (object3->field_8 == 0) {
                            stricmp = length2 != 0 ? -1 : 0;
                        }
                        else {
                            if (length2 == 0) {
                                value5 = 1;
                                break;
                            }
                            stricmp = exe::stricmp(object3->field_C, characters);
                        }
                        if (stricmp != 0) {
                            value5 = 1;
                            break;
                        }
                        value5 = 0;
                        break;
                    }
                }
                length2 = string2.length;
                characters = string2.characters.get();
                value5 = 1;
            } while (false);
            if (value4 & 1) {
                value4 &= 0xFEu;
                if (characters) {
                    singleton = exe::SizedStoragePool_GetSingleton(0);
                    exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, length2 + 1, 1);
                }
            }
            if (u8(value5) == 0) {
                child_0 = object->field_4->field_0.get();
                local.field_0.address = addressOf(object);
                local.field_4.address = addressOf(child_0);
                value7 = 0;
                for (;;) {
                    child_4 = object->field_4.get();
                    if (child_0 == child_4) break;
                    string3 = &child_0->field_C;
                    string.length = 0;
                    string.characters.address = 0;
                    string.assign(*string3);
                    if (exe::ScoreTable_IsBadgeEarned(string.length, string.characters)) ++value7;
                    exe::STL_NativeStringIntTree_IncrementIterator(&local);
                    child_0 = local.field_4.get();
                }
                object3->field_48 = object->field_174;
                object3->field_44 = object->field_118;
                object3->field_2C = effectiveGameMode;
                object3->field_40 = value7;
            }
            object = advance(object, 644);
            value6 += 4;
        } while (value6 < 6380);
        ++value2;
        value3 += 80;
    }
    self->field_74 = 1;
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
void* function_993540(Object_4* object, Object_4* object2, Object_5* object3) {
    exe::function_992FC0(object, object2, object3);
    const s32 value = s32(addressOf(object2) - addressOf(object)) / 80;
    return as<void>(advance(object3, value * 80));
}

// 9935A0
// to polish: 4 places without a name
void function_9935A0(Object_18* object, Object_18* object2, Object_19* object3) {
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

// 9936D0
void function_9936D0(Object_4* object, Object_4* object2, Object_5* object3) {
    exe::function_993540(object, object2, object3);
}

// 993850
void function_993850() {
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

// 993A00
bool function_993A00(Object_22* self, Bad_alloc_std* bad_alloc_std) {
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    if (!bad_alloc_std) return false;
    if (bad_alloc_std > pointer<Bad_alloc_std>(0x3333333)) exe::function_993850();
    const s32 result = exe::function_992C90(bad_alloc_std);
    self->field_4 = result;
    self->field_8 = result;
    self->field_C = s32(addressOf(bad_alloc_std)) * 80 + result;
    return true;
}

// 993AE0
s32 function_993AE0(u32 value, s32 arg1, s32 arg2, s32 arg3) {
    exe::function_9938F0(arg1, arg2, arg3, value, arg3, value & 0xFFFFFF00u);
    return arg2 * 80 + arg1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::BSP_XLiveStatRecord_Assign), "auto_network", "XLiveStatRecord_Assign", enter_992F60},
    {EXE_ROW(fn::network::fn_992FC0), "auto_network", "function_992FC0", GAME_CDECL(function_992FC0)},
    {EXE_ROW(fn::network::fn_9930A0), "auto_network", "function_9930A0", GAME_CDECL(function_9930A0)},
    {EXE_ROW(fn::network::BSP_XLiveStatsField_Construct), "auto_network", "XLiveStatsField_Construct", GAME_MEMBER(XLiveStatsField_Construct)},
    {EXE_ROW(fn::network::BSP_XLiveStatsBlock_FillFromGame), "auto_network", "XLiveStatsBlock_FillFromGame", GAME_MEMBER(XLiveStatsBlock_FillFromGame)},
    {EXE_ROW(fn::network::BSP_XLiveStatRecord_CopyConstruct), "auto_network", "XLiveStatRecord_CopyConstruct", GAME_MEMBER(XLiveStatRecord_CopyConstruct)},
    {EXE_ROW(fn::network::fn_993540), "auto_network", "function_993540", GAME_CDECL(function_993540)},
    {EXE_ROW(fn::network::fn_9935A0), "auto_network", "function_9935A0", GAME_CDECL(function_9935A0)},
    {EXE_ROW(fn::network::fn_9936D0), "auto_network", "function_9936D0", GAME_CDECL(function_9936D0)},
    {EXE_ROW(fn::network::fn_993850), "auto_network", "function_993850", GAME_STDCALL(function_993850)},
    {EXE_ROW(fn::network::fn_993A00), "auto_network", "function_993A00", GAME_MEMBER(function_993A00)},
    {EXE_ROW(fn::network::fn_993AE0), "auto_network", "function_993AE0", GAME_MEMBER(function_993AE0)},
};
extern "C" const x32::Fn k3a_00992F60 = enter_992F60; extern "C" void k3_00992F60(x32::Cpu& c) { k3a_00992F60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00992FC0 = GAME_CDECL(function_992FC0); extern "C" void k3_00992FC0(x32::Cpu& c) { k3a_00992FC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009930A0 = GAME_CDECL(function_9930A0); extern "C" void k3_009930A0(x32::Cpu& c) { k3a_009930A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00993140 = GAME_MEMBER(XLiveStatsField_Construct); extern "C" void k3_00993140(x32::Cpu& c) { k3a_00993140(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00993220 = GAME_MEMBER(XLiveStatsBlock_FillFromGame); extern "C" void k3_00993220(x32::Cpu& c) { k3a_00993220(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009934D0 = GAME_MEMBER(XLiveStatRecord_CopyConstruct); extern "C" void k3_009934D0(x32::Cpu& c) { k3a_009934D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00993540 = GAME_CDECL(function_993540); extern "C" void k3_00993540(x32::Cpu& c) { k3a_00993540(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009935A0 = GAME_CDECL(function_9935A0); extern "C" void k3_009935A0(x32::Cpu& c) { k3a_009935A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009936D0 = GAME_CDECL(function_9936D0); extern "C" void k3_009936D0(x32::Cpu& c) { k3a_009936D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00993850 = GAME_STDCALL(function_993850); extern "C" void k3_00993850(x32::Cpu& c) { k3a_00993850(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00993A00 = GAME_MEMBER(function_993A00); extern "C" void k3_00993A00(x32::Cpu& c) { k3a_00993A00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00993AE0 = GAME_MEMBER(function_993AE0); extern "C" void k3_00993AE0(x32::Cpu& c) { k3a_00993AE0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
