// xmenu46a400_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu46a400_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu46a400 {
namespace {
// 46A400
void STL_xlen_throw() {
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

// 4C2310
Object_33* STL_List_BuyNode(s32 next, s32 previous, s32* actualValueCell) {
    auto* allocate2 = as<Object_33>(allocate(12u));
    if (allocate2) allocate2->field_0 = next;
    auto* p = &allocate2->field_4;
    if (p) *p = previous;
    auto* p2 = &allocate2->field_8;
    if (p2) *p2 = *actualValueCell;
    return allocate2;
}

// 4D49B0
void STL_inst(Object_23* self, Object_23* object, u32, u32) {
    for (; self != object; ++self) {
        const s32 value_4 = self->field_4;
        if (value_4 != 0) exe::free_BF65AC(value_4);
        self->field_4 = 0;
        self->field_8 = 0;
        self->field_C = 0;
    }
}

// 4E5D20
Color* Color_ScaleRgbaByScalar(Color* self, float s) {
    self->field_0 *= s;
    self->field_4 *= s;
    self->field_8 = s * self->field_8;
    self->field_C = s * self->field_C;
    return self;
}

// 57D4A0
s32 function_57D4A0(Object_1* self, s32 arg1) {
    checked::checkIndex<1076>(self, arg1);
    return arg1 * 1076 + self->field_4;
}

// 582130
s32 function_582130(Object_2* self) {
    checked::checkIterator(at<u32>(self, 0) != 0);
    checked::checkIterator(at<u32>(self, 4) != at<u32>(at<u32>(self, 0), 4));
    return self->field_4 + 8;
}

// 582160
Object_4* function_582160(Object_3* self, Object_4* object, u32) {
    const s32 value_0 = self->field_0;
    auto* child_4 = self->field_4.get();
    object->field_0 = value_0;
    object->field_4.address = addressOf(child_4);
    checked::checkIterator(value_0 != 0);
    checked::checkIterator(at<u32>(self, 4) != at<u32>(at<u32>(self, 0), 4));
    self->field_4.address = self->field_4->field_0.address;
    return object;
}

// 5CF180
// to polish: 6 places without a name
void STL_ChatHistoryList_DestroyNodeValue(Object_10* self) {
    as<String>(advance(self, 8))->destroy();
    const s32 value_4 = self->field_4;
    if (value_4 != 0) {
        SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(at<s32>(self, 0) * 2 + 2);
        auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, value_4, sizedStoragePool, 1);
    }
}

// 6A7540
void STL_InputDeviceTree_DestroySubtree(s32 value, Object_24* object) {
    if (object->field_99 == 0) {
        for (;;) {
            exe::STL_InputDeviceTree_DestroySubtree(value, object->field_8);
            auto* child_0 = object->field_0.get();
            auto* string = &object->field_C;
            exe::STL_InputDeviceRecord_Destroy(advance(string, 8));
            string->destroy();
            exe::free_BF65AC(object);
            if (child_0->field_99 != 0) break;
            object = child_0;
        }
    }
}

// 702910
Object_27* MessageRecordMap_Find(MessageRecordMap* self, Object_27* object, s32 arg2) {
    const s32 lowerBound = exe::MessageRecordMap_LowerBound(self, arg2);
    Object_28 local{};
    local.field_4 = lowerBound;
    checked::checkIterator(self != nullptr);
    const s32 value_4 = self->field_4;
    local.messageRecordMap_0.address = addressOf(self);
    Object_28 local2{};
    Object_28* object2{};
    if (lowerBound != value_4 && !exe::NativeString_LessCaseInsensitive(arg2, lowerBound + 12)) {
        object2 = &local;
    }
    else {
        local2.field_4 = self->field_4;
        local2.messageRecordMap_0.address = addressOf(self);
        object2 = &local2;
    }
    const s32 value_42 = object2->field_4;
    object->messageRecordMap_0.address = object2->messageRecordMap_0.address;
    object->field_4 = value_42;
    return object;
}

// 76E850
void function_76E850(Object_19* self) {
    auto* child_4 = self->field_4.get();
    auto* child_0 = child_4->field_0.get();
    child_4->field_0.address = addressOf(child_4);
    auto* child_42 = self->field_4.get();
    child_42->field_4.address = addressOf(child_42);
    self->field_8 = 0;
    if (child_0 != self->field_4.get()) {
        for (;;) {
            auto* child_02 = child_0->field_0.get();
            exe::free_BF65AC(child_0);
            if (child_02 == self->field_4.get()) break;
            child_0 = child_02;
        }
    }
}

// 799620
void KeyframeEventKilled_SetEntity(KeyframeEventKilled* self, Observer* observer) {
    auto* object = &self->field_10;
    auto* observer_14 = object->observer_14.get();
    if (observer_14 != observer) {
        if (observer_14) exe::Observer_UnregisterPair(observer_14, object);
        object->observer_14.address = addressOf(observer);
        if (observer) exe::Observer_RegisterPair(observer, object);
    }
}

// 799650
void KeyframeEventSunk_SetEntity(KeyframeEventSunk* self, Observer* observer) {
    auto* object = &self->field_10;
    auto* observer_14 = object->observer_14.get();
    if (observer_14 != observer) {
        if (observer_14) exe::Observer_UnregisterPair(observer_14, object);
        object->observer_14.address = addressOf(observer);
        if (observer) exe::Observer_RegisterPair(observer, object);
    }
}

// 8288D0
s32 function_8288D0(Bad_alloc_std* self) {
    if (!self) {
        self = nullptr;
    }
    else if (0xFFFFFFFFu / addressOf(self) < 16u) {
        s32 local{};
        local = 0;
        struct { Exception_std part; u8 rest[8]; } exception_std_{};
        Exception_std& exception_std = exception_std_.part;
        exe::exception(&exception_std, &local);
        exception_std.field_0 = kTable_bad_alloc_std;
        exe::throwException(&exception_std, s32(game::exe::var::rdata::rdata_E03CC0));
        return {};
    }
    return addressOf(allocate(u32(s32(addressOf(self)) * 16)));
}

// 828C30
// to polish: 31 places without a name
void STL_Copy40(Object_21* object, Object_21* object2, Object_22* object3) {
    if (object != object2) {
        for (;;) {
            auto* object4 = advance(object, 64);
            object3->field_0 = object->field_0;
            object3 = advance(object3, 64);
            at<float>(object3, -60) = at<float>(object4, -60);
            at<float>(object3, -56) = at<float>(object4, -56);
            at<float>(object3, -52) = at<float>(object4, -52);
            at<float>(object3, -48) = at<float>(object4, -48);
            at<float>(object3, -44) = at<float>(object4, -44);
            at<float>(object3, -40) = at<float>(object4, -40);
            at<float>(object3, -36) = at<float>(object4, -36);
            at<float>(object3, -32) = at<float>(object4, -32);
            at<float>(object3, -28) = at<float>(object4, -28);
            at<float>(object3, -24) = at<float>(object4, -24);
            at<float>(object3, -20) = at<float>(object4, -20);
            at<float>(object3, -16) = at<float>(object4, -16);
            at<float>(object3, -12) = at<float>(object4, -12);
            at<float>(object3, -8) = at<float>(object4, -8);
            at<float>(object3, -4) = at<float>(object4, -4);
            if (object4 == object2) break;
            object = object4;
        }
    }
}

// 82B0E0
// to polish: 4 places without a name
String* function_82B0E0(String* string, String* string2, String* string3) {
    if (string != string2) {
        auto* string4 = advance(string3, 8);
        auto* string5 = advance(string2, 8);
        do {
            string2 += -2;
            string3 += -2;
            string5 += -2;
            string4 += -2;
            if (string3 != string2) {
                exe::NativeString_Resize(string3, string2->length, 1);
                if (string2->length != 0) {
                    std::memcpy(pointer<void>(at<s32>(string4, -4)), pointer<void>(at<s32>(string5, -4)), u32(string3->length));
                }
            }
            string4->assign(*string5);
        } while (string2 != string);
    }
    return string3;
}

// 82B380
// to polish: 3 places without a name
void function_82B380(String* string, String* string2, String* string3) {
    auto* string4 = advance(string3, 8);
    auto* string5 = advance(string, 8);
    for (; string != string2; string += 2) {
        if (string != string3) {
            exe::NativeString_Resize(string, string3->length, 1);
            if (string3->length != 0) std::memcpy(pointer<void>(at<s32>(string5, -4)), string3->characters.get(), u32(string->length));
        }
        string5->assign(*string4);
        string5 += 2;
    }
}

// 9D5DF0
void function_9D5DF0(u32) {

}

// A4D572
s32 function_A4D572(s32 user) {
    return call<s32>(imported(kImport_xlive_5262), 0, {user});
}

// AA4960
Object_36* STL_tree_insert(Object_35* self, Object_36* object, float* to) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    const s32 value_15 = child_42->field_15;
    struct { Object_37 part; u8 rest[7]; } local_{};
    Object_37& local = local_.part;
    local.field_0 = 1;
    if (value_15 == 0) {
        const float to2 = *to;
        for (;;) {
            Object_38* child_0{};
            if (child_42->field_C > to2) {
                child_0 = child_42->field_0.get();
                local.field_0 = 1;
            }
            else {
                child_0 = child_42->field_8.get();
                local.field_0 = 0;
            }
            if (child_0->field_15 != 0) break;
            child_42 = child_0;
        }
    }
    else {
        child_42 = child_4;
    }
    auto* throw_ = exe::STL_xlen_throw(self, &local, at<s32>(&local, 0), child_42, to);
    const s32 value_0 = throw_->field_0;
    const s32 value_4 = throw_->field_4;
    object->field_8 = 1;
    object->field_0 = value_0;
    object->field_4 = value_4;
    return object;
}

// B19750
void ProceduralTextureSource_DestroyBase(ProceduralTextureSource* self) {
    self->field_0 = kTable_PhysicalStream;
    exe::RefCounted_DestroyBase(self);
}

// B1ACA0
// to polish: 2 places without a name
ResourceRegistry* ResourceRegistry_ConstructNode(ResourceRegistry* self, s32 arg1, s32 arg2, s32 arg3, String* string, s32 arg5) {
    auto* string2 = &self->field_C;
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

// B22B30
// to polish: 6 places without a name
void RendererCapabilityRecords_Reserve(RendererCapabilityRecords* self, s32 arg1) {
    if (arg1 < 1) arg1 = 1;
    if (self->field_8 >= arg1) return;
    auto* new_ = exe::operator_new(arg1 * 12);
    auto* object = new_;
    const s32 value = 0;
    for (s32 i = 0; i < self->field_4; ++i) {
        if (object) {
            auto* child_0 = self->field_0.get();
            auto* object2 = as<Object_16>(advance(child_0, i * 12));
            at<s32>(object, i * 12) = at<s32>(child_0, i * 12);
            at<s32>(object, i * 12 + 4) = object2->field_4;
            at<s32>(object, i * 12 + 8) = object2->field_8;
        }
    }
    exe::free(self->field_0);
    self->field_0.address = addressOf(new_);
    self->field_8 = arg1;
}

// B24610
// to polish: 3 places without a name
void D3D9Renderer_SetSamplerStateCached(D3D9Renderer* self, u32 arg1, s32 arg2, s32 arg3) {
    s32 value{};
    if (g_108D6DC != 0) value = exe::Renderer_EnterOptionalGuard(self);
    const s32 value2 = arg2 + s32(arg1 * 72);
    auto* p = as<u8>(advance(self, value2 + 4556));
    if (self->items_11CC[value2] != 0 && at<s32>(self, (arg2 + s32(arg1 * 18)) * 4 + 4572) == arg3) {
        if (g_108D6DC == 0) return;
    }
    else {
        *p = 1;
        at<s32>(self, (arg2 + s32(arg1 * 18)) * 4 + 4572) = arg3;
        if (arg1 >= 16u) arg1 += 241;
        auto* child_1A10 = self->field_1A10.get();
        callVirtual(child_1A10, 69, {child_1A10, arg1, arg2, arg3});
        ++self->field_1BA4;
        if (g_108D6DC == 0) return;
    }
    exe::Renderer_LeaveOptionalGuard(self, value);
}

// B77790
PostprocessItemPointers* PostprocessItemPointers_Copy(PostprocessItemPointers* self, Object_13* object) {
    exe::PostprocessItemPointers_Resize(self, 0);
    exe::PostprocessItemPointers_Reserve(self, object->field_4);
    for (s32 i = 0; i < object->field_4; ++i) {
        const s32 value_8 = self->field_8;
        s32* p = pointer<s32>(object->field_0 + i * 4);
        if (self->field_4 == value_8) {
            s32 value = value_8 * 2;
            if (value <= 1) value = 1;
            exe::PostprocessItemPointers_Reserve(self, value);
        }
        s32* p2 = pointer<s32>(self->field_0 + self->field_4 * 4);
        if (p2) *p2 = *p;
        ++self->field_4;
    }
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::STL_xlen_throw), "lanec_menu", "STL_xlen_throw", GAME_STDCALL(STL_xlen_throw)},
    {EXE_ROW(fn::menu::STL_List_BuyNode), "lanec_menu", "STL_List_BuyNode", GAME_STDCALL(STL_List_BuyNode)},
    {EXE_ROW(fn::other::STL_inst_004d49b0), "lanec_menu", "STL_inst", GAME_REGISTERS(STL_inst)},
    {EXE_ROW(fn::other::BSP_Color_ScaleRgbaByScalar), "lanec_menu", "Color_ScaleRgbaByScalar", GAME_MEMBER(Color_ScaleRgbaByScalar)},
    {EXE_ROW(fn::menu::fn_57D4A0), "lanec_menu", "function_57D4A0", GAME_MEMBER(function_57D4A0)},
    {EXE_ROW(fn::menu::fn_582130), "lanec_menu", "function_582130", GAME_MEMBER(function_582130)},
    {EXE_ROW(fn::menu::fn_582160), "lanec_menu", "function_582160", GAME_MEMBER(function_582160)},
    {EXE_ROW(fn::other::STL_ChatHistoryList_DestroyNodeValue), "lanec_menu", "STL_ChatHistoryList_DestroyNodeValue", GAME_MEMBER(STL_ChatHistoryList_DestroyNodeValue)},
    {EXE_ROW(fn::camera::STL_InputDeviceTree_DestroySubtree_006A7540), "lanec_menu", "STL_InputDeviceTree_DestroySubtree", GAME_MEMBER(STL_InputDeviceTree_DestroySubtree)},
    {EXE_ROW(fn::menu::MessageRecordMap_Find), "lanec_menu", "MessageRecordMap_Find", GAME_MEMBER(MessageRecordMap_Find)},
    {EXE_ROW(fn::network::fn_76E850), "lanec_menu", "function_76E850", GAME_MEMBER(function_76E850)},
    {EXE_ROW(fn::app::BSP_KeyframeEventKilled_SetEntity), "lanec_menu", "KeyframeEventKilled_SetEntity", GAME_MEMBER(KeyframeEventKilled_SetEntity)},
    {EXE_ROW(fn::app::BSP_KeyframeEventSunk_SetEntity), "lanec_menu", "KeyframeEventSunk_SetEntity", GAME_MEMBER(KeyframeEventSunk_SetEntity)},
    {EXE_ROW(fn::script::fn_8288D0), "lanec_menu", "function_8288D0", GAME_MEMBER(function_8288D0)},
    {EXE_ROW(fn::other::STL_Copy40_00828C30), "lanec_menu", "STL_Copy40", GAME_CDECL(STL_Copy40)},
    {EXE_ROW(fn::script::fn_82B0E0), "lanec_menu", "function_82B0E0", GAME_CDECL(function_82B0E0)},
    {EXE_ROW(fn::script::fn_82B380), "lanec_menu", "function_82B380", GAME_CDECL(function_82B380)},
    {EXE_ROW(fn::ships::fn_9D5DF0), "lanec_menu", "function_9D5DF0", GAME_STDCALL(function_9D5DF0)},
    {EXE_ROW(fn::network::fn_A4D572), "lanec_menu", "function_A4D572", GAME_STDCALL(function_A4D572)},
    {EXE_ROW(fn::other::STL_tree_insert_00aa4960), "lanec_menu", "STL_tree_insert", GAME_MEMBER(STL_tree_insert)},
    {EXE_ROW(fn::menu::ProceduralTextureSource_DestroyBase), "lanec_menu", "ProceduralTextureSource_DestroyBase", GAME_MEMBER(ProceduralTextureSource_DestroyBase)},
    {EXE_ROW(fn::files::BSP_ResourceRegistry_ConstructNode), "lanec_menu", "ResourceRegistry_ConstructNode", GAME_MEMBER(ResourceRegistry_ConstructNode)},
    {EXE_ROW(fn::render::BSP_RendererCapabilityRecords_Reserve), "lanec_menu", "RendererCapabilityRecords_Reserve", GAME_MEMBER(RendererCapabilityRecords_Reserve)},
    {EXE_ROW(fn::d3D9Renderer::setSamplerStateCached), "lanec_menu", "D3D9Renderer_SetSamplerStateCached", GAME_MEMBER(D3D9Renderer_SetSamplerStateCached)},
    {EXE_ROW(fn::other::BSP_PostprocessItemPointers_Copy), "lanec_menu", "PostprocessItemPointers_Copy", GAME_MEMBER(PostprocessItemPointers_Copy)},
};
extern "C" const x32::Fn k3a_00B1ACA0 = GAME_MEMBER(ResourceRegistry_ConstructNode); extern "C" void k3_00B1ACA0(x32::Cpu& c) { k3a_00B1ACA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004D49B0 = GAME_REGISTERS(STL_inst); extern "C" void k3_004D49B0(x32::Cpu& c) { k3a_004D49B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00582130 = GAME_MEMBER(function_582130); extern "C" void k3_00582130(x32::Cpu& c) { k3a_00582130(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00582160 = GAME_MEMBER(function_582160); extern "C" void k3_00582160(x32::Cpu& c) { k3a_00582160(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005CF180 = GAME_MEMBER(STL_ChatHistoryList_DestroyNodeValue); extern "C" void k3_005CF180(x32::Cpu& c) { k3a_005CF180(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006A7540 = GAME_MEMBER(STL_InputDeviceTree_DestroySubtree); extern "C" void k3_006A7540(x32::Cpu& c) { k3a_006A7540(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0076E850 = GAME_MEMBER(function_76E850); extern "C" void k3_0076E850(x32::Cpu& c) { k3a_0076E850(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00799620 = GAME_MEMBER(KeyframeEventKilled_SetEntity); extern "C" void k3_00799620(x32::Cpu& c) { k3a_00799620(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00799650 = GAME_MEMBER(KeyframeEventSunk_SetEntity); extern "C" void k3_00799650(x32::Cpu& c) { k3a_00799650(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008288D0 = GAME_MEMBER(function_8288D0); extern "C" void k3_008288D0(x32::Cpu& c) { k3a_008288D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00828C30 = GAME_CDECL(STL_Copy40); extern "C" void k3_00828C30(x32::Cpu& c) { k3a_00828C30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0082B0E0 = GAME_CDECL(function_82B0E0); extern "C" void k3_0082B0E0(x32::Cpu& c) { k3a_0082B0E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0082B380 = GAME_CDECL(function_82B380); extern "C" void k3_0082B380(x32::Cpu& c) { k3a_0082B380(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009D5DF0 = GAME_STDCALL(function_9D5DF0); extern "C" void k3_009D5DF0(x32::Cpu& c) { k3a_009D5DF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AA4960 = GAME_MEMBER(STL_tree_insert); extern "C" void k3_00AA4960(x32::Cpu& c) { k3a_00AA4960(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B22B30 = GAME_MEMBER(RendererCapabilityRecords_Reserve); extern "C" void k3_00B22B30(x32::Cpu& c) { k3a_00B22B30(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
