// xrenderb32920f_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderb32920f_calls.h"

namespace game::xrenderb32920f {
namespace {
// B32920
// to polish: 57 places without a name, long
void D3D9Renderer_Destroy(D3D9Renderer* self) {
    self->field_0 = kTable_D3D9Renderer;
    self->field_C.field_0 = kTable_D3D9Renderer_;
    exe::CriticalSection_DestroyOwned(&self->field_199C);
    auto* child_1970 = self->field_1970.get();
    if (child_1970) {
        callVirtual(child_1970, 0, {1});
        self->field_1970.address = 0;
    }
    exe::D3D9Renderer_ResetBindingsBeforeRecreation(self);
    for (u32 i = 0u; i < u32(self->field_19A4); ++i) {
        auto* child_19A0 = self->field_19A0.get();
        Object_17* child_0 = pointer<Object_17>(child_19A0->items_0[i]);
        auto* p = &child_19A0->items_0[i];
        if (child_0) {
            letGo(child_0);
            *p = 0;
        }
    }
    exe::D3D9Renderer_ClearBindingCache(advance(self, 52));
    auto* object = &self->field_197C;
    s32 value = 4;
    for (;;) {
        auto* child_02 = object->field_0.get();
        if (child_02) {
            letGo(child_02);
            object->field_0.address = 0;
        }
        object = advance(object, 4);
        const s32 value2 = value - 1;
        if (value == 1) break;
        value = value2;
    }
    auto* child_198C = self->field_198C.get();
    if (child_198C) {
        letGo(child_198C);
        self->field_198C.address = 0;
    }
    while (self->field_1AE0 != 0) {
        const s32 value_1AE0 = self->field_1AE0;
        auto* child_1ADC = self->field_1ADC.get();
        Object_21* object2 = pointer<Object_21>(at<s32>(child_1ADC, value_1AE0 * 4 + -4));
        auto* p2 = as<s32>(advance(child_1ADC, value_1AE0 * 4 + -4));
        if (object2) {
            letGo(object2);
            *p2 = 0;
        }
        const s32 value_1AE02 = self->field_1AE0;
        if (value_1AE02 != 0) self->field_1AE0 = value_1AE02 - 1;
    }
    while (self->field_1AF8 != 0) {
        const s32 value_1AF8 = self->field_1AF8;
        auto* child_1AF4 = self->field_1AF4.get();
        Object_23* object3 = pointer<Object_23>(at<s32>(child_1AF4, value_1AF8 * 4 + -4));
        auto* p3 = as<s32>(advance(child_1AF4, value_1AF8 * 4 + -4));
        if (object3) {
            letGo(object3);
            *p3 = 0;
        }
        const s32 value_1AF82 = self->field_1AF8;
        if (value_1AF82 != 0) self->field_1AF8 = value_1AF82 - 1;
    }
    while (self->field_1AEC != 0) {
        const s32 value_1AEC = self->field_1AEC;
        auto* child_1AE8 = self->field_1AE8.get();
        Object_25* object4 = pointer<Object_25>(at<s32>(child_1AE8, value_1AEC * 4 + -4));
        auto* p4 = as<s32>(advance(child_1AE8, value_1AEC * 4 + -4));
        if (object4) {
            letGo(object4);
            *p4 = 0;
        }
        const s32 value_1AEC2 = self->field_1AEC;
        if (value_1AEC2 != 0) self->field_1AEC = value_1AEC2 - 1;
    }
    auto* node_19E0 = self->node_19E0.get();
    if (node_19E0) {
        exe::Node_UnlinkAndRelease(node_19E0);
        self->node_19E0.address = 0;
    }
    auto* node_19E4 = self->node_19E4.get();
    if (node_19E4) {
        exe::Node_UnlinkAndRelease(node_19E4);
        self->node_19E4.address = 0;
    }
    auto* node_19E8 = self->node_19E8.get();
    if (node_19E8) {
        exe::Node_UnlinkAndRelease(node_19E8);
        self->node_19E8.address = 0;
    }
    exe::NativeDeclarationRegistry_Flush(&self->field_1A60);
    exe::MaterialEffectCache_Clear(&self->field_1A98);
    exe::NativeRenderResourceCache_Clear(advance(self, 6772));
    auto* object_27 = g_108FE90.get();
    if (object_27) callVirtual(object_27, 0, {1});
    auto* object_28 = g_108FE94.get();
    if (object_28) callVirtual(object_28, 0, {1});
    auto* object_29 = g_F8D434.get();
    if (object_29) callVirtual(object_29, 0, {1});
    auto* child_1A10 = self->field_1A10.get();
    if (child_1A10) {
        callInterface(child_1A10, 1, {});
        callInterface(child_1A10, 2, {});
    }
    auto* child_1990 = self->field_1990.get();
    if (child_1990) {
        callInterface(child_1990, 1, {});
        callInterface(child_1990, 2, {});
    }
    callInterface(self->field_1A10.get(), 2, {});
    auto* child_1A102 = self->field_1A10.get();
    if (child_1A102) {
        callInterface(child_1A102, 1, {});
        callInterface(child_1A102, 2, {});
    }
    auto* child_19902 = self->field_1990.get();
    if (child_19902) {
        callInterface(child_19902, 1, {});
        callInterface(child_19902, 2, {});
    }
    callInterface(self->field_1990.get(), 2, {});
    auto* child_19903 = self->field_1990.get();
    if (child_19903) {
        callInterface(child_19903, 1, {});
        callInterface(child_19903, 2, {});
    }
    auto* child_1A103 = self->field_1A10.get();
    if (child_1A103) {
        callInterface(child_1A103, 1, {});
        callInterface(child_1A103, 2, {});
    }
    auto* child_1974 = self->field_1974.get();
    if (child_1974) {
        letGo(child_1974);
        self->field_1974.address = 0;
    }
    auto* child_1978 = self->field_1978.get();
    if (child_1978) {
        letGo(child_1978);
        self->field_1978.address = 0;
    }
    auto* child_19904 = self->field_1990.get();
    if (child_19904) {
        callInterface(child_19904, 1, {});
        callInterface(child_19904, 2, {});
    }
    auto* child_1A104 = self->field_1A10.get();
    if (child_1A104) {
        callInterface(child_1A104, 1, {});
        callInterface(child_1A104, 2, {});
    }
    exe::RendererWorkerRecord_Destroy(&self->field_1D2C);
    auto* rendererRecords40 = &self->field_1D18;
    if (self->field_1D20 < 0) exe::RendererRecords40_Reserve(rendererRecords40, 0);
    while (rendererRecords40->field_4 > 0) --rendererRecords40->field_4;
    rendererRecords40->field_4 = 0;
    exe::free(rendererRecords40->field_0);
    auto* rendererRecords24 = &self->field_1D0C;
    if (rendererRecords24->field_8 < 0) exe::RendererRecords24_Reserve(rendererRecords24, 0);
    while (rendererRecords24->field_4 > 0) --rendererRecords24->field_4;
    rendererRecords24->field_4 = 0;
    exe::free(rendererRecords24->field_0);
    auto* rendererRecords20 = &self->field_1D00;
    if (rendererRecords20->field_8 < 0) exe::RendererRecords20_Reserve(rendererRecords20, 0);
    while (rendererRecords20->field_4 > 0) --rendererRecords20->field_4;
    rendererRecords20->field_4 = 0;
    exe::free(rendererRecords20->field_0);
    auto* rendererRecords16 = &self->field_1CF4;
    if (rendererRecords16->field_8 < 0) exe::RendererRecords16_Reserve(rendererRecords16, 0);
    while (rendererRecords16->field_4 > 0) --rendererRecords16->field_4;
    rendererRecords16->field_4 = 0;
    exe::free(rendererRecords16->field_0);
    auto* object5 = &self->field_1B18;
    auto* rendererCapabilityHeaders = &object5->field_50;
    exe::RendererCapabilityHeaders_Resize(rendererCapabilityHeaders, 0);
    exe::free(rendererCapabilityHeaders->field_0);
    const s32 value_4C = object5->field_4C;
    if (value_4C < 0 && value_4C < 1) {
        auto* new_ = exe::operator_new(4);
        auto* object6 = new_;
        for (s32 j = 0; j < object5->field_48; ++j) {
            if (object6) at<s32>(object6, j * 4) = at<s32>(object5->field_44, j * 4);
        }
        exe::free(object5->field_44);
        object5->field_44.address = addressOf(new_);
        object5->field_4C = 1;
    }
    const s32 value_48 = object5->field_48;
    if (value_48 < 0) {
        s32 value3 = value_48 * 4;
        do {
            auto* p5 = as<s32>(&object5->field_44->items_0[value3]);
            if (p5) *p5 = 0;
            value3 += 4;
        } while (value3 < 0);
    }
    while (object5->field_48 > 0) --object5->field_48;
    object5->field_48 = 0;
    exe::free(object5->field_44);
    const s32 value_1B14 = self->field_1B14;
    if (value_1B14 < 0 && value_1B14 < 1) {
        auto* new_2 = as<Object_35>(exe::operator_new(4));
        auto* object7 = new_2;
        for (s32 k = 0; k < self->field_1B10; ++k) {
            if (object7) at<s32>(object7, k * 4) = at<s32>(self->field_1B0C, k * 4);
        }
        exe::free(self->field_1B0C);
        self->field_1B0C.address = addressOf(new_2);
        self->field_1B14 = 1;
    }
    const s32 value_1B10 = self->field_1B10;
    if (value_1B10 < 0) {
        s32 value4 = value_1B10 * 4;
        do {
            auto* p6 = as<s32>(&self->field_1B0C->items_0[value4]);
            if (p6) *p6 = 0;
            value4 += 4;
        } while (value4 < 0);
    }
    while (self->field_1B10 > 0) --self->field_1B10;
    self->field_1B10 = 0;
    exe::free(self->field_1B0C);
    const s32 value_1B08 = self->field_1B08;
    if (value_1B08 < 0 && value_1B08 < 1) {
        auto* new_3 = as<Object_36>(exe::operator_new(4));
        auto* object8 = new_3;
        for (s32 m = 0; m < self->field_1B04; ++m) {
            if (object8) at<s32>(object8, m * 4) = at<s32>(self->field_1B00, m * 4);
        }
        exe::free(self->field_1B00);
        self->field_1B00.address = addressOf(new_3);
        self->field_1B08 = 1;
    }
    const s32 value_1B04 = self->field_1B04;
    if (value_1B04 < 0) {
        s32 value5 = value_1B04 * 4;
        do {
            auto* p7 = as<s32>(&self->field_1B00->items_0[value5]);
            if (p7) *p7 = 0;
            value5 += 4;
        } while (value5 < 0);
    }
    while (self->field_1B04 > 0) --self->field_1B04;
    self->field_1B04 = 0;
    exe::free(self->field_1B00);
    const s32 value_1AFC = self->field_1AFC;
    if (value_1AFC < 0 && value_1AFC < 1) {
        auto* new_4 = as<Object_22>(exe::operator_new(4));
        auto* object9 = new_4;
        for (s32 n = 0; n < self->field_1AF8; ++n) {
            if (object9) at<s32>(object9, n * 4) = at<s32>(self->field_1AF4, n * 4);
        }
        exe::free(self->field_1AF4);
        self->field_1AF4.address = addressOf(new_4);
        self->field_1AFC = 1;
    }
    const s32 value_1AF83 = self->field_1AF8;
    if (value_1AF83 < 0) {
        s32 value6 = value_1AF83 * 4;
        do {
            auto* p8 = as<s32>(&self->field_1AF4->items_0[value6]);
            if (p8) *p8 = 0;
            value6 += 4;
        } while (value6 < 0);
    }
    while (self->field_1AF8 > 0) --self->field_1AF8;
    self->field_1AF8 = 0;
    exe::free(self->field_1AF4);
    const s32 value_1AF0 = self->field_1AF0;
    if (value_1AF0 < 0 && value_1AF0 < 1) {
        auto* new_5 = as<Object_24>(exe::operator_new(4));
        auto* object10 = new_5;
        for (s32 index = 0; index < self->field_1AEC; ++index) {
            if (object10) at<s32>(object10, index * 4) = at<s32>(self->field_1AE8, index * 4);
        }
        exe::free(self->field_1AE8);
        self->field_1AE8.address = addressOf(new_5);
        self->field_1AF0 = 1;
    }
    const s32 value_1AEC3 = self->field_1AEC;
    if (value_1AEC3 < 0) {
        s32 value7 = value_1AEC3 * 4;
        do {
            auto* p9 = as<s32>(&self->field_1AE8->items_0[value7]);
            if (p9) *p9 = 0;
            value7 += 4;
        } while (value7 < 0);
    }
    while (self->field_1AEC > 0) --self->field_1AEC;
    self->field_1AEC = 0;
    exe::free(self->field_1AE8);
    const s32 value_1AE4 = self->field_1AE4;
    if (value_1AE4 < 0 && value_1AE4 < 1) {
        auto* new_6 = as<Object_20>(exe::operator_new(4));
        auto* object11 = new_6;
        for (s32 index2 = 0; index2 < self->field_1AE0; ++index2) {
            if (object11) at<s32>(object11, index2 * 4) = at<s32>(self->field_1ADC, index2 * 4);
        }
        exe::free(self->field_1ADC);
        self->field_1ADC.address = addressOf(new_6);
        self->field_1AE4 = 1;
    }
    const s32 value_1AE03 = self->field_1AE0;
    if (value_1AE03 < 0) {
        s32 value8 = value_1AE03 * 4;
        do {
            auto* p10 = as<s32>(&self->field_1ADC->items_0[value8]);
            if (p10) *p10 = 0;
            value8 += 4;
        } while (value8 < 0);
    }
    while (self->field_1AE0 > 0) --self->field_1AE0;
    self->field_1AE0 = 0;
    exe::free(self->field_1ADC);
    const s32 value_1AD8 = self->field_1AD8;
    if (value_1AD8 < 0 && value_1AD8 < 1) {
        auto* new_7 = as<Object_37>(exe::operator_new(4));
        auto* object12 = new_7;
        for (s32 index3 = 0; index3 < self->field_1AD4; ++index3) {
            if (object12) at<s32>(object12, index3 * 4) = at<s32>(self->field_1AD0, index3 * 4);
        }
        exe::free(self->field_1AD0);
        self->field_1AD0.address = addressOf(new_7);
        self->field_1AD8 = 1;
    }
    const s32 value_1AD4 = self->field_1AD4;
    if (value_1AD4 < 0) {
        s32 value9 = value_1AD4 * 4;
        do {
            auto* p11 = as<s32>(&self->field_1AD0->items_0[value9]);
            if (p11) *p11 = 0;
            value9 += 4;
        } while (value9 < 0);
    }
    while (self->field_1AD4 > 0) --self->field_1AD4;
    self->field_1AD4 = 0;
    exe::free(self->field_1AD0);
    const s32 value_1ACC = self->field_1ACC;
    if (value_1ACC < 0 && value_1ACC < 1) {
        auto* new_8 = as<Object_38>(exe::operator_new(4));
        auto* object13 = new_8;
        for (s32 index4 = 0; index4 < self->field_1AC8; ++index4) {
            if (object13) at<s32>(object13, index4 * 4) = at<s32>(self->field_1AC4, index4 * 4);
        }
        exe::free(self->field_1AC4);
        self->field_1AC4.address = addressOf(new_8);
        self->field_1ACC = 1;
    }
    const s32 value_1AC8 = self->field_1AC8;
    if (value_1AC8 < 0) {
        s32 value10 = value_1AC8 * 4;
        do {
            auto* p12 = as<s32>(&self->field_1AC4->items_0[value10]);
            if (p12) *p12 = 0;
            value10 += 4;
        } while (value10 < 0);
    }
    while (self->field_1AC8 > 0) --self->field_1AC8;
    self->field_1AC8 = 0;
    exe::free(self->field_1AC4);
    const s32 value_1AC0 = self->field_1AC0;
    if (value_1AC0 < 0 && value_1AC0 < 1) {
        auto* new_9 = as<Object_39>(exe::operator_new(4));
        auto* object14 = new_9;
        for (s32 index5 = 0; index5 < self->field_1ABC; ++index5) {
            if (object14) at<s32>(object14, index5 * 4) = at<s32>(self->field_1AB8, index5 * 4);
        }
        exe::free(self->field_1AB8);
        self->field_1AB8.address = addressOf(new_9);
        self->field_1AC0 = 1;
    }
    const s32 value_1ABC = self->field_1ABC;
    if (value_1ABC < 0) {
        s32 value11 = value_1ABC * 4;
        do {
            auto* p13 = as<s32>(&self->field_1AB8->items_0[value11]);
            if (p13) *p13 = 0;
            value11 += 4;
        } while (value11 < 0);
    }
    while (self->field_1ABC > 0) --self->field_1ABC;
    self->field_1ABC = 0;
    exe::free(self->field_1AB8);
    const s32 value_1AB4 = self->field_1AB4;
    if (value_1AB4 < 0 && value_1AB4 < 1) {
        auto* new_10 = as<Object_40>(exe::operator_new(4));
        auto* object15 = new_10;
        for (s32 index6 = 0; index6 < self->field_1AB0; ++index6) {
            if (object15) at<s32>(object15, index6 * 4) = at<s32>(self->field_1AAC, index6 * 4);
        }
        exe::free(self->field_1AAC);
        self->field_1AAC.address = addressOf(new_10);
        self->field_1AB4 = 1;
    }
    const s32 value_1AB0 = self->field_1AB0;
    if (value_1AB0 < 0) {
        s32 value12 = value_1AB0 * 4;
        do {
            auto* p14 = as<s32>(&self->field_1AAC->items_0[value12]);
            if (p14) *p14 = 0;
            value12 += 4;
        } while (value12 < 0);
    }
    while (self->field_1AB0 > 0) --self->field_1AB0;
    self->field_1AB0 = 0;
    exe::free(self->field_1AAC);
    auto* materialEffectCache = &self->field_1A98;
    materialEffectCache->field_0 = kTable_MaterialEffectCacheBase;
    exe::MaterialEffectCache_Clear(materialEffectCache);
    auto* p15 = &materialEffectCache->field_4;
    exe::NativeEffectRecordArray_Resize(p15, 0);
    exe::free(*p15);
    exe::NativeTextureResourceCache_Destroy(advance(self, 6772));
    auto* object16 = &self->field_1A60;
    object16->field_0 = kTable_DeclarationRegistryBase;
    exe::NativeDeclarationRegistry_Flush(object16);
    auto* p16 = &object16->field_4;
    exe::NativeDeclarationRecordArray_Resize(p16, 0);
    exe::free(*p16);
    auto* object17 = &self->field_19F4;
    if (object17->field_18 > 0) {
        const s32 global_CE2210 = g_CE2210;
        do {
            --object17->field_18;
            call(u32(global_CE2210), 0, {object17});
        } while (object17->field_18 > 0);
    }
    call(imported(kImport_DeleteCriticalSection), 0, {object17});
    const s32 value_19CC = self->field_19CC;
    if (value_19CC < 0 && value_19CC < 1) {
        auto* new_11 = as<Object_41>(exe::operator_new(4));
        auto* object18 = new_11;
        for (s32 index7 = 0; index7 < self->field_19C8; ++index7) {
            if (object18) at<s32>(object18, index7 * 4) = at<s32>(self->field_19C4, index7 * 4);
        }
        exe::free(self->field_19C4);
        self->field_19C4.address = addressOf(new_11);
        self->field_19CC = 1;
    }
    const s32 value_19C8 = self->field_19C8;
    if (value_19C8 < 0) {
        s32 value13 = value_19C8 * 4;
        do {
            auto* p17 = as<s32>(&self->field_19C4->items_0[value13]);
            if (p17) *p17 = 0;
            value13 += 4;
        } while (value13 < 0);
    }
    while (self->field_19C8 > 0) --self->field_19C8;
    self->field_19C8 = 0;
    exe::free(self->field_19C4);
    const s32 value_19B8 = self->field_19B8;
    if (value_19B8 < 0 && value_19B8 < 1) {
        auto* new_12 = as<Object_42>(exe::operator_new(4));
        auto* object19 = new_12;
        for (s32 index8 = 0; index8 < self->field_19B4; ++index8) {
            if (object19) at<s32>(object19, index8 * 4) = at<s32>(self->field_19B0, index8 * 4);
        }
        exe::free(self->field_19B0);
        self->field_19B0.address = addressOf(new_12);
        self->field_19B8 = 1;
    }
    const s32 value_19B4 = self->field_19B4;
    if (value_19B4 < 0) {
        s32 value14 = value_19B4 * 4;
        do {
            auto* p18 = as<s32>(&self->field_19B0->items_0[value14]);
            if (p18) *p18 = 0;
            value14 += 4;
        } while (value14 < 0);
    }
    while (self->field_19B4 > 0) --self->field_19B4;
    self->field_19B4 = 0;
    exe::free(self->field_19B0);
    const s32 value_19A8 = self->field_19A8;
    if (value_19A8 < 0 && value_19A8 < 1) {
        auto* new_13 = as<Object_16>(exe::operator_new(4));
        auto* object20 = new_13;
        for (s32 index9 = 0; index9 < self->field_19A4; ++index9) {
            if (object20) object20->items_0[index9] = self->field_19A0->items_0[index9];
        }
        exe::free(self->field_19A0);
        self->field_19A0.address = addressOf(new_13);
        self->field_19A8 = 1;
    }
    const s32 value_19A4 = self->field_19A4;
    if (value_19A4 < 0) {
        s32 value15 = value_19A4 * 4;
        do {
            auto* p19 = as<s32>(advance(self->field_19A0.get(), value15));
            if (p19) *p19 = 0;
            value15 += 4;
        } while (value15 < 0);
    }
    while (self->field_19A4 > 0) --self->field_19A4;
    self->field_19A4 = 0;
    exe::free(self->field_19A0);
    const s32 value_30 = self->field_30;
    if (value_30 < 0 && value_30 < 1) {
        auto* new_14 = as<Object_43>(exe::operator_new(4));
        auto* object21 = new_14;
        for (s32 index10 = 0; index10 < self->field_2C; ++index10) {
            if (object21) at<s32>(object21, index10 * 4) = at<s32>(self->field_28, index10 * 4);
        }
        exe::free(self->field_28);
        self->field_28.address = addressOf(new_14);
        self->field_30 = 1;
    }
    const s32 value_2C = self->field_2C;
    if (value_2C < 0) {
        s32 value16 = value_2C * 4;
        do {
            auto* p20 = as<s32>(&self->field_28->items_0[value16]);
            if (p20) *p20 = 0;
            value16 += 4;
        } while (value16 < 0);
    }
    while (self->field_2C > 0) --self->field_2C;
    self->field_2C = 0;
    exe::free(self->field_28);
    const s32 value_24 = self->field_24;
    if (value_24 < 0 && value_24 < 1) {
        auto* new_15 = as<Object_44>(exe::operator_new(8));
        auto* object22 = new_15;
        for (s32 index11 = 0; index11 < self->field_20; ++index11) {
            if (object22) {
                auto* child_1C = self->field_1C.get();
                at<s32>(object22, index11 * 8) = at<s32>(child_1C, index11 * 8);
                at<s32>(object22, index11 * 8 + 4) = at<s32>(child_1C, index11 * 8 + 4);
            }
        }
        exe::free(self->field_1C);
        self->field_1C.address = addressOf(new_15);
        self->field_24 = 1;
    }
    while (self->field_20 > 0) --self->field_20;
    self->field_20 = 0;
    exe::free(self->field_1C);
    auto* rendererSingletonSubobject = &self->field_C;
    self->field_0 = kTable_RendererBase;
    rendererSingletonSubobject->field_0 = kTable_RendererBase_;
    exe::RendererSingletonSubobject_Destroy(rendererSingletonSubobject);
    exe::RendererPrimaryBase_Destroy(self);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::D3D9Renderer_Destroy), "auto_render", "D3D9Renderer_Destroy", GAME_MEMBER(D3D9Renderer_Destroy)},
};
const bool installed = install(rows);
}  // namespace
}
