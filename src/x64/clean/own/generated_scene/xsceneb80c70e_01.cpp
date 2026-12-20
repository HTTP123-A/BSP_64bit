// xsceneb80c70e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsceneb80c70e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsceneb80c70e {
namespace {
// B80C70
void StringTableRows_Reserve(StringTableRows* self, s32 capacity) {
    if (capacity < 1) capacity = 1;
    if (self->field_8 >= capacity) return;
    const s32 new_ = exe::operator_new(capacity * 12);
    for (s32 i = 0; i < self->field_4; ++i) {
        const s32 value = i * 12;
        Object_2* object = pointer<Object_2>(new_ + value);
        if (object) {
            const s32 value2 = self->field_0 + value;
            object->field_0 = 0;
            object->field_4 = 0;
            object->field_8 = 0;
            exe::NativeStringVector_CopyContents(object, value2);
        }
    }
    const s32 value3 = 0;
    for (s32 j = 0; j < self->field_4; ++j) {
        s32* p = pointer<s32>(self->field_0 + j * 12);
        exe::NativeStringVector_Resize(p, 0);
        exe::free(*p);
    }
    exe::free(self->field_0);
    self->field_0 = new_;
    self->field_8 = capacity;
}

// B80E10
void StringTableRows_Resize(StringTableRows* self, s32 argument2) {
    if (argument2 > self->field_8) exe::StringTableRows_Reserve(self, argument2);
    const s32 value_4 = self->field_4;
    if (value_4 < argument2) {
        s32 value = value_4 * 12;
        s32 value2 = argument2 - value_4;
        for (;;) {
            Object_3* object = pointer<Object_3>(self->field_0 + value);
            if (object) {
                object->field_0 = 0;
                object->field_4 = 0;
                object->field_8 = 0;
            }
            value += 12;
            const s32 value3 = value2 - 1;
            if (value2 == 1) break;
            value2 = value3;
        }
    }
    while (argument2 < self->field_4) {
        --self->field_4;
        s32* p = pointer<s32>(self->field_0 + self->field_4 * 12);
        exe::NativeStringVector_Resize(p, 0);
        exe::free(*p);
    }
    self->field_4 = argument2;
}

// B82650
// to polish: 4 places without a name
Object_5* SceneRegistry_EqualRange(SceneRegistry* self, Object_5* object, u32* to) {
    const auto checkIndex = [self](u32 index) {
        const u32 first = self->field_14.address;
        if (!first || index >= u32(s32(self->field_18 - first) >> 3)) call(::game::exe::fn::crt::invalidParameter, 0);
    };
    const s32 value = *to ^ 0xDEADBEEFu;
    const s32 value2 = value % 0x1f31d * 16807;
    const s32 value3 = value / 0x1f31d * 2836;
    u32 value4 = value2 - value3;
    if (value2 - value3 < 0) value4 += 0x7FFFFFFFu;
    const u32 value_20 = self->field_20;
    u32 value5 = value_20 & value4;
    if (self->field_24 <= value5) value5 = s32(value5) + -1 - s32(value_20 >> 1);
    checkIndex(value5);
    SceneRegistry* sceneRegistry_0 = pointer<SceneRegistry>(at<s32>(self->field_14, s32(u32(value5) * 8 + 4)));
    auto* sceneRegistry = as<SceneRegistry>(&self->sceneRegistry_4);
    if (addressOf(sceneRegistry) == 0) call(::game::exe::fn::crt::invalidParameter, 0);
    const s32 value6 = value5 + 1;
    for (;;) {
        checkIndex(value6);
        if (at<s32>(self->field_14, s32(u32(value6) * 8 + 4)) == s32(addressOf(sceneRegistry_0))) break;
        if (addressOf(sceneRegistry) == 0) call(::game::exe::fn::crt::invalidParameter, 0);
        if (addressOf(sceneRegistry_0) == at<u32>(addressOf(sceneRegistry), 4)) call(::game::exe::fn::crt::invalidParameter, 0);
        if (sceneRegistry_0->sceneRegistry_8.address >= *to) {
            auto* sceneRegistry_02 = sceneRegistry_0;
            for (;;) {
                checkIndex(value6);
                if (at<s32>(self->field_14, s32(u32(value6) * 8 + 4)) == s32(addressOf(sceneRegistry_02))) break;
                if (sceneRegistry_02 == sceneRegistry->sceneRegistry_4.get()) call(::game::exe::fn::crt::invalidParameter, 0);
                if (*to < sceneRegistry_02->sceneRegistry_8.address) break;
                if (sceneRegistry_02 == sceneRegistry->sceneRegistry_4.get()) call(::game::exe::fn::crt::invalidParameter, 0);
                sceneRegistry_02 = sceneRegistry_02->sceneRegistry_0.get();
            }
            if (addressOf(sceneRegistry) == 0 || addressOf(sceneRegistry) != addressOf(sceneRegistry)) call(::game::exe::fn::crt::invalidParameter, 0);
            if (sceneRegistry_0 == sceneRegistry_02) break;
            object->sceneRegistry_C.address = addressOf(sceneRegistry_02);
            object->sceneRegistry_0.address = addressOf(sceneRegistry);
            object->sceneRegistry_8.address = addressOf(sceneRegistry);
            object->sceneRegistry_4.address = addressOf(sceneRegistry_0);
            return object;
        }
        if (sceneRegistry_0 == sceneRegistry->sceneRegistry_4.get()) call(::game::exe::fn::crt::invalidParameter, 0);
        sceneRegistry_0 = sceneRegistry_0->sceneRegistry_0.get();
    }
    auto* sceneRegistry_4 = sceneRegistry->sceneRegistry_4.get();
    object->sceneRegistry_4.address = addressOf(sceneRegistry_4);
    object->sceneRegistry_0.address = addressOf(sceneRegistry);
    object->sceneRegistry_8.address = addressOf(sceneRegistry);
    object->sceneRegistry_C.address = addressOf(sceneRegistry_4);
    return object;
}

// B827C0
// to polish: 5 places without a name
Object_7* SceneRegistry_EraseListEntry(SceneRegistry* self, Object_7* object, s32 arg2, SceneRegistry* sceneRegistry) {
    const auto checkIndex = [self](u32 index) {
        const u32 first = self->field_14.address;
        if (!first || index >= u32(s32(self->field_18 - first) >> 3)) call(::game::exe::fn::crt::invalidParameter, 0);
    };
    if (u32(arg2) == 0) call(::game::exe::fn::crt::invalidParameter, 0);
    if (addressOf(sceneRegistry) == at<u32>(u32(arg2), 4)) call(::game::exe::fn::crt::invalidParameter, 0);
    const s32 value = sceneRegistry->sceneRegistry_8.address ^ 0xDEADBEEFu;
    const s32 value2 = value % 0x1f31d * 16807;
    const s32 value3 = value / 0x1f31d * 2836;
    u32 value4 = value2 - value3;
    if (value2 - value3 < 0) value4 += 0x7FFFFFFFu;
    const u32 value_20 = self->field_20;
    u32 value5 = value_20 & value4;
    if (self->field_24 <= value5) value5 = s32(value5) + -1 - s32(value_20 >> 1);
    for (;;) {
        checkIndex(value5);
        auto* child_14 = self->field_14.get();
        if (at<s32>(child_14, s32(u32(value5) * 8 + 4)) != s32(addressOf(sceneRegistry))) break;
        checkIndex(value5);
        SceneRegistry* sceneRegistry2 = pointer<SceneRegistry>(at<s32>(self->field_14, s32(u32(value5) * 8 + 4)));
        auto* sceneRegistry3 = as<SceneRegistry>(&self->sceneRegistry_4);
        if (addressOf(sceneRegistry3) == 0) call(::game::exe::fn::crt::invalidParameter, 0);
        if (addressOf(sceneRegistry3) == 0) call(::game::exe::fn::crt::invalidParameter, 0);
        if (addressOf(sceneRegistry2) == at<u32>(addressOf(sceneRegistry3), 4)) call(::game::exe::fn::crt::invalidParameter, 0);
        auto* sceneRegistry_0 = sceneRegistry2->sceneRegistry_0.get();
        checkIndex(value5);
        auto* child_142 = self->field_14.get();
        at<s32>(child_142, s32(u32(value5) * 8)) = addressOf(sceneRegistry3);
        at<s32>(child_142, s32(u32(value5) * 8 + 4)) = addressOf(sceneRegistry_0);
        if (value5 == 0u) break;
        --value5;
    }
    if (addressOf(sceneRegistry) == at<u32>(u32(arg2), 4)) call(::game::exe::fn::crt::invalidParameter, 0);
    auto* sceneRegistry_02 = sceneRegistry->sceneRegistry_0.get();
    if (sceneRegistry != self->sceneRegistry_8.get()) {
        sceneRegistry->sceneRegistry_4->sceneRegistry_0.address = addressOf(sceneRegistry_02);
        sceneRegistry->sceneRegistry_0->sceneRegistry_4.address = sceneRegistry->sceneRegistry_4.address;
        exe::free_BF65AC(sceneRegistry);
        --self->field_C;
    }
    object->sceneRegistry_4.address = addressOf(sceneRegistry_02);
    object->field_0 = arg2;
    return object;
}

// B82DD0
void function_B82DD0() {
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

// B82E90
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3), kept below: still called in this file
void enter_B82E90(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    eax = memory<u32>(esi + 0x14);
    if (eax == 0) goto atB82EA3;
    word8 = eax;
    enter(c, entry - 8, game::exe::fn::ship::deleteSlot, game::exe::fn::scene::SceneRegistry_DestroyStorage + 0x10);  // _free
atB82EA3:
    memory<u32>(esi + 0x14) = 0;
    memory<u32>(esi + 0x18) = 0;
    memory<u32>(esi + 0x1C) = 0;
    ecx = esi + 4;
    esi = word4;
    { leaveTo(c, entry, game::exe::fn::other::BSP_SceneRegistry_DestroyList); return; }  // SceneRegistry_DestroyList
}


// B82ED0
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3), kept below: still called in this file
void enter_B82ED0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::files::BSP_SceneResource_DestroyEHBoundary;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word10 = ecx;
    word14 = ebx;
    word18 = esi;
    esi = ecx;
    word1C = edi;
    word10 = esi;
    memory<u32>(esi) = game::exe::var::rdata::rdata_D63168;
    edi = memory<u32>(esi + 0x10);
    ebx = 0;
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    word4 = 2;
    if (zero) goto atB82F1F;
    eax = edi + 4;
    word20 = eax;
    enter(c, entry - 0x20, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::scene::SceneResource_Destroy + 0x40);
    if (eax != 0) goto atB82F1C;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, entry - 0x1C, eax, game::exe::fn::scene::SceneResource_Destroy + 0x4C);
atB82F1C:
    memory<u32>(esi + 0x10) = ebx;
atB82F1F:
    eax = memory<u32>(esi + 0x28);
    if (eax == ebx) goto atB82F2F;
    word20 = eax;
    enter(c, entry - 0x20, game::exe::fn::ship::deleteSlot, game::exe::fn::scene::SceneResource_Destroy + 0x5C);  // _free
atB82F2F:
    ecx = esi + 0x18;
    memory<u32>(esi + 0x28) = ebx;
    memory<u32>(esi + 0x2C) = ebx;
    memory<u32>(esi + 0x30) = ebx;
    enter(c, entry - 0x1C, game::exe::fn::other::BSP_SceneRegistry_DestroyList, game::exe::fn::scene::SceneResource_Destroy + 0x70);  // SceneRegistry_DestroyList
    eax = memory<u32>(esi + 0xC);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(u8(ebx));
    if (zero) goto atB82F61;
    ecx = memory<u32>(esi + 8);
    word20 = 1;
    ecx += 1;
    word24 = ecx;
    word28 = eax;
    enter(c, entry - 0x28, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::scene::SceneResource_Destroy + 0x8A);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x28, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::scene::SceneResource_Destroy + 0x91);  // SizedStoragePool_ReturnBlock
atB82F61:
    ecx = esi;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x1C, game::exe::fn::counted::end, game::exe::fn::scene::SceneResource_Destroy + 0xA0);  // RefCounted_DestroyBase_00bd30f0
    ecx = wordC;
    edi = word1C;
    esi = word18;
    ebx = word14;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
}


// B83220
// to polish: 2 places without a name
void SceneRegistry_ConstructIteratorVector(SceneRegistry* self, SceneRegistry* sceneRegistry, Object_13* object) {
    self->sceneRegistry_4.address = 0;
    self->sceneRegistry_8.address = 0;
    self->field_C = 0u;
    if (!sceneRegistry) return;
    if (sceneRegistry > pointer<SceneRegistry>(0x1FFFFFFF)) exe::function_B82DD0();
    auto* allocateIteratorPairs = exe::SceneRegistry_AllocateIteratorPairs(sceneRegistry);
    const s32 value = addressOf(sceneRegistry) & 0xFFFFFF00u;
    self->field_C = addressOf(advance(allocateIteratorPairs, s32(addressOf(sceneRegistry)) * 8));
    self->sceneRegistry_4.address = addressOf(allocateIteratorPairs);
    self->sceneRegistry_8.address = addressOf(allocateIteratorPairs);
    exe::SceneRegistry_FillIteratorPairs(allocateIteratorPairs, sceneRegistry, object, self, value, value);
    self->sceneRegistry_8.address = addressOf(advance(allocateIteratorPairs, s32(addressOf(sceneRegistry)) * 8));
}

// B83490
void SceneRegistry_ResizeBucketBoundaries(SceneRegistry* self, u32 arg1, SceneRegistry* sceneRegistry, SceneRegistry* sceneRegistry2) {
    Object_14& local = argumentObject<Object_14>(2);
    auto* sceneRegistry_4 = self->sceneRegistry_4.get();
    const u32 value = sceneRegistry_4 ? u32(s32(self->sceneRegistry_8.address - addressOf(sceneRegistry_4)) >> 3) : 0u;
    if (value < arg1) {
        const s32 value2 = sceneRegistry_4 ? s32(self->sceneRegistry_8.address - addressOf(sceneRegistry_4)) >> 3 : 0;
        auto* sceneRegistry_8 = self->sceneRegistry_8.get();
        if (addressOf(sceneRegistry_4) > addressOf(sceneRegistry_8)) call(::game::exe::fn::crt::invalidParameter, 0);
        exe::SceneRegistryVector_InsertRepeatedPair(self, self, sceneRegistry_8, s32(arg1) - value2, &local);
        return;
    }
    if (sceneRegistry_4) {
        auto* sceneRegistry_82 = self->sceneRegistry_8.get();
        if (arg1 < u32(s32(addressOf(sceneRegistry_82) - addressOf(sceneRegistry_4)) >> 3)) {
            if (addressOf(sceneRegistry_4) > addressOf(sceneRegistry_82)) call(::game::exe::fn::crt::invalidParameter, 0);
            auto* sceneRegistry_42 = self->sceneRegistry_4.get();
            if (addressOf(sceneRegistry_42) > self->sceneRegistry_8.address) call(::game::exe::fn::crt::invalidParameter, 0);
            local.sceneRegistry_4.address = addressOf(sceneRegistry_42);
            auto* sceneRegistry3 = advance(sceneRegistry_42, s32(arg1 * 8));
            if (addressOf(sceneRegistry3) > self->sceneRegistry_8.address || addressOf(sceneRegistry3) < self->sceneRegistry_4.address) call(::game::exe::fn::crt::invalidParameter, 0);
            exe::SceneRegistryVector_ErasePairRange(self, &local, self, sceneRegistry3, self, sceneRegistry_82);
        }
    }
}

// B83560
void SceneRegistry_AssignBucketBoundaries(SceneRegistry* self, s32 arg1, Object_15* object) {
    auto* sceneRegistry_4 = object->sceneRegistry_4.get();
    auto* sceneRegistry_8 = self->sceneRegistry_8.get();
    Object_14 local{};
    local.sceneRegistry_0.address = object->sceneRegistry_0.address;
    local.sceneRegistry_4.address = addressOf(sceneRegistry_4);
    if (self->sceneRegistry_4.address > addressOf(sceneRegistry_8)) call(::game::exe::fn::crt::invalidParameter, 0);
    auto* sceneRegistry_42 = self->sceneRegistry_4.get();
    if (addressOf(sceneRegistry_42) > self->sceneRegistry_8.address) call(::game::exe::fn::crt::invalidParameter, 0);
    Object_14 local2{};
    exe::SceneRegistryVector_ErasePairRange(self, &local2, self, sceneRegistry_42, self, sceneRegistry_8);
    auto* sceneRegistry_43 = self->sceneRegistry_4.get();
    if (addressOf(sceneRegistry_43) > self->sceneRegistry_8.address) call(::game::exe::fn::crt::invalidParameter, 0);
    exe::SceneRegistryVector_InsertRepeatedPair(self, self, sceneRegistry_43, arg1, &local);
}

// B83600
SceneRegistry* SceneRegistry_Construct(SceneRegistry* self, u8* to, u32) {
    part<u8>(self->sceneRegistry_0, 0) = *to;
    auto* sceneRegistry = as<SceneRegistry>(&self->sceneRegistry_4);
    sceneRegistry->sceneRegistry_4.address = addressOf(exe::SceneRegistry_AllocateSentinel());
    sceneRegistry->sceneRegistry_8.address = 0;
    Object_13 local{};
    local.sceneRegistry_4.address = sceneRegistry->sceneRegistry_4.address;
    local.sceneRegistry_0.address = addressOf(sceneRegistry);
    exe::SceneRegistry_ConstructIteratorVector(&self->field_10, 9, &local);
    self->field_20 = 1u;
    self->field_24 = 1u;
    return self;
}

// B83700
// to polish: 17 places without a name
Object_16* SceneRegistry_InsertUnique(SceneRegistry* self, Object_16* object, u32* to) {
    const auto checkIndex = [self](u32 index) {
        const u32 first = self->field_14.address;
        if (!first || index >= u32(s32(self->field_18 - first) >> 3)) call(::game::exe::fn::crt::invalidParameter, 0);
    };
    const u32 value_24 = self->field_24;
    if (value_24 <= self->field_C >> 2) {
        auto* child_14 = self->field_14.get();
        auto* sceneRegistry = as<SceneRegistry>(&self->field_10);
        const s32 value = child_14 ? s32(sceneRegistry->sceneRegistry_8.address - addressOf(child_14)) >> 3 : 0;
        if (u32(value - 1) > value_24) {
            const u32 value_20 = self->field_20;
            if (value_20 < value_24) self->field_20 = value_20 * 2 + 1;
        }
        else {
            const s32 value2 = child_14 ? s32(sceneRegistry->sceneRegistry_8.address - addressOf(child_14)) >> 3 : 0;
            self->field_20 = value2 * 2 - 3;
            exe::SceneRegistry_ResizeBucketBoundaries(sceneRegistry, self->field_20 + 2, &self->sceneRegistry_4, self->sceneRegistry_8);
        }
        const u32 value3 = self->field_24 - (self->field_20 >> 1) - 1;
        auto* sceneRegistry2 = as<SceneRegistry>(&self->sceneRegistry_4);
        checkIndex(value3);
        SceneRegistry* sceneRegistry_0 = pointer<SceneRegistry>(at<s32>(sceneRegistry->sceneRegistry_4, s32(u32(value3) * 8 + 4)));
        if (addressOf(sceneRegistry2) == 0) call(::game::exe::fn::crt::invalidParameter, 0);
        u32 i{};
        SceneRegistry* sceneRegistry_4{};
        SceneRegistry* sceneRegistry_42{};
        SceneRegistry* sceneRegistry_43{};
        SceneRegistry* sceneRegistry_44{};
        SceneRegistry* sceneRegistry_45{};
        for (;;) {
            checkIndex(value3 + 1);
            if (at<s32>(sceneRegistry->sceneRegistry_4, s32(value3 * 8 + 12)) == s32(addressOf(sceneRegistry_0))) break;
            if (addressOf(sceneRegistry2) == 0) call(::game::exe::fn::crt::invalidParameter, 0);
            if (addressOf(sceneRegistry_0) == at<u32>(addressOf(sceneRegistry2), 4)) call(::game::exe::fn::crt::invalidParameter, 0);
            const s32 value4 = sceneRegistry_0->sceneRegistry_8.address ^ 0xDEADBEEFu;
            const s32 value5 = value4 % 0x1f31d * 16807;
            const s32 value6 = value4 / 0x1f31d * 2836;
            u32 value7 = value5 - value6;
            if (value5 - value6 < 0) value7 += 0x7FFFFFFFu;
            if ((value7 & self->field_20) == value3) {
                if (sceneRegistry_0 == sceneRegistry2->sceneRegistry_4.get()) call(::game::exe::fn::crt::invalidParameter, 0);
                sceneRegistry_0 = sceneRegistry_0->sceneRegistry_0.get();
            }
            else {
                auto* sceneRegistry_46 = sceneRegistry2->sceneRegistry_4.get();
                auto* const iteratorOwner = sceneRegistry2;
                if (sceneRegistry_0 == sceneRegistry2->sceneRegistry_4.get()) call(::game::exe::fn::crt::invalidParameter, 0);
                auto* sceneRegistry_02 = sceneRegistry_0->sceneRegistry_0.get();
                if (iteratorOwner != sceneRegistry2) call(::game::exe::fn::crt::invalidParameter, 0);
                if (sceneRegistry_02 != sceneRegistry_46) {
                    u32 value8 = value3;
                    for (;;) {
                        checkIndex(value8);
                        sceneRegistry_45 = sceneRegistry->sceneRegistry_4.get();
                        if (at<s32>(sceneRegistry_45, s32(u32(value8) * 8 + 4)) != s32(addressOf(sceneRegistry_0))) break;
                        checkIndex(value8);
                        sceneRegistry_42 = sceneRegistry->sceneRegistry_4.get();
                        at<s32>(sceneRegistry_42, s32(u32(value8) * 8)) = addressOf(sceneRegistry2);
                        at<s32>(sceneRegistry_42, s32(u32(value8) * 8 + 4)) = addressOf(sceneRegistry_02);
                        if (value8 == 0u) break;
                        --value8;
                    }
                    auto* sceneRegistry_47 = sceneRegistry2->sceneRegistry_4.get();
                    if (sceneRegistry2 != sceneRegistry2) exe::SceneRegistry_GrowListSizeChecked(sceneRegistry2, 0);
                    sceneRegistry_0->sceneRegistry_4->sceneRegistry_0.address = addressOf(sceneRegistry_02);
                    sceneRegistry_02->sceneRegistry_4->sceneRegistry_0.address = addressOf(sceneRegistry_47);
                    sceneRegistry_47->sceneRegistry_4->sceneRegistry_0.address = addressOf(sceneRegistry_0);
                    auto* sceneRegistry_48 = sceneRegistry_47->sceneRegistry_4.get();
                    sceneRegistry_47->sceneRegistry_4.address = sceneRegistry_02->sceneRegistry_4.address;
                    sceneRegistry_02->sceneRegistry_4.address = sceneRegistry_0->sceneRegistry_4.address;
                    sceneRegistry_0->sceneRegistry_4.address = addressOf(sceneRegistry_48);
                    auto* sceneRegistry_49 = sceneRegistry2->sceneRegistry_4.get();
                    sceneRegistry_0 = sceneRegistry_49->sceneRegistry_4.get();
                    if (sceneRegistry_0 == sceneRegistry_49) call(::game::exe::fn::crt::invalidParameter, 0);
                    auto* sceneRegistry_410 = sceneRegistry2->sceneRegistry_4.get();
                    const s32 value9 = self->field_24 + 1;
                    checkIndex(value9);
                    auto* sceneRegistry_411 = sceneRegistry->sceneRegistry_4.get();
                    at<s32>(sceneRegistry_411, s32(u32(value9) * 8)) = addressOf(sceneRegistry2);
                    at<s32>(sceneRegistry_411, s32(u32(value9) * 8 + 4)) = addressOf(sceneRegistry_410);
                }
                for (i = self->field_24; value3 < i; --i) {
                    sceneRegistry_44 = sceneRegistry2->sceneRegistry_4.get();
                    checkIndex(i);
                    sceneRegistry_4 = sceneRegistry->sceneRegistry_4.get();
                    if (at<s32>(sceneRegistry_4, s32(u32(i) * 8 + 4)) != s32(addressOf(sceneRegistry_44))) break;
                    checkIndex(i);
                    sceneRegistry_43 = sceneRegistry->sceneRegistry_4.get();
                    at<s32>(sceneRegistry_43, s32(u32(i) * 8)) = addressOf(sceneRegistry2);
                    at<s32>(sceneRegistry_43, s32(u32(i) * 8 + 4)) = addressOf(sceneRegistry_0);
                }
                auto* sceneRegistry_412 = sceneRegistry2->sceneRegistry_4.get();
                if (iteratorOwner != sceneRegistry2) call(::game::exe::fn::crt::invalidParameter, 0);
                if (sceneRegistry_02 == sceneRegistry_412) break;
                sceneRegistry_0 = sceneRegistry_02;
            }
        }
        ++self->field_24;
    }
    const s32 value10 = *to ^ 0xDEADBEEFu;
    const s32 value11 = value10 / 0x1f31d * 2836;
    const s32 value12 = value10 % 0x1f31d * 16807;
    u32 value13 = value12 - value11;
    if (value12 - value11 < 0) value13 += 0x7FFFFFFFu;
    const u32 value_202 = self->field_20;
    u32 value14 = value13 & value_202;
    if (self->field_24 <= value14) value14 = s32(value14) + -1 - s32(value_202 >> 1);
    const s32 value15 = value14 + 1;
    checkIndex(value15);
    SceneRegistry* sceneRegistry_413 = pointer<SceneRegistry>(at<s32>(self->field_14, s32(u32(value15) * 8 + 4)));
    auto* sceneRegistry3 = as<SceneRegistry>(&self->sceneRegistry_4);
    if (addressOf(sceneRegistry3) == 0) call(::game::exe::fn::crt::invalidParameter, 0);
    bool leave = false;
    do {
        checkIndex(value14);
        if (at<s32>(self->field_14, s32(u32(value14) * 8 + 4)) == s32(addressOf(sceneRegistry_413))) {
            leave = true;
            break;
        }
        if (addressOf(sceneRegistry3) == 0) call(::game::exe::fn::crt::invalidParameter, 0);
        sceneRegistry_413 = sceneRegistry_413->sceneRegistry_4.get();
        if (sceneRegistry_413 == sceneRegistry3->sceneRegistry_4.get()) {
            call(::game::exe::fn::crt::invalidParameter, 0);
            if (sceneRegistry_413 == sceneRegistry3->sceneRegistry_4.get()) call(::game::exe::fn::crt::invalidParameter, 0);
        }
    } while (*to < sceneRegistry_413->sceneRegistry_8.address);
    if (!leave) {
        if (sceneRegistry_413 == sceneRegistry3->sceneRegistry_4.get()) call(::game::exe::fn::crt::invalidParameter, 0);
        if (sceneRegistry_413->sceneRegistry_8.address >= *to) {
            object->sceneRegistry_0.address = addressOf(sceneRegistry3);
            object->sceneRegistry_4.address = addressOf(sceneRegistry_413);
            object->field_8 = 0;
            return object;
        }
        if (sceneRegistry_413 == sceneRegistry3->sceneRegistry_4.get()) call(::game::exe::fn::crt::invalidParameter, 0);
        sceneRegistry_413 = sceneRegistry_413->sceneRegistry_0.get();
    }
    auto* allocateListNode = exe::SceneRegistry_AllocateListNode(sceneRegistry_413, sceneRegistry_413->sceneRegistry_4, to);
    exe::SceneRegistry_GrowListSizeChecked(sceneRegistry3, 1);
    sceneRegistry_413->sceneRegistry_4.address = addressOf(allocateListNode);
    allocateListNode->sceneRegistry_4->sceneRegistry_0.address = addressOf(allocateListNode);
    if (addressOf(sceneRegistry3) == 0) call(::game::exe::fn::crt::invalidParameter, 0);
    auto* sceneRegistry_414 = sceneRegistry_413->sceneRegistry_4.get();
    if (sceneRegistry_414 == sceneRegistry3->sceneRegistry_4.get()) call(::game::exe::fn::crt::invalidParameter, 0);
    for (;;) {
        checkIndex(value14);
        auto* child_142 = self->field_14.get();
        if (at<s32>(child_142, s32(u32(value14) * 8 + 4)) != s32(addressOf(sceneRegistry_413))) break;
        checkIndex(value14);
        auto* child_143 = self->field_14.get();
        at<s32>(child_143, s32(u32(value14) * 8)) = addressOf(sceneRegistry3);
        at<s32>(child_143, s32(u32(value14) * 8 + 4)) = addressOf(sceneRegistry_414);
        if (value14 == 0u) break;
        --value14;
    }
    object->sceneRegistry_0.address = addressOf(sceneRegistry3);
    object->sceneRegistry_4.address = addressOf(sceneRegistry_414);
    object->field_8 = 1;
    return object;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_StringTableRows_Reserve), "auto_scene", "StringTableRows_Reserve", GAME_MEMBER(StringTableRows_Reserve)},
    {EXE_ROW(fn::stringTableRows::resize), "auto_scene", "StringTableRows_Resize", GAME_MEMBER(StringTableRows_Resize)},
    {EXE_ROW(fn::other::BSP_SceneRegistry_EqualRange), "auto_scene", "SceneRegistry_EqualRange", GAME_MEMBER(SceneRegistry_EqualRange)},
    {EXE_ROW(fn::other::BSP_SceneRegistry_EraseListEntry), "auto_scene", "SceneRegistry_EraseListEntry", GAME_MEMBER(SceneRegistry_EraseListEntry)},
    {EXE_ROW(fn::scene::fn_B82DD0), "auto_scene", "function_B82DD0", GAME_STDCALL(function_B82DD0)},
    {EXE_ROW(fn::scene::SceneRegistry_DestroyStorage), "auto_scene", "SceneRegistry_DestroyStorage", enter_B82E90},
    {EXE_ROW(fn::scene::SceneResource_Destroy), "auto_scene", "SceneResource_Destroy", enter_B82ED0},
    {EXE_ROW(fn::other::BSP_SceneRegistry_ConstructIteratorVector), "auto_scene", "SceneRegistry_ConstructIteratorVector", GAME_MEMBER(SceneRegistry_ConstructIteratorVector)},
    {EXE_ROW(fn::other::BSP_SceneRegistry_ResizeBucketBoundaries), "auto_scene", "SceneRegistry_ResizeBucketBoundaries", GAME_MEMBER(SceneRegistry_ResizeBucketBoundaries)},
    {EXE_ROW(fn::other::BSP_SceneRegistry_AssignBucketBoundaries), "auto_scene", "SceneRegistry_AssignBucketBoundaries", GAME_MEMBER(SceneRegistry_AssignBucketBoundaries)},
    {EXE_ROW(fn::other::BSP_SceneRegistry_Construct), "auto_scene", "SceneRegistry_Construct", GAME_MEMBER(SceneRegistry_Construct)},
    {EXE_ROW(fn::sceneRegistry::insertUnique), "auto_scene", "SceneRegistry_InsertUnique", GAME_MEMBER(SceneRegistry_InsertUnique)},
};
extern "C" const x32::Fn k3a_00B80C70 = GAME_MEMBER(StringTableRows_Reserve); extern "C" void k3_00B80C70(x32::Cpu& c) { k3a_00B80C70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B82650 = GAME_MEMBER(SceneRegistry_EqualRange); extern "C" void k3_00B82650(x32::Cpu& c) { k3a_00B82650(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B827C0 = GAME_MEMBER(SceneRegistry_EraseListEntry); extern "C" void k3_00B827C0(x32::Cpu& c) { k3a_00B827C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B82DD0 = GAME_STDCALL(function_B82DD0); extern "C" void k3_00B82DD0(x32::Cpu& c) { k3a_00B82DD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B83220 = GAME_MEMBER(SceneRegistry_ConstructIteratorVector); extern "C" void k3_00B83220(x32::Cpu& c) { k3a_00B83220(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B83490 = GAME_MEMBER(SceneRegistry_ResizeBucketBoundaries); extern "C" void k3_00B83490(x32::Cpu& c) { k3a_00B83490(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B83560 = GAME_MEMBER(SceneRegistry_AssignBucketBoundaries); extern "C" void k3_00B83560(x32::Cpu& c) { k3a_00B83560(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B83600 = GAME_MEMBER(SceneRegistry_Construct); extern "C" void k3_00B83600(x32::Cpu& c) { k3a_00B83600(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
