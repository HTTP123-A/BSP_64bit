// xnetworka49df0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetworka49df0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetworka49df0e {
namespace {
// A49DF0
// to polish: 57 places without a name, long
s32 XLiveMatchmaking_PollSearch(XLiveMatchmaking* self) {
    const s32 value_193C = self->field_193C;
    if (value_193C == 0) return value_193C;
    if (value_193C != 4) {
        if (value_193C == 3) {
            auto* object = as<Object_5>(advance(self, 242));
            const s32 value = 0;
            for (u32 i = 0u; i < self->field_1808; ++i) {
                if (at<s32>(object, s32(i) * 246) == 0) {
                    auto* child_1938 = self->field_1938.get();
                    const s32 value2 = addressOf(advance(child_1938, s32(i) * 24 + 8));
                    if (at<u8>(child_1938, s32(i) * 24 + 8) & 1) at<s32>(object, s32(i) * 246) = value2;
                }
            }
            if (self->field_1938->field_4 != 0) return 997;
        }
        else {
            if (value_193C != 2) {
                auto* p = &self->field_1944;
                if (self->field_1944 == 997) return 997;
                Object_4 local{};
                if (exe::function_A4D422(p) != 0) {
                    exe::function_A4D42E(p, &local.field_4, 0);
                    exe::function_A4D422(p);
                    return -0x7FFF0001;
                }
                self->field_193C = 4;
                u32 value_0 = self->field_1960->field_0;
                local.field_4 = value_0;
                self->field_1808 = value_0;
                if (value_0 != 0u) {
                    auto* object2 = &self->field_1870;
                    auto* object3 = as<Object_2>(self->items_E6);
                    s32 value3 = 0;
                    u32 value4 = 0u;
                    u32 value_4 = value_0;
                    u32 value5 = 0u;
                    Object_8* object4{};
                    u32 j{};
                    Object_9* child_14{};
                    Object_11* object6{};
                    Object_12* object7{};
                    Object_13* object8{};
                    s32 value_02{};
                    Object_14* object9{};
                    Object_15* object10{};
                    Object_16* object11{};
                    Object_17* object12{};
                    Object_18* object13{};
                    Object_19* object14{};
                    Object_20* object15{};
                    Object_21* object16{};
                    Object_22* object17{};
                    Object_23* object18{};
                    Object_24* object19{};
                    Object_25* object20{};
                    Object_26* object21{};
                    s32 value_10{};
                    Object_27* object22{};
                    Object_28* object23{};
                    Object_29* object24{};
                    Object_10* object5{};
                    Object_30* object25{};
                    Object_31* object26{};
                    Object_32* object27{};
                    Object_33* object28{};
                    for (;;) {
                        exe::function_A4D434(self->field_1960->field_4 + value3 + 8, &local);
                        const s32 value_03 = local.field_0;
                        object3->field_C = 0;
                        if (value_03 != 1) {
                            Object_34* object29 = pointer<Object_34>(self->field_1960->field_4 + value3);
                            at<s32>(object3, -64) = object29->field_0;
                            at<s32>(object3, -60) = object29->field_4;
                            at<s32>(object3, -56) = object29->field_2C;
                            at<s32>(object3, -52) = object29->field_30;
                            at<s32>(object3, -48) = object29->field_34;
                            at<s32>(object3, -44) = object29->field_38;
                            std::memcpy(advance(object3, -40), &object29->field_8, 36u);
                            at<s32>(object3, -4) = object29->field_3C;
                            object3->field_0 = object29->field_40;
                            object3->field_4 = object29->field_44;
                            object3->field_8 = object29->field_48;
                            const s32 value_44 = object29->field_44;
                            const s32 value6 = object29->field_40 + object29->field_3C + object29->field_48 + value_44;
                            at<s32>(object3, -214) = value6;
                            at<s32>(object3, -210) = 0;
                            at<s32>(object3, -206) = object29->field_3C;
                            at<s32>(object3, -202) = 0;
                            at<s32>(object3, -230) = 0;
                            at<s32>(object3, -226) = 0;
                            at<s32>(object3, -222) = 0;
                            at<s32>(object3, -218) = 0;
                            const s32 value7 = 0;
                            for (j = 0u; j < object29->field_4C; ++j) {
                                object5 = pointer<Object_10>(object29->field_54 + s32(j * 24));
                                if (object5->field_8 == 4) {
                                    child_14 = object5->field_14.get();
                                    object11 = as<Object_16>(advance(object3, -198));
                                    do {
                                        value_02 = child_14->field_0;
                                        object11->field_0 = u16(value_02);
                                        child_14 = advance(child_14, 2);
                                        object11 = advance(object11, 2);
                                    } while (u16(value_02) != 0);
                                }
                                object19 = pointer<Object_24>(object29->field_54 + s32(j * 24));
                                if (object19->field_0 == 0x10000030) {
                                    value_10 = object19->field_10;
                                    at<s32>(object3, -164) = value_10;
                                    at<s32>(object3, -140) = value_10;
                                }
                                object28 = pointer<Object_33>(object29->field_54 + s32(j * 24));
                                if (object28->field_0 == 0x10000048) at<s32>(object3, -160) = object28->field_10;
                                object13 = pointer<Object_18>(object29->field_54 + s32(j * 24));
                                if (object13->field_0 == 0x10000047) at<s32>(object3, -156) = object13->field_10;
                                object23 = pointer<Object_28>(object29->field_54 + s32(j * 24));
                                if (object23->field_0 == 0x200000d7) {
                                    at<s32>(object3, -88) = object23->field_10;
                                    at<s32>(object3, -84) = object23->field_14;
                                }
                                object10 = pointer<Object_15>(object29->field_54 + s32(j * 24));
                                if (object10->field_0 == 0x100000d0) at<s32>(object3, -132) = object10->field_10;
                                object21 = pointer<Object_26>(object29->field_54 + s32(j * 24));
                                if (object21->field_0 == 0x100000d6) at<s32>(object3, -128) = object21->field_10;
                                object6 = pointer<Object_11>(object29->field_54 + s32(j * 24));
                                if (object6->field_0 == 0x100000d3) at<s32>(object3, -124) = object6->field_10;
                                object16 = pointer<Object_21>(object29->field_54 + s32(j * 24));
                                if (object16->field_0 == 0x100000d5) at<s32>(object3, -120) = object16->field_10;
                                object26 = pointer<Object_31>(object29->field_54 + s32(j * 24));
                                if (object26->field_0 == 0x100000d5) at<s32>(object3, -116) = object26->field_10;
                                object9 = pointer<Object_14>(object29->field_54 + s32(j * 24));
                                if (object9->field_0 == 0x100000d1) at<s32>(object3, -112) = object9->field_10;
                                object20 = pointer<Object_25>(object29->field_54 + s32(j * 24));
                                if (object20->field_0 == 0x100000d4) at<s32>(object3, -108) = object20->field_10;
                                object4 = pointer<Object_8>(object29->field_54 + s32(j * 24));
                                if (object4->field_0 == 0x100000cf) at<s32>(object3, -104) = object4->field_10;
                                object14 = pointer<Object_19>(object29->field_54 + s32(j * 24));
                                if (object14->field_0 == 0x100000ce) at<s32>(object3, -100) = object14->field_10;
                                object24 = pointer<Object_29>(object29->field_54 + s32(j * 24));
                                if (object24->field_0 == 0x100000d2) at<s32>(object3, -96) = object24->field_10;
                                object7 = pointer<Object_12>(object29->field_54 + s32(j * 24));
                                if (object7->field_0 == 0x100000c9 && object7->field_10 == 1) at<s32>(object3, -136) = 4;
                                object17 = pointer<Object_22>(object29->field_54 + s32(j * 24));
                                if (object17->field_0 == 0x100000cb && object17->field_10 == 1) at<s32>(object3, -136) = 6;
                                object27 = pointer<Object_32>(object29->field_54 + s32(j * 24));
                                if (object27->field_0 == 0x100000ca && object27->field_10 == 1) at<s32>(object3, -136) = 5;
                                object15 = pointer<Object_20>(object29->field_54 + s32(j * 24));
                                if (object15->field_0 == 0x100000cc && object15->field_10 == 1) at<s32>(object3, -136) = 7;
                                object25 = pointer<Object_30>(object29->field_54 + s32(j * 24));
                                if (object25->field_0 == 0x100000cd && object25->field_10 == 1) at<s32>(object3, -136) = 0;
                                object12 = pointer<Object_17>(object29->field_54 + s32(j * 24));
                                if (object12->field_0 == 0x200000db) {
                                    at<s32>(object3, -72) = object12->field_10;
                                    at<s32>(object3, -68) = object12->field_14;
                                }
                                object22 = pointer<Object_27>(object29->field_54 + s32(j * 24));
                                if (object22->field_0 == 0x200000d8) {
                                    at<s32>(object3, -80) = object22->field_10;
                                    at<s32>(object3, -76) = object22->field_14;
                                }
                                object8 = pointer<Object_13>(object29->field_54 + s32(j * 24));
                                if (object8->field_0 == 0x100000d9) at<s32>(object3, -152) = object8->field_10;
                                object18 = pointer<Object_23>(object29->field_54 + s32(j * 24));
                                if (object18->field_0 == 0x100000da) at<s32>(object3, -148) = object18->field_10;
                            }
                            if (at<s32>(object3, -136) == 0) at<s32>(object3, -136) = at<s32>(object3, -132);
                            value4 = value5 + 1;
                            value_4 = local.field_4;
                            object3->field_C = 0;
                            at<s32>(object2, -100) = addressOf(advance(object3, -40));
                            object2->field_0.address = addressOf(advance(object3, -64));
                            object2->field_64.address = addressOf(advance(object3, -56));
                            object3 = advance(object3, 246);
                            object2 = advance(object2, 4);
                            value5 = value4;
                        }
                        value3 += 92;
                        const u32 value8 = value_0 - 1;
                        if (value_0 == 1u) break;
                        value_0 = value8;
                    }
                    if (value4 < value_4) self->field_1808 = value4;
                    if (value4 != 0u) {
                        auto* object30 = &self->field_1870;
                        void* p2 = &self->field_180C;
                        if (exe::XNetQosLookup(value4, p2, object30, &self->field_1870.field_64, 0, 0, 0, 8, 64000, 0, 0, &self->field_1938) == 0) {
                            self->field_193C = 3;
                        }
                    }
                }
                return 0;
            }
            if (self->field_1938->field_4 != 0) return 997;
            u32 value_1808 = self->field_1808;
            if (value_1808 != 0u) {
                auto* object31 = as<Object_5>(advance(self, 242));
                s32 value9 = 0;
                s32 value10 = 0;
                for (;;) {
                    auto* child_19382 = self->field_1938.get();
                    const u32 value_8 = child_19382->items_8[value9];
                    void* p3 = as<void>(&child_19382->items_8[value9]);
                    if (value_8 & 2 && !(value_8 & 4)) {
                        object31->field_0.address = addressOf(p3);
                        ++value10;
                        object31 = advance(object31, 246);
                    }
                    else {
                        exe::XLiveMatchmaking_RemoveResultAt(self, value10);
                    }
                    value9 += 24;
                    const u32 value11 = value_1808 - 1;
                    if (value_1808 == 1u) break;
                    value_1808 = value11;
                }
            }
        }
        self->field_193C = 12;
    }
    return self->field_1940;
}

// A4A380
XLiveHostQos* XLiveHostQos_Construct(XLiveHostQos* self) {
    part<s32>(self->items_3E, 58) = 0;
    part<s32>(self->items_3E, 78) = 0;
    part<s32>(self->items_3E, 82) = 1;
    part<s32>(self->items_3E, 74) = 0;
    return self;
}

// A4A3A0
Object_6* XLiveHostQos_ReleaseLookup(XLiveHostQos* self) {
    Object_6* result = pointer<Object_6>(part<s32>(self->items_3E, 74));
    if (result) {
        result = exe::function_A4D45E(result);
        part<s32>(self->items_3E, 74) = 0;
    }
    part<s32>(self->items_3E, 58) = 0;
    return result;
}

// A4A3D0
s32 XLiveHostQos_FinishIfComplete(XLiveHostQos* self, u32, u32) {
    if (part<s32>(self->items_3E, 78) == 4) {
        Object_6* object = pointer<Object_6>(part<s32>(self->items_3E, 74));
        if (object) {
            exe::function_A4D45E(object);
            part<s32>(self->items_3E, 74) = 0;
        }
        part<s32>(self->items_3E, 58) = 0;
        part<s32>(self->items_3E, 78) = 0;
    }
    return part<s32>(self->items_3E, 78) != 0 ? -0x7FFF0001 : 0;
}

// A4A420
// to polish: 9 places without a name
s32 XLiveHostQos_ReleaseAndRelinkEntries(XLiveHostQos* self) {
    if (part<s32>(self->items_3E, 78) != 4) return -0x7FFF0001;
    Object_6* object = pointer<Object_6>(part<s32>(self->items_3E, 74));
    auto* p = as<Ref<Object_6>>(advance(self, 136));
    if (object) {
        exe::function_A4D45E(object);
        (*p).address = 0;
    }
    const u32 value = part<s32>(self->items_3E, 58);
    if (value == 0u) return 0;
    auto* object2 = as<Object_3>(advance(self, 128));
    auto* object3 = as<Object_36>(self->items_3E);
    u32 value2 = value;
    for (;;) {
        object3->field_34 = 0;
        object2->field_0.address = addressOf(advance(object3, -24));
        at<s32>(object2, -4) = addressOf(object3);
        object2->field_4.address = addressOf(advance(object3, -16));
        object2 = advance(object2, 4);
        object3 = advance(object3, 118);
        const u32 value3 = value2 - 1;
        if (value2 == 1u) break;
        value2 = value3;
    }
    void* p2 = as<void>(advance(self, 124));
    if (exe::XNetQosLookup(value, p2, advance(self, 128), advance(self, 132), 0, 0, 0, 8, 64000, 0, 0, p) != 0) return -0x7FFFBFFB;
    part<s32>(self->items_3E, 78) = 3;
    return 0;
}

// A4A4E0
// to polish: 36 places without a name
s32 XLiveHostQos_Poll(XLiveHostQos* self) {
    const s32 value = part<s32>(self->items_3E, 78);
    if (value == 0) return 0;
    if (value != 4) {
        if (value == 3) {
            auto* object = as<Object_37>(advance(self, 114));
            const s32 value2 = 0;
            for (u32 i = 0u; i < u32(part<s32>(self->items_3E, 58)); ++i) {
                if (at<s32>(object, s32(i) * 118) == 0) {
                    Object_6* object2 = pointer<Object_6>(part<s32>(self->items_3E, 74));
                    const s32 value3 = addressOf(advance(object2, s32(i) * 24 + 8));
                    if (at<u8>(object2, s32(i) * 24 + 8) & 1) at<s32>(object, s32(i) * 118) = value3;
                }
            }
            if (at<s32>(pointer<u8>(part<s32>(self->items_3E, 74)), 4) != 0) return 997;
        }
        else {
            if (value != 2) {
                auto* p = as<s32>(advance(self, 148));
                if (part<s32>(self->items_3E, 86) == 997) return 0;
                u32 local{};
                if (exe::function_A4D422(p) != 0) {
                    exe::function_A4D42E(p, &local, 0);
                    exe::function_A4D422(p);
                    return -0x7FFF0001;
                }
                part<s32>(self->items_3E, 78) = 4;
                u32 local2 = at<s32>(pointer<u8>(part<s32>(self->items_3E, 114)), 0);
                local = local2;
                part<s32>(self->items_3E, 58) = local2;
                if (local2 != 0u) {
                    auto* object3 = as<Object_3>(advance(self, 128));
                    auto* object4 = as<Object_38>(advance(self, 102));
                    s32 value4 = 0;
                    for (;;) {
                        Object_39* object5 = pointer<Object_39>(at<s32>(pointer<u8>(part<s32>(self->items_3E, 114)), 4) + value4);
                        auto* object6 = as<Object_40>(advance(object4, -56));
                        at<s32>(object4, -64) = object5->field_0;
                        at<s32>(object4, -60) = object5->field_4;
                        object6->field_0 = object5->field_2C;
                        object6->field_4 = object5->field_30;
                        object6->field_8 = object5->field_34;
                        value4 += 92;
                        object6->field_C = object5->field_38;
                        std::memcpy(advance(object4, -40), &object5->field_8, 36u);
                        at<s32>(object4, -4) = object5->field_3C;
                        at<s32>(object4, 0) = object5->field_40;
                        at<s32>(object4, 4) = object5->field_44;
                        at<s32>(object4, 8) = object5->field_48;
                        at<s32>(object4, 12) = 0;
                        at<s32>(object3, -4) = addressOf(advance(object4, -40));
                        object3->field_0.address = addressOf(advance(object4, -64));
                        object3->field_4.address = addressOf(object6);
                        object3 = advance(object3, 4);
                        object4 = advance(object4, 118);
                        const u32 value5 = local2 - 1;
                        if (local2 == 1u) break;
                        local2 = value5;
                    }
                    local2 = local;
                }
                if (local2 != 0u) {
                    auto* object7 = as<Object_3>(advance(self, 128));
                    void* p2 = as<void>(advance(self, 124));
                    if (exe::XNetQosLookup(local2, p2, object7, advance(self, 132), 0, 0, 0, 0, 64000, 0, 0, advance(self, 136)) != 0) return 0;
                    part<s32>(self->items_3E, 78) = 2;
                }
                return 0;
            }
            if (at<s32>(pointer<u8>(part<s32>(self->items_3E, 74)), 4) != 0) return 997;
            u32 value6 = part<s32>(self->items_3E, 58);
            if (value6 != 0u) {
                auto* object8 = as<Object_37>(advance(self, 114));
                s32 value7 = 0;
                s32 value8 = 0;
                for (;;) {
                    Object_6* object9 = pointer<Object_6>(part<s32>(self->items_3E, 74));
                    const u32 value_8 = object9->items_8[value7];
                    void* p3 = as<void>(&object9->items_8[value7]);
                    if (value_8 & 2 && !(value_8 & 4)) {
                        object8->field_0.address = addressOf(p3);
                        ++value8;
                        object8 = advance(object8, 118);
                    }
                    else {
                        exe::XLiveHostQos_RemoveEntryAt(self, value8);
                    }
                    value7 += 24;
                    const u32 value9 = value6 - 1;
                    if (value6 == 1u) break;
                    value6 = value9;
                }
            }
        }
        part<s32>(self->items_3E, 78) = 4;
    }
    return part<s32>(self->items_3E, 82);
}

// A4A790
// to polish: 13 places without a name
void XLiveSession_TerminateXNet(XLiveSession* self) {
    self->field_158 = 0;
    self->field_160 = 0;
    if (self->field_130 != 0) {
        const s32 xNetQosListen = exe::XNetQosListen(&self->field_C7, 0, 0, 0, 16);
        if (xNetQosListen == 0) {
            self->field_130 = 0;
        }
        else {
            exe::function_4254B0(xNetQosListen, kText_Warning_Failed_to_stop_QoS_listener_erro, xNetQosListen);
        }
    }
    if (self->field_15C == 0) return;
    const s32 value = at<u8>(self, 189);
    const s32 value2 = at<u8>(self, 188);
    const s32 value3 = at<u8>(self, 187);
    const s32 value4 = at<u8>(self, 186);
    const s32 value5 = at<u8>(self, 185);
    const s32 value_A0 = self->items_A0[24];
    exe::function_4254B0_9(value4, kText_x_x_x_x_x_x_x_x_UnregisterKey_cNetworkCo, value_A0, value5, value4, value3, value2, value, at<u8>(self, 190), at<u8>(self, 191));
    exe::function_A4D488(advance(self, 184));
    self->field_15C = 0;
}

// A4A850
void XLiveSystem_PublishUserProperty10000030(u32) {
    auto* object_45 = g_E188A8.get();
    if (object_45->field_5FC != 0) {
        Object_43* object = pointer<Object_43>(object_45->field_5FC + 4248);
        exe::XUserSetProperty(exe::XenonSystemManager_GetActiveUserSlot(g_F8ABE8), 0x10000030, 4, object);
    }
}

// A4A890
// to polish: 13 places without a name
void XLiveSession_SetUserProperties(XLiveSession* self, Object_46* object, s32 arg2, s32 arg3, s32 arg4, s32 arg5, u32 arg6, u32 arg7, s32 arg8) {
    Object_43& local3 = argumentObject<Object_43>(2);
    const s32 activeUserSlot = exe::XenonSystemManager_GetActiveUserSlot(g_F8ABE8);
    const s32 value_58 = self->field_58;
    const bool yes = value_58 == 0 || value_58 == 1 || value_58 == 2 || value_58 == 3;
    const s32 value_0 = object->items_0[2];
    const s32 value_18 = local3.field_18;
    Object_43 local{};
    local.field_0 = 1;
    Object_43 local2{};
    local2.field_0 = 0;
    if (value_58 != value_0 || u8(value_18) != 0) {
        auto* object2 = yes ? &local : &local2;
        exe::XUserSetProperty(activeUserSlot, 0x100000cd, 4, object2);
        auto* object3 = self->field_58 == 4 ? &local : &local2;
        exe::XUserSetProperty(activeUserSlot, 0x100000c9, 4, object3);
        auto* object4 = self->field_58 == 5 ? &local : &local2;
        exe::XUserSetProperty(activeUserSlot, 0x100000ca, 4, object4);
        auto* object5 = self->field_58 == 6 ? &local : &local2;
        exe::XUserSetProperty(activeUserSlot, 0x100000cb, 4, object5);
        auto* object6 = self->field_58 == 7 ? &local : &local2;
        exe::XUserSetProperty(activeUserSlot, 0x100000cc, 4, object6);
    }
    if (local3.field_0 != self->field_44 || u8(value_18) != 0) exe::XUserSetProperty(activeUserSlot, 0x10000048, 4, &local3);
    if (local3.field_4 != self->field_40 || u8(value_18) != 0) exe::XUserSetProperty(activeUserSlot, 0x10000047, 4, &local3.field_4);
    if (local3.field_10 != self->field_48 || u8(value_18) != 0) {
        exe::XUserSetProperty(activeUserSlot, 0x100000d9, 4, &local3.field_10);
    }
    if (local3.field_14 != self->field_4C || u8(value_18) != 0) {
        exe::XUserSetProperty(activeUserSlot, 0x100000da, 4, &local3.field_14);
    }
    auto* object7 = as<Object_43>(self->items_A0);
    if (self->field_98 != part<s32>(self->items_A0, 0) || self->field_9C != object7->field_4 || u8(value_18) != 0) {
        exe::XUserSetProperty(activeUserSlot, 0x200000db, 8, object7);
    }
    auto* object8 = as<Object_43>(advance(self, 184));
    if (self->field_90 != at<s32>(self, 184) || self->field_94 != object8->field_4 || local3.field_18 != 0) {
        exe::XUserSetProperty(activeUserSlot, 0x200000d8, 8, object8);
    }
    if (self->field_88 != local3.field_8 || self->field_8C != local3.field_C || local3.field_18 != 0) {
        exe::XUserSetProperty(activeUserSlot, 0x200000d7, 8, &local3.field_8);
    }
    auto* object9 = as<Object_43>(object->items_C);
    if (self->field_5C != part<s32>(object->items_C, 0) || local3.field_18 != 0) {
        exe::XUserSetProperty(activeUserSlot, 0x100000d0, 4, object9);
    }
    auto* object10 = as<Object_43>(advance(object, 16));
    if (self->field_60 != part<s32>(object->items_C, 4) || local3.field_18 != 0) {
        exe::XUserSetProperty(activeUserSlot, 0x100000d6, 4, object10);
    }
    auto* object11 = as<Object_43>(advance(object, 20));
    if (self->field_64 != part<s32>(object->items_C, 8) || local3.field_18 != 0) {
        exe::XUserSetProperty(activeUserSlot, 0x100000d3, 4, object11);
    }
    auto* object12 = as<Object_43>(advance(object, 24));
    if (self->field_68 != part<s32>(object->items_C, 12) || local3.field_18 != 0) {
        exe::XUserSetProperty(activeUserSlot, 0x100000d5, 4, object12);
    }
    auto* object13 = as<Object_43>(advance(object, 28));
    if (self->field_6C != part<s32>(object->items_C, 16) || local3.field_18 != 0) {
        exe::XUserSetProperty(activeUserSlot, 0x100000d5, 4, object13);
    }
    auto* object14 = as<Object_43>(advance(object, 32));
    if (self->field_70 != part<s32>(object->items_C, 20) || local3.field_18 != 0) {
        exe::XUserSetProperty(activeUserSlot, 0x100000d1, 4, object14);
    }
    auto* object15 = as<Object_43>(advance(object, 36));
    if (self->field_74 != at<s32>(object, 36) || local3.field_18 != 0) exe::XUserSetProperty(activeUserSlot, 0x100000d4, 4, object15);
    auto* object16 = as<Object_43>(object->items_28);
    if (self->field_78 != part<s32>(object->items_28, 0) || local3.field_18 != 0) {
        exe::XUserSetProperty(activeUserSlot, 0x100000cf, 4, object16);
    }
    auto* object17 = as<Object_43>(advance(object, 44));
    if (self->field_7C != part<s32>(object->items_28, 4) || local3.field_18 != 0) {
        exe::XUserSetProperty(activeUserSlot, 0x100000ce, 4, object17);
    }
    auto* object18 = as<Object_43>(advance(object, 48));
    if (self->field_80 != part<s32>(object->items_28, 8) || local3.field_18 != 0) {
        exe::XUserSetProperty(activeUserSlot, 0x100000d2, 4, object18);
    }
    const s32 value_4 = local3.field_4;
    const s32 value_10 = local3.field_10;
    self->field_44 = local3.field_0;
    const s32 value_14 = local3.field_14;
    self->field_40 = value_4;
    self->field_4C = value_14;
    self->field_48 = value_10;
    auto* object19 = &self->field_50;
    s32 value = 0;
    do {
        object19->field_0 = object->items_0[value];
        ++value;
        object19 = advance(object19, 4);
    } while (value < 14);
    const s32 value_42 = object8->field_4;
    self->field_90 = object8->field_0;
    self->field_94 = value_42;
    const s32 value_8 = local3.field_8;
    self->field_98 = part<s32>(self->items_A0, 0);
    const s32 value_C = local3.field_C;
    self->field_9C = part<s32>(self->items_A0, 4);
    self->field_88 = value_8;
    self->field_8C = value_C;
}

// A4AC40
// to polish: 5 places without a name
s32 XLiveSession_Create(XLiveSession* self) {
    if (self->field_158 != 0) {
        self->field_158 = 0;
        self->field_160 = 0;
    }
    self->field_110.field_0 = 0;
    auto* object = &self->field_110;
    object->field_4 = 0;
    object->field_8 = 0;
    object->field_C = 0;
    object->field_10 = 0;
    object->field_14 = 0;
    object->field_18 = 0;
    auto* xenonSystemManager = g_F8ABE8.get();
    exe::function_A4D3F2(exe::XenonSystemManager_GetActiveUserSlot(xenonSystemManager), 32779, 0);
    s32 value{};
    s32 value2{};
    if (g_F8A2FC->field_4D == 0) {
        value2 = 1;
        value = 1071;
    }
    else {
        value2 = 0;
        value = 1087;
    }
    exe::function_4254B0_1(exe::function_A4D3F2(exe::XenonSystemManager_GetActiveUserSlot(xenonSystemManager), 32778, value2), kText_CSession_Create_XSessionCreate);
    const s32 value_3C = self->field_3C;
    const s32 value_34 = self->field_34;
    const s32 xSessionCreate = exe::XSessionCreate(value, exe::XenonSystemManager_GetActiveUserSlot(xenonSystemManager), value_34, value_3C, &self->field_108, &self->field_C7, object, &self->field_12C);
    auto* object_45 = g_E188A8.get();
    if (object_45->field_5FC != 0) {
        Object_43* object2 = pointer<Object_43>(object_45->field_5FC + 4248);
        exe::XUserSetProperty(exe::XenonSystemManager_GetActiveUserSlot(g_F8ABE8), 0x10000030, 4, object2);
        object_45 = g_E188A8.get();
    }
    u32 value_73C = object_45->field_73C;
    const u32 value_358 = xenonSystemManager->field_358;
    if (value_358 > value_73C) value_73C = value_358;
    const u32 value_740 = object_45->field_740;
    u32 value_35C = xenonSystemManager->field_35C;
    if (value_35C <= value_740) value_35C = value_740;
    const s32 value3 = s8(object_45->field_201D);
    const s32 value4 = s8(object_45->field_201C);
    auto* object3 = &object_45->field_2020;
    exe::XLiveSession_SetUserProperties(self, object3, value4, value3, at<s32>(&object_45->field_2020, 64), at<s32>(&object_45->field_2020, 68), value_73C, value_35C, 1);
    if (xSessionCreate == 997) {
        at<u8>(self, 196) = 0;
        at<u8>(self, 197) = 0;
        at<u8>(self, 198) = 0;
        self->field_158 = 1;
    }
    return 0;
}

// A4ADC0
s32 XLiveSession_Delete(XLiveSession* self) {
    if (self->field_158 != 0) exe::XLiveSession_End(self);
    const s32 value_158 = self->field_158;
    if (value_158 <= 0) return 0;
    if (value_158 <= 3) {
        exe::function_A4D416(&self->field_110);
        self->field_158 = 0;
        self->field_160 = 0;
    }
    else if (value_158 != 4) return 0;
    self->field_15C = 0;
    self->field_110.field_0 = 0;
    auto* object = &self->field_110;
    object->field_4 = 0;
    object->field_8 = 0;
    object->field_C = 0;
    object->field_10 = 0;
    object->field_14 = 0;
    object->field_18 = 0;
    exe::function_4254B0_1(0, kText_ONLINE_CSesssion_Delete);
    if (at<u8>(self, 197) != 0) return 0;
    const s32 xSessionDelete = exe::XSessionDelete(self->field_12C, object);
    self->field_158 = 3;
    return xSessionDelete;
}

// A4AE70
s32 XLiveSession_JoinLocalPlayer(XLiveSession* self, s32 extra) {
    exe::function_4254B0_1(extra, kText_ONLINE_Server_Join_Local_Player);
    const s32 activeUserSlot = exe::XenonSystemManager_GetActiveUserSlot(g_F8ABE8);
    const s32 value_12C = self->field_12C;
    Object_49 local{};
    local.field_4 = activeUserSlot;
    local.field_0 = 0;
    if (exe::XSessionJoinLocal(value_12C, 1, &local.field_4, &local, 0) == 0) return 0;
    return exe::function_A4D422(0);
}

// ---- functions whose arguments come in registers
void enter_A4AE70(Cpu& c) { enterPrivate(c, 0, [&] { return XLiveSession_JoinLocalPlayer(incoming<XLiveSession*>(c.ecx), incoming<s32>(c.eax)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::network::BSP_XLiveMatchmaking_PollSearch), "auto_network", "XLiveMatchmaking_PollSearch", GAME_MEMBER(XLiveMatchmaking_PollSearch)},
    {EXE_ROW(fn::network::BSP_XLiveHostQos_Construct), "auto_network", "XLiveHostQos_Construct", GAME_MEMBER(XLiveHostQos_Construct)},
    {EXE_ROW(fn::network::XLiveHostQos_ReleaseLookup), "auto_network", "XLiveHostQos_ReleaseLookup", GAME_MEMBER(XLiveHostQos_ReleaseLookup)},
    {EXE_ROW(fn::network::BSP_XLiveHostQos_FinishIfComplete), "auto_network", "XLiveHostQos_FinishIfComplete", GAME_MEMBER(XLiveHostQos_FinishIfComplete)},
    {EXE_ROW(fn::network::BSP_XLiveHostQos_ReleaseAndRelinkEntries), "auto_network", "XLiveHostQos_ReleaseAndRelinkEntries", GAME_MEMBER(XLiveHostQos_ReleaseAndRelinkEntries)},
    {EXE_ROW(fn::network::BSP_XLiveHostQos_Poll), "auto_network", "XLiveHostQos_Poll", GAME_MEMBER(XLiveHostQos_Poll)},
    {EXE_ROW(fn::network::BSP_XLiveSession_TerminateXNet), "auto_network", "XLiveSession_TerminateXNet", GAME_MEMBER(XLiveSession_TerminateXNet)},
    {EXE_ROW(fn::network::BSP_XLiveSystem_PublishUserProperty10000030), "auto_network", "XLiveSystem_PublishUserProperty10000030", GAME_STDCALL(XLiveSystem_PublishUserProperty10000030)},
    {EXE_ROW(fn::network::BSP_XLiveSession_SetUserProperties), "auto_network", "XLiveSession_SetUserProperties", GAME_MEMBER(XLiveSession_SetUserProperties)},
    {EXE_ROW(fn::network::BSP_XLiveSession_Create), "auto_network", "XLiveSession_Create", GAME_MEMBER(XLiveSession_Create)},
    {EXE_ROW(fn::network::BSP_XLiveSession_Delete), "auto_network", "XLiveSession_Delete", GAME_MEMBER(XLiveSession_Delete)},
    {s32(game::exe::fn::network::BSP_XLiveSession_JoinLocalPlayer), "auto_network", "XLiveSession_JoinLocalPlayer", enter_A4AE70},
};
extern "C" const x32::Fn k3a_00A49DF0 = GAME_MEMBER(XLiveMatchmaking_PollSearch); extern "C" void k3_00A49DF0(x32::Cpu& c) { k3a_00A49DF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A4A3D0 = GAME_MEMBER(XLiveHostQos_FinishIfComplete); extern "C" void k3_00A4A3D0(x32::Cpu& c) { k3a_00A4A3D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A4A420 = GAME_MEMBER(XLiveHostQos_ReleaseAndRelinkEntries); extern "C" void k3_00A4A420(x32::Cpu& c) { k3a_00A4A420(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A4A4E0 = GAME_MEMBER(XLiveHostQos_Poll); extern "C" void k3_00A4A4E0(x32::Cpu& c) { k3a_00A4A4E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A4A790 = GAME_MEMBER(XLiveSession_TerminateXNet); extern "C" void k3_00A4A790(x32::Cpu& c) { k3a_00A4A790(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A4A850 = GAME_STDCALL(XLiveSystem_PublishUserProperty10000030); extern "C" void k3_00A4A850(x32::Cpu& c) { k3a_00A4A850(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A4A890 = GAME_MEMBER(XLiveSession_SetUserProperties); extern "C" void k3_00A4A890(x32::Cpu& c) { k3a_00A4A890(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A4AC40 = GAME_MEMBER(XLiveSession_Create); extern "C" void k3_00A4AC40(x32::Cpu& c) { k3a_00A4AC40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A4ADC0 = GAME_MEMBER(XLiveSession_Delete); extern "C" void k3_00A4ADC0(x32::Cpu& c) { k3a_00A4ADC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A4A380 = GAME_MEMBER(XLiveHostQos_Construct); extern "C" void k3_00A4A380(x32::Cpu& c) { k3a_00A4A380(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00A4AE70 = &::game::xnetworka49df0e::enter_A4AE70; extern "C" void k3_00A4AE70(x32::Cpu& c) { k3a_00A4AE70(c); }   // K3 direct target (batch 6: adapter of this module)
