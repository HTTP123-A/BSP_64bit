// xsceneae84e0f_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsceneae84e0f_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsceneae84e0f {
namespace {
// AE84E0
// to polish: 278 places without a name, block left with break, long
void FoliageSystem_ParseTypeTable(FoliageSystem* self) {
    auto* object = &self->foliage;
    const s32 value_8 = object->field_8;
    struct { String part; u8 rest[180]; } string6_{};
    String& string6 = string6_.part;
    at<s32>(&string6, 176) = addressOf(object);
    const s32 value_4 = object->field_4;
    // the exe's checked iterators (_invalid_parameter_noinfo, 00BF6713; the game ends) before it empties the vector: first <= last (AE8517 / AE8524)
    if (u32(value_4) > u32(value_8)) call(::game::exe::fn::crt::invalidParameter, 0);
    exe::function_AE7EB0(object, advance(&string6, 124), object, value_4, object, value_8);
    at<s32>(&string6, 44) = 0;
    at<s32>(&string6, 48) = 0;
    at<s32>(&string6, 52) = 0;
    at<s32>(&string6, 56) = 0;
    at<s32>(&string6, 104) = 0;
    at<s32>(&string6, 108) = 0;
    String string5{};
    string5.length = 0;
    string5.characters.address = 0;
    String string4{};
    string4.length = 0;
    string4.characters.address = 0;
    at<s32>(&string6, 88) = 0;
    at<s32>(&string6, 92) = 0;
    at<s32>(&string6, 96) = 0;
    at<s32>(&string6, 100) = 0;
    at<s32>(&string6, 112) = 0;
    at<s32>(&string6, 116) = 0;
    at<s32>(&string6, 8) = 0;
    at<s32>(&string6, 12) = 0;
    struct { FoliageTypeRecord part; u8 rest[1224]; } foliageTypeRecord_{};
    FoliageTypeRecord& foliageTypeRecord = foliageTypeRecord_.part;
    exe::LuaStateOwner_Construct(&foliageTypeRecord.field_60);
    exe::LuaStateOwner_Open(&foliageTypeRecord.field_60, 1);
    string6.construct(pointer<char>(kText_Effects_foliage_FoliageTypes_lua));
    exe::LuaStateOwner_RunScriptWithOverrides(&foliageTypeRecord.field_60, &string6, 0);
    string6.destroy();
    struct { LuaObject part; u8 rest[12]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    struct { LuaObject part; u8 rest[12]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(&foliageTypeRecord.field_60, &luaObject2), &luaObject, kText_Foliages));
    at<s32>(&string6, 16) = 0;
    at<s32>(&string6, 20) = 0;
    at<s32>(&string6, 28) = 0;
    at<s32>(&string6, 32) = 0;
    at<s32>(&string6, 36) = 0;
    const bool isNil = exe::LuaObject_IsNil(exe::LuaObject_GetByIndex(&luaObject, advance(&string6, 60), 1));
    auto* destruct = exe::LuaObject_Destruct(advance(&string6, 60), isNil);
    struct { String part; u8 rest[4]; } string_{};
    String& string = string_.part;
    String string2{};
    struct { String part; u8 rest[12]; } string3_{};
    String& string3 = string3_.part;
    u32 local[2]{};
    if (!isNil) {
        at<s32>(&string6, 120) = 1;
        u32 value = 0u;
        char* characters{};
        char* p{};
        char* p2{};
        char* allocateBlock{};
        char* singleton{};
        bool isNil2{};
        void* p3{};
        char* characters2{};
        LuaObject* luaObject3{};
        char* returnBlock{};
        char* singleton2{};
        char* p4{};
        s32 words{};
        char* p5{};
        s32 value2{};
        char* characters3{};
        char* p6{};
        LuaObject* length2{};
        LuaObject* length3{};
        char* characters4{};
        LuaObject* integer{};
        LuaObject* length4{};
        LuaObject* length5{};
        char* p7{};
        char* characters5{};
        LuaObject* luaObject4{};
        char* singleton3{};
        char* p8{};
        LuaObject* luaObject5{};
        char* characters6{};
        char* characters7{};
        char* p9{};
        char* p10{};
        s32 value3{};
        char* singleton4{};
        LuaObject* returnBlock2{};
        char* singleton5{};
        char* characters8{};
        bool isNil3{};
        char* characters9{};
        s32 value4{};
        LuaObject* length6{};
        char* allocateBlock2{};
        LuaObject* luaObject6{};
        LuaObject* string7{};
        char* singleton6{};
        char* p11{};
        char* p12{};
        char* singleton7{};
        char* p13{};
        char* p14{};
        bool isNil4{};
        char* singleton8{};
        LuaObject* returnBlock3{};
        void* p15{};
        char* allocateBlock3{};
        char* singleton9{};
        LuaObject* luaObject7{};
        s32 value5{};
        char* singleton10{};
        char* p16{};
        char* p17{};
        s32 words2{};
        char* p18{};
        char* allocateBlock4{};
        s32 value6{};
        LuaObject* integer2{};
        LuaObject* length7{};
        LuaObject* string9{};
        char* p19{};
        void* p20{};
        char* p21{};
        LuaObject* luaObject8{};
        char* singleton11{};
        LuaObject* length8{};
        char* p22{};
        char* characters10{};
        char* allocateBlock5{};
        s32 words3{};
        LuaObject* length9{};
        s32 value7{};
        char* singleton12{};
        LuaObject* length10{};
        char* characters11{};
        char* singleton13{};
        LuaObject* luaObject9{};
        char* p23{};
        char* p24{};
        char* allocateBlock6{};
        LuaObject* luaObject10{};
        s32 value8{};
        LuaObject* luaObject11{};
        char* allocateBlock7{};
        LuaObject* luaObject12{};
        char* p25{};
        LuaObject* length11{};
        FoliageTypeRecord* foliageTypeRecord2{};
        s32 words4{};
        char* singleton14{};
        char* singleton15{};
        char* p26{};
        char* singleton16{};
        char* allocateBlock8{};
        char* singleton17{};
        s32 value9{};
        bool isNil5{};
        LuaObject* string8{};
        char* allocateBlock9{};
        LuaObject* luaObject14{};
        LuaObject* luaObject15{};
        do {
            char* p27 = pointer<char>(at<s32>(&string6, 56));
            exe::LuaObject_GetByIndex(&luaObject, advance(&string6, 132), at<s32>(&string6, 120));
            auto* string10 = exe::LuaObject_GetString(exe::LuaObject_GetByName(advance(&string6, 132), advance(&string6, 60), kText_name));
            LuaObject* luaObject16{};
            if (!string10) {
                luaObject16 = nullptr;
            }
            else {
                const s32 value10 = addressOf(&string10->field_1);
                auto* luaObject13 = string10;
                do {
                    words4 = luaObject13->words[0];
                    luaObject13 = advance(luaObject13, 1);
                } while (u8(words4) != 0);
                luaObject16 = pointer<LuaObject>(s32(addressOf(luaObject13)) - value10);
            }
            do {
                returnBlock2 = pointer<LuaObject>(at<s32>(&string6, 16));
                if (luaObject16 != returnBlock2) {
                    if (!luaObject16) {
                        p7 = pointer<char>(at<s32>(&string6, 20));
                        if (p7) {
                            singleton3 = exe::SizedStoragePool_GetSingleton(p7);
                            returnBlock2 = exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, p7, &returnBlock2->field_1, 1);
                        }
                        at<s32>(&string6, 20) = 0;
                        at<s32>(&string6, 16) = 0;
                        break;
                    }
                    allocateBlock = exe::SizedStoragePool_AllocateBlock(exe::SizedStoragePool_GetSingleton(0), &luaObject16->field_1, 1);
                    advance(&string6, 16)->destroy();
                    at<s32>(&string6, 16) = addressOf(luaObject16);
                    at<s32>(&string6, 20) = addressOf(allocateBlock);
                    allocateBlock[s32(addressOf(luaObject16))] = 0;
                    returnBlock2 = pointer<LuaObject>(at<s32>(&string6, 16));
                }
                p6 = pointer<char>(at<s32>(&string6, 20));
                if (p6) returnBlock2 = as<LuaObject>(std::memcpy(p6, string10, addressOf(returnBlock2)));
            } while (false);
            exe::LuaObject_Destruct(advance(&string6, 60), returnBlock2);
            FoliageTypeRecord* foliageTypeRecord3 = pointer<FoliageTypeRecord>(at<s32>(&string6, 32));
            FoliageTypeRecord* foliageTypeRecord4 = pointer<FoliageTypeRecord>(at<s32>(&string6, 28));
            if (foliageTypeRecord4 > foliageTypeRecord3) call(::game::exe::fn::crt::invalidParameter, 0);   // AE8807 / AE881A: first <= last, as above
            exe::function_AE6FB0(advance(&string6, 24), local, advance(&string6, 24), foliageTypeRecord4, advance(&string6, 24), foliageTypeRecord3);
            s32 value11 = 1;
            for (;;) {
                value6 = at<s32>(&string6, 52);
                p14 = pointer<char>(at<s32>(&string6, 48));
                if (value6 == 5) {
                    allocateBlock4 = p27;
                }
                else {
                    allocateBlock4 = exe::SizedStoragePool_AllocateBlock(exe::SizedStoragePool_GetSingleton(0), 6, 1);
                    if (p27) {
                        singleton10 = exe::SizedStoragePool_GetSingleton(0);
                        exe::SizedStoragePool_ReturnBlock(singleton10, singleton10, p27, value6 + 1, 1);
                    }
                    at<s32>(&string6, 56) = addressOf(allocateBlock4);
                    at<s32>(&string6, 52) = 5;
                    allocateBlock4[5] = 0;
                    value6 = 5;
                }
                if (allocateBlock4) std::memcpy(allocateBlock4, pointer<void>(kText_model), u32(value6));
                exe::NativeString_AppendInt(advance(&string6, 52), value11);
                value8 = at<s32>(&string6, 104);
                if (value8 == 9) {
                    allocateBlock6 = pointer<char>(at<s32>(&string6, 108));
                }
                else {
                    allocateBlock6 = exe::SizedStoragePool_AllocateBlock(exe::SizedStoragePool_GetSingleton(0), 10, 1);
                    p22 = pointer<char>(at<s32>(&string6, 108));
                    if (p22) {
                        singleton12 = exe::SizedStoragePool_GetSingleton(p22);
                        exe::SizedStoragePool_ReturnBlock(singleton12, singleton12, p22, value8 + 1, 1);
                    }
                    at<s32>(&string6, 108) = addressOf(allocateBlock6);
                    at<s32>(&string6, 104) = 9;
                    allocateBlock6[9] = 0;
                    value8 = 9;
                }
                if (allocateBlock6) std::memcpy(allocateBlock6, pointer<void>(kText_modeltype), u32(value8));
                exe::NativeString_AppendInt(advance(&string6, 104), value11);
                value4 = at<s32>(&string6, 44);
                if (value4 == 7) {
                    allocateBlock9 = p14;
                }
                else {
                    allocateBlock9 = exe::SizedStoragePool_AllocateBlock(exe::SizedStoragePool_GetSingleton(0), 8, 1);
                    if (p14) {
                        singleton17 = exe::SizedStoragePool_GetSingleton(0);
                        exe::SizedStoragePool_ReturnBlock(singleton17, singleton17, p14, value4 + 1, 1);
                    }
                    at<s32>(&string6, 48) = addressOf(allocateBlock9);
                    at<s32>(&string6, 44) = 7;
                    allocateBlock9[7] = 0;
                    value4 = 7;
                }
                if (allocateBlock9) std::memcpy(allocateBlock9, pointer<void>(kText_percent), u32(value4));
                exe::NativeString_AppendInt(advance(&string6, 44), value11);
                length2 = pointer<LuaObject>(string5.length);
                if (length2 == pointer<LuaObject>(0x9)) {
                    characters3 = string5.characters.get();
                }
                else {
                    characters3 = exe::SizedStoragePool_AllocateBlock(exe::SizedStoragePool_GetSingleton(0), 10, 1);
                    characters2 = string5.characters.get();
                    if (characters2) {
                        singleton2 = exe::SizedStoragePool_GetSingleton(characters2);
                        exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters2, &length2->field_1, 1);
                    }
                    string5.characters.address = addressOf(characters3);
                    string5.length = 9;
                    characters3[9] = 0;
                    length2 = pointer<LuaObject>(0x9);
                }
                if (characters3) std::memcpy(characters3, pointer<void>(kText_uptexture), addressOf(length2));
                exe::NativeString_AppendInt(&string5, value11);
                length6 = pointer<LuaObject>(string4.length);
                if (length6 == pointer<LuaObject>(0xB)) {
                    characters9 = string4.characters.get();
                }
                else {
                    characters9 = exe::SizedStoragePool_AllocateBlock(exe::SizedStoragePool_GetSingleton(0), 12, 1);
                    characters7 = string4.characters.get();
                    if (characters7) {
                        singleton4 = exe::SizedStoragePool_GetSingleton(characters7);
                        exe::SizedStoragePool_ReturnBlock(singleton4, singleton4, characters7, &length6->field_1, 1);
                    }
                    string4.characters.address = addressOf(characters9);
                    string4.length = 11;
                    characters9[11] = 0;
                    length6 = pointer<LuaObject>(0xB);
                }
                if (characters9) std::memcpy(characters9, pointer<void>(kText_sidetexture), addressOf(length6));
                exe::NativeString_AppendInt(&string4, value11);
                value5 = at<s32>(&string6, 88);
                if (value5 == 5) {
                    allocateBlock3 = pointer<char>(at<s32>(&string6, 92));
                }
                else {
                    allocateBlock3 = exe::SizedStoragePool_AllocateBlock(exe::SizedStoragePool_GetSingleton(0), 6, 1);
                    p13 = pointer<char>(at<s32>(&string6, 92));
                    if (p13) {
                        singleton8 = exe::SizedStoragePool_GetSingleton(p13);
                        exe::SizedStoragePool_ReturnBlock(singleton8, singleton8, p13, value5 + 1, 1);
                    }
                    at<s32>(&string6, 92) = addressOf(allocateBlock3);
                    at<s32>(&string6, 88) = 5;
                    allocateBlock3[5] = 0;
                    value5 = 5;
                }
                if (allocateBlock3) std::memcpy(allocateBlock3, pointer<void>(kText_scale), u32(value5));
                exe::NativeString_AppendInt(advance(&string6, 88), value11);
                value7 = at<s32>(&string6, 96);
                if (value7 == 6) {
                    allocateBlock5 = pointer<char>(at<s32>(&string6, 100));
                }
                else {
                    allocateBlock5 = exe::SizedStoragePool_AllocateBlock(exe::SizedStoragePool_GetSingleton(0), 7, 1);
                    p19 = pointer<char>(at<s32>(&string6, 100));
                    if (p19) {
                        singleton11 = exe::SizedStoragePool_GetSingleton(p19);
                        exe::SizedStoragePool_ReturnBlock(singleton11, singleton11, p19, value7 + 1, 1);
                    }
                    at<s32>(&string6, 100) = addressOf(allocateBlock5);
                    at<s32>(&string6, 96) = 6;
                    allocateBlock5[6] = 0;
                    value7 = 6;
                }
                if (allocateBlock5) std::memcpy(allocateBlock5, pointer<void>(kText_height), u32(value7));
                exe::NativeString_AppendInt(advance(&string6, 96), value11);
                value9 = at<s32>(&string6, 112);
                if (value9 == 9) {
                    allocateBlock8 = pointer<char>(at<s32>(&string6, 116));
                }
                else {
                    allocateBlock8 = exe::SizedStoragePool_AllocateBlock(exe::SizedStoragePool_GetSingleton(0), 10, 1);
                    p25 = pointer<char>(at<s32>(&string6, 116));
                    if (p25) {
                        singleton14 = exe::SizedStoragePool_GetSingleton(p25);
                        exe::SizedStoragePool_ReturnBlock(singleton14, singleton14, p25, value9 + 1, 1);
                    }
                    at<s32>(&string6, 116) = addressOf(allocateBlock8);
                    at<s32>(&string6, 112) = 9;
                    allocateBlock8[9] = 0;
                    value9 = 9;
                }
                if (allocateBlock8) std::memcpy(allocateBlock8, pointer<void>(kText_topheight), u32(value9));
                exe::NativeString_AppendInt(advance(&string6, 112), value11);
                p2 = pointer<char>(at<s32>(&string6, 48));
                if (!p2) p2 = pointer<char>(game::exe::var::data::data_F8C268);
                isNil2 = exe::LuaObject_IsNil(exe::LuaObject_GetByName(advance(&string6, 132), advance(&string6, 60), p2));
                exe::LuaObject_Destruct(advance(&string6, 60), isNil2);
                if (isNil2) break;
                p18 = pointer<char>(at<s32>(&string6, 56));
                p11 = p18 ? p18 : pointer<char>(game::exe::var::data::data_F8C268);
                isNil4 = exe::LuaObject_IsNil(exe::LuaObject_GetByName(advance(&string6, 132), advance(&string6, 60), p11));
                exe::LuaObject_Destruct(advance(&string6, 60), isNil4);
                if (!isNil4) {
                    if (!p18) p18 = pointer<char>(game::exe::var::data::data_F8C268);
                    string9 = exe::LuaObject_GetString(exe::LuaObject_GetByName(advance(&string6, 132), advance(&string6, 60), p18));
                    if (!string9) {
                        luaObject11 = nullptr;
                    }
                    else {
                        p20 = &string9->field_1;
                        luaObject8 = string9;
                        do {
                            words3 = luaObject8->words[0];
                            luaObject8 = advance(luaObject8, 1);
                        } while (u8(words3) != 0);
                        luaObject11 = pointer<LuaObject>(s32(addressOf(luaObject8) - addressOf(p20)));
                    }
                    do {
                        luaObject15 = pointer<LuaObject>(at<s32>(&string6, 8));
                        if (luaObject11 == luaObject15) {
                            returnBlock = pointer<char>(at<s32>(&string6, 12));
                        }
                        else {
                            if (!luaObject11) {
                                returnBlock = pointer<char>(at<s32>(&string6, 12));
                                if (returnBlock) {
                                    singleton = exe::SizedStoragePool_GetSingleton(0);
                                    returnBlock = as<char>(exe::SizedStoragePool_ReturnBlock(singleton, singleton, returnBlock, &luaObject15->field_1, 1));
                                }
                                at<s32>(&string6, 12) = 0;
                                at<s32>(&string6, 8) = 0;
                                break;
                            }
                            returnBlock = exe::SizedStoragePool_AllocateBlock(exe::SizedStoragePool_GetSingleton(0), &luaObject11->field_1, 1);
                            p26 = pointer<char>(at<s32>(&string6, 12));
                            if (p26) {
                                singleton16 = exe::SizedStoragePool_GetSingleton(0);
                                exe::SizedStoragePool_ReturnBlock(singleton16, singleton16, p26, &luaObject15->field_1, 1);
                            }
                            at<s32>(&string6, 12) = addressOf(returnBlock);
                            at<s32>(&string6, 8) = addressOf(luaObject11);
                            at<u8>(luaObject11, s32(addressOf(returnBlock))) = 0;
                            luaObject15 = luaObject11;
                        }
                        if (returnBlock) returnBlock = as<char>(std::memcpy(returnBlock, string9, addressOf(luaObject15)));
                    } while (false);
                    exe::LuaObject_Destruct(advance(&string6, 60), returnBlock);
                    p4 = pointer<char>(at<s32>(&string6, 108));
                    if (!p4) p4 = pointer<char>(game::exe::var::data::data_F8C268);
                    integer = exe::LuaObject_GetInteger(exe::LuaObject_GetByName(advance(&string6, 132), advance(&string6, 60), p4));
                    at<s32>(&string6, 172) = addressOf(integer);
                    exe::LuaObject_Destruct(advance(&string6, 60), integer);
                    value = (value & 0xFFFFFFu) | 0x1000000u;
                }
                else {
                    characters6 = string5.characters.get();
                    p9 = characters6 ? characters6 : pointer<char>(game::exe::var::data::data_F8C268);
                    isNil3 = exe::LuaObject_IsNil(exe::LuaObject_GetByName(advance(&string6, 132), advance(&string6, 60), p9));
                    exe::LuaObject_Destruct(advance(&string6, 60), isNil3);
                    if (!isNil3) {
                        p12 = characters6 ? characters6 : pointer<char>(game::exe::var::data::data_F8C268);
                        string8 = exe::LuaObject_GetString(exe::LuaObject_GetByName(advance(&string6, 132), advance(&string6, 60), p12));
                        at<s32>(&string6, 40) = addressOf(string8);
                        if (!string8) {
                            luaObject12 = nullptr;
                        }
                        else {
                            p15 = &string8->field_1;
                            do {
                                words2 = string8->words[0];
                                string8 = advance(string8, 1);
                            } while (u8(words2) != 0);
                            luaObject12 = pointer<LuaObject>(s32(addressOf(string8) - addressOf(p15)));
                            string8 = luaObject12;
                        }
                        do {
                            length7 = pointer<LuaObject>(string5.length);
                            if (luaObject12 == length7) {
                                allocateBlock7 = characters6;
                                luaObject12 = length7;
                            }
                            else {
                                if (!luaObject12) {
                                    if (characters6) {
                                        singleton15 = exe::SizedStoragePool_GetSingleton(0);
                                        string8 = exe::SizedStoragePool_ReturnBlock(singleton15, singleton15, characters6, &length7->field_1, 1);
                                    }
                                    string5.characters.address = 0;
                                    string5.length = 0;
                                    break;
                                }
                                allocateBlock7 = exe::SizedStoragePool_AllocateBlock(exe::SizedStoragePool_GetSingleton(0), &luaObject12->field_1, 1);
                                if (!characters6) {
                                    string8 = as<LuaObject>(allocateBlock7);
                                }
                                else {
                                    singleton13 = exe::SizedStoragePool_GetSingleton(0);
                                    string8 = exe::SizedStoragePool_ReturnBlock(singleton13, singleton13, characters6, &length7->field_1, 1);
                                }
                                string5.characters.address = addressOf(allocateBlock7);
                                string5.length = addressOf(luaObject12);
                                at<u8>(luaObject12, s32(addressOf(allocateBlock7))) = 0;
                            }
                            if (allocateBlock7) {
                                string8 = as<LuaObject>(std::memcpy(allocateBlock7, pointer<void>(at<s32>(&string6, 40)), addressOf(luaObject12)));
                            }
                        } while (false);
                        exe::LuaObject_Destruct(advance(&string6, 60), string8);
                        characters = string4.characters.get();
                        p = characters ? characters : pointer<char>(game::exe::var::data::data_F8C268);
                        string7 = exe::LuaObject_GetString(exe::LuaObject_GetByName(advance(&string6, 132), advance(&string6, 60), p));
                        at<s32>(&string6, 40) = addressOf(string7);
                        if (!string7) {
                            luaObject6 = nullptr;
                            returnBlock3 = string7;
                        }
                        else {
                            p3 = &string7->field_1;
                            luaObject3 = string7;
                            do {
                                words = luaObject3->words[0];
                                luaObject3 = advance(luaObject3, 1);
                            } while (u8(words) != 0);
                            luaObject6 = pointer<LuaObject>(s32(addressOf(luaObject3) - addressOf(p3)));
                            returnBlock3 = luaObject6;
                        }
                        do {
                            length4 = pointer<LuaObject>(string4.length);
                            if (luaObject6 == length4) {
                                allocateBlock2 = characters;
                                luaObject6 = length4;
                            }
                            else {
                                if (!luaObject6) {
                                    if (characters) {
                                        singleton7 = exe::SizedStoragePool_GetSingleton(0);
                                        returnBlock3 = exe::SizedStoragePool_ReturnBlock(singleton7, singleton7, characters, &length4->field_1, 1);
                                    }
                                    string4.characters.address = 0;
                                    string4.length = 0;
                                    break;
                                }
                                allocateBlock2 = exe::SizedStoragePool_AllocateBlock(exe::SizedStoragePool_GetSingleton(0), &luaObject6->field_1, 1);
                                if (!characters) {
                                    returnBlock3 = as<LuaObject>(allocateBlock2);
                                }
                                else {
                                    singleton5 = exe::SizedStoragePool_GetSingleton(0);
                                    returnBlock3 = exe::SizedStoragePool_ReturnBlock(singleton5, singleton5, characters, &length4->field_1, 1);
                                }
                                at<u8>(luaObject6, s32(addressOf(allocateBlock2))) = 0;
                                string7 = pointer<LuaObject>(at<s32>(&string6, 40));
                                string4.characters.address = addressOf(allocateBlock2);
                                string4.length = addressOf(luaObject6);
                            }
                            if (allocateBlock2) returnBlock3 = as<LuaObject>(std::memcpy(allocateBlock2, string7, addressOf(luaObject6)));
                        } while (false);
                        exe::LuaObject_Destruct(advance(&string6, 60), returnBlock3);
                        p16 = pointer<char>(at<s32>(&string6, 92));
                        if (!p16) p16 = pointer<char>(game::exe::var::data::data_F8C268);
                        at<float>(&string6, 164) = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string6, 132), advance(&string6, 60), p16));
                        exe::LuaObject_Destruct(advance(&string6, 60), 0);
                        p21 = pointer<char>(at<s32>(&string6, 100));
                        if (!p21) p21 = pointer<char>(game::exe::var::data::data_F8C268);
                        at<float>(&string6, 168) = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string6, 132), advance(&string6, 60), p21));
                        exe::LuaObject_Destruct(advance(&string6, 60), 0);
                        p23 = pointer<char>(at<s32>(&string6, 116));
                        if (!p23) p23 = pointer<char>(game::exe::var::data::data_F8C268);
                        at<float>(&string6, 40) = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string6, 132), advance(&string6, 60), p23));
                        exe::LuaObject_Destruct(advance(&string6, 60), 0);
                        value &= 0xFFFFFFu;
                    }
                    else {
                        at<s32>(&string6, 80) = 0;
                        at<s32>(&string6, 84) = 0;
                        exe::NativeString_Resize(advance(&string6, 80), 9, 1);
                        p10 = pointer<char>(at<s32>(&string6, 84));
                        value3 = at<s32>(&string6, 80);
                        if (p10) std::memcpy(p10, pointer<void>(kText_Foliage), u32(value3 + 1));
                        luaObject14 = pointer<LuaObject>(at<s32>(&string6, 16));
                        if (luaObject14) {
                            exe::NativeString_Resize(advance(&string6, 80), advance(luaObject14, value3), 1);
                            p10 = pointer<char>(at<s32>(&string6, 84));
                            std::memcpy(p10 + value3, pointer<void>(at<s32>(&string6, 20)), addressOf(luaObject14));
                            value3 = at<s32>(&string6, 80);
                        }
                        at<s32>(&string6, 152) = 0;
                        at<s32>(&string6, 156) = 0;
                        exe::NativeString_Resize(advance(&string6, 152), 40, 1);
                        p5 = pointer<char>(at<s32>(&string6, 156));
                        value2 = at<s32>(&string6, 152);
                        if (p5) std::memcpy(p5, pointer<void>(kText_se_modell_se_uptexture_nincs_megadva), u32(value2 + 1));
                        if (value2 != 0) {
                            exe::NativeString_Resize(advance(&string6, 80), value2 + value3, 1);
                            p10 = pointer<char>(at<s32>(&string6, 84));
                            std::memcpy(p10 + value3, p5, u32(value2));
                            value3 = at<s32>(&string6, 80);
                        }
                        if (p5) {
                            singleton6 = exe::SizedStoragePool_GetSingleton(0);
                            exe::SizedStoragePool_ReturnBlock(singleton6, singleton6, p5, value2 + 1, 1);
                        }
                        if (p10) {
                            singleton9 = exe::SizedStoragePool_GetSingleton(0);
                            exe::SizedStoragePool_ReturnBlock(singleton9, singleton9, p10, value3 + 1, 1);
                        }
                    }
                }
                p17 = pointer<char>(at<s32>(&string6, 48));
                if (!p17) p17 = pointer<char>(game::exe::var::data::data_F8C268);
                integer2 = exe::LuaObject_GetInteger(exe::LuaObject_GetByName(advance(&string6, 132), advance(&string6, 60), p17));
                exe::LuaObject_Destruct(advance(&string6, 60), integer2);
                if (value >> 24 == 0u) {
                    at<float>(&string3, 16) = at<float>(&string6, 40);
                    at<float>(&string3, 12) = at<float>(&string6, 168);
                    string3.length = 0;
                    at<float>(&string3, 8) = at<float>(&string6, 164);
                    string3.characters.address = 0;
                    if (&string3 != &string4) {
                        length10 = pointer<LuaObject>(string4.length);
                        exe::NativeString_Resize(&string3, length10, 1);
                        if (length10) std::memcpy(string3.characters.get(), string4.characters.get(), u32(string3.length));
                    }
                    string2.length = 0;
                    string2.characters.address = 0;
                    if (&string2 != &string5) {
                        length11 = pointer<LuaObject>(string5.length);
                        exe::NativeString_Resize(&string2, length11, 1);
                        if (length11) std::memcpy(string2.characters.get(), string5.characters.get(), u32(string2.length));
                    }
                    at<s32>(&string, 8) = 0;
                    string.construct(pointer<char>(game::exe::var::strings::empty));
                    length3 = pointer<LuaObject>(string2.length);
                    characters4 = string2.characters.get();
                    length5 = pointer<LuaObject>(string3.length);
                    characters5 = string3.characters.get();
                    luaObject4 = pointer<LuaObject>(at<s32>(&string3, 8));
                    p8 = pointer<char>(at<s32>(&string3, 12));
                    luaObject5 = pointer<LuaObject>(at<s32>(&string3, 16));
                    exe::function_AE7910(advance(&string6, 24), exe::FoliageTypeRecord_Construct(advance(&foliageTypeRecord, 48), 0, integer2, string.length, string.characters, at<s32>(&string, 8), length3, characters4, length5, characters5, luaObject4, p8, luaObject5));
                    foliageTypeRecord2 = advance(&foliageTypeRecord, 48);
                }
                else {
                    at<float>(&string3, 16) = 0.5f;
                    at<float>(&string3, 12) = 1.0f;
                    string3.length = 0;
                    at<float>(&string3, 8) = 1.0f;
                    string3.characters.address = 0;
                    exe::NativeString_Resize(&string3, 0, 1);
                    characters8 = string3.characters.get();
                    if (characters8) std::memcpy(characters8, pointer<void>(game::exe::var::strings::empty), u32(string3.length + 1));
                    string2.construct(pointer<char>(game::exe::var::strings::empty));
                    at<s32>(&string, 8) = at<s32>(&string6, 172);
                    string.length = 0;
                    string.characters.address = 0;
                    if (&string != advance(&string6, 8)) {
                        luaObject7 = pointer<LuaObject>(at<s32>(&string6, 8));
                        exe::NativeString_Resize(&string, luaObject7, 1);
                        if (luaObject7) std::memcpy(string.characters.get(), pointer<void>(at<s32>(&string6, 12)), u32(string.length));
                    }
                    length8 = pointer<LuaObject>(string2.length);
                    characters10 = string2.characters.get();
                    length9 = pointer<LuaObject>(string3.length);
                    characters11 = string3.characters.get();
                    luaObject9 = pointer<LuaObject>(at<s32>(&string3, 8));
                    p24 = pointer<char>(at<s32>(&string3, 12));
                    luaObject10 = pointer<LuaObject>(at<s32>(&string3, 16));
                    exe::function_AE7910(advance(&string6, 24), exe::FoliageTypeRecord_Construct(&foliageTypeRecord, 1, integer2, string.length, string.characters, at<s32>(&string, 8), length8, characters10, length9, characters11, luaObject9, p24, luaObject10));
                    foliageTypeRecord2 = &foliageTypeRecord;
                }
                exe::FoliageTypeRecord_Destroy(foliageTypeRecord2);
                ++value11;
                p27 = pointer<char>(at<s32>(&string6, 56));
            }
            string6.length = 0;
            string6.characters.address = 0;
            exe::NativeString_Resize(&string6, 9, 1);
            auto* characters12 = string6.characters.get();
            LuaObject* length12 = pointer<LuaObject>(string6.length);
            if (characters12) std::memcpy(characters12, pointer<void>(kText_Foliage), addressOf(&length12->field_1));
            LuaObject* luaObject17 = pointer<LuaObject>(at<s32>(&string6, 16));
            if (luaObject17) {
                exe::NativeString_Resize(&string6, advance(length12, s32(addressOf(luaObject17))), 1);
                characters12 = string6.characters.get();
                std::memcpy(advance(length12, s32(addressOf(characters12))), pointer<void>(at<s32>(&string6, 20)), addressOf(luaObject17));
                length12 = pointer<LuaObject>(string6.length);
            }
            at<s32>(&string6, 124) = 0;
            at<s32>(&string6, 128) = 0;
            exe::NativeString_Resize(advance(&string6, 124), 18, 1);
            char* p28 = pointer<char>(at<s32>(&string6, 128));
            const s32 value12 = at<s32>(&string6, 124);
            if (p28) std::memcpy(p28, pointer<void>(game::exe::var::rdata::rdata_D5D58C), u32(value12 + 1));
            if (value12 != 0) {
                exe::NativeString_Resize(&string6, advance(length12, value12), 1);
                characters12 = string6.characters.get();
                std::memcpy(advance(length12, s32(addressOf(characters12))), p28, u32(value12));
                length12 = pointer<LuaObject>(string6.length);
            }
            if (p28) {
                auto* singleton18 = exe::SizedStoragePool_GetSingleton(0);
                exe::SizedStoragePool_ReturnBlock(singleton18, singleton18, p28, value12 + 1, 1);
            }
            if (characters12) {
                auto* singleton19 = exe::SizedStoragePool_GetSingleton(0);
                exe::SizedStoragePool_ReturnBlock(singleton19, singleton19, characters12, &length12->field_1, 1);
            }
            exe::LuaObject_Destruct(advance(&string6, 132), exe::function_AE8430(at<s32>(&string6, 176), advance(&string6, 16)));
            const s32 value13 = at<s32>(&string6, 120) + 1;
            at<s32>(&string6, 120) = value13;
            isNil5 = exe::LuaObject_IsNil(exe::LuaObject_GetByIndex(&luaObject, advance(&string6, 60), value13));
            destruct = exe::LuaObject_Destruct(advance(&string6, 60), isNil5);
        } while (!isNil5);
    }
    FoliageTypeRecord* foliageTypeRecord5 = pointer<FoliageTypeRecord>(at<s32>(&string6, 28));
    if (foliageTypeRecord5) {
        FoliageTypeRecord* foliageTypeRecord6 = pointer<FoliageTypeRecord>(at<s32>(&string6, 32));
        if (foliageTypeRecord5 != foliageTypeRecord6) {
            do {
                exe::FoliageTypeRecord_Destroy(foliageTypeRecord5);
                foliageTypeRecord5 = advance(foliageTypeRecord5, 48);
            } while (foliageTypeRecord5 != foliageTypeRecord6);
            foliageTypeRecord5 = pointer<FoliageTypeRecord>(at<s32>(&string6, 28));
        }
        destruct = exe::free(foliageTypeRecord5);
    }
    char* p29 = pointer<char>(at<s32>(&string6, 20));
    at<s32>(&string6, 28) = 0;
    at<s32>(&string6, 32) = 0;
    at<s32>(&string6, 36) = 0;
    if (p29) {
        void* p30 = pointer<void>(at<s32>(&string6, 16) + 1);
        auto* singleton20 = exe::SizedStoragePool_GetSingleton(p29);
        destruct = exe::SizedStoragePool_ReturnBlock(singleton20, singleton20, p29, p30, 1);
    }
    exe::LuaObject_Destruct(&luaObject, destruct);
    exe::LuaStateOwner_Close(&foliageTypeRecord.field_60);
    advance(&string6, 8)->destroy();
    advance(&string6, 112)->destroy();
    advance(&string6, 96)->destroy();
    advance(&string6, 88)->destroy();
    string4.destroy();
    string5.destroy();
    advance(&string6, 104)->destroy();
    advance(&string6, 52)->destroy();
    advance(&string6, 44)->destroy();
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ocean::BSP_FoliageSystem_ParseTypeTable), "auto_scene", "FoliageSystem_ParseTypeTable", GAME_MEMBER(FoliageSystem_ParseTypeTable)},
};
extern "C" const x32::Fn k3a_00AE84E0 = GAME_MEMBER(FoliageSystem_ParseTypeTable); extern "C" void k3_00AE84E0(x32::Cpu& c) { k3a_00AE84E0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
