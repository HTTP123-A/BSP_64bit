// xmenu68f030f_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu68f030f_calls.h"

namespace game::xmenu68f030f {
namespace {
// 68F030
// to polish: 290 places without a name, block left with break, long
void AwardTracker_LoadHintDefinitions(AwardTracker* self, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    LuaObject& luaObject3 = argumentObject<LuaObject>(1);
    struct { String part; u8 rest[456]; } string_{};
    String& string = string_.part;
    exe::LuaObject_Construct(advance(&string, 424));
    LuaObject luaObject2{};
    exe::LuaObject_Construct(&luaObject2);
    exe::LuaObject_IterateFirst(&luaObject3, advance(&string, 424), &luaObject2);
    Object_5* isUnbound = pointer<Object_5>(exe::LuaObject_IsUnbound(advance(&string, 424)));
    LuaObject luaObject{};
    if (u8(addressOf(isUnbound)) == 0) {
        at<s32>(&string, 44) = addressOf(&self->field_30);
        u32 value = 0u;
        char* p{};
        Object_5* returnBlock{};
        s32 value_0{};
        s32 value_02{};
        s32 value_03{};
        Object_5* returnBlock2{};
        char* p2{};
        Object_5* length2{};
        Object_5* returnBlock3{};
        char* p3{};
        Object_7* string2{};
        char* p4{};
        Object_5* object4{};
        s32 stricmp{};
        Object_5* object5{};
        char* singleton{};
        Object_5* object6{};
        LuaObject* byName{};
        char* singleton2{};
        Object_7* string3{};
        char* p5{};
        LuaObject* byName2{};
        LuaObject* byName3{};
        char* singleton3{};
        char* allocateBlock{};
        char* allocateBlock2{};
        char* allocateBlock3{};
        s32 value2{};
        Object_7* string4{};
        void* p6{};
        Object_7* object7{};
        void* p7{};
        void* p8{};
        Object_5* returnBlock4{};
        Object_7* string5{};
        Object_7* object8{};
        Object_7* object9{};
        Object_5* returnBlock5{};
        s32 value_04{};
        char* p9{};
        char* p10{};
        s32 value_05{};
        Object_5* returnBlock6{};
        s32 value_06{};
        char* p11{};
        Object_5* returnBlock7{};
        Object_7* string6{};
        LuaObject* byName4{};
        Object_5* object10{};
        char* p12{};
        char* p13{};
        LuaObject* byName5{};
        Object_5* object11{};
        Object_7* string7{};
        char* p14{};
        Object_5* object12{};
        LuaObject* byName6{};
        char* singleton4{};
        char* singleton5{};
        LuaObject* byName7{};
        char* singleton6{};
        char* allocateBlock4{};
        LuaObject* byName8{};
        void* p15{};
        char* allocateBlock5{};
        Object_7* object13{};
        char* allocateBlock6{};
        Object_7* string8{};
        void* p16{};
        void* p17{};
        Object_7* object14{};
        void* p18{};
        Object_7* object15{};
        s32 value_07{};
        Object_7* object16{};
        void* p19{};
        Object_5* returnBlock8{};
        Object_7* object17{};
        s32 value_08{};
        char* p20{};
        s32 value_09{};
        Object_5* returnBlock9{};
        HintDefinition* hintDefinition{};
        s32 value_010{};
        Object_5* returnBlock10{};
        Object_7* string9{};
        char* p21{};
        Object_5* object18{};
        char* p22{};
        LuaObject* byName9{};
        s32 value_011{};
        Object_5* object19{};
        char* p23{};
        Object_5* object20{};
        LuaObject* byName10{};
        Object_5* object21{};
        LuaObject* byName11{};
        char* p24{};
        char* singleton7{};
        char* p25{};
        char* allocateBlock7{};
        Object_5* object22{};
        char* singleton8{};
        Object_7* string10{};
        char* singleton9{};
        char* allocateBlock8{};
        void* p26{};
        Object_7* object23{};
        char* allocateBlock9{};
        char* allocateBlock10{};
        void* p27{};
        char* allocateBlock11{};
        Object_7* object24{};
        void* p28{};
        Object_7* string11{};
        Object_7* object25{};
        s32 value_012{};
        char* p29{};
        s32 value_013{};
        Object_7* string12{};
        s32 value_014{};
        Object_5* returnBlock11{};
        char* p30{};
        Object_5* returnBlock12{};
        Object_5* object26{};
        char* p31{};
        char* p32{};
        Object_5* returnBlock13{};
        char* characters{};
        char* p33{};
        Object_5* object27{};
        Object_7* string13{};
        Object_5* object28{};
        LuaObject* byName12{};
        char* singleton10{};
        char* p34{};
        LuaObject* byName13{};
        char* allocateBlock12{};
        char* p35{};
        char* p36{};
        LuaObject* byName14{};
        char* singleton11{};
        char* characters2{};
        Object_7* string14{};
        Object_2* object29{};
        char* singleton12{};
        char* allocateBlock13{};
        char* singleton13{};
        char* singleton14{};
        char* allocateBlock14{};
        Object_9* result{};
        void* p37{};
        void* p38{};
        Object_7* object2{};
        Object_9* child_4{};
        Object_7* string15{};
        Object_7* object{};
        void* p39{};
        Object_5* returnBlock14{};
        Object_7* object3{};
        char* p40{};
        do {
            auto* string16 = exe::LuaObject_GetString(exe::LuaObject_GetByName(&luaObject2, &luaObject, kText_id));
            at<s32>(&string, 56) = 0;
            at<s32>(&string, 60) = 0;
            exe::NativeString_Resize(advance(&string, 56), s32(std::strlen(as<char>(string16))), 1);
            char* p41 = pointer<char>(at<s32>(&string, 60));
            const s32 value3 = at<s32>(&string, 56);
            if (p41) std::memcpy(p41, string16, u32(value3 + 1));
            do {
                object29 = pointer<Object_2>(at<s32>(&string, 44));
                checked::checkIterator(object29 != nullptr);
                result = exe::function_5FD0C0(object29, advance(&string, 56));
                at<s32>(&string, 412) = addressOf(result);
                checked::checkIterator(object29 != nullptr);
                child_4 = object29->field_4.get();
                at<s32>(&string, 408) = addressOf(object29);
                if (result != child_4) {
                    if (value3 == 0) {
                        stricmp = result->field_C != 0 ? -1 : 0;
                    }
                    else {
                        if (result->field_C == 0) {
                            returnBlock6 = as<Object_5>(advance(&string, 408));
                            break;
                        }
                        stricmp = exe::stricmp(p41, result->field_10);
                    }
                    if (stricmp >= 0) {
                        returnBlock6 = as<Object_5>(advance(&string, 408));
                        break;
                    }
                }
                at<s32>(&string, 420) = object29->field_4.address;
                at<s32>(&string, 416) = addressOf(object29);
                returnBlock6 = as<Object_5>(advance(&string, 416));
            } while (false);
            char* p42 = pointer<char>(at<s32>(returnBlock6, 0));
            at<s32>(&string, 88) = part<s32>(returnBlock6->items_1, 3);
            checked::checkIteratorOwner(addressOf(p42), addressOf(object29));
            if (p41) {
                auto* singleton15 = exe::SizedStoragePool_GetSingleton(p42);
                returnBlock6 = exe::SizedStoragePool_ReturnBlock(singleton15, singleton15, p41, value3 + 1, 1);
            }
            do {
                exe::LuaObject_Destruct(&luaObject, returnBlock6);
                exe::function_5FD650(advance(&string, 92));
                if (exe::LuaObject_IsNil(exe::LuaObject_GetByName(&luaObject2, advance(&string, 24), kText_Title)) == 0) {
                    byName7 = exe::LuaObject_GetByName(&luaObject2, &luaObject, kText_Title);
                    value |= 1;
                    string11 = exe::LuaObject_GetString(byName7);
                    if (!string11) {
                        object21 = nullptr;
                        break;
                    }
                }
                else {
                    string11 = pointer<Object_7>(game::exe::var::strings::empty);
                }
                p18 = &string11->field_1;
                object16 = string11;
                do {
                    value_010 = object16->field_0;
                    object16 = advance(object16, 1);
                } while (u8(value_010) != 0);
                object21 = pointer<Object_5>(s32(addressOf(object16) - addressOf(p18)));
            } while (false);
            do {
                returnBlock3 = pointer<Object_5>(at<s32>(&string, 92));
                if (object21 != returnBlock3) {
                    if (!object21) {
                        p36 = pointer<char>(at<s32>(&string, 96));
                        if (p36) {
                            singleton13 = exe::SizedStoragePool_GetSingleton(p36);
                            returnBlock3 = exe::SizedStoragePool_ReturnBlock(singleton13, singleton13, p36, as<Object_6>(returnBlock3->items_1), 1);
                        }
                        at<s32>(&string, 96) = 0;
                        at<s32>(&string, 92) = 0;
                        break;
                    }
                    allocateBlock10 = exe::SizedStoragePool_AllocateBlock(exe::SizedStoragePool_GetSingleton(0), as<Object_6>(object21->items_1), 1);
                    advance(&string, 92)->destroy();
                    at<s32>(&string, 92) = addressOf(object21);
                    at<s32>(&string, 96) = addressOf(allocateBlock10);
                    allocateBlock10[s32(addressOf(object21))] = 0;
                    returnBlock3 = pointer<Object_5>(at<s32>(&string, 92));
                }
                p32 = pointer<char>(at<s32>(&string, 96));
                if (p32) returnBlock3 = as<Object_5>(std::memcpy(p32, string11, addressOf(returnBlock3)));
            } while (false);
            if (value & 1) {
                value &= 0xFFFFFFFEu;
                returnBlock3 = exe::LuaObject_Destruct(&luaObject, returnBlock3);
            }
            do {
                exe::LuaObject_Destruct(advance(&string, 24), returnBlock3);
                if (exe::LuaObject_IsNil(exe::LuaObject_GetByName(&luaObject2, advance(&string, 24), kText_Description)) == 0) {
                    byName3 = exe::LuaObject_GetByName(&luaObject2, &luaObject, kText_Description);
                    value |= 2;
                    string13 = exe::LuaObject_GetString(byName3);
                    if (!string13) {
                        object12 = nullptr;
                        break;
                    }
                }
                else {
                    string13 = pointer<Object_7>(game::exe::var::strings::empty);
                }
                p8 = &string13->field_1;
                object9 = string13;
                do {
                    value_06 = object9->field_0;
                    object9 = advance(object9, 1);
                } while (u8(value_06) != 0);
                object12 = pointer<Object_5>(s32(addressOf(object9) - addressOf(p8)));
            } while (false);
            do {
                returnBlock13 = pointer<Object_5>(at<s32>(&string, 108));
                if (object12 != returnBlock13) {
                    if (!object12) {
                        p25 = pointer<char>(at<s32>(&string, 112));
                        if (p25) {
                            singleton9 = exe::SizedStoragePool_GetSingleton(p25);
                            returnBlock13 = exe::SizedStoragePool_ReturnBlock(singleton9, singleton9, p25, as<Object_6>(returnBlock13->items_1), 1);
                        }
                        at<s32>(&string, 112) = 0;
                        at<s32>(&string, 108) = 0;
                        break;
                    }
                    allocateBlock6 = exe::SizedStoragePool_AllocateBlock(exe::SizedStoragePool_GetSingleton(0), as<Object_6>(object12->items_1), 1);
                    advance(&string, 108)->destroy();
                    at<s32>(&string, 108) = addressOf(object12);
                    at<s32>(&string, 112) = addressOf(allocateBlock6);
                    allocateBlock6[s32(addressOf(object12))] = 0;
                    returnBlock13 = pointer<Object_5>(at<s32>(&string, 108));
                }
                p22 = pointer<char>(at<s32>(&string, 112));
                if (p22) returnBlock13 = as<Object_5>(std::memcpy(p22, string13, addressOf(returnBlock13)));
            } while (false);
            if (value & 2) {
                value &= 0xFFFFFFFDu;
                returnBlock13 = exe::LuaObject_Destruct(&luaObject, returnBlock13);
            }
            do {
                exe::LuaObject_Destruct(advance(&string, 24), returnBlock13);
                if (exe::LuaObject_IsNil(exe::LuaObject_GetByName(&luaObject2, advance(&string, 24), kText_LuaCommand)) == 0) {
                    byName14 = exe::LuaObject_GetByName(&luaObject2, &luaObject, kText_LuaCommand);
                    value |= 4;
                    string15 = exe::LuaObject_GetString(byName14);
                    if (!string15) {
                        object6 = nullptr;
                        break;
                    }
                }
                else {
                    string15 = pointer<Object_7>(game::exe::var::strings::empty);
                }
                p39 = &string15->field_1;
                object3 = string15;
                do {
                    value_03 = object3->field_0;
                    object3 = advance(object3, 1);
                } while (u8(value_03) != 0);
                object6 = pointer<Object_5>(s32(addressOf(object3) - addressOf(p39)));
            } while (false);
            do {
                returnBlock10 = pointer<Object_5>(at<s32>(&string, 116));
                if (object6 != returnBlock10) {
                    if (!object6) {
                        p14 = pointer<char>(at<s32>(&string, 120));
                        if (p14) {
                            singleton6 = exe::SizedStoragePool_GetSingleton(p14);
                            returnBlock10 = exe::SizedStoragePool_ReturnBlock(singleton6, singleton6, p14, as<Object_6>(returnBlock10->items_1), 1);
                        }
                        at<s32>(&string, 120) = 0;
                        at<s32>(&string, 116) = 0;
                        break;
                    }
                    allocateBlock3 = exe::SizedStoragePool_AllocateBlock(exe::SizedStoragePool_GetSingleton(0), as<Object_6>(object6->items_1), 1);
                    advance(&string, 116)->destroy();
                    at<s32>(&string, 116) = addressOf(object6);
                    at<s32>(&string, 120) = addressOf(allocateBlock3);
                    allocateBlock3[s32(addressOf(object6))] = 0;
                    returnBlock10 = pointer<Object_5>(at<s32>(&string, 116));
                }
                p11 = pointer<char>(at<s32>(&string, 120));
                if (p11) returnBlock10 = as<Object_5>(std::memcpy(p11, string15, addressOf(returnBlock10)));
            } while (false);
            if (value & 4) {
                value &= 0xFFFFFFFBu;
                returnBlock10 = exe::LuaObject_Destruct(&luaObject, returnBlock10);
            }
            do {
                exe::LuaObject_Destruct(advance(&string, 24), returnBlock10);
                if (exe::LuaObject_IsNil(exe::LuaObject_GetByName(&luaObject2, advance(&string, 24), kText_AlliedTitle)) == 0) {
                    byName11 = exe::LuaObject_GetByName(&luaObject2, &luaObject, kText_AlliedTitle);
                    value |= 8;
                    string2 = exe::LuaObject_GetString(byName11);
                    if (!string2) {
                        object28 = nullptr;
                        break;
                    }
                }
                else {
                    string2 = pointer<Object_7>(game::exe::var::strings::empty);
                }
                p28 = &string2->field_1;
                object25 = string2;
                do {
                    value_014 = object25->field_0;
                    object25 = advance(object25, 1);
                } while (u8(value_014) != 0);
                object28 = pointer<Object_5>(s32(addressOf(object25) - addressOf(p28)));
            } while (false);
            do {
                returnBlock7 = pointer<Object_5>(at<s32>(&string, 124));
                if (object28 != returnBlock7) {
                    if (!object28) {
                        p5 = pointer<char>(at<s32>(&string, 128));
                        if (p5) {
                            singleton3 = exe::SizedStoragePool_GetSingleton(p5);
                            returnBlock7 = exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, p5, as<Object_6>(returnBlock7->items_1), 1);
                        }
                        at<s32>(&string, 128) = 0;
                        at<s32>(&string, 124) = 0;
                        break;
                    }
                    allocateBlock14 = exe::SizedStoragePool_AllocateBlock(exe::SizedStoragePool_GetSingleton(0), as<Object_6>(object28->items_1), 1);
                    advance(&string, 124)->destroy();
                    at<s32>(&string, 124) = addressOf(object28);
                    at<s32>(&string, 128) = addressOf(allocateBlock14);
                    allocateBlock14[s32(addressOf(object28))] = 0;
                    returnBlock7 = pointer<Object_5>(at<s32>(&string, 124));
                }
                p2 = pointer<char>(at<s32>(&string, 128));
                if (p2) returnBlock7 = as<Object_5>(std::memcpy(p2, string2, addressOf(returnBlock7)));
            } while (false);
            if (value & 8) {
                value &= 0xFFFFFFF7u;
                returnBlock7 = exe::LuaObject_Destruct(&luaObject, returnBlock7);
            }
            do {
                exe::LuaObject_Destruct(advance(&string, 24), returnBlock7);
                if (exe::LuaObject_IsNil(exe::LuaObject_GetByName(&luaObject2, advance(&string, 24), kText_AlliedLuaCommand)) == 0) {
                    byName6 = exe::LuaObject_GetByName(&luaObject2, &luaObject, kText_AlliedLuaCommand);
                    value |= 0x10u;
                    string4 = exe::LuaObject_GetString(byName6);
                    if (!string4) {
                        object20 = nullptr;
                        break;
                    }
                }
                else {
                    string4 = pointer<Object_7>(game::exe::var::strings::empty);
                }
                p17 = &string4->field_1;
                object15 = string4;
                do {
                    value_09 = object15->field_0;
                    object15 = advance(object15, 1);
                } while (u8(value_09) != 0);
                object20 = pointer<Object_5>(s32(addressOf(object15) - addressOf(p17)));
            } while (false);
            do {
                returnBlock2 = pointer<Object_5>(at<s32>(&string, 132));
                if (object20 != returnBlock2) {
                    if (!object20) {
                        p35 = pointer<char>(at<s32>(&string, 136));
                        if (p35) {
                            singleton12 = exe::SizedStoragePool_GetSingleton(p35);
                            returnBlock2 = exe::SizedStoragePool_ReturnBlock(singleton12, singleton12, p35, as<Object_6>(returnBlock2->items_1), 1);
                        }
                        at<s32>(&string, 136) = 0;
                        at<s32>(&string, 132) = 0;
                        break;
                    }
                    allocateBlock9 = exe::SizedStoragePool_AllocateBlock(exe::SizedStoragePool_GetSingleton(0), as<Object_6>(object20->items_1), 1);
                    advance(&string, 132)->destroy();
                    at<s32>(&string, 132) = addressOf(object20);
                    at<s32>(&string, 136) = addressOf(allocateBlock9);
                    allocateBlock9[s32(addressOf(object20))] = 0;
                    returnBlock2 = pointer<Object_5>(at<s32>(&string, 132));
                }
                p31 = pointer<char>(at<s32>(&string, 136));
                if (p31) returnBlock2 = as<Object_5>(std::memcpy(p31, string4, addressOf(returnBlock2)));
            } while (false);
            if (value & 0x10u) {
                value &= 0xFFFFFFEFu;
                returnBlock2 = exe::LuaObject_Destruct(&luaObject, returnBlock2);
            }
            do {
                exe::LuaObject_Destruct(advance(&string, 24), returnBlock2);
                if (exe::LuaObject_IsNil(exe::LuaObject_GetByName(&luaObject2, advance(&string, 24), kText_AlliedDescription)) == 0) {
                    byName = exe::LuaObject_GetByName(&luaObject2, &luaObject, kText_AlliedDescription);
                    value |= 0x20u;
                    string6 = exe::LuaObject_GetString(byName);
                    if (!string6) {
                        object10 = nullptr;
                        break;
                    }
                }
                else {
                    string6 = pointer<Object_7>(game::exe::var::strings::empty);
                }
                p6 = &string6->field_1;
                object7 = string6;
                do {
                    value_04 = object7->field_0;
                    object7 = advance(object7, 1);
                } while (u8(value_04) != 0);
                object10 = pointer<Object_5>(s32(addressOf(object7) - addressOf(p6)));
            } while (false);
            do {
                returnBlock11 = pointer<Object_5>(at<s32>(&string, 140));
                if (object10 != returnBlock11) {
                    if (!object10) {
                        p23 = pointer<char>(at<s32>(&string, 144));
                        if (p23) {
                            singleton7 = exe::SizedStoragePool_GetSingleton(p23);
                            returnBlock11 = exe::SizedStoragePool_ReturnBlock(singleton7, singleton7, p23, as<Object_6>(returnBlock11->items_1), 1);
                        }
                        at<s32>(&string, 144) = 0;
                        at<s32>(&string, 140) = 0;
                        break;
                    }
                    allocateBlock4 = exe::SizedStoragePool_AllocateBlock(exe::SizedStoragePool_GetSingleton(0), as<Object_6>(object10->items_1), 1);
                    advance(&string, 140)->destroy();
                    at<s32>(&string, 140) = addressOf(object10);
                    at<s32>(&string, 144) = addressOf(allocateBlock4);
                    allocateBlock4[s32(addressOf(object10))] = 0;
                    returnBlock11 = pointer<Object_5>(at<s32>(&string, 140));
                }
                p20 = pointer<char>(at<s32>(&string, 144));
                if (p20) returnBlock11 = as<Object_5>(std::memcpy(p20, string6, addressOf(returnBlock11)));
            } while (false);
            if (value & 0x20u) {
                value &= 0xFFFFFFDFu;
                returnBlock11 = exe::LuaObject_Destruct(&luaObject, returnBlock11);
            }
            do {
                exe::LuaObject_Destruct(advance(&string, 24), returnBlock11);
                if (exe::LuaObject_IsNil(exe::LuaObject_GetByName(&luaObject2, advance(&string, 24), kText_JapaneseTitle)) == 0) {
                    byName12 = exe::LuaObject_GetByName(&luaObject2, &luaObject, kText_JapaneseTitle);
                    value |= 0x40u;
                    string8 = exe::LuaObject_GetString(byName12);
                    if (!string8) {
                        object5 = nullptr;
                        break;
                    }
                }
                else {
                    string8 = pointer<Object_7>(game::exe::var::strings::empty);
                }
                p37 = &string8->field_1;
                object2 = string8;
                do {
                    value_02 = object2->field_0;
                    object2 = advance(object2, 1);
                } while (u8(value_02) != 0);
                object5 = pointer<Object_5>(s32(addressOf(object2) - addressOf(p37)));
            } while (false);
            do {
                returnBlock9 = pointer<Object_5>(at<s32>(&string, 148));
                if (object5 != returnBlock9) {
                    if (!object5) {
                        p13 = pointer<char>(at<s32>(&string, 152));
                        if (p13) {
                            singleton5 = exe::SizedStoragePool_GetSingleton(p13);
                            returnBlock9 = exe::SizedStoragePool_ReturnBlock(singleton5, singleton5, p13, as<Object_6>(returnBlock9->items_1), 1);
                        }
                        at<s32>(&string, 152) = 0;
                        at<s32>(&string, 148) = 0;
                        break;
                    }
                    allocateBlock2 = exe::SizedStoragePool_AllocateBlock(exe::SizedStoragePool_GetSingleton(0), as<Object_6>(object5->items_1), 1);
                    advance(&string, 148)->destroy();
                    at<s32>(&string, 148) = addressOf(object5);
                    at<s32>(&string, 152) = addressOf(allocateBlock2);
                    allocateBlock2[s32(addressOf(object5))] = 0;
                    returnBlock9 = pointer<Object_5>(at<s32>(&string, 148));
                }
                p10 = pointer<char>(at<s32>(&string, 152));
                if (p10) returnBlock9 = as<Object_5>(std::memcpy(p10, string8, addressOf(returnBlock9)));
            } while (false);
            if (value & 0x40u) {
                value &= 0xFFFFFFBFu;
                returnBlock9 = exe::LuaObject_Destruct(&luaObject, returnBlock9);
            }
            do {
                exe::LuaObject_Destruct(advance(&string, 24), returnBlock9);
                if (exe::LuaObject_IsNil(exe::LuaObject_GetByName(&luaObject2, advance(&string, 24), kText_JapaneseLuaCommand)) == 0) {
                    byName10 = exe::LuaObject_GetByName(&luaObject2, &luaObject, kText_JapaneseLuaCommand);
                    value |= 0x80u;
                    string9 = exe::LuaObject_GetString(byName10);
                    if (!string9) {
                        object27 = nullptr;
                        break;
                    }
                }
                else {
                    string9 = pointer<Object_7>(game::exe::var::strings::empty);
                }
                p27 = &string9->field_1;
                object24 = string9;
                do {
                    value_013 = object24->field_0;
                    object24 = advance(object24, 1);
                } while (u8(value_013) != 0);
                object27 = pointer<Object_5>(s32(addressOf(object24) - addressOf(p27)));
            } while (false);
            do {
                returnBlock5 = pointer<Object_5>(at<s32>(&string, 156));
                if (object27 != returnBlock5) {
                    if (!object27) {
                        p4 = pointer<char>(at<s32>(&string, 160));
                        if (p4) {
                            singleton2 = exe::SizedStoragePool_GetSingleton(p4);
                            returnBlock5 = exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, p4, as<Object_6>(returnBlock5->items_1), 1);
                        }
                        at<s32>(&string, 160) = 0;
                        at<s32>(&string, 156) = 0;
                        break;
                    }
                    allocateBlock13 = exe::SizedStoragePool_AllocateBlock(exe::SizedStoragePool_GetSingleton(0), as<Object_6>(object27->items_1), 1);
                    advance(&string, 156)->destroy();
                    at<s32>(&string, 160) = addressOf(allocateBlock13);
                    at<s32>(&string, 156) = addressOf(object27);
                    allocateBlock13[s32(addressOf(object27))] = 0;
                    returnBlock5 = pointer<Object_5>(at<s32>(&string, 156));
                }
                p = pointer<char>(at<s32>(&string, 160));
                if (p) returnBlock5 = as<Object_5>(std::memcpy(p, string9, addressOf(returnBlock5)));
            } while (false);
            if (value & 0x80u) {
                value &= 0xFFFFFF7Fu;
                returnBlock5 = exe::LuaObject_Destruct(&luaObject, returnBlock5);
            }
            do {
                exe::LuaObject_Destruct(advance(&string, 24), returnBlock5);
                if (exe::LuaObject_IsNil(exe::LuaObject_GetByName(&luaObject2, advance(&string, 24), kText_JapaneseDescription)) == 0) {
                    byName4 = exe::LuaObject_GetByName(&luaObject2, &luaObject, kText_JapaneseDescription);
                    value |= 0x100u;
                    string10 = exe::LuaObject_GetString(byName4);
                    if (!string10) {
                        object18 = nullptr;
                        break;
                    }
                }
                else {
                    string10 = pointer<Object_7>(game::exe::var::strings::empty);
                }
                p15 = &string10->field_1;
                object13 = string10;
                do {
                    value_07 = object13->field_0;
                    object13 = advance(object13, 1);
                } while (u8(value_07) != 0);
                object18 = pointer<Object_5>(s32(addressOf(object13) - addressOf(p15)));
            } while (false);
            do {
                returnBlock14 = pointer<Object_5>(at<s32>(&string, 164));
                if (object18 != returnBlock14) {
                    if (!object18) {
                        p33 = pointer<char>(at<s32>(&string, 168));
                        if (p33) {
                            singleton10 = exe::SizedStoragePool_GetSingleton(p33);
                            returnBlock14 = exe::SizedStoragePool_ReturnBlock(singleton10, singleton10, p33, as<Object_6>(returnBlock14->items_1), 1);
                        }
                        at<s32>(&string, 168) = 0;
                        at<s32>(&string, 164) = 0;
                        break;
                    }
                    allocateBlock7 = exe::SizedStoragePool_AllocateBlock(exe::SizedStoragePool_GetSingleton(0), as<Object_6>(object18->items_1), 1);
                    advance(&string, 164)->destroy();
                    at<s32>(&string, 168) = addressOf(allocateBlock7);
                    at<s32>(&string, 164) = addressOf(object18);
                    allocateBlock7[s32(addressOf(object18))] = 0;
                    returnBlock14 = pointer<Object_5>(at<s32>(&string, 164));
                }
                p29 = pointer<char>(at<s32>(&string, 168));
                if (p29) returnBlock14 = as<Object_5>(std::memcpy(p29, string10, addressOf(returnBlock14)));
            } while (false);
            if (value & 0x100u) {
                value &= 0xFFFFFEFFu;
                returnBlock14 = exe::LuaObject_Destruct(&luaObject, returnBlock14);
            }
            exe::LuaObject_Destruct(advance(&string, 24), returnBlock14);
            Object_5* isNil = pointer<Object_5>(exe::LuaObject_IsNil(exe::LuaObject_GetByName(&luaObject2, advance(&string, 24), kText_critical)));
            if (u8(addressOf(isNil)) == 0) {
                auto* byName15 = exe::LuaObject_GetByName(&luaObject2, &luaObject, kText_critical);
                value |= 0x200u;
                isNil = pointer<Object_5>(exe::LuaObject_GetBoolean(byName15));
                at<u8>(&string, 368) = addressOf(isNil);
            }
            else {
                at<u8>(&string, 368) = 0;
            }
            if (value & 0x200u) {
                value &= 0xFFFFFDFFu;
                isNil = exe::LuaObject_Destruct(&luaObject, isNil);
            }
            do {
                exe::LuaObject_Destruct(advance(&string, 24), isNil);
                at<u8>(&string, 172) = luaObject3.owned;
                if (exe::LuaObject_IsNil(exe::LuaObject_GetByName(&luaObject2, advance(&string, 24), kText_storingrule)) == 0) {
                    byName5 = exe::LuaObject_GetByName(&luaObject2, &luaObject, kText_storingrule);
                    value |= 0x400u;
                    string12 = exe::LuaObject_GetString(byName5);
                    if (!string12) {
                        object19 = nullptr;
                        break;
                    }
                }
                else {
                    string12 = pointer<Object_7>(kText_repeatable);
                }
                p16 = &string12->field_1;
                object14 = string12;
                do {
                    value_08 = object14->field_0;
                    object14 = advance(object14, 1);
                } while (u8(value_08) != 0);
                object19 = pointer<Object_5>(s32(addressOf(object14) - addressOf(p16)));
            } while (false);
            do {
                returnBlock = pointer<Object_5>(at<s32>(&string, 372));
                if (object19 != returnBlock) {
                    if (!object19) {
                        p34 = pointer<char>(at<s32>(&string, 376));
                        if (p34) {
                            singleton11 = exe::SizedStoragePool_GetSingleton(p34);
                            returnBlock = exe::SizedStoragePool_ReturnBlock(singleton11, singleton11, p34, as<Object_6>(returnBlock->items_1), 1);
                        }
                        at<s32>(&string, 376) = 0;
                        at<s32>(&string, 372) = 0;
                        break;
                    }
                    allocateBlock8 = exe::SizedStoragePool_AllocateBlock(exe::SizedStoragePool_GetSingleton(0), as<Object_6>(object19->items_1), 1);
                    advance(&string, 372)->destroy();
                    at<s32>(&string, 376) = addressOf(allocateBlock8);
                    at<s32>(&string, 372) = addressOf(object19);
                    allocateBlock8[s32(addressOf(object19))] = 0;
                    returnBlock = pointer<Object_5>(at<s32>(&string, 372));
                }
                p30 = pointer<char>(at<s32>(&string, 376));
                if (p30) returnBlock = as<Object_5>(std::memcpy(p30, string12, addressOf(returnBlock)));
            } while (false);
            if (value & 0x400u) {
                value &= 0xFFFFFBFFu;
                returnBlock = exe::LuaObject_Destruct(&luaObject, returnBlock);
            }
            exe::LuaObject_Destruct(advance(&string, 24), returnBlock);
            Object_5* isNil2 = pointer<Object_5>(exe::LuaObject_IsNil(exe::LuaObject_GetByName(&luaObject2, advance(&string, 24), kText_cooldowntime)));
            if (u8(addressOf(isNil2)) == 0) {
                auto* byName16 = exe::LuaObject_GetByName(&luaObject2, &luaObject, kText_cooldowntime);
                value |= 0x800u;
                isNil2 = exe::LuaObject_GetInteger(byName16);
                at<s32>(&string, 380) = addressOf(isNil2);
            }
            else {
                at<s32>(&string, 380) = 0;
            }
            if (value & 0x800u) {
                value &= 0xFFFFF7FFu;
                isNil2 = exe::LuaObject_Destruct(&luaObject, isNil2);
            }
            exe::LuaObject_Destruct(advance(&string, 24), isNil2);
            Object_5* isNil3 = pointer<Object_5>(exe::LuaObject_IsNil(exe::LuaObject_GetByName(&luaObject2, advance(&string, 24), kText_duration)));
            if (u8(addressOf(isNil3)) == 0) {
                auto* byName17 = exe::LuaObject_GetByName(&luaObject2, &luaObject, kText_duration);
                value |= 0x1000u;
                isNil3 = exe::LuaObject_GetInteger(byName17);
                at<s32>(&string, 384) = addressOf(isNil3);
            }
            else {
                at<s32>(&string, 384) = 12;
            }
            if (value & 0x1000u) {
                value &= 0xFFFFEFFFu;
                isNil3 = exe::LuaObject_Destruct(&luaObject, isNil3);
            }
            do {
                exe::LuaObject_Destruct(advance(&string, 24), isNil3);
                if (exe::LuaObject_IsNil(exe::LuaObject_GetByName(&luaObject2, advance(&string, 24), kText_Type)) == 0) {
                    byName9 = exe::LuaObject_GetByName(&luaObject2, &luaObject, kText_Type);
                    value |= 0x2000u;
                    string14 = exe::LuaObject_GetString(byName9);
                    if (!string14) {
                        object26 = nullptr;
                        break;
                    }
                }
                else {
                    string14 = pointer<Object_7>(kText_hints_gameplay_general_hint);
                }
                p26 = &string14->field_1;
                object23 = string14;
                do {
                    value_012 = object23->field_0;
                    object23 = advance(object23, 1);
                } while (u8(value_012) != 0);
                object26 = pointer<Object_5>(s32(addressOf(object23) - addressOf(p26)));
            } while (false);
            do {
                returnBlock4 = pointer<Object_5>(at<s32>(&string, 100));
                if (object26 != returnBlock4) {
                    if (!object26) {
                        p3 = pointer<char>(at<s32>(&string, 104));
                        if (p3) {
                            singleton = exe::SizedStoragePool_GetSingleton(p3);
                            returnBlock4 = exe::SizedStoragePool_ReturnBlock(singleton, singleton, p3, as<Object_6>(returnBlock4->items_1), 1);
                        }
                        at<s32>(&string, 104) = 0;
                        at<s32>(&string, 100) = 0;
                        break;
                    }
                    allocateBlock12 = exe::SizedStoragePool_AllocateBlock(exe::SizedStoragePool_GetSingleton(0), as<Object_6>(object26->items_1), 1);
                    advance(&string, 100)->destroy();
                    at<s32>(&string, 104) = addressOf(allocateBlock12);
                    at<s32>(&string, 100) = addressOf(object26);
                    allocateBlock12[s32(addressOf(object26))] = 0;
                    returnBlock4 = pointer<Object_5>(at<s32>(&string, 100));
                }
                p40 = pointer<char>(at<s32>(&string, 104));
                if (p40) returnBlock4 = as<Object_5>(std::memcpy(p40, string14, addressOf(returnBlock4)));
            } while (false);
            if (value & 0x2000u) {
                value &= 0xFFFFDFFFu;
                returnBlock4 = exe::LuaObject_Destruct(&luaObject, returnBlock4);
            }
            exe::LuaObject_Destruct(advance(&string, 24), returnBlock4);
            Object_5* isNil4 = pointer<Object_5>(exe::LuaObject_IsNil(exe::LuaObject_GetByName(&luaObject2, advance(&string, 24), kText_hidden)));
            if (u8(addressOf(isNil4)) == 0) {
                auto* byName18 = exe::LuaObject_GetByName(&luaObject2, &luaObject, kText_hidden);
                value |= 0x4000u;
                isNil4 = pointer<Object_5>(exe::LuaObject_GetBoolean(byName18));
                at<u8>(&string, 369) = addressOf(isNil4);
            }
            else {
                at<u8>(&string, 369) = 0;
            }
            if (value & 0x4000u) {
                value &= 0xFFFFBFFFu;
                isNil4 = exe::LuaObject_Destruct(&luaObject, isNil4);
            }
            exe::LuaObject_Destruct(advance(&string, 24), isNil4);
            Object_5* isNil5 = pointer<Object_5>(exe::LuaObject_IsNil(exe::LuaObject_GetByName(&luaObject2, advance(&string, 24), kText_missionspecific)));
            if (u8(addressOf(isNil5)) == 0) {
                auto* byName19 = exe::LuaObject_GetByName(&luaObject2, &luaObject, kText_missionspecific);
                value |= 0x8000u;
                isNil5 = pointer<Object_5>(exe::LuaObject_GetBoolean(byName19));
                at<u8>(&string, 370) = addressOf(isNil5);
            }
            else {
                at<u8>(&string, 370) = 0;
            }
            if (value & 0x8000u) {
                value &= 0xFFFF7FFFu;
                isNil5 = exe::LuaObject_Destruct(&luaObject, isNil5);
            }
            exe::LuaObject_Destruct(advance(&string, 24), isNil5);
            if (at<u8>(&string, 370) != 0) {
                if (at<s32>(&string, 100) != 17) {
                    auto* allocateBlock15 = exe::SizedStoragePool_AllocateBlock(exe::SizedStoragePool_GetSingleton(0), 18, 1);
                    advance(&string, 100)->destroy();
                    at<s32>(&string, 104) = addressOf(allocateBlock15);
                    at<s32>(&string, 100) = 17;
                    allocateBlock15[17] = 0;
                }
                char* p43 = pointer<char>(at<s32>(&string, 104));
                if (p43) std::memcpy(p43, pointer<void>(kText_hints_missionhint), u32(at<s32>(&string, 100)));
            }
            const bool isNil6 = exe::LuaObject_IsNil(exe::LuaObject_GetByName(&luaObject2, &luaObject, kText_TitleDescList));
            exe::LuaObject_Destruct(&luaObject, isNil6);
            if (!isNil6) {
                exe::LuaObject_GetByName(&luaObject2, &luaObject, kText_TitleDescList);
                exe::LuaObject_Construct(advance(&string, 24));
                exe::LuaObject_Construct(advance(&string, 64));
                exe::LuaObject_IterateFirst(&luaObject, advance(&string, 24), advance(&string, 64));
                Object_5* isUnbound2 = pointer<Object_5>(exe::LuaObject_IsUnbound(advance(&string, 24)));
                if (u8(addressOf(isUnbound2)) == 0) {
                    at<s32>(&string, 84) = addressOf(advance(&string, 176));
                    do {
                        do {
                            string.length = 0;
                            string.characters.address = 0;
                            at<s32>(&string, 8) = 0;
                            at<s32>(&string, 12) = 0;
                            at<s32>(&string, 16) = 0;
                            at<s32>(&string, 20) = 0;
                            if (exe::LuaObject_IsNil(exe::LuaObject_GetByName(advance(&string, 64), advance(&string, 388), kText_Title)) == 0) {
                                byName8 = exe::LuaObject_GetByName(advance(&string, 64), advance(&string, 444), kText_Title);
                                value |= 0x10000u;
                                string3 = exe::LuaObject_GetString(byName8);
                                if (!string3) {
                                    object22 = nullptr;
                                    break;
                                }
                            }
                            else {
                                string3 = pointer<Object_7>(game::exe::var::strings::empty);
                            }
                            p19 = &string3->field_1;
                            object17 = string3;
                            do {
                                value_011 = object17->field_0;
                                object17 = advance(object17, 1);
                            } while (u8(value_011) != 0);
                            object22 = pointer<Object_5>(s32(addressOf(object17) - addressOf(p19)));
                        } while (false);
                        do {
                            length2 = pointer<Object_5>(string.length);
                            if (object22 != length2) {
                                if (!object22) {
                                    characters2 = string.characters.get();
                                    if (characters2) {
                                        singleton14 = exe::SizedStoragePool_GetSingleton(characters2);
                                        length2 = exe::SizedStoragePool_ReturnBlock(singleton14, singleton14, characters2, as<Object_6>(length2->items_1), 1);
                                    }
                                    string.characters.address = 0;
                                    string.length = 0;
                                    break;
                                }
                                allocateBlock11 = exe::SizedStoragePool_AllocateBlock(exe::SizedStoragePool_GetSingleton(0), as<Object_6>(object22->items_1), 1);
                                string.destroy();
                                string.length = addressOf(object22);
                                string.characters.address = addressOf(allocateBlock11);
                                allocateBlock11[s32(addressOf(object22))] = 0;
                                length2 = pointer<Object_5>(string.length);
                            }
                            characters = string.characters.get();
                            if (characters) length2 = as<Object_5>(std::memcpy(characters, string3, addressOf(length2)));
                        } while (false);
                        if (value & 0x10000u) {
                            value &= 0xFFFEFFFFu;
                            length2 = exe::LuaObject_Destruct(advance(&string, 444), length2);
                        }
                        do {
                            exe::LuaObject_Destruct(advance(&string, 388), length2);
                            if (exe::LuaObject_IsNil(exe::LuaObject_GetByName(advance(&string, 64), advance(&string, 444), kText_Description)) == 0) {
                                byName2 = exe::LuaObject_GetByName(advance(&string, 64), advance(&string, 388), kText_Description);
                                value |= 0x20000u;
                                string5 = exe::LuaObject_GetString(byName2);
                                if (!string5) {
                                    object11 = nullptr;
                                    break;
                                }
                            }
                            else {
                                string5 = pointer<Object_7>(game::exe::var::strings::empty);
                            }
                            p7 = &string5->field_1;
                            object8 = string5;
                            do {
                                value_05 = object8->field_0;
                                object8 = advance(object8, 1);
                            } while (u8(value_05) != 0);
                            object11 = pointer<Object_5>(s32(addressOf(object8) - addressOf(p7)));
                        } while (false);
                        do {
                            returnBlock12 = pointer<Object_5>(at<s32>(&string, 8));
                            if (object11 != returnBlock12) {
                                if (!object11) {
                                    p24 = pointer<char>(at<s32>(&string, 12));
                                    if (p24) {
                                        singleton8 = exe::SizedStoragePool_GetSingleton(p24);
                                        returnBlock12 = exe::SizedStoragePool_ReturnBlock(singleton8, singleton8, p24, as<Object_6>(returnBlock12->items_1), 1);
                                    }
                                    at<s32>(&string, 12) = 0;
                                    at<s32>(&string, 8) = 0;
                                    break;
                                }
                                allocateBlock5 = exe::SizedStoragePool_AllocateBlock(exe::SizedStoragePool_GetSingleton(0), as<Object_6>(object11->items_1), 1);
                                advance(&string, 8)->destroy();
                                at<s32>(&string, 8) = addressOf(object11);
                                at<s32>(&string, 12) = addressOf(allocateBlock5);
                                allocateBlock5[s32(addressOf(object11))] = 0;
                                returnBlock12 = pointer<Object_5>(at<s32>(&string, 8));
                            }
                            p21 = pointer<char>(at<s32>(&string, 12));
                            if (p21) returnBlock12 = as<Object_5>(std::memcpy(p21, string5, addressOf(returnBlock12)));
                        } while (false);
                        if (value & 0x20000u) {
                            value &= 0xFFFDFFFFu;
                            returnBlock12 = exe::LuaObject_Destruct(advance(&string, 388), returnBlock12);
                        }
                        do {
                            exe::LuaObject_Destruct(advance(&string, 444), returnBlock12);
                            if (exe::LuaObject_IsNil(exe::LuaObject_GetByName(advance(&string, 64), advance(&string, 444), kText_LuaCommand)) == 0) {
                                byName13 = exe::LuaObject_GetByName(advance(&string, 64), advance(&string, 388), kText_LuaCommand);
                                value |= 0x40000u;
                                string7 = exe::LuaObject_GetString(byName13);
                                if (!string7) {
                                    object4 = nullptr;
                                    break;
                                }
                            }
                            else {
                                string7 = pointer<Object_7>(game::exe::var::strings::empty);
                            }
                            p38 = &string7->field_1;
                            object = string7;
                            do {
                                value_0 = object->field_0;
                                object = advance(object, 1);
                            } while (u8(value_0) != 0);
                            object4 = pointer<Object_5>(s32(addressOf(object) - addressOf(p38)));
                        } while (false);
                        do {
                            returnBlock8 = pointer<Object_5>(at<s32>(&string, 16));
                            if (object4 != returnBlock8) {
                                if (!object4) {
                                    p12 = pointer<char>(at<s32>(&string, 20));
                                    if (p12) {
                                        singleton4 = exe::SizedStoragePool_GetSingleton(p12);
                                        returnBlock8 = exe::SizedStoragePool_ReturnBlock(singleton4, singleton4, p12, as<Object_6>(returnBlock8->items_1), 1);
                                    }
                                    at<s32>(&string, 20) = 0;
                                    at<s32>(&string, 16) = 0;
                                    break;
                                }
                                allocateBlock = exe::SizedStoragePool_AllocateBlock(exe::SizedStoragePool_GetSingleton(0), as<Object_6>(object4->items_1), 1);
                                advance(&string, 16)->destroy();
                                at<s32>(&string, 16) = addressOf(object4);
                                at<s32>(&string, 20) = addressOf(allocateBlock);
                                allocateBlock[s32(addressOf(object4))] = 0;
                                returnBlock8 = pointer<Object_5>(at<s32>(&string, 16));
                            }
                            p9 = pointer<char>(at<s32>(&string, 20));
                            if (p9) returnBlock8 = as<Object_5>(std::memcpy(p9, string7, addressOf(returnBlock8)));
                        } while (false);
                        if (value & 0x40000u) {
                            value &= 0xFFFBFFFFu;
                            returnBlock8 = exe::LuaObject_Destruct(advance(&string, 388), returnBlock8);
                        }
                        exe::LuaObject_Destruct(advance(&string, 444), returnBlock8);
                        hintDefinition = pointer<HintDefinition>(at<s32>(&string, 84));
                        exe::HintDefinition_Assign(hintDefinition, &string);
                        at<s32>(&string, 84) = addressOf(&hintDefinition->luaCommand);
                        exe::HintDefinitionRecord_Destruct(&string);
                        exe::LuaObject_IterateNext(&luaObject, advance(&string, 24), advance(&string, 64));
                        isUnbound2 = pointer<Object_5>(exe::LuaObject_IsUnbound(advance(&string, 24)));
                    } while (u8(addressOf(isUnbound2)) == 0);
                }
                exe::LuaObject_Destruct(&luaObject, exe::LuaObject_Destruct(advance(&string, 24), exe::LuaObject_Destruct(advance(&string, 64), isUnbound2)));
            }
            else {
                string.length = 0;
                string.characters.address = 0;
                at<s32>(&string, 8) = 0;
                at<s32>(&string, 12) = 0;
                at<s32>(&string, 16) = 0;
                at<s32>(&string, 20) = 0;
                auto* hintDefinition2 = as<HintDefinition>(advance(&string, 176));
                s32 value4 = 8;
                for (;;) {
                    exe::HintDefinition_Assign(hintDefinition2, &string);
                    hintDefinition2 = advance(hintDefinition2, 24);
                    value2 = value4 - 1;
                    if (value4 == 1) break;
                    value4 = value2;
                }
                exe::HintDefinitionRecord_Destruct(&string);
            }
            auto* string17 = exe::LuaObject_GetString(exe::LuaObject_GetByName(&luaObject2, advance(&string, 388), kText_id));
            at<s32>(&string, 48) = 0;
            at<s32>(&string, 52) = 0;
            exe::NativeString_Resize(advance(&string, 48), s32(std::strlen(as<char>(string17))), 1);
            char* p44 = pointer<char>(at<s32>(&string, 52));
            const s32 value5 = at<s32>(&string, 48);
            if (p44) std::memcpy(p44, string17, u32(value5 + 1));
            auto* assignFull = exe::HintDefinition_AssignFull(exe::function_5FFB20(at<s32>(&string, 44), advance(&string, 48)), advance(&string, 92));
            if (p44) {
                auto* singleton16 = exe::SizedStoragePool_GetSingleton(0);
                assignFull = exe::SizedStoragePool_ReturnBlock(singleton16, singleton16, p44, value5 + 1, 1);
            }
            exe::LuaObject_Destruct(advance(&string, 388), assignFull);
            exe::HintDefinition_Destruct(advance(&string, 92));
            exe::LuaObject_IterateNext(&luaObject3, advance(&string, 424), &luaObject2);
            isUnbound = pointer<Object_5>(exe::LuaObject_IsUnbound(advance(&string, 424)));
        } while (u8(addressOf(isUnbound)) == 0);
    }
    exe::LuaObject_Destruct(&luaObject3, exe::LuaObject_Destruct(advance(&string, 424), exe::LuaObject_Destruct(&luaObject2, isUnbound)));
}

x32::Rep rows[] = {
    {EXE_ROW(fn::app::BSP_AwardTracker_LoadHintDefinitions), "auto_menu", "AwardTracker_LoadHintDefinitions", GAME_MEMBER(AwardTracker_LoadHintDefinitions)},
};
const bool installed = install(rows);
}  // namespace
}
