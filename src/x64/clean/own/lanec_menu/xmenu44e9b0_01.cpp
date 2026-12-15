// xmenu44e9b0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu44e9b0_calls.h"
#include "../auto/plain_support.h"

namespace game::xmenu44e9b0 {
namespace {
// 44E9B0
void STL_PanelSequenceSlotRange_Destroy(PanelSequenceSlot* panelSequenceSlot, PanelSequenceSlot* panelSequenceSlot2) {
    for (; panelSequenceSlot != panelSequenceSlot2; panelSequenceSlot = advance(panelSequenceSlot, 20)) {
        exe::PanelSequenceSlot_Destroy(panelSequenceSlot);
    }
}

// 44F6F0
void STL_PanelSequenceSlotVector_InsertN(Object_2* self, u32, s32 arg2, u32 arg3, s32 arg4) {
    struct { PanelSequenceSlot part; u8 rest[4]; } panelSequenceSlot_{};
    PanelSequenceSlot& panelSequenceSlot = panelSequenceSlot_.part;
    panelSequenceSlot.field_18.address = addressOf(self);
    exe::PanelSequenceSlot_CopyConstruct(&panelSequenceSlot, arg4);
    const s32 value_4 = self->field_4;
    u32 value{};
    if (value_4 == 0) {
        value = 0u;
    }
    else {
        const u32 value2 = (self->field_C - value_4) / 20;
        value = value2;
    }
    if (arg3 != 0u) {
        s32 value3{};
        if (value_4 == 0) {
            value3 = 0;
        }
        else {
            const s32 value4 = (self->field_8 - value_4) / 20;
            value3 = value4;
        }
        if (u32(0xccccccc - value3) < arg3) exe::function_44D250();
        s32 value5{};
        if (value_4 == 0) {
            value5 = 0;
        }
        else {
            const s32 value6 = (self->field_8 - value_4) / 20;
            value5 = value6;
        }
        if (value >= u32(value5 + s32(arg3))) {
            const s32 value_8 = self->field_8;
            const u32 value7 = (value_8 - arg2) / 20;
            if (value7 >= arg3) {
                const s32 value8 = arg3 * 20;
                const s32 value9 = value_8 - value8;
                self->field_8 = exe::function_44F1A0(self, value9, value_8, value_8);
                exe::function_44E5E0(arg2, value9, value_8);
                exe::function_44D8D0(arg2, value8 + arg2, &panelSequenceSlot);
            }
            else {
                const s32 value10 = arg3 * 20;
                exe::function_44F1A0(self, arg2, value_8, value10 + arg2);
                const s32 value_82 = self->field_8;
                const s32 value11 = (value_82 - arg2) / 20;
                exe::function_44E770(self, value_82, s32(arg3) - value11, &panelSequenceSlot);
                self->field_8 += value10;
                exe::function_44D8D0(arg2, self->field_8 - value10, &panelSequenceSlot);
            }
        }
        else {
            const s32 value12 = value >> 1;
            auto* bad_alloc_std = u32(0xccccccc - value12) >= value ? pointer<Bad_alloc_std>(s32(value) + value12) : nullptr;
            s32 value13{};
            if (value_4 == 0) {
                value13 = 0;
            }
            else {
                const s32 value14 = (self->field_8 - value_4) / 20;
                value13 = value14;
            }
            if (addressOf(bad_alloc_std) < u32(value13 + s32(arg3))) {
                bad_alloc_std = pointer<Bad_alloc_std>(exe::function_448490(self) + s32(arg3));
            }
            const s32 result = exe::function_449390(bad_alloc_std);
            const s32 value_42 = self->field_4;
            panelSequenceSlot.field_14 = 0;
            const s32 result2 = exe::function_44E770(self, exe::function_44D150(value_42, arg2, result, self, result, at<s32>(&panelSequenceSlot, 20)), arg3, &panelSequenceSlot);
            const s32 value_83 = self->field_8;
            panelSequenceSlot.field_14 = 0;
            exe::function_44D150(arg2, value_83, result2, self, result2, at<s32>(&panelSequenceSlot, 20));
            const s32 value_43 = self->field_4;
            s32 value15{};
            if (value_43 == 0) {
                value15 = 0;
            }
            else {
                const s32 value16 = (self->field_8 - value_43) / 20;
                value15 = value16;
            }
            const s32 value17 = s32(arg3) + value15;
            if (value_43 != 0) {
                exe::STL_PanelSequenceSlotRange_Destroy(value_43, self->field_8);
                exe::free(self->field_4);
            }
            self->field_C = result + s32(addressOf(bad_alloc_std)) * 20;
            self->field_8 = result + value17 * 20;
            self->field_4 = result;
        }
    }
    exe::PanelSequenceSlot_Destroy(&panelSequenceSlot);
}

// 450210
void STL_PanelSequenceSlotVector_Resize(Object_4* self, u32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    PanelSequenceSlot& panelSequenceSlot = argumentObject<PanelSequenceSlot>(2);
    const s32 value_4 = self->field_4;
    u32 value{};
    if (value_4 == 0) {
        value = 0u;
    }
    else {
        const u32 value2 = (self->field_8 - value_4) / 20;
        value = value2;
    }
    if (value >= arg1) {
        if (value_4 != 0) {
            const s32 value_8 = self->field_8;
            const u32 value3 = (value_8 - value_4) / 20;
            if (arg1 < value3) {
                const s32 value_42 = self->field_4;
                const s32 value4 = value_42 + s32(arg1 * 20);
                Object_5 local{};
                local.field_4 = value_42;
                exe::function_44F020(self, &local, self, value4, self, value_8);
            }
        }
    }
    else {
        s32 value5{};
        if (value_4 == 0) {
            value5 = 0;
        }
        else {
            const s32 value6 = (self->field_8 - value_4) / 20;
            value5 = value6;
        }
        const s32 value_82 = self->field_8;
        exe::STL_PanelSequenceSlotVector_InsertN(self, self, value_82, s32(arg1) - value5, &panelSequenceSlot);
    }
    exe::PanelSequenceSlot_Destroy(&panelSequenceSlot);
}

// 478B30
// to polish: 3 places without a name
Object_12* STL_Tree_ConstructNode(Object_12* self, s32 arg1, s32 arg2, s32 arg3, String* string, s32 arg5) {
    auto* string2 = as<String>(advance(self, 12));
    self->field_0 = arg1;
    self->field_4 = arg2;
    self->field_8 = arg3;
    string2->length = 0;
    string2->characters.address = 0;
    string2->assign(*string);
    at<s32>(string2, 8) = at<s32>(string, 8);
    self->field_18 = u8(arg5);
    self->field_19 = 0;
    return self;
}

// 478BF0
s32 STL_Tree_BuyNode(s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    const s32 allocate2 = addressOf(allocate(28u));
    if (allocate2 != 0) exe::STL_Tree_ConstructNode(allocate2, arg1, arg2, arg3, arg4, arg5);
    return allocate2;
}

// 4C9C90
void Trace_MessageStub() {

}

// 664120
bool STL_Vector_Buy(Object_7* self, Bad_alloc_std* bad_alloc_std) {
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    if (!bad_alloc_std) return false;
    if (bad_alloc_std > pointer<Bad_alloc_std>(0x9249249)) exe::function_662A00();
    const s32 result = exe::function_655670(bad_alloc_std);
    self->field_4 = result;
    self->field_8 = result;
    self->field_C = result + s32(addressOf(bad_alloc_std)) * 28;
    return true;
}

// 6F34F0
ObserverMember* ObserverMember_SetTarget(ObserverMember* self, Observer* observer) {
    auto* observer_14 = self->observer_14.get();
    if (observer_14 != observer) {
        if (observer_14) exe::Observer_UnregisterPair(observer_14, self);
        self->observer_14.address = addressOf(observer);
        if (observer) exe::Observer_RegisterPair(observer, self);
    }
    return self;
}

// 71BDC0
void function_71BDC0(u32) {

}

// 72B990
Entity* Entity_AsKind08(Entity* self) {
    if (self && callVirtual<bool>(self, 23 /* IsKindOf */, {8})) return self;
    return nullptr;
}

// 8DB6A0
Object_13* STL_List_BuyNode4(s32 arg1, s32 arg2, s32* to) {
    auto* allocate2 = as<Object_13>(allocate(12u));
    if (allocate2) allocate2->field_0 = arg1;
    auto* p = &allocate2->field_4;
    if (p) *p = arg2;
    auto* p2 = &allocate2->field_8;
    if (p2) *p2 = *to;
    return allocate2;
}

// 923B80
void Entity_SetPartyRace(AnimEntity* self, s32 arg1, s32 arg2, s32* to) {
    auto* child_48 = self->field_48.get();
    self->field_54 = arg1;
    self->field_58 = arg2;
    while (child_48) {
        if (!callVirtual<bool>(child_48, 23, {*to})) callVirtual(child_48, 11, {arg1, arg2, to});
        child_48 = child_48->field_44.get();
    }
    exe::Observer_NotifySlot0C(self, 6, arg1);
}

// 99B660
void BotTask_UpdateCruiseProfileBase() {

}

// A4D482
s32 function_A4D482(s32 arg1, s32 arg2, s32 arg3) {
    return call<s32>(imported(kImport_xlive_5265), 0, {arg1, arg2, arg3});
}

// A4D4A0
s32 XUserReadProfileSettings(s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7) {
    return call<s32>(imported(kImport_xlive_5331), 0, {arg1, arg2, arg3, arg4, arg5, arg6, arg7});
}

// AD56C0
void TerrainRenderObject_SetField3C_Provisional(TerrainRenderObject* self, s32 arg1) {
    self->field_3C = arg1;
}

// B9A1C0
void TaggedLeaf_NoOpPop04(u32) {

}

// B9D240
void OceanPairVector_Reserve(OceanPairVector* self, s32 arg1) {
    if (arg1 < 1) arg1 = 1;
    if (self->field_8 >= arg1) return;
    auto* new_ = exe::operator_new(arg1 * 8);
    auto* object = new_;
    for (s32 i = 0; i < self->field_4; ++i) {
        if (object) {
            auto* child_0 = self->field_0.get();
            object->items_0[i].field_0 = child_0->items_0[i].field_0;
            object->items_0[i].field_4 = child_0->items_0[i].field_4;
        }
    }
    exe::free_BF6989(self->field_0);
    self->field_0.address = addressOf(new_);
    self->field_8 = arg1;
}

// B9D360
void OceanPairVector_Resize(OceanPairVector* self, s32 arg1) {
    if (arg1 > self->field_8) exe::OceanPairVector_Reserve(self, arg1);
    for (s32 i = self->field_4; i < arg1; ++i) {
        auto* object = &self->field_0->items_0[i];
        if (object) {
            object->field_0 = 0;
            object->field_4 = 0;
        }
    }
    while (arg1 < self->field_4) --self->field_4;
    self->field_4 = arg1;
}

// BBDDB0
s32 Atmosphere_GetSkyBox(Atmosphere* self) {
    return self->field_18;
}

// BBDDC0
s32 Atmosphere_GetSource(Atmosphere* self) {
    return self->skyBox18;
}

// BBF200
void SkyBox_SetLuminance(SkyBox* self, float luminance) {
    self->field_30 = luminance;
}

// BDCFC0
// to polish: 4 places without a name
s32* NativeVfsMountRecord_ConstructFromPayload(s32* self, s32* to, String* string) {
    auto* string2 = as<String>(self + 1);
    *self = *to;
    string2->length = 0;
    string2->characters.address = 0;
    string2->assign(*string);
    at<s32>(string2, 8) = at<s32>(string, 8);
    at<u8>(string2, 12) = at<u8>(string, 12);
    return self;
}

// BDF7A0
void NativePhysicalIndex_DestroySubtree(s32 value, Object_10* object) {
    if (object->field_1D == 0) {
        for (;;) {
            exe::NativePhysicalIndex_DestroySubtree(value, object->field_8);
            auto* child_0 = object->field_0.get();
            exe::TrafficStringPair_Destroy(&object->field_C);
            exe::free(object);
            if (child_0->field_1D != 0) break;
            object = child_0;
        }
    }
}

x32::Rep rows[] = {
    {0x44E9B0, "lanec_menu", "STL_PanelSequenceSlotRange_Destroy", GAME_STDCALL(STL_PanelSequenceSlotRange_Destroy)},
    {0x44F6F0, "lanec_menu", "STL_PanelSequenceSlotVector_InsertN", GAME_MEMBER(STL_PanelSequenceSlotVector_InsertN)},
    {0x450210, "lanec_menu", "STL_PanelSequenceSlotVector_Resize", GAME_MEMBER(STL_PanelSequenceSlotVector_Resize)},
    {0x478B30, "lanec_menu", "STL_Tree_ConstructNode", GAME_MEMBER(STL_Tree_ConstructNode)},
    {0x478BF0, "lanec_menu", "STL_Tree_BuyNode", GAME_STDCALL(STL_Tree_BuyNode)},
    {0x4C9C90, "lanec_menu", "Trace_MessageStub", GAME_STDCALL(Trace_MessageStub)},
    {0x664120, "lanec_menu", "STL_Vector_Buy", GAME_MEMBER(STL_Vector_Buy)},
    {0x6F34F0, "lanec_menu", "ObserverMember_SetTarget", GAME_MEMBER(ObserverMember_SetTarget)},
    {0x71BDC0, "lanec_menu", "function_71BDC0", GAME_STDCALL(function_71BDC0)},
    {0x72B990, "lanec_menu", "Entity_AsKind08", GAME_MEMBER(Entity_AsKind08)},
    {0x8DB6A0, "lanec_menu", "STL_List_BuyNode4", GAME_STDCALL(STL_List_BuyNode4)},
    {0x923B80, "lanec_menu", "Entity_SetPartyRace", GAME_MEMBER(Entity_SetPartyRace)},
    {0x99B660, "lanec_menu", "BotTask_UpdateCruiseProfileBase", GAME_STDCALL(BotTask_UpdateCruiseProfileBase)},
    {0xA4D482, "lanec_menu", "function_A4D482", GAME_STDCALL(function_A4D482)},
    {0xA4D4A0, "lanec_menu", "XUserReadProfileSettings", GAME_STDCALL(XUserReadProfileSettings)},
    {0xAD56C0, "lanec_menu", "TerrainRenderObject_SetField3C_Provisional", GAME_MEMBER(TerrainRenderObject_SetField3C_Provisional)},
    {0xB9A1C0, "lanec_menu", "TaggedLeaf_NoOpPop04", GAME_STDCALL(TaggedLeaf_NoOpPop04)},
    {0xB9D240, "lanec_menu", "OceanPairVector_Reserve", GAME_MEMBER(OceanPairVector_Reserve)},
    {0xB9D360, "lanec_menu", "OceanPairVector_Resize", GAME_MEMBER(OceanPairVector_Resize)},
    {0xBBDDB0, "lanec_menu", "Atmosphere_GetSkyBox", GAME_MEMBER(Atmosphere_GetSkyBox)},
    {0xBBDDC0, "lanec_menu", "Atmosphere_GetSource", GAME_MEMBER(Atmosphere_GetSource)},
    {0xBBF200, "lanec_menu", "SkyBox_SetLuminance", GAME_MEMBER(SkyBox_SetLuminance)},
    {0xBDCFC0, "lanec_menu", "NativeVfsMountRecord_ConstructFromPayload", GAME_MEMBER(NativeVfsMountRecord_ConstructFromPayload)},
    {0xBDF7A0, "lanec_menu", "NativePhysicalIndex_DestroySubtree", GAME_MEMBER(NativePhysicalIndex_DestroySubtree)},
};
const bool installed = install(rows);
}  // namespace
}
