// xcontainers42ed80_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xcontainers42ed80_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xlayout42ed80 {
namespace {
// 47BC00
s32 MenuPairVector_ElementAddress(Object_53* self, s32 arg1) {
    checked::checkIndexShift<3>(self, u32(arg1));
    return s32(u32(self->field_4) + u32(arg1) * 8);
}

// 4AD5E0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_4AD5E0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg5 = memory<u32>(entry + 0x14), &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8);
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    eax = arg1;
    edx = arg3;
    word4 = ebp;
    ebp = arg4;
    word8 = esi;
    esi = ecx;
    ecx = arg2;
    wordC = edi;
    edi = esi + 0xC;
    { const u32 left = edi, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi) = eax;
    memory<u32>(esi + 4) = ecx;
    memory<u32>(esi + 8) = edx;
    memory<u32>(edi) = 0;
    memory<u32>(edi + 4) = 0;
    if (zero) goto at4AD637;
    eax = memory<u32>(ebp);
    word10 = 1;
    word14 = eax;
    ecx = edi;
    enter(c, entry - 0x14, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_4AD5E0 + 0x3E);  // NativeString_Resize
    if (memory<u32>(ebp) == 0) goto at4AD637;
    ecx = memory<u32>(edi);
    edx = memory<u32>(ebp + 4);
    eax = memory<u32>(edi + 4);
    word10 = ecx;
    word14 = edx;
    word18 = eax;
    enter(c, entry - 0x18, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_4AD5E0 + 0x54);  // _memcpy
at4AD637:
    ecx = memory<u32>(ebp + 8);
    setLow(edx, part<u8>(arg5, 0));
    memory<u32>(edi + 8) = ecx;
    edi = wordC;
    memory<u8>(esi + 0x18) = u8(u8(edx));
    memory<u8>(esi + 0x19) = u8(0);
    eax = esi;
    esi = word8;
    ebp = word4;
    c.esp = entry + 0x18; return;
}

// 519DC0
s32 ListboxVector_ElementAddress(Object_54* self, s32 arg1) {
    checked::checkIndexShift<2>(self, u32(arg1));
    return s32(u32(self->field_4) + u32(arg1) * 4);
}

// 6A1560
void* STL_Tree_MapIndex_IntKey_N18A(Object_21* self, s32* to) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_15 == 0) {
        const s32 to2 = *to;
        do {
            if (child_42->field_C >= to2) {
                auto* child_0 = child_42->field_0.get();
                child_4 = child_42;
                child_42 = child_0;
            }
            else {
                child_42 = child_42->field_8.get();
            }
        } while (child_42->field_15 == 0);
    }
    struct { Object_22 part; u8 rest[4]; } local_{};
    Object_22& local = local_.part;
    if (child_4 == self->field_4.get() || *to < child_4->field_C) {
        local.field_0 = *to;
        local.field_4 = 0.0f;
        auto* n18A = exe::STL_Tree_InsertHint_IntKey_N18A(self, &local.field_8, self, child_4, &local);
        self = n18A->field_0.get();
        child_4 = n18A->field_4.get();
    }
    return &child_4->field_10;
}

// 6A19A0
String* STL_StringDescriptorVectorPair_Construct(String* self, String* string, s32 arg2) {
    self->length = 0;
    self->characters.address = 0;
    self->assign(*string);
    exe::function_5578C0(advance(self, 8), arg2);
    return self;
}

// 6A45C0
s32 STL_DescriptorVectorMap_Index_N28(Object_25* self, s32 arg1) {
    s32 n28 = exe::STL_Tree_Lbound_StrKeyCI_N28(self, arg1);
    u32 local[2]{};
    Object_26 local2{};
    Object_27 local3{};
    if (n28 == self->field_4 || exe::NativeString_LessCaseInsensitive(arg1, n28 + 12)) {
        local2.field_4 = 0;
        local2.field_8 = 0;
        local2.field_C = 0;
        auto* insertHint = exe::STL_DescriptorVectorMap_InsertHint(self, local, self, n28, exe::STL_StringDescriptorVectorPair_Construct(&local3, arg1, &local2));
        self = insertHint->field_0.get();
        n28 = insertHint->field_4;
        const s32 value_C = local3.field_C;
        if (value_C != 0) exe::free(value_C);
        auto* sizedStoragePool_4 = local3.sizedStoragePool_4.get();
        local3.field_C = 0;
        local3.field_10 = 0;
        local3.field_14 = 0;
        if (sizedStoragePool_4) {
            const s32 value = local3.field_0 + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool_4);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, sizedStoragePool_4, value, 1);
        }
        const s32 value_4 = local2.field_4;
        if (value_4 != 0) exe::free(value_4);
    }
    return n28 + 20;
}

// 6A5AA0
void* STL_IntScalarTreeMap_Index_N20(Object_30* self, s32* code) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_1D == 0) {
        const s32 code2 = *code;
        do {
            if (child_42->field_C >= code2) {
                auto* child_0 = child_42->field_0.get();
                child_4 = child_42;
                child_42 = child_0;
            }
            else {
                child_42 = child_42->field_8.get();
            }
        } while (child_42->field_1D == 0);
    }
    u32 local[2]{};
    u32 local2[2]{};
    Object_31 local3{};
    if (child_4 == self->field_4.get() || *code < child_4->field_C) {
        auto* n18 = exe::STL_IntScalarTree_AllocateHead_N18();
        local3.field_4.address = addressOf(n18);
        n18->field_15 = 1;
        auto* child_43 = local3.field_4.get();
        child_43->field_4.address = addressOf(child_43);
        auto* child_44 = local3.field_4.get();
        child_44->field_0.address = addressOf(child_44);
        auto* child_45 = local3.field_4.get();
        child_45->field_8.address = addressOf(child_45);
        local3.field_8 = 0;
        local3.field_C = *code;
        exe::STL_IntScalarTree_CopyConstruct_N18(&local3.field_10, &local3);
        auto* insertHint = exe::STL_IntScalarTreeMap_InsertHint(self, local, self, child_4, &local3.field_C);
        self = insertHint->field_0.get();
        child_4 = insertHint->field_4.get();
        auto* child_14 = local3.field_14.get();
        exe::STL_IntScalarTree_EraseRange_N18(&local3.field_10, local2, &local3.field_10, *child_14, &local3.field_10, child_14);
        exe::free(local3.field_14);
        auto* child_46 = local3.field_4.get();
        local3.field_14.address = 0;
        local3.field_18 = 0;
        exe::STL_IntScalarTree_EraseRange_N18(&local3, local2, &local3, child_46->field_0, &local3, child_46);
        exe::free(local3.field_4);
        local3.field_4.address = 0;
        local3.field_8 = 0;
    }
    return &child_4->field_10;
}

// 6AC2F0
Object_13* DwordList_AllocateNode(Object_13* object, Object_13* object2, s32* to) {
    auto* allocate2 = as<Object_13>(allocate(12u));
    if (allocate2) allocate2->field_0.address = addressOf(object);
    auto* p = &allocate2->field_4;
    if (p) (*p).address = addressOf(object2);
    auto* p2 = &allocate2->field_8;
    if (p2) *p2 = *to;
    return allocate2;
}

// 6ACD80
void STL_List_PushBack(Length_error_std* self, s32* value) {
    auto* child_4 = self->field_4.get();
    auto* result = exe::function_6AC2F0(child_4, child_4->field_4, value);
    exe::function_6ACCA0(self, 1);
    child_4->field_4.address = addressOf(result);
    result->field_4->field_0.address = addressOf(result);
}

// 7880A0
// to polish: 3 places without a name
void ScalarRange_CopyBackward(Object_1* object, Object_1* object2, s32 arg3) {
    if (object != object2) {
        Object_2* object3 = pointer<Object_2>(arg3 - s32(addressOf(object2)));
        for (;;) {
            auto* object4 = advance(object2, -4);
            at<s32>(object3, s32(addressOf(object4))) = at<s32>(object2, -4);
            if (object4 == object) break;
            object2 = object4;
        }
    }
}

// 796980
Object_12* IntList_AllocateNode(s32 arg1, s32 arg2, s32* to) {
    auto* allocate2 = as<Object_12>(allocate(12u));
    if (allocate2) allocate2->field_0 = arg1;
    auto* p = &allocate2->field_4;
    if (p) *p = arg2;
    auto* p2 = &allocate2->field_8;
    if (p2) *p2 = *to;
    return allocate2;
}

// 8399B0
// to polish: 4 places without a name
void STL_FillSettingsKeyedStrings(Object_3* object, Object_3* object2, Object_4* object3) {
    auto* string = as<String>(advance(object3, 4));
    auto* string2 = as<String>(advance(object, 4));
    while (object != object2) {
        object->field_0 = object3->field_0;
        string2->assign(*string);
        object = advance(object, 20);
        at<float>(string2, 8) = object3->field_C;
        at<u8>(string2, 12) = object3->field_10;
        string2 = advance(string2, 20);
    }
}

// 839FD0
// to polish: 2 places without a name
void STL_UninitializedFillNSettingsKeyedStrings(Object_6* self, s32 extra, Object_7* object, u32, u32, u32) {
    for (;;) {
        if (extra == 0) return;
        if (self) {
            auto* string = as<String>(advance(self, 4));
            auto* string2 = as<String>(advance(object, 4));
            self->field_0 = object->field_0;
            string->length = 0;
            string->characters.address = 0;
            string->assign(*string2);
            self->field_C = object->field_C;
            self->field_10 = object->field_10;
        }
        --extra;
        self = advance(self, 20);
    }
}

// 83AB40
void STL_Vector_InsertN(Object_8* self, u32, s32 arg2, u32 arg3, s32 arg4) {
    struct { SettingsKeyedString part; u8 rest[4]; } settingsKeyedString_{};
    SettingsKeyedString& settingsKeyedString = settingsKeyedString_.part;
    settingsKeyedString.field_18.address = addressOf(self);
    exe::SettingsKeyedString_CopyConstruct(&settingsKeyedString, arg4);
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
        if (u32(s32(maxItems(20)) - value3) < arg3) exe::function_420250();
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
                self->field_8 = exe::function_83AA60(self, value9, value_8, value_8);
                exe::function_839F70(arg2, value9, value_8);
                exe::STL_FillSettingsKeyedStrings(arg2, value8 + arg2, &settingsKeyedString);
            }
            else {
                const s32 value10 = arg3 * 20;
                exe::function_83AA60(self, arg2, value_8, value10 + arg2);
                const s32 value_82 = self->field_8;
                const s32 value11 = (value_82 - arg2) / 20;
                exe::function_83A7A0(self, value_82, s32(arg3) - value11, &settingsKeyedString);
                self->field_8 += value10;
                exe::STL_FillSettingsKeyedStrings(arg2, self->field_8 - value10, &settingsKeyedString);
            }
        }
        else {
            const s32 value12 = value >> 1;
            u32 value13 = u32(s32(maxItems(20)) - value12) >= value ? u32(s32(value) + value12) : 0u;
            s32 value14{};
            if (value_4 == 0) {
                value14 = 0;
            }
            else {
                const s32 value15 = (self->field_8 - value_4) / 20;
                value14 = value15;
            }
            if (value13 < u32(value14 + s32(arg3))) value13 = exe::function_64A5B0(self) + s32(arg3);
            const s32 result = exe::STL_allocate_20B(value13);
            const s32 value_42 = self->field_4;
            settingsKeyedString.field_14 = 0;
            const s32 result2 = exe::function_83A7A0(self, exe::STL_UninitializedCopySettingsKeyedStrings(value_42, arg2, result, self, result, at<s32>(&settingsKeyedString, 20)), arg3, &settingsKeyedString);
            const s32 value_83 = self->field_8;
            settingsKeyedString.field_14 = 0;
            exe::STL_UninitializedCopySettingsKeyedStrings(arg2, value_83, result2, self, result2, at<s32>(&settingsKeyedString, 20));
            const s32 value_43 = self->field_4;
            s32 value16{};
            if (value_43 == 0) {
                value16 = 0;
            }
            else {
                const s32 value17 = (self->field_8 - value_43) / 20;
                value16 = value17;
            }
            const s32 value18 = s32(arg3) + value16;
            if (value_43 != 0) {
                exe::function_421470(value_43, self->field_8, self, result2);
                exe::free(self->field_4);
            }
            self->field_C = result + s32(value13 * 20);
            self->field_8 = result + value18 * 20;
            self->field_4 = result;
        }
    }
    settingsKeyedString.field_4.destroy();
}

// 84FC50
// to polish: 3 places without a name
Object_35* StringRecord_Construct(Object_35* self, s32 arg1, s32 arg2, s32 arg3, String* string, s32 arg5) {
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

// 8500F0
Object_35* STL_Tree_BuyNode(s32 arg1, s32 arg2, s32 arg3, String* string, s32 arg5) {
    auto* allocate2 = as<Object_35>(allocate(28u));
    if (allocate2) exe::function_84FC50(allocate2, arg1, arg2, arg3, string, arg5);
    return allocate2;
}

// AD4540
Object_40* STL_Tree_LboundU16(Object_39* self, Object_40* actualOutput8, u16* actualKey) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_15 == 0) {
        const u32 actualKey2 = *actualKey;
        do {
            if (child_42->field_C >= u16(actualKey2)) {
                auto* child_0 = child_42->field_0.get();
                child_4 = child_42;
                child_42 = child_0;
            }
            else {
                child_42 = child_42->field_8.get();
            }
        } while (child_42->field_15 == 0);
    }
    auto* child_43 = self->field_4.get();
    Object_41 local{};
    local.field_4.address = addressOf(child_4);
    local.field_0.address = addressOf(self);
    Object_41 local2{};
    Object_41* object{};
    if (child_4 != child_43 && *actualKey >= child_4->field_C) {
        object = &local;
    }
    else {
        local2.field_0.address = addressOf(self);
        local2.field_4.address = addressOf(child_43);
        object = &local2;
    }
    auto* child_44 = object->field_4.get();
    actualOutput8->field_0.address = object->field_0.address;
    actualOutput8->field_4.address = addressOf(child_44);
    return actualOutput8;
}

// AD4AA0
Object_44* STL_Tree_InsertUnique(Object_43* self, Object_44* object, u16* to) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    bool yes{};
    u32 value{};
    if (child_42->field_15 == 0) {
        const u32 to2 = *to;
        value = 1u;
        for (;;) {
            yes = u16(to2) < child_42->field_C;
            value = (value & 0xFFFFFF00u) | yes;
            auto* object2 = !yes ? child_42->field_8.get() : child_42->field_0.get();
            if (object2->field_15 != 0) break;
            child_42 = object2;
        }
    }
    else {
        yes = true;
        child_42 = child_4;
        value = 1u;
    }
    Object_45 local{};
    local.field_4.address = addressOf(child_42);
    local.field_0.address = addressOf(self);
    Object_47* insertAndRebalance{};
    Object_46* child_43{};
    Object_46* child_44{};
    if (!yes) {
        child_43 = child_42;
    }
    else {
        if (child_42 == self->field_4->field_0.get()) {
            value = 1u;
            insertAndRebalance = exe::STL_Tree_InsertAndRebalance(self, &local, value, child_42, to);
            child_44 = insertAndRebalance->field_4.get();
            object->field_0.address = insertAndRebalance->field_0.address;
            object->field_4.address = addressOf(child_44);
            object->field_8 = 1;
            return object;
        }
        exe::STL_TreeIter_Dec(&local);
        child_43 = local.field_4.get();
    }
    if (child_43->field_C >= *to) {
        object->field_0.address = local.field_0.address;
        object->field_4.address = addressOf(child_43);
        object->field_8 = 0;
        return object;
    }
    insertAndRebalance = exe::STL_Tree_InsertAndRebalance(self, &local, value, child_42, to);
    child_44 = insertAndRebalance->field_4.get();
    object->field_0.address = insertAndRebalance->field_0.address;
    object->field_4.address = addressOf(child_44);
    object->field_8 = 1;
    return object;
}


x32::Rep rows[] = {
    {EXE_ROW(fn::menu::fn_47BC00), "lanec_shared_containers", "MenuPairVector_ElementAddress", GAME_MEMBER(MenuPairVector_ElementAddress)},
    {s32(game::exe::fn::shared::fn_4AD5E0), "lanec_shared_containers", "StringTree_ConstructNode", enter_4AD5E0},
    {EXE_ROW(fn::other::STL_inst_00519dc0), "lanec_shared_containers", "ListboxVector_ElementAddress", GAME_MEMBER(ListboxVector_ElementAddress)},
    {EXE_ROW(fn::other::STL_Tree_MapIndex_IntKey_N18A_006a1560), "lanec_shared_containers", "STL_Tree_MapIndex_IntKey_N18A", GAME_MEMBER(STL_Tree_MapIndex_IntKey_N18A)},
    {EXE_ROW(fn::script::STL_StringDescriptorVectorPair_Construct_006A19A), "lanec_shared_containers", "STL_StringDescriptorVectorPair_Construct", GAME_MEMBER(STL_StringDescriptorVectorPair_Construct)},
    {EXE_ROW(fn::script::STL_DescriptorVectorMap_Index_N28_006A45C0), "lanec_shared_containers", "STL_DescriptorVectorMap_Index_N28", GAME_MEMBER(STL_DescriptorVectorMap_Index_N28)},
    {EXE_ROW(fn::other::STL_IntScalarTreeMap_Index_N20_006A5AA0), "lanec_shared_containers", "STL_IntScalarTreeMap_Index_N20", GAME_MEMBER(STL_IntScalarTreeMap_Index_N20)},
    {EXE_ROW(fn::ships::fn_6AC2F0), "lanec_shared_containers", "DwordList_AllocateNode", GAME_STDCALL(DwordList_AllocateNode)},
    {EXE_ROW(fn::other::STL_List_PushBack_006acd80), "lanec_shared_containers", "STL_List_PushBack", GAME_MEMBER(STL_List_PushBack)},
    {EXE_ROW(fn::network::fn_7880A0), "lanec_shared_containers", "ScalarRange_CopyBackward", GAME_CDECL(ScalarRange_CopyBackward)},
    {EXE_ROW(fn::menu::fn_796980), "lanec_shared_containers", "IntList_AllocateNode", GAME_STDCALL(IntList_AllocateNode)},
    {EXE_ROW(fn::other::STL_FillSettingsKeyedStrings_008399B0), "lanec_shared_containers", "STL_FillSettingsKeyedStrings", GAME_CDECL(STL_FillSettingsKeyedStrings)},
    {EXE_ROW(fn::app::STL_UninitializedFillNSettingsKeyedStrings_00839), "lanec_shared_containers", "STL_UninitializedFillNSettingsKeyedStrings", GAME_REGISTERS(STL_UninitializedFillNSettingsKeyedStrings)},
    {EXE_ROW(fn::other::STL_Vector_InsertN_0083AB40), "lanec_shared_containers", "STL_Vector_InsertN", GAME_MEMBER(STL_Vector_InsertN)},
    {EXE_ROW(fn::scene::fn_84FC50), "lanec_shared_containers", "StringRecord_Construct", GAME_MEMBER(StringRecord_Construct)},
    {EXE_ROW(fn::network::STL_Tree_BuyNode), "lanec_shared_containers", "STL_Tree_BuyNode", GAME_STDCALL(STL_Tree_BuyNode)},
    {EXE_ROW(fn::other::STL_Tree_LboundU16_00ad4540), "lanec_shared_containers", "STL_Tree_LboundU16", GAME_MEMBER(STL_Tree_LboundU16)},
    {EXE_ROW(fn::other::STL_Tree_InsertUnique_00ad4aa0), "lanec_shared_containers", "STL_Tree_InsertUnique", GAME_MEMBER(STL_Tree_InsertUnique)},
};
extern "C" const x32::Fn k3a_00839FD0 = GAME_REGISTERS(STL_UninitializedFillNSettingsKeyedStrings); extern "C" void k3_00839FD0(x32::Cpu& c) { k3a_00839FD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0084FC50 = GAME_MEMBER(StringRecord_Construct); extern "C" void k3_0084FC50(x32::Cpu& c) { k3a_0084FC50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006A19A0 = GAME_MEMBER(STL_StringDescriptorVectorPair_Construct); extern "C" void k3_006A19A0(x32::Cpu& c) { k3a_006A19A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006A45C0 = GAME_MEMBER(STL_DescriptorVectorMap_Index_N28); extern "C" void k3_006A45C0(x32::Cpu& c) { k3a_006A45C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006AC2F0 = GAME_STDCALL(DwordList_AllocateNode); extern "C" void k3_006AC2F0(x32::Cpu& c) { k3a_006AC2F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006ACD80 = GAME_MEMBER(STL_List_PushBack); extern "C" void k3_006ACD80(x32::Cpu& c) { k3a_006ACD80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007880A0 = GAME_CDECL(ScalarRange_CopyBackward); extern "C" void k3_007880A0(x32::Cpu& c) { k3a_007880A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00796980 = GAME_STDCALL(IntList_AllocateNode); extern "C" void k3_00796980(x32::Cpu& c) { k3a_00796980(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008399B0 = GAME_CDECL(STL_FillSettingsKeyedStrings); extern "C" void k3_008399B0(x32::Cpu& c) { k3a_008399B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0083AB40 = GAME_MEMBER(STL_Vector_InsertN); extern "C" void k3_0083AB40(x32::Cpu& c) { k3a_0083AB40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AD4540 = GAME_MEMBER(STL_Tree_LboundU16); extern "C" void k3_00AD4540(x32::Cpu& c) { k3a_00AD4540(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AD4AA0 = GAME_MEMBER(STL_Tree_InsertUnique); extern "C" void k3_00AD4AA0(x32::Cpu& c) { k3a_00AD4AA0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_004AD5E0 = &::game::xlayout42ed80::enter_4AD5E0; extern "C" void k3_004AD5E0(x32::Cpu& c) { k3a_004AD5E0(c); }   // K3 direct target (batch 6: adapter of this module)
