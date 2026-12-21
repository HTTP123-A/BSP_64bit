// xnetwork992f60e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork992f60e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xlayout992f60e {
namespace {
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

// 9936D0
void function_9936D0(Object_4* object, Object_4* object2, Object_5* object3) {
    exe::function_993540(object, object2, object3);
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


x32::Rep rows[] = {
    {EXE_ROW(fn::network::BSP_XLiveStatsBlock_FillFromGame), "auto_network", "XLiveStatsBlock_FillFromGame", GAME_MEMBER(XLiveStatsBlock_FillFromGame)},
    {EXE_ROW(fn::network::fn_9936D0), "auto_network", "function_9936D0", GAME_CDECL(function_9936D0)},
    {EXE_ROW(fn::network::fn_993A00), "auto_network", "function_993A00", GAME_MEMBER(function_993A00)},
};
extern "C" const x32::Fn k3a_00993220 = GAME_MEMBER(XLiveStatsBlock_FillFromGame); extern "C" void k3_00993220(x32::Cpu& c) { k3a_00993220(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009936D0 = GAME_CDECL(function_9936D0); extern "C" void k3_009936D0(x32::Cpu& c) { k3a_009936D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00993A00 = GAME_MEMBER(function_993A00); extern "C" void k3_00993A00(x32::Cpu& c) { k3a_00993A00(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
