// by hand: fix_scene, 15.12.2026; the judge: weak
#include "h670020_calls.h"
#include "own/auto/checked_iterators.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h670020 {
namespace {
// 670020
// to polish: 127 places without a name, block left with break, long
void HudSupportManagerScreen_RefreshView(HudSupportManagerScreen* self) {
    exe::HudSupportManager_SyncCursorIterators(self);
    auto* object = &self->field_8C;
    s32 value = 4;
    s32 value2{};
    for (;;) {
        callVirtual(object->field_0.get(), 34, {3, 0, 1.0f});
        callVirtual(object->field_0.get(), 13, {1});
        callVirtual(object->field_10.get(), 13, {0});
        callVirtual(object->field_40.get(), 13, {0});
        object = advance(object, 4);
        value2 = value - 1;
        if (value == 1) break;
        value = value2;
    }
    if (self->field_1F4 != value2) exe::HudSupportManagerScreen_UpdateSlotStrip(self);
    struct { String part; u8 rest[4]; } string_{};
    String& string = string_.part;
    struct { Object_7 part; u8 rest[64]; } local2_{};
    Object_7& local2 = local2_.part;
    if (self->field_34C != 0) {
        exe::HudSupportManagerScreen_RefreshSiteIcons(self);
        const s32 value_34C = self->field_34C;
        if (self->field_45C != value_34C && self->field_2B1 == 0) {
            auto* child_0 = self->sites.field_4->field_0.get();
            self->siteCursor.address = addressOf(&self->sites);
            self->field_354.address = addressOf(child_0);
            self->cursorIndex = 0;
            self->field_288 = 1;
            self->field_28C = 1.0f;
        }
        self->field_2B1 = 0;
        self->field_45C = value_34C;
        exe::HudSupportManager_SyncCursorIterators(self);
        auto* object2 = &self->sites;
        for (s32 i = 0; i < self->field_30C; ++i) {
            auto* child_02 = object2->field_4->field_0.get();
            checked::checkIteratorOwner(self->siteCursor.address, addressOf(&self->sites));
            if (self->field_354.get() == child_02) {
                auto* child_4 = object2->field_4.get();
                self->siteCursor.address = addressOf(object2);
                self->field_354.address = addressOf(child_4);
            }
            checked::checkIterator(self->siteCursor.address != 0);
            auto* child_42 = self->field_354->field_4.get();
            self->field_354.address = addressOf(child_42);
            checked::checkIterator(self->field_354.address != at<u32>(self->siteCursor.address, 4));
        }
        if (u32(self->field_34C) <= 4u) {
            auto* object3 = &self->field_8C;
            s32 value3 = 4;
            for (;;) {
                callVirtual(object3->field_0.get(), 13, {0});
                object3 = advance(object3, 4);
                const s32 value4 = value3 - 1;
                if (value3 == 1) break;
                value3 = value4;
            }
            const s32 value_34C2 = self->field_34C;
            at<s32>(&string, 8) = 0;
            if (value_34C2 != 0) {
                s32 value5 = 0;
                s32 value_0{};
                u32 allocateBlock{};
                u32 characters{};
                s32 value6{};
                Ref<Object_13>* p{};
                s32 length2{};
                Object_12* object5{};
                s32 value7{};
                Object_13* p2{};
                String* substring{};
                s32 value8{};
                Ref<Object_13>* p3{};
                void* p4{};
                u32 characters2{};
                s32 value9{};
                s32 value10{};
                Object_13* p32{};
                Object_12* object6{};
                Ref<Object_13>* p5{};
                u32 characters3{};
                s32 value_02{};
                Object_13* p52{};
                bool leave{};
                Object_14* object7{};
                s32 reverseFindAnyByte{};
                u32 allocateBlock2{};
                s32 length3{};
                s32 value_03{};
                s32 length4{};
                Ref<Object_13>* p6{};
                s32 value11{};
                s32 value12{};
                u32 characters4{};
                u32 characters5{};
                Object_13* p62{};
                s32 value13{};
                s32 value_34C3{};
                Object_15* object8{};
                void* p7{};
                String* substring2{};
                Object_12* object4{};
                s32 value14{};
                String* substring3{};
                s32 reverseFindAnyByte2{};
                u32 characters6{};
                u32 allocateBlock3{};
                Ref<Object_13>* p8{};
                bool leave2{};
                s32 length5{};
                Object_13* p82{};
                s32 value15{};
                Object_12* result{};
                u32 characters7{};
                do {
                    bool leave3 = false;
                    do {
                        callVirtual(pointer<void>(at<s32>(&self->field_8C, value5 * 4)), 34, {0, 0, 1.0f});
                        callVirtual(pointer<void>(at<s32>(&self->field_8C, value5 * 4)), 13, {1});
                        string.length = 0;
                        string.characters.address = 0;
                        checked::checkIteratorNode(self->siteCursor.address, self->field_354.address);
                        if (!self->field_354->field_8.field_0) {
                            checked::checkIteratorNode(self->siteCursor.address, self->field_354.address);
                            p = pointer<Ref<Object_13>>(at<s32>(&self->field_354->field_8, 8));
                            p2 = (*p).get();
                            checked::checkIterator(addressOf(p2) != addressOf(p));
                            if (!p2->field_8->field_3C) {
                                checked::checkIteratorNode(self->siteCursor.address, self->field_354.address);
                                p8 = pointer<Ref<Object_13>>(at<s32>(&self->field_354->field_8, 8));
                                p82 = (*p8).get();
                                checked::checkIterator(addressOf(p82) != addressOf(p8));
                                if (!p82->field_8) {
                                    leave3 = true;
                                    break;
                                }
                                checked::checkIteratorNode(self->siteCursor.address, self->field_354.address);
                                p6 = pointer<Ref<Object_13>>(at<s32>(&self->field_354->field_8, 8));
                                p62 = (*p6).get();
                                checked::checkIterator(addressOf(p62) != addressOf(p6));
                                result = callVirtual<Object_12*>(p62->field_8.get(), 5);
                                if (!result) {
                                    value13 = 0;
                                }
                                else {
                                    value6 = addressOf(&result->field_1);
                                    object5 = result;
                                    do {
                                        value_02 = object5->field_0;
                                        object5 = advance(object5, 1);
                                    } while (u8(value_02) != 0);
                                    value13 = s32(addressOf(object5)) - value6;
                                }
                                do {
                                    length5 = string.length;
                                    if (value13 != length5) {
                                        if (value13 == 0) {
                                            characters4 = string.characters.address;
                                            if (characters4 != 0u) exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(0), characters4, length5 + 1, 1);
                                            string.characters.address = 0;
                                            string.length = 0;
                                            length5 = 0;
                                            break;
                                        }
                                        allocateBlock3 = exe::SizedStoragePool_AllocateBlock(exe::SizedStoragePool_GetSingleton(0), value13 + 1, 1);
                                        string.destroy();
                                        string.characters.address = allocateBlock3;
                                        string.length = value13;
                                        at<u8>(pointer<Object_5>(value13), s32(allocateBlock3)) = 0;
                                        length5 = string.length;
                                    }
                                    characters3 = string.characters.address;
                                    if (characters3 != 0u) {
                                        std::memcpy(pointer<void>(characters3), result, u32(length5));
                                        length5 = string.length;
                                    }
                                } while (false);
                                reverseFindAnyByte2 = exe::NativeString_ReverseFindAnyByte(&string, s32(game::exe::var::rdata::rdata_CF100C), 0x7fffffff);
                                value15 = length5 - reverseFindAnyByte2;
                                if (u32(value15 - 1) > 2u) {
                                    callVirtual(pointer<void>(at<s32>(&self->field_8C, at<s32>(&string, 8) * 4 + 16)), 13, {0});
                                    leave3 = true;
                                    break;
                                }
                                substring = exe::NativeString_Substring(&string, &local2.field_30, reverseFindAnyByte2 + 1, value15 - 1);
                                string.assign(*substring);
                                characters5 = local2.field_30.characters.address;
                                if (characters5 == 0u) break;
                                length3 = local2.field_30.length;
                            }
                            else {
                                checked::checkIteratorNode(self->siteCursor.address, self->field_354.address);
                                p5 = pointer<Ref<Object_13>>(at<s32>(&self->field_354->field_8, 8));
                                p52 = (*p5).get();
                                checked::checkIterator(addressOf(p52) != addressOf(p5));
                                if (callVirtual<bool>(p52->field_8->field_3C.get(), 23, {9})) {
                                    leave3 = true;
                                    break;
                                }
                                checked::checkIteratorNode(self->siteCursor.address, self->field_354.address);
                                p3 = pointer<Ref<Object_13>>(at<s32>(&self->field_354->field_8, 8));
                                p32 = (*p3).get();
                                checked::checkIterator(addressOf(p32) != addressOf(p3));
                                result = callVirtual<Object_12*>(p32->field_8->field_3C.get(), 5);
                                if (!result) {
                                    value10 = 0;
                                }
                                else {
                                    p7 = &result->field_1;
                                    object4 = result;
                                    do {
                                        value_0 = object4->field_0;
                                        object4 = advance(object4, 1);
                                    } while (u8(value_0) != 0);
                                    value10 = s32(addressOf(object4) - addressOf(p7));
                                }
                                do {
                                    length4 = string.length;
                                    if (value10 != length4) {
                                        if (value10 == 0) {
                                            characters2 = string.characters.address;
                                            if (characters2 != 0u) exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(0), characters2, length4 + 1, 1);
                                            string.characters.address = 0;
                                            string.length = 0;
                                            length4 = 0;
                                            break;
                                        }
                                        allocateBlock2 = exe::SizedStoragePool_AllocateBlock(exe::SizedStoragePool_GetSingleton(0), value10 + 1, 1);
                                        string.destroy();
                                        string.characters.address = allocateBlock2;
                                        string.length = value10;
                                        at<u8>(pointer<Object_5>(value10), s32(allocateBlock2)) = 0;
                                        length4 = string.length;
                                    }
                                    characters7 = string.characters.address;
                                    if (characters7 != 0u) {
                                        std::memcpy(pointer<void>(characters7), result, u32(length4));
                                        length4 = string.length;
                                    }
                                } while (false);
                                reverseFindAnyByte = exe::NativeString_ReverseFindAnyByte(&string, s32(game::exe::var::rdata::rdata_CF100C), 0x7fffffff);
                                value11 = length4 - reverseFindAnyByte;
                                if (u32(value11 - 1) > 2u) {
                                    callVirtual(pointer<void>(at<s32>(&self->field_8C, at<s32>(&string, 8) * 4 + 16)), 13, {0});
                                    leave3 = true;
                                    break;
                                }
                                substring3 = exe::NativeString_Substring(&string, &local2.field_38, reverseFindAnyByte + 1, value11 - 1);
                                string.assign(*substring3);
                                characters5 = local2.field_38.characters.address;
                                if (characters5 == 0u) break;
                                length3 = local2.field_38.length;
                            }
                        }
                        else {
                            checked::checkIteratorNode(self->siteCursor.address, self->field_354.address);
                            result = callVirtual<Object_12*>(self->field_354->field_8.field_0.get(), 5);
                            if (!result) {
                                value14 = 0;
                            }
                            else {
                                p4 = &result->field_1;
                                object6 = result;
                                do {
                                    value_03 = object6->field_0;
                                    object6 = advance(object6, 1);
                                } while (u8(value_03) != 0);
                                value14 = s32(addressOf(object6) - addressOf(p4));
                            }
                            do {
                                length2 = string.length;
                                if (value14 != length2) {
                                    if (value14 == 0) {
                                        characters6 = string.characters.address;
                                        if (characters6 != 0u) {
                                            exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(characters6), characters6, length2 + 1, 1);
                                        }
                                        string.characters.address = 0;
                                        string.length = 0;
                                        characters = 0u;
                                        length2 = 0;
                                        break;
                                    }
                                    allocateBlock = exe::SizedStoragePool_AllocateBlock(exe::SizedStoragePool_GetSingleton(0), value14 + 1, 1);
                                    string.destroy();
                                    string.characters.address = allocateBlock;
                                    string.length = value14;
                                    at<u8>(pointer<Object_5>(value14), s32(allocateBlock)) = 0;
                                    length2 = string.length;
                                }
                                characters = string.characters.address;
                                if (characters != 0u) {
                                    std::memcpy(pointer<void>(characters), result, u32(length2));
                                    characters = string.characters.address;
                                    length2 = string.length;
                                }
                            } while (false);
                            if (characters != 0u && length2 != 0) {
                                value9 = u32(length2) > 0x7FFFFFFFu ? 0x7fffffff : length2 - 1;
                                object7 = pointer<Object_14>(s32(characters) + value9);
                                leave2 = false;
                                do {
                                    value12 = at<u8>(object7, 0);
                                    object8 = nullptr;
                                    leave = false;
                                    for (;;) {
                                        if (u8(value12) == object8->field_CF100C) {
                                            leave = true;
                                            break;
                                        }
                                        object8 = advance(object8, 1);
                                        if (s32(addressOf(object8)) >= 1) {
                                            if (addressOf(object7) > characters) {
                                                object7 = advance(object7, -1);
                                                break;
                                            }
                                            value7 = -1;
                                            leave2 = true;
                                            break;
                                        }
                                    }
                                    if (leave) break;
                                } while (!leave2);
                                if (!leave2) value7 = s32(addressOf(object7)) - s32(characters);
                            }
                            else {
                                value7 = -1;
                            }
                            value8 = length2 - value7;
                            if (u32(value8 - 1) > 2u) {
                                callVirtual(pointer<void>(at<s32>(&self->field_8C, at<s32>(&string, 8) * 4 + 16)), 13, {0});
                                leave3 = true;
                                break;
                            }
                            substring2 = exe::NativeString_Substring(&string, &local2.field_14, value7 + 1, value8 - 1);
                            string.assign(*substring2);
                            characters5 = local2.field_14.characters.address;
                            if (characters5 == 0u) break;
                            length3 = local2.field_14.length;
                        }
                        exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(characters5), characters5, length3 + 1, 1);
                    } while (false);
                    if (!leave3) {
                        const s32 value16 = at<s32>(&string, 8);
                        exe::GuiText_SetLocalisedSource(at<s32>(&self->field_8C, value16 * 4 + 16), result, &string, 1);
                        callVirtual(pointer<void>(at<s32>(&self->field_8C, value16 * 4 + 16)), 13, {1});
                    }
                    checked::checkIteratorNode(self->siteCursor.address, self->field_354.address);
                    self->field_354.address = self->field_354->field_0.address;
                    auto* child_43 = self->sites.field_4.get();
                    auto* object9 = &self->sites;
                    checked::checkIteratorOwner(self->siteCursor.address, addressOf(&self->sites));
                    if (self->field_354.get() == child_43) {
                        auto* child_03 = object9->field_4->field_0.get();
                        self->siteCursor.address = addressOf(object9);
                        self->field_354.address = addressOf(child_03);
                    }
                    string.destroy();
                    value5 = at<s32>(&string, 8) + 1;
                    value_34C3 = self->field_34C;
                    at<s32>(&string, 8) = value5;
                } while (u32(value5) < u32(value_34C3));
            }
            const s32 value_34C4 = self->field_34C;
            if (value_34C4 < 4) {
                auto* object10 = as<Object_17>(advance(self, value_34C4 * 4 + 156));
                s32 value17 = 4 - value_34C4;
                for (;;) {
                    callVirtual(pointer<void>(at<s32>(object10, -16)), 34, {3, 0, 1.0f});
                    callVirtual(object10->field_0.get(), 13, {0});
                    object10 = advance(object10, 4);
                    const s32 value18 = value17 - 1;
                    if (value17 == 1) break;
                    value17 = value18;
                }
            }
        }
        else {
            at<s32>(&string, 8) = 0;
            s32 reverseFindAnyByte3{};
            Object_13* p92{};
            u32 allocateBlock4{};
            s32 value_04{};
            u32 characters8{};
            Object_12* object12{};
            String* substring4{};
            s32 length6{};
            s32 value19{};
            Ref<Object_13>* p10{};
            Ref<Object_13>* p11{};
            u32 characters9{};
            Object_13* p102{};
            s32 value_05{};
            Object_13* p112{};
            void* p12{};
            u32 characters10{};
            s32 value20{};
            Object_12* object13{};
            s32 length7{};
            s32 reverseFindAnyByte4{};
            u32 characters11{};
            u32 characters12{};
            u32 allocateBlock5{};
            u32 characters13{};
            Ref<Object_13>* p13{};
            s32 value21{};
            s32 length8{};
            s32 value_06{};
            s32 value22{};
            Object_13* p132{};
            s32 value23{};
            String* substring5{};
            void* p14{};
            s32 reverseFindAnyByte5{};
            Object_12* object11{};
            u32 allocateBlock6{};
            Ref<Object_13>* p15{};
            s32 length9{};
            u32 characters14{};
            s32 value24{};
            Object_13* p152{};
            s32 value25{};
            String* substring6{};
            Object_12* result2{};
            Ref<Object_13>* p9{};
            s32 value26{};
            do {
                bool leave4 = false;
                do {
                    callVirtual(pointer<void>(at<s32>(&self->field_8C, at<s32>(&string, 8) * 4)), 34, {0, 0, 1.0f});
                    string.length = 0;
                    string.characters.address = 0;
                    checked::checkIteratorNode(self->siteCursor.address, self->field_354.address);
                    if (!self->field_354->field_8.field_0) {
                        checked::checkIteratorNode(self->siteCursor.address, self->field_354.address);
                        p9 = pointer<Ref<Object_13>>(at<s32>(&self->field_354->field_8, 8));
                        p92 = (*p9).get();
                        checked::checkIterator(addressOf(p92) != addressOf(p9));
                        if (!p92->field_8->field_3C) {
                            checked::checkIteratorNode(self->siteCursor.address, self->field_354.address);
                            p15 = pointer<Ref<Object_13>>(at<s32>(&self->field_354->field_8, 8));
                            p152 = (*p15).get();
                            checked::checkIterator(addressOf(p152) != addressOf(p15));
                            if (!p152->field_8) {
                                leave4 = true;
                                break;
                            }
                            checked::checkIteratorNode(self->siteCursor.address, self->field_354.address);
                            p13 = pointer<Ref<Object_13>>(at<s32>(&self->field_354->field_8, 8));
                            p132 = (*p13).get();
                            checked::checkIterator(addressOf(p132) != addressOf(p13));
                            result2 = callVirtual<Object_12*>(p132->field_8.get(), 5);
                            if (!result2) {
                                value21 = 0;
                            }
                            else {
                                value26 = addressOf(&result2->field_1);
                                object12 = result2;
                                do {
                                    value_05 = object12->field_0;
                                    object12 = advance(object12, 1);
                                } while (u8(value_05) != 0);
                                value21 = s32(addressOf(object12)) - value26;
                            }
                            do {
                                length9 = string.length;
                                if (value21 != length9) {
                                    if (value21 == 0) {
                                        characters12 = string.characters.address;
                                        if (characters12 != 0u) exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(0), characters12, length9 + 1, 1);
                                        string.characters.address = 0;
                                        string.length = 0;
                                        length9 = 0;
                                        break;
                                    }
                                    allocateBlock6 = exe::SizedStoragePool_AllocateBlock(exe::SizedStoragePool_GetSingleton(0), value21 + 1, 1);
                                    string.destroy();
                                    string.characters.address = allocateBlock6;
                                    string.length = value21;
                                    at<u8>(pointer<Object_5>(value21), s32(allocateBlock6)) = 0;
                                    length9 = string.length;
                                }
                                characters9 = string.characters.address;
                                if (characters9 != 0u) {
                                    std::memcpy(pointer<void>(characters9), result2, u32(length9));
                                    length9 = string.length;
                                }
                            } while (false);
                            reverseFindAnyByte5 = exe::NativeString_ReverseFindAnyByte(&string, s32(game::exe::var::rdata::rdata_CF100C), 0x7fffffff);
                            value25 = length9 - reverseFindAnyByte5;
                            if (u32(value25 - 1) > 2u) {
                                callVirtual(pointer<void>(at<s32>(&self->field_8C, at<s32>(&string, 8) * 4 + 16)), 13, {0});
                                leave4 = true;
                                break;
                            }
                            substring4 = exe::NativeString_Substring(&string, &local2.field_30, reverseFindAnyByte5 + 1, value25 - 1);
                            string.assign(*substring4);
                            characters13 = local2.field_30.characters.address;
                            if (characters13 == 0u) break;
                            length7 = local2.field_30.length;
                        }
                        else {
                            checked::checkIteratorNode(self->siteCursor.address, self->field_354.address);
                            p11 = pointer<Ref<Object_13>>(at<s32>(&self->field_354->field_8, 8));
                            p112 = (*p11).get();
                            checked::checkIterator(addressOf(p112) != addressOf(p11));
                            if (callVirtual<bool>(p112->field_8->field_3C.get(), 23, {9})) {
                                leave4 = true;
                                break;
                            }
                            checked::checkIteratorNode(self->siteCursor.address, self->field_354.address);
                            p10 = pointer<Ref<Object_13>>(at<s32>(&self->field_354->field_8, 8));
                            p102 = (*p10).get();
                            checked::checkIterator(addressOf(p102) != addressOf(p10));
                            result2 = callVirtual<Object_12*>(p102->field_8->field_3C.get(), 5);
                            if (!result2) {
                                value20 = 0;
                            }
                            else {
                                p14 = &result2->field_1;
                                object11 = result2;
                                do {
                                    value_04 = object11->field_0;
                                    object11 = advance(object11, 1);
                                } while (u8(value_04) != 0);
                                value20 = s32(addressOf(object11) - addressOf(p14));
                            }
                            do {
                                length8 = string.length;
                                if (value20 != length8) {
                                    if (value20 == 0) {
                                        characters10 = string.characters.address;
                                        if (characters10 != 0u) exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(0), characters10, length8 + 1, 1);
                                        string.characters.address = 0;
                                        string.length = 0;
                                        length8 = 0;
                                        break;
                                    }
                                    allocateBlock5 = exe::SizedStoragePool_AllocateBlock(exe::SizedStoragePool_GetSingleton(0), value20 + 1, 1);
                                    string.destroy();
                                    string.characters.address = allocateBlock5;
                                    string.length = value20;
                                    at<u8>(pointer<Object_5>(value20), s32(allocateBlock5)) = 0;
                                    length8 = string.length;
                                }
                                characters8 = string.characters.address;
                                if (characters8 != 0u) {
                                    std::memcpy(pointer<void>(characters8), result2, u32(length8));
                                    length8 = string.length;
                                }
                            } while (false);
                            reverseFindAnyByte4 = exe::NativeString_ReverseFindAnyByte(&string, s32(game::exe::var::rdata::rdata_CF100C), 0x7fffffff);
                            value23 = length8 - reverseFindAnyByte4;
                            if (u32(value23 - 1) > 2u) {
                                callVirtual(pointer<void>(at<s32>(&self->field_8C, at<s32>(&string, 8) * 4 + 16)), 13, {0});
                                leave4 = true;
                                break;
                            }
                            substring6 = exe::NativeString_Substring(&string, &local2.field_38, reverseFindAnyByte4 + 1, value23 - 1);
                            string.assign(*substring6);
                            characters13 = local2.field_38.characters.address;
                            if (characters13 == 0u) break;
                            length7 = local2.field_38.length;
                        }
                    }
                    else {
                        checked::checkIteratorNode(self->siteCursor.address, self->field_354.address);
                        result2 = callVirtual<Object_12*>(self->field_354->field_8.field_0.get(), 5);
                        if (!result2) {
                            value24 = 0;
                        }
                        else {
                            p12 = &result2->field_1;
                            object13 = result2;
                            do {
                                value_06 = object13->field_0;
                                object13 = advance(object13, 1);
                            } while (u8(value_06) != 0);
                            value24 = s32(addressOf(object13) - addressOf(p12));
                        }
                        do {
                            length6 = string.length;
                            if (value24 != length6) {
                                if (value24 == 0) {
                                    characters14 = string.characters.address;
                                    if (characters14 != 0u) exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(0), characters14, length6 + 1, 1);
                                    string.characters.address = 0;
                                    string.length = 0;
                                    length6 = 0;
                                    break;
                                }
                                allocateBlock4 = exe::SizedStoragePool_AllocateBlock(exe::SizedStoragePool_GetSingleton(0), value24 + 1, 1);
                                string.destroy();
                                string.characters.address = allocateBlock4;
                                string.length = value24;
                                at<u8>(pointer<Object_5>(value24), s32(allocateBlock4)) = 0;
                                length6 = string.length;
                            }
                            characters11 = string.characters.address;
                            if (characters11 != 0u) {
                                std::memcpy(pointer<void>(characters11), result2, u32(length6));
                                length6 = string.length;
                            }
                        } while (false);
                        reverseFindAnyByte3 = exe::NativeString_ReverseFindAnyByte(&string, s32(game::exe::var::rdata::rdata_CF100C), 0x7fffffff);
                        value19 = length6 - reverseFindAnyByte3;
                        if (u32(value19 - 1) > 2u) {
                            callVirtual(pointer<void>(at<s32>(&self->field_8C, at<s32>(&string, 8) * 4 + 16)), 13, {0});
                            leave4 = true;
                            break;
                        }
                        substring5 = exe::NativeString_Substring(&string, &local2.field_14, reverseFindAnyByte3 + 1, value19 - 1);
                        string.assign(*substring5);
                        characters13 = local2.field_14.characters.address;
                        if (characters13 == 0u) break;
                        length7 = local2.field_14.length;
                    }
                    exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(characters13), characters13, length7 + 1, 1);
                } while (false);
                if (!leave4) {
                    const s32 value27 = at<s32>(&string, 8);
                    exe::GuiText_SetLocalisedSource(at<s32>(&self->field_8C, value27 * 4 + 16), result2, &string, 1);
                    callVirtual(pointer<void>(at<s32>(&self->field_8C, value27 * 4 + 16)), 13, {1});
                }
                checked::checkIteratorNode(self->siteCursor.address, self->field_354.address);
                self->field_354.address = self->field_354->field_0.address;
                auto* child_44 = self->sites.field_4.get();
                auto* object14 = &self->sites;
                checked::checkIteratorOwner(self->siteCursor.address, addressOf(&self->sites));
                if (self->field_354.get() == child_44) {
                    auto* child_04 = object14->field_4->field_0.get();
                    self->siteCursor.address = addressOf(object14);
                    self->field_354.address = addressOf(child_04);
                }
                string.destroy();
                value22 = at<s32>(&string, 8) + 1;
                at<s32>(&string, 8) = value22;
            } while (value22 < 4);
        }
    }
    exe::HudSupportManager_SyncCursorIterators(self);
    const s32 value_1F4 = self->field_1F4;
    at<s32>(&string, 8) = 0;
    if (value_1F4 != 0) {
        do {
            GuiIcon* guiIcon_1CC{};
            s32 addState{};
            checked::checkIteratorNode(at<u32>(self, 768), at<u32>(self, 772));
            if (!callVirtual<bool>(self->selectedNode->field_8.get(), 23, {70})) {
                checked::checkIteratorNode(at<u32>(self, 768), at<u32>(self, 772));
                if (!callVirtual<bool>(self->selectedNode->field_8.get(), 23, {9})) {
                    checked::checkIteratorNode(at<u32>(self, 768), at<u32>(self, 772));
                    if (!callVirtual<bool>(self->selectedNode->field_8.get(), 23, {69})) break;
                    guiIcon_1CC = self->guiIcon_1CC.get();
                    addState = 2;
                }
                else {
                    const s32 value_430 = self->field_430;
                    void* p16 = &self->field_42C;
                    checked::checkIteratorNode(at<u32>(self, 768), at<u32>(self, 772));
                    auto* find = exe::STL_IntMap_Find(p16, &local2.field_5C, &self->selectedNode->field_8->field_538->field_70);
                    checked::checkIteratorOwner(at<u32>(find, 0), addressOf(p16));
                    if (find->field_4 == value_430) {
                        local2.field_4C = 0.0f;
                        local2.field_50 = bitsOf(0.0f);
                        local2.field_54 = 1.0f;
                        local2.field_58 = 1.0f;
                        checked::checkIteratorNode(at<u32>(self, 768), at<u32>(self, 772));
                        const s32 value_D4 = self->selectedNode->field_8->field_538->field_D4;
                        addState = exe::GuiIcon_AddState(self->guiIcon_1CC, value_D4, &local2.field_4C);
                        checked::checkIteratorNode(at<u32>(self, 768), at<u32>(self, 772));
                        *exe::STL_Map_Subscript(p16, &self->selectedNode->field_8->field_538->field_70) = addState;
                    }
                    else {
                        checked::checkIteratorNode(at<u32>(self, 768), at<u32>(self, 772));
                        auto* subscript = exe::STL_Map_Subscript(p16, &self->selectedNode->field_8->field_538->field_70);
                        addState = *subscript;
                    }
                    guiIcon_1CC = self->guiIcon_1CC.get();
                    at<s32>(&string, 8) = addState;
                }
            }
            else {
                guiIcon_1CC = self->guiIcon_1CC.get();
                addState = 0;
            }
            callVirtual(guiIcon_1CC, 34 /* SelectState */, {addState, 0, 1.0f});
        } while (false);
        auto* child_05 = self->field_400->field_0.get();
        s32 value_40 = addressOf(&self->markers);
        local2.field_40 = floatOf(value_40);
        local2.field_44.address = addressOf(child_05);
        Object_5 local{};
        for (;;) {
            auto* child_400 = self->field_400.get();
            checked::checkIteratorOwner(value_40, addressOf(&self->markers));
            if (child_05 == child_400) break;
            s32 value28{};
            GuiWidget* guiWidget_10{};
            checked::checkIteratorNode(value_40, addressOf(child_05));
            checked::checkIteratorNode(at<u32>(self, 768), at<u32>(self, 772));
            if (child_05->field_C.get() == self->selectedNode->field_8.get()) {
                checked::checkIterator(addressOf(child_05) != at<u32>(u32(value_40), 4));
                guiWidget_10 = child_05->guiWidget_10.get();
                value28 = 0;
            }
            else {
                checked::checkIterator(addressOf(child_05) != at<u32>(u32(value_40), 4));
                guiWidget_10 = child_05->guiWidget_10.get();
                value28 = 1;
            }
            callVirtual(guiWidget_10, 34, {value28, 0, 1.0f});
            checked::checkIterator(addressOf(child_05) != at<u32>(u32(value_40), 4));
            callVirtual(child_05->guiWidget_10.get(), 13 /* SetVisible */, {1});
            checked::checkIterator(addressOf(child_05) != at<u32>(u32(value_40), 4));
            auto* child_C = child_05->field_C.get();
            if (child_C->field_C8 == 0) {
                auto* entityPose_3C = child_C->entityPose_3C.get();
                if (entityPose_3C) exe::EntityPose_RefreshWorld(entityPose_3C);
                auto* entityPose_3C2 = child_C->entityPose_3C.get();
                Matrix* multiply4x4{};
                if (!entityPose_3C2) {
                    multiply4x4 = &child_C->field_74;
                }
                else {
                    multiply4x4 = exe::Matrix_Multiply4x4(&child_C->field_74, &local2.field_90, &entityPose_3C2->world);
                }
                child_C->field_CC = multiply4x4->row;
                child_C->field_D0 = multiply4x4->field_4;
                child_C->field_D4 = multiply4x4->field_8;
                child_C->field_D8 = multiply4x4->w0;
                child_C->field_DC = multiply4x4->up;
                child_C->field_E0 = multiply4x4->field_14;
                child_C->field_E4 = multiply4x4->field_18;
                child_C->field_E8 = multiply4x4->w1;
                child_C->field_EC = multiply4x4->forward;
                child_C->field_F0 = multiply4x4->field_24;
                child_C->field_F4 = multiply4x4->field_28;
                child_C->field_F8 = multiply4x4->w2;
                child_C->field_FC = multiply4x4->place;
                child_C->field_100 = multiply4x4->field_34;
                child_C->field_104 = multiply4x4->field_38;
                child_C->field_108 = multiply4x4->one;
                child_C->field_C8 = 1;
                child_C->field_10C = 0;
            }
            local.field_0 = bitsOf(child_C->field_FC);
            const float x_100 = child_C->field_100;
            string.length = addressOf(&local);
            local.field_4 = bitsOf(x_100);
            local.field_8 = child_C->field_104;
            exe::HudSupportManagerScreen_WorldToMap(self, &local2.field_14, local.field_0, local.field_4, local.field_8);
            checked::checkIterator(addressOf(child_05) != at<u32>(u32(value_40), 4));
            exe::GuiWidget_SetLocalXYAndBounds(child_05->guiWidget_10, local2.field_14.length, local2.field_14.characters);
            exe::function_654650(&local2.field_40);
            child_05 = local2.field_44.get();
            value_40 = bitsOf(local2.field_40);
        }
    }
    if (self->field_34C != 0) {
        checked::checkIteratorNode(self->siteCursor.address, self->field_354.address);
        auto* child_354 = self->field_354.get();
        auto* object15 = &child_354->field_8;
        local2.field_1C.address = child_354->field_8.field_0.address;
        exe::function_5AAAF0(&local2.field_20, &object15->field_4);
        local2.guiWidget_2C.address = object15->guiWidget_10.address;
        exe::function_5AAAF0(&local2.field_4C, &local2.field_20);
        auto* child_24 = local2.field_24.get();
        auto* child_06 = child_24->field_0.get();
        child_24->field_0.address = addressOf(child_24);
        auto* child_242 = local2.field_24.get();
        child_242->field_4.address = addressOf(child_242);
        auto* child_243 = local2.field_24.get();
        local2.field_28 = 0;
        if (child_06 != child_243) {
            for (;;) {
                auto* child_07 = child_06->field_0.get();
                exe::free(child_06);
                child_243 = local2.field_24.get();
                if (child_07 == child_243) break;
                child_06 = child_07;
            }
        }
        exe::free(child_243);
        local2.field_24.address = 0;
        local2.field_2.field_1 = 0;
        local2.field_2.field_3 = 0;
        local2.field_6 = 0;
        local2.field_2.field_2 = 0;
        local2.field_7 = 0;
        local2.field_48 = 0.0f;
        local2.field_40 = 0.0f;
        if (bitsOf(local2.field_54) != 0u) {
            u32 value29 = at<s32>(pointer<u8>(local2.field_50), 0);
            local2.field_14.characters.address = value29;
            s32 value_4{};
            UnitInstance* unitInstance_3C{};
            UnitInstance* unitInstance_3C2{};
            s32 value_07{};
            void* p17{};
            s32 value30{};
            UnitInstance* unitInstance_3C3{};
            s32 value_42{};
            Object_30* find2{};
            s32 addState2{};
            UnitInstance* unitInstance_3C4{};
            s32 value_08{};
            s32 value_43{};
            Object_29* object16{};
            s32 value_44{};
            s32 result3{};
            Object_9* object17{};
            Object_31* object_31{};
            s32 value_84{};
            Object_31* object_312{};
            UnitInstance* unitInstance_3C5{};
            s32 length10{};
            s32* subscript2{};
            s32 value31{};
            s32 value32{};
            while (value29 != local2.field_50) {
                bool leave5 = false;
                do {
                    object16 = pointer<Object_29>(at<s32>(pointer<char>(value29), 8));
                    result3 = exe::function_4E79F0();
                    local2.field_8.field_4 = result3;
                    local2.field_10 = 0;
                    object_312 = g_E188A8.get();
                    value31 = at<s32>(pointer<u8>(at<s32>(object_312, object_312->field_18EC * 4 + 6348)), 40);
                    if (value31 == 0) {
                        object17 = as<Object_9>(advance(object16, 808));
                        if (&local2.field_8 == object17) break;
                        value_44 = object17->field_4;
                        local2.field_84 = pointer<Object_5>(value_44)->field_0;
                        value_07 = pointer<Object_5>(result3)->field_0;
                        pointer<Object_5>(result3)->field_0 = result3;
                        value_4 = local2.field_8.field_4;
                        pointer<Object_5>(value_4)->field_4 = value_4;
                        value_43 = local2.field_8.field_4;
                        local2.field_10 = 0;
                        while (value_07 != value_43) {
                            string.length = pointer<Object_5>(value_07)->field_0;
                            exe::free(value_07);
                            value_07 = string.length;
                            value_43 = local2.field_8.field_4;
                        }
                        length10 = string.length;
                        value_84 = local2.field_84;
                    }
                    else {
                        object17 = as<Object_9>(advance(object16, 796));
                        if (&local2.field_8 == object17) break;
                        value_44 = object17->field_4;
                        local2.field_8C = pointer<Object_5>(value_44)->field_0;
                        value_08 = pointer<Object_5>(result3)->field_0;
                        pointer<Object_5>(result3)->field_0 = result3;
                        value_42 = local2.field_8.field_4;
                        pointer<Object_5>(value_42)->field_4 = value_42;
                        value_43 = local2.field_8.field_4;
                        local2.field_10 = 0;
                        while (value_08 != value_43) {
                            string.length = pointer<Object_5>(value_08)->field_0;
                            exe::free(value_08);
                            value_08 = string.length;
                            value_43 = local2.field_8.field_4;
                        }
                        length10 = string.length;
                        value_84 = local2.field_8C;
                    }
                    exe::function_664AF0(&local2.field_8, &local2.field_8, pointer<Object_5>(value_43)->field_0, object17, value_84, object17, value_44, length10);
                    if (local2.field_10 != 0) {
                        if (!object16->unitInstance_3C) {
                            leave5 = true;
                            break;
                        }
                        unitInstance_3C2 = object16->unitInstance_3C.get();
                        local2.field_2.field_0 = 0;
                        if (callVirtual<bool>(unitInstance_3C2, 23 /* IsKindOf */, {70})) {
                            exe::NativeString_Assign(&local2.field_30, kText_InferiorFailure);
                            callVirtual(object16->unitInstance_3C.get(), 102, {&local2.field_30, 0, &local2.field_2});
                            local2.field_30.destroy();
                            local2.field_6 = 1;
                            if (local2.field_2.field_0 == 0) {
                                leave5 = true;
                                break;
                            }
                            unitInstance_3C3 = object16->unitInstance_3C.get();
                            local2.field_2.field_2 = 1;
                            local2.field_48 = exe::UnitInstance_GetHealth(unitInstance_3C3);
                            leave5 = true;
                            break;
                        }
                        if (callVirtual<bool>(object16->unitInstance_3C.get(), 23 /* IsKindOf */, {69})) {
                            exe::NativeString_Assign(&local2.field_38, kText_InferiorFailure);
                            callVirtual(object16->unitInstance_3C.get(), 102, {&local2.field_38, 0, &local2.field_2});
                            local2.field_38.destroy();
                            local2.field_2.field_1 = 1;
                            if (local2.field_2.field_0 == 0) {
                                leave5 = true;
                                break;
                            }
                            unitInstance_3C4 = object16->unitInstance_3C.get();
                            local2.field_2.field_3 = 1;
                            local2.field_40 = exe::UnitInstance_GetHealth(unitInstance_3C4);
                            leave5 = true;
                            break;
                        }
                        if (!callVirtual<bool>(object16->unitInstance_3C.get(), 23 /* IsKindOf */, {9})) {
                            leave5 = true;
                            break;
                        }
                        object_31 = g_E188A8.get();
                        unitInstance_3C5 = object16->unitInstance_3C.get();
                        value32 = at<s32>(pointer<u8>(at<s32>(object_31, object_31->field_18EC * 4 + 6348)), 40);
                        if (unitInstance_3C5->field_54 == value32) {
                            p17 = &self->field_42C;
                            value30 = addressOf(&unitInstance_3C5->field_538->field_70);
                            local2.field_60 = self->field_430;
                            find2 = as<Object_30>(exe::STL_IntMap_Find(p17, &local2.field_64, value30));
                            checked::checkIteratorOwner(at<u32>(find2, 0), addressOf(p17));
                            if (find2->field_4 == local2.field_60) {
                                unitInstance_3C = object16->unitInstance_3C.get();
                                local2.field_70 = 0.0f;
                                local2.field_74 = 0.0f;
                                local2.field_78 = 1.0f;
                                local2.field_7C = 1.0f;
                                addState2 = exe::GuiIcon_AddState(self->guiIcon_1CC, unitInstance_3C->field_538->field_D4, &local2.field_70);
                                *exe::STL_Map_Subscript(p17, &object16->unitInstance_3C->field_538->field_70) = addState2;
                                at<s32>(&string, 8) = addState2;
                            }
                            else {
                                subscript2 = exe::STL_Map_Subscript(p17, &object16->unitInstance_3C->field_538->field_70);
                                at<s32>(&string, 8) = *subscript2;
                            }
                        }
                        local2.field_7 = 1;
                        leave5 = true;
                        break;
                    }
                } while (false);
                if (!leave5 && self->field_204 == 0) self->field_204 = 1;
                exe::function_4E8150(&local2.field_8);
                const u32 characters15 = local2.field_14.characters.address;
                checked::checkIterator(characters15 != local2.field_50);
                value29 = at<s32>(pointer<char>(characters15), 0);
                local2.field_14.characters.address = value29;
            }
        }
        bool leave6 = false;
        GuiWidget* guiWidget_130{};
        float length11{};
        do {
            callVirtual(self->guiWidget_12C.get(), 13 /* SetVisible */, {0});
            callVirtual(self->guiWidget_130.get(), 13 /* SetVisible */, {0});
            callVirtual(self->guiWidget_134.get(), 13 /* SetVisible */, {0});
            if (local2.field_2.field_1 == 0) {
                if (local2.field_6 != 0) {
                    callVirtual(self->guiIcon_1CC.get(), 34 /* SelectState */, {0, 0, 1.0f});
                    if (local2.field_2.field_2 == 0) {
                        leave6 = true;
                        break;
                    }
                    callVirtual(self->guiWidget_12C.get(), 13 /* SetVisible */, {1});
                    string.length = bitsOf(1.0f - local2.field_48);
                    length11 = floatOf(string.length);
                    break;
                }
            }
            else if (local2.field_6 != 0) {
                callVirtual(self->guiIcon_1CC.get(), 34 /* SelectState */, {3, 0, 1.0f});
                if (local2.field_2.field_2 != 0) {
                    callVirtual(self->guiWidget_134.get(), 13 /* SetVisible */, {1});
                    auto* guiWidget_134 = self->guiWidget_134.get();
                    string.length = bitsOf((1.0f - local2.field_48) * 0.5f);
                    exe::GuiWidget_SetQuadFloats(guiWidget_134, string.length, s32(floatBits(0.7853f)), 0, 1.0f);
                    callVirtual(self->guiWidget_134.get(), 19 /* SetAlpha */, {s32(floatBits(0.4f))});
                }
                if (local2.field_2.field_3 == 0) {
                    leave6 = true;
                    break;
                }
                callVirtual(self->guiWidget_130.get(), 13 /* SetVisible */, {1});
                auto* guiWidget_1302 = self->guiWidget_130.get();
                string.length = bitsOf((1.0f - local2.field_40) * 0.5f);
                exe::GuiWidget_SetQuadFloats(guiWidget_1302, string.length, s32(floatBits(3.9268f)), 0, 1.0f);
                guiWidget_130 = self->guiWidget_130.get();
                callVirtual(guiWidget_130, 19 /* SetAlpha */, {s32(floatBits(0.4f))});
                leave6 = true;
                break;
            }
            if (local2.field_7 != 0) {
                auto* guiIcon_1CC2 = self->guiIcon_1CC.get();
                const s32 value33 = at<s32>(&string, 8);
                if (value33 == 0) {
                    callVirtual(guiIcon_1CC2, 34 /* SelectState */, {1, 0, 1.0f});
                    leave6 = true;
                    break;
                }
                callVirtual(guiIcon_1CC2, 34 /* SelectState */, {value33, 0, 1.0f});
                leave6 = true;
                break;
            }
            if (local2.field_2.field_1 == 0) {
                leave6 = true;
                break;
            }
            callVirtual(self->guiIcon_1CC.get(), 34 /* SelectState */, {2, 0, 1.0f});
            if (local2.field_2.field_3 == 0) {
                leave6 = true;
                break;
            }
            callVirtual(self->guiWidget_12C.get(), 13 /* SetVisible */, {1});
            string.length = bitsOf(1.0f - local2.field_40);
            length11 = floatOf(string.length);
        } while (false);
        if (!leave6) {
            exe::GuiWidget_SetQuadFloats(self->guiWidget_12C, length11, 0, 0, 1.0f);
            guiWidget_130 = self->guiWidget_12C.get();
            callVirtual(guiWidget_130, 19 /* SetAlpha */, {s32(floatBits(0.4f))});
        }
        exe::function_5A0B80(&local2.field_4C);
        if (self->field_34C != 0) {
            auto* child_08 = self->allSites.field_4->field_0.get();
            auto* object18 = &self->allSites;
            for (;;) {
                auto* child_45 = object18->field_4.get();
                checked::checkIterator(addressOf(object18) == addressOf(&self->allSites));
                if (child_08 == child_45) break;
                checked::checkIterator(child_08 != object18->field_4.get());
                local2.field_1C.address = child_08->field_8.address;
                exe::function_5AAAF0(&local2.field_20, &child_08->field_C);
                auto* guiWidget_18 = child_08->guiWidget_18.get();
                local2.guiWidget_2C.address = addressOf(guiWidget_18);
                callVirtual(guiWidget_18, 13 /* SetVisible */, {0});
                exe::function_5A0B80(&local2.field_20);
                checked::checkIterator(child_08 != object18->field_4.get());
                child_08 = child_08->field_0.get();
            }
            auto* child_09 = self->sites.field_4->field_0.get();
            auto* object19 = &self->sites;
            for (;;) {
                auto* child_46 = object19->field_4.get();
                checked::checkIterator(addressOf(object19) == addressOf(&self->sites));
                if (child_09 == child_46) break;
                checked::checkIterator(child_09 != object19->field_4.get());
                local2.field_1C.address = child_09->field_8.field_0.address;
                exe::function_5AAAF0(&local2.field_20, &child_09->field_8.field_4);
                auto* guiWidget_102 = child_09->field_8.guiWidget_10.get();
                local2.guiWidget_2C.address = addressOf(guiWidget_102);
                callVirtual(guiWidget_102, 34, {1, 0, 1.0f});
                exe::function_5A0B80(&local2.field_20);
                checked::checkIterator(child_09 != object19->field_4.get());
                local2.field_1C.address = child_09->field_8.field_0.address;
                exe::function_5AAAF0(&local2.field_20, &child_09->field_8.field_4);
                auto* guiWidget_103 = child_09->field_8.guiWidget_10.get();
                local2.guiWidget_2C.address = addressOf(guiWidget_103);
                callVirtual(guiWidget_103, 13 /* SetVisible */, {1});
                exe::function_5A0B80(&local2.field_20);
                checked::checkIterator(child_09 != object19->field_4.get());
                child_09 = child_09->field_0.get();
            }
            checked::checkIteratorNode(self->siteCursor.address, self->field_354.address);
            auto* child_3542 = self->field_354.get();
            auto* object20 = &child_3542->field_8;
            local2.field_1C.address = child_3542->field_8.field_0.address;
            exe::function_5AAAF0(&local2.field_20, &object20->field_4);
            auto* guiWidget_104 = object20->guiWidget_10.get();
            local2.guiWidget_2C.address = addressOf(guiWidget_104);
            exe::function_5A0B80(&local2.field_20);
            callVirtual(guiWidget_104, 34, {0, 0, 1.0f});
            exe::GuiWidget_GetResolvedPosition(guiWidget_104, &local2.field_64);
            local2.field_8.field_0 = local2.field_64;
            local2.field_8.field_4 = bitsOf(local2.field_68);
            local2.field_10 = bitsOf(self->cursorDepth);
            exe::GuiWidget_SetResolvedPosition(guiWidget_104, &local2.field_8);
        }
    }
    callVirtual(pointer<void>(at<s32>(&self->field_8C, self->field_30C * 4 + 64)), 13, {1});
}

x32::Rep rows[] = {
    {EXE_ROW(fn::hud::BSP_HudSupportManagerScreen_RefreshView), "auto_menu", "HudSupportManagerScreen_RefreshView", GAME_MEMBER(HudSupportManagerScreen_RefreshView)},
};
extern "C" const x32::Fn k3a_00670020 = GAME_MEMBER(HudSupportManagerScreen_RefreshView); extern "C" void k3_00670020(x32::Cpu& c) { k3a_00670020(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
