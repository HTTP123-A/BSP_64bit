// xmenu98c890e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu98c890e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xmenu98c890e {
namespace {
// 98C890
s32 HardwareInfo_GpuDeviceName(HardwareInfo* self) {
    s32 value{};
    if (g_E0CFF8 == 0) {
        value = 0;
    }
    else {
        Object_3* object = nullptr;
        value = 0;
        while (object->hardwareInfo_E0CFF4.get() != self) {
            ++value;
            object = pointer<Object_3>(value * 12);
            if (object->field_E0CFF8 == 0) return g_E0CFF8;
        }
    }
    return at<s32>(game::exe::var::data::gpuNames, value * 12);
}

// 98D400
s32 Localization_LanguageRowForLcid(Localization* self) {
    void* p = as<void>(advance(self, -1031));
    switch (s32(addressOf(p))) {
    case 0: {
        return 2;
    }
    case 5: {
        return 1;
    }
    case 9: {
        return 3;
    }
    case 14: {
        return 4;
    }
    case 18: {
        return 5;
    }
    default: {
        return 0;
    }
    }
}

// 98D570
void HardwareRegistry_WriteDword(HardwareRegistry* self, s32 value) {
    Object_6 local{};
    local.field_0 = value;
    exe::HardwareRegistry_WriteValue(self, 11, &local, 4);
}

// 98D590
// to polish: 2 places without a name
void HardwareRegistry_WriteString(HardwareRegistry* self, Object_6* text2) {
    const s32 value = addressOf(advance(text2, 1));
    auto* object = text2;
    for (;;) {
        auto* object2 = advance(object, 1);
        if (part<u8>(object->field_0, 0) == 0) {
            exe::HardwareRegistry_WriteValue(self, 1, text2, s32(addressOf(object2)) - value + 1);
            return;
        }
        object = object2;
    }
}

// 98E1B0
// to polish: 2 places without a name
void function_98E1B0(Object_7* self, s32 offset, s32 count, s32 ch) {
    if (count != 1) {
        auto* object = self->field_18 < 16u ? &self->field_4 : pointer<Object_8>(at<s32>(&self->field_4, 0));
        std::memset(&object->items_0[offset], s8(ch), u32(count));
        return;
    }
    if (self->field_18 < 16u) {
        self->field_4.items_0[offset] = ch;
        return;
    }
    pointer<u8>(at<s32>(&self->field_4, 0))[offset] = ch;
}

// 98E910
// to polish: 144 places without a name, block left with break, long
Object_2* HardwareInfo_BuildDefaultOptionsText(HardwareInfo* self) {
    struct { Object_9 part; u8 rest[2044]; } local_{};
    Object_9& local = local_.part;
    Object_9* object{};
    s32 value{};
    bool leave{};
    s32 value2{};
    Object_2* object2{};
    s32 recommendDetailLevel{};
    do {
        object2 = &self->field_C3C;
        at<u8>(object2, 0) = 0;
        recommendDetailLevel = exe::HardwareInfo_RecommendDetailLevel(self);
        leave = false;
        if (recommendDetailLevel == 1) {
            if (exe::HardwareInfo_SupportsDisplayMode(self, 800, 600)) {
                value = 600;
                value2 = 800;
                exe::sprintf(&local, kText_fullscreen_1);
                object = &local;
                leave = true;
            }
        }
        else {
            if (recommendDetailLevel != 2) {
                if (recommendDetailLevel != 3) break;
                if (exe::HardwareInfo_SupportsDisplayMode(self, 1280, 1024)) {
                    value = 1024;
                    value2 = 1280;
                    exe::sprintf(&local, kText_fullscreen_1);
                    object = &local;
                    leave = true;
                    break;
                }
            }
            if (exe::HardwareInfo_SupportsDisplayMode(self, 1024, 768)) {
                value = 768;
                value2 = 1024;
                exe::sprintf(&local, kText_fullscreen_1);
                object = &local;
                leave = true;
            }
        }
    } while (false);
    if (!leave) {
        value = 480;
        value2 = 640;
        exe::sprintf(&local, kText_fullscreen_1);
        object = &local;
    }
    Object_9* object3{};
    for (;;) {
        object3 = as<Object_9>(advance(&object->items_0[0], 1));
        if (at<u8>(&object->items_0[0], 0) == 0) break;
        object = object3;
    }
    const u32 value3 = s32(addressOf(object3) - addressOf(&local));
    auto* object4 = as<Object_10>(advance(object2, -1));
    Object_10* object5{};
    for (;;) {
        object5 = as<Object_10>(advance(&object4->items_0[0], 1));
        if (at<u8>(&object4->items_0[0], 1) == 0) break;
        object4 = object5;
    }
    const s32 value4 = value3 >> 2;
    std::memcpy(object5, &local, u32(value4 * 4));
    std::memcpy(&object5->items_0[value4], &local.items_0[value4], value3 & 3);
    exe::sprintf(&local, kText_Resolution_i_i, value2, value);
    auto* object6 = &local;
    Object_9* object7{};
    for (;;) {
        object7 = as<Object_9>(advance(&object6->items_0[0], 1));
        if (at<u8>(&object6->items_0[0], 0) == 0) break;
        object6 = object7;
    }
    const u32 value5 = s32(addressOf(object7) - addressOf(&local));
    auto* object8 = as<Object_10>(advance(object2, -1));
    Object_10* object9{};
    for (;;) {
        object9 = as<Object_10>(advance(&object8->items_0[0], 1));
        if (at<u8>(&object8->items_0[0], 1) == 0) break;
        object8 = object9;
    }
    const s32 value6 = value5 >> 2;
    std::memcpy(object9, &local, u32(value6 * 4));
    std::memcpy(&object9->items_0[value6], &local.items_0[value6], value5 & 3);
    exe::sprintf(&local, kText_Vsync_1);
    auto* object10 = &local;
    Object_9* object11{};
    for (;;) {
        object11 = as<Object_9>(advance(&object10->items_0[0], 1));
        if (at<u8>(&object10->items_0[0], 0) == 0) break;
        object10 = object11;
    }
    const u32 value7 = s32(addressOf(object11) - addressOf(&local));
    auto* object12 = as<Object_10>(advance(object2, -1));
    Object_10* object13{};
    for (;;) {
        object13 = as<Object_10>(advance(&object12->items_0[0], 1));
        if (at<u8>(&object12->items_0[0], 1) == 0) break;
        object12 = object13;
    }
    const s32 value8 = value7 >> 2;
    std::memcpy(object13, &local, u32(value8 * 4));
    std::memcpy(&object13->items_0[value8], &local.items_0[value8], value7 & 3);
    exe::sprintf(&local, kText_ShaderModel_i, self->field_24);
    auto* object14 = &local;
    Object_9* object15{};
    for (;;) {
        object15 = as<Object_9>(advance(&object14->items_0[0], 1));
        if (at<u8>(&object14->items_0[0], 0) == 0) break;
        object14 = object15;
    }
    const u32 value9 = s32(addressOf(object15) - addressOf(&local));
    auto* object16 = as<Object_10>(advance(object2, -1));
    Object_10* object17{};
    for (;;) {
        object17 = as<Object_10>(advance(&object16->items_0[0], 1));
        if (at<u8>(&object16->items_0[0], 1) == 0) break;
        object16 = object17;
    }
    Object_9* object18{};
    do {
        const s32 value10 = value9 >> 2;
        std::memcpy(object17, &local, u32(value10 * 4));
        std::memcpy(&object17->items_0[value10], &local.items_0[value10], value9 & 3);
        if (recommendDetailLevel == 3) {
            auto* child_14 = self->field_14.get();
            if (child_14 && self->field_18 - s32(addressOf(child_14)) >> 2 != 0) {
                const s32 value11 = self->field_18 - s32(addressOf(child_14)) >> 2;
                const s32 value12 = value11 - 1;
                checked::checkIndex<4>(advance(self, 16), value12);
                exe::sprintf(&local, kText_Antialias_i, at<s32>(self->field_14.get(), s32(u32(value12) * 4)));
                object18 = &local;
                break;
            }
        }
        exe::sprintf(&local, kText_Antialias_0);
        object18 = &local;
    } while (false);
    Object_9* object19{};
    for (;;) {
        object19 = as<Object_9>(advance(&object18->items_0[0], 1));
        if (at<u8>(&object18->items_0[0], 0) == 0) break;
        object18 = object19;
    }
    const u32 value13 = s32(addressOf(object19) - addressOf(&local));
    auto* object20 = as<Object_10>(advance(object2, -1));
    Object_10* object21{};
    for (;;) {
        object21 = as<Object_10>(advance(&object20->items_0[0], 1));
        if (at<u8>(&object20->items_0[0], 1) == 0) break;
        object20 = object21;
    }
    const s32 value14 = value13 >> 2;
    std::memcpy(object21, &local, u32(value14 * 4));
    std::memcpy(&object21->items_0[value14], &local.items_0[value14], value13 & 3);
    exe::sprintf(&local, kText_Clouds_1);
    auto* object22 = &local;
    Object_9* object23{};
    for (;;) {
        object23 = as<Object_9>(advance(&object22->items_0[0], 1));
        if (at<u8>(&object22->items_0[0], 0) == 0) break;
        object22 = object23;
    }
    const u32 value15 = s32(addressOf(object23) - addressOf(&local));
    auto* object24 = as<Object_10>(advance(object2, -1));
    Object_10* object25{};
    for (;;) {
        object25 = as<Object_10>(advance(&object24->items_0[0], 1));
        if (at<u8>(&object24->items_0[0], 1) == 0) break;
        object24 = object25;
    }
    const s32 value16 = value15 >> 2;
    std::memcpy(object25, &local, u32(value16 * 4));
    std::memcpy(&object25->items_0[value16], &local.items_0[value16], value15 & 3);
    const s32 value17 = recommendDetailLevel != 3 ? kText_Foliage_0 : kText_Foliage_1;
    exe::sprintf(&local, value17);
    auto* object26 = &local;
    Object_9* object27{};
    for (;;) {
        object27 = as<Object_9>(advance(&object26->items_0[0], 1));
        if (at<u8>(&object26->items_0[0], 0) == 0) break;
        object26 = object27;
    }
    const u32 value18 = s32(addressOf(object27) - addressOf(&local));
    auto* object28 = as<Object_10>(advance(object2, -1));
    Object_10* object29{};
    for (;;) {
        object29 = as<Object_10>(advance(&object28->items_0[0], 1));
        if (at<u8>(&object28->items_0[0], 1) == 0) break;
        object28 = object29;
    }
    const s32 value19 = value18 >> 2;
    std::memcpy(object29, &local, u32(value19 * 4));
    std::memcpy(&object29->items_0[value19], &local.items_0[value19], value18 & 3);
    const s32 value20 = recommendDetailLevel <= 1 ? kText_Shadow_0 : kText_Shadow_1;
    exe::sprintf(&local, value20);
    auto* object30 = &local;
    Object_9* object31{};
    for (;;) {
        object31 = as<Object_9>(advance(&object30->items_0[0], 1));
        if (at<u8>(&object30->items_0[0], 0) == 0) break;
        object30 = object31;
    }
    const u32 value21 = s32(addressOf(object31) - addressOf(&local));
    auto* object32 = as<Object_10>(advance(object2, -1));
    Object_10* object33{};
    for (;;) {
        object33 = as<Object_10>(advance(&object32->items_0[0], 1));
        if (at<u8>(&object32->items_0[0], 1) == 0) break;
        object32 = object33;
    }
    const s32 value22 = value21 >> 2;
    std::memcpy(object33, &local, u32(value22 * 4));
    std::memcpy(&object33->items_0[value22], &local.items_0[value22], value21 & 3);
    const s32 value23 = recommendDetailLevel <= 1 ? kText_Reflection_0 : kText_Reflection_1;
    exe::sprintf(&local, value23);
    auto* object34 = &local;
    Object_9* object35{};
    for (;;) {
        object35 = as<Object_9>(advance(&object34->items_0[0], 1));
        if (at<u8>(&object34->items_0[0], 0) == 0) break;
        object34 = object35;
    }
    const u32 value24 = s32(addressOf(object35) - addressOf(&local));
    auto* object36 = as<Object_10>(advance(object2, -1));
    Object_10* object37{};
    for (;;) {
        object37 = as<Object_10>(advance(&object36->items_0[0], 1));
        if (at<u8>(&object36->items_0[0], 1) == 0) break;
        object36 = object37;
    }
    const s32 value25 = value24 >> 2;
    std::memcpy(object37, &local, u32(value25 * 4));
    std::memcpy(&object37->items_0[value25], &local.items_0[value25], value24 & 3);
    const s32 value26 = recommendDetailLevel <= 1 ? kText_OceanDetail_0 : kText_OceanDetail_1;
    exe::sprintf(&local, value26);
    auto* object38 = &local;
    Object_9* object39{};
    for (;;) {
        object39 = as<Object_9>(advance(&object38->items_0[0], 1));
        if (at<u8>(&object38->items_0[0], 0) == 0) break;
        object38 = object39;
    }
    const u32 value27 = s32(addressOf(object39) - addressOf(&local));
    auto* object40 = as<Object_10>(advance(object2, -1));
    Object_10* object41{};
    for (;;) {
        object41 = as<Object_10>(advance(&object40->items_0[0], 1));
        if (at<u8>(&object40->items_0[0], 1) == 0) break;
        object40 = object41;
    }
    const s32 value28 = value27 >> 2;
    std::memcpy(object41, &local, u32(value28 * 4));
    std::memcpy(&object41->items_0[value28], &local.items_0[value28], value27 & 3);
    const s32 value29 = recommendDetailLevel <= 1 ? kText_TextureDetail_0 : kText_TextureDetail_2;
    exe::sprintf(&local, value29);
    auto* object42 = &local;
    Object_9* object43{};
    for (;;) {
        object43 = as<Object_9>(advance(&object42->items_0[0], 1));
        if (at<u8>(&object42->items_0[0], 0) == 0) break;
        object42 = object43;
    }
    const u32 value30 = s32(addressOf(object43) - addressOf(&local));
    auto* object44 = as<Object_10>(advance(object2, -1));
    Object_10* object45{};
    for (;;) {
        object45 = as<Object_10>(advance(&object44->items_0[0], 1));
        if (at<u8>(&object44->items_0[0], 1) == 0) break;
        object44 = object45;
    }
    const s32 value31 = value30 >> 2;
    std::memcpy(object45, &local, u32(value31 * 4));
    std::memcpy(&object45->items_0[value31], &local.items_0[value31], value30 & 3);
    const s32 value32 = recommendDetailLevel <= 1 ? kText_ObjectDetail_0 : kText_ObjectDetail_2;
    exe::sprintf(&local, value32);
    auto* object46 = &local;
    Object_9* object47{};
    for (;;) {
        object47 = as<Object_9>(advance(&object46->items_0[0], 1));
        if (at<u8>(&object46->items_0[0], 0) == 0) break;
        object46 = object47;
    }
    const u32 value33 = s32(addressOf(object47) - addressOf(&local));
    auto* object48 = as<Object_10>(advance(object2, -1));
    Object_10* object49{};
    for (;;) {
        object49 = as<Object_10>(advance(&object48->items_0[0], 1));
        if (at<u8>(&object48->items_0[0], 1) == 0) break;
        object48 = object49;
    }
    const s32 value34 = value33 >> 2;
    std::memcpy(object49, &local, u32(value34 * 4));
    std::memcpy(&object49->items_0[value34], &local.items_0[value34], value33 & 3);
    auto* object50 = as<Object_10>(advance(object2, -1));
    Object_10* object51{};
    for (;;) {
        object51 = as<Object_10>(advance(&object50->items_0[0], 1));
        if (at<u8>(&object50->items_0[0], 1) == 0) break;
        object50 = object51;
    }
    at<s32>(&object51->items_0[0], 0) = 0x20584145;
    at<u16>(&object51->items_0[1], 0) = 2608;
    at<u8>(&object51->items_0[1], 2) = 0;
    auto* object52 = as<Object_10>(advance(object2, -1));
    Object_10* object53{};
    for (;;) {
        object53 = as<Object_10>(advance(&object52->items_0[0], 1));
        if (at<u8>(&object52->items_0[0], 1) == 0) break;
        object52 = object53;
    }
    at<s32>(&object53->items_0[0], 0) = 0x6e756f53;
    at<s32>(&object53->items_0[1], 0) = 0x20575364;
    at<u16>(&object53->items_0[2], 0) = 2608;
    at<u8>(&object53->items_0[2], 2) = 0;
    auto* object54 = as<Object_10>(advance(object2, -1));
    Object_10* object55{};
    for (;;) {
        object55 = as<Object_10>(advance(&object54->items_0[0], 1));
        if (at<u8>(&object54->items_0[0], 1) == 0) break;
        object54 = object55;
    }
    at<s32>(&object55->items_0[0], 0) = 0x20676f4c;
    at<u16>(&object55->items_0[1], 0) = 2608;
    at<u8>(&object55->items_0[1], 2) = 0;
    auto* object56 = as<Object_10>(advance(object2, -1));
    Object_10* object57{};
    for (;;) {
        object57 = as<Object_10>(advance(&object56->items_0[0], 1));
        if (at<u8>(&object56->items_0[0], 1) == 0) break;
        object56 = object57;
    }
    at<s32>(&object57->items_0[0], 0) = 0x61656843;
    at<s32>(&object57->items_0[1], 0) = 0x6e4f7374;
    at<s32>(&object57->items_0[2], 0) = 0x74537441;
    at<s32>(&object57->items_0[3], 0) = 0x75747261;
    at<s32>(&object57->items_0[4], 0) = 0xa302070;
    at<u8>(&object57->items_0[5], 0) = 0;
    auto* object58 = as<Object_10>(advance(object2, -1));
    Object_10* object59{};
    for (;;) {
        object59 = as<Object_10>(advance(&object58->items_0[0], 1));
        if (at<u8>(&object58->items_0[0], 1) == 0) break;
        object58 = object59;
    }
    at<s32>(&object59->items_0[0], 0) = 0x46657355;
    at<s32>(&object59->items_0[1], 0) = 0x694c7370;
    at<s32>(&object59->items_0[2], 0) = 0x2074696d;
    at<u16>(&object59->items_0[3], 0) = 2608;
    at<u8>(&object59->items_0[3], 2) = 0;
    auto* object60 = as<Object_10>(advance(object2, -1));
    Object_10* object61{};
    for (;;) {
        object61 = as<Object_10>(advance(&object60->items_0[0], 1));
        if (at<u8>(&object60->items_0[0], 1) == 0) break;
        object60 = object61;
    }
    at<s32>(&object61->items_0[0], 0) = 0x4c535046;
    at<s32>(&object61->items_0[1], 0) = 0x74696d69;
    at<s32>(&object61->items_0[2], 0) = 0xa303320;
    at<u8>(&object61->items_0[3], 0) = 0;
    auto* object62 = as<Object_10>(advance(object2, -1));
    Object_10* object63{};
    for (;;) {
        object63 = as<Object_10>(advance(&object62->items_0[0], 1));
        if (at<u8>(&object62->items_0[0], 1) == 0) break;
        object62 = object63;
    }
    at<s32>(&object63->items_0[0], 0) = 0x65526948;
    at<s32>(&object63->items_0[1], 0) = 0x70614373;
    at<s32>(&object63->items_0[2], 0) = 0x65727574;
    at<s32>(&object63->items_0[3], 0) = 0xa3220;
    auto* object64 = as<Object_10>(advance(object2, -1));
    Object_10* object65{};
    for (;;) {
        object65 = as<Object_10>(advance(&object64->items_0[0], 1));
        if (at<u8>(&object64->items_0[0], 1) == 0) break;
        object64 = object65;
    }
    at<s32>(&object65->items_0[0], 0) = 0x65726946;
    at<s32>(&object65->items_0[1], 0) = 0x6c6c6177;
    at<s32>(&object65->items_0[2], 0) = 0xa3120;
    auto* object66 = as<Object_10>(advance(object2, -1));
    s32 value35{};
    Object_10* object67{};
    if (g_F8A0E0 == 0) {
        for (;;) {
            object67 = as<Object_10>(advance(&object66->items_0[0], 1));
            if (at<u8>(&object66->items_0[0], 1) == 0) break;
            object66 = object67;
        }
        at<s32>(&object67->items_0[0], 0) = 0x6e756f53;
        at<s32>(&object67->items_0[1], 0) = 0x616e4564;
        at<s32>(&object67->items_0[2], 0) = 0x64656c62;
        value35 = 0xa3020;
    }
    else {
        for (;;) {
            object67 = as<Object_10>(advance(&object66->items_0[0], 1));
            if (at<u8>(&object66->items_0[0], 1) == 0) break;
            object66 = object67;
        }
        at<s32>(&object67->items_0[0], 0) = 0x6e756f53;
        at<s32>(&object67->items_0[1], 0) = 0x616e4564;
        at<s32>(&object67->items_0[2], 0) = 0x64656c62;
        value35 = 0xa3120;
    }
    at<s32>(&object67->items_0[3], 0) = value35;
    auto* object68 = as<Object_10>(advance(object2, -1));
    Object_10* object69{};
    for (;;) {
        object69 = as<Object_10>(advance(&object68->items_0[0], 1));
        if (at<u8>(&object68->items_0[0], 1) == 0) break;
        object68 = object69;
    }
    at<s32>(&object69->items_0[0], 0) = 0x676e614c;
    at<s32>(&object69->items_0[1], 0) = 0x65676175;
    at<u16>(&object69->items_0[2], 0) = 32;
    const s32 value36 = self->field_C38 - 1031;
    Object_11* object70{};
    switch (value36) {
    case 0: {
        object70 = pointer<Object_11>(kText_deutsch);
        break;
    }
    case 5: {
        object70 = pointer<Object_11>(kText_francais);
        break;
    }
    case 9: {
        object70 = pointer<Object_11>(kText_italiano);
        break;
    }
    case 14: {
        object70 = pointer<Object_11>(kText_polski);
        break;
    }
    case 18: {
        object70 = pointer<Object_11>(kText_russian);
        break;
    }
    default: {
        object70 = pointer<Object_11>(kText_english);
        break;
    }
    }
    auto* object71 = object70;
    Object_11* object72{};
    for (;;) {
        object72 = as<Object_11>(advance(&object71->items_0[0], 1));
        if (at<u8>(&object71->items_0[0], 0) == 0) break;
        object71 = object72;
    }
    const u32 value37 = s32(addressOf(object72) - addressOf(object70));
    auto* object73 = as<Object_10>(advance(object2, -1));
    Object_10* object74{};
    for (;;) {
        object74 = as<Object_10>(advance(&object73->items_0[0], 1));
        if (at<u8>(&object73->items_0[0], 1) == 0) break;
        object73 = object74;
    }
    const s32 value38 = value37 >> 2;
    std::memcpy(object74, object70, u32(value38 * 4));
    std::memcpy(&object74->items_0[value38], &object70->items_0[value38], value37 & 3);
    auto* object75 = as<Object_10>(advance(object2, -1));
    for (;;) {
        auto* object76 = as<Object_10>(advance(&object75->items_0[0], 1));
        if (at<u8>(&object75->items_0[0], 1) == 0) {
            at<u16>(&object76->items_0[0], 0) = 10;
            return object2;
        }
        object75 = object76;
    }
}

// 98F490
s32 function_98F490(Object_12* self, s32 arg1) {
    if (self->field_18 < 16u) {
        exe::function_98E340(arg1, &self->field_4, self);
        return arg1;
    }
    exe::function_98E340(arg1, self->field_4.field_0, self);
    return arg1;
}

// 98F580
bool function_98F580(s32 value, s32 extra) {
    return exe::function_BFC87F(s8(value), extra) != -1;
}

// 98F5E0
s32 function_98F5E0(StdBasicStreambuf* self) {
    if (self->field_4C != 0 && callVirtual<s32>(self, 1, {-1}) != -1 && exe::function_BFCE0B(self->field_4C) < 0) return -1;
    return 0;
}

// 98F6F0
// to polish: 2 places without a name
s32 function_98F6F0(StdBasicStreambuf* self, s32 arg1) {
    auto* object = (*self->field_20.get()).get();
    if (!object || *self->field_10.get() >= addressOf(object) || (arg1 != -1 && at<u8>(object, -1) != arg1)) {
        const s32 value_4C = self->field_4C;
        if (value_4C != 0 && arg1 != -1 && self->field_3C == 0 && exe::function_BFCC1B(u8(arg1), value_4C) != -1) return arg1;
        return -1;
    }
    auto* child_30 = self->field_30.get();
    ++*child_30;
    auto* child_20 = self->field_20.get();
    (*child_20).address = addressOf(advance((*child_20).get(), -1));
    return arg1 != -1 ? arg1 : 0;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_HardwareInfo_GpuDeviceName), "auto_menu", "HardwareInfo_GpuDeviceName", GAME_MEMBER(HardwareInfo_GpuDeviceName)},
    {EXE_ROW(fn::other::BSP_Localization_LanguageRowForLcid), "auto_menu", "Localization_LanguageRowForLcid", GAME_MEMBER(Localization_LanguageRowForLcid)},
    {EXE_ROW(fn::other::BSP_HardwareRegistry_WriteDword), "auto_menu", "HardwareRegistry_WriteDword", GAME_REGISTERS(HardwareRegistry_WriteDword)},
    {EXE_ROW(fn::other::BSP_HardwareRegistry_WriteString), "auto_menu", "HardwareRegistry_WriteString", GAME_REGISTERS(HardwareRegistry_WriteString)},
    {EXE_ROW(fn::menu::fn_98E1B0), "auto_menu", "function_98E1B0", GAME_MEMBER(function_98E1B0)},
    {EXE_ROW(fn::menu::HardwareInfo_BuildDefaultOptionsText), "auto_menu", "HardwareInfo_BuildDefaultOptionsText", GAME_MEMBER(HardwareInfo_BuildDefaultOptionsText)},
    {EXE_ROW(fn::menu::fn_98F490), "auto_menu", "function_98F490", GAME_MEMBER(function_98F490)},
    {EXE_ROW(fn::menu::fn_98F580), "auto_menu", "function_98F580", GAME_REGISTERS(function_98F580)},
    {EXE_ROW(fn::menu::function_98F5E0), "auto_menu", "function_98F5E0", GAME_MEMBER(function_98F5E0)},
    {EXE_ROW(fn::menu::function_98F6F0), "auto_menu", "function_98F6F0", GAME_MEMBER(function_98F6F0)},
};
extern "C" const x32::Fn k3a_0098D570 = GAME_REGISTERS(HardwareRegistry_WriteDword); extern "C" void k3_0098D570(x32::Cpu& c) { k3a_0098D570(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0098D590 = GAME_REGISTERS(HardwareRegistry_WriteString); extern "C" void k3_0098D590(x32::Cpu& c) { k3a_0098D590(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0098E1B0 = GAME_MEMBER(function_98E1B0); extern "C" void k3_0098E1B0(x32::Cpu& c) { k3a_0098E1B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0098F490 = GAME_MEMBER(function_98F490); extern "C" void k3_0098F490(x32::Cpu& c) { k3a_0098F490(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0098F580 = GAME_REGISTERS(function_98F580); extern "C" void k3_0098F580(x32::Cpu& c) { k3a_0098F580(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0098C890 = GAME_MEMBER(HardwareInfo_GpuDeviceName); extern "C" void k3_0098C890(x32::Cpu& c) { k3a_0098C890(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0098D400 = GAME_MEMBER(Localization_LanguageRowForLcid); extern "C" void k3_0098D400(x32::Cpu& c) { k3a_0098D400(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
