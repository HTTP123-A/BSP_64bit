// xscenebf1090e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscenebf1090e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xscenebf1090e {
namespace {
// BF1090
// to be polished: plain form, because: jump at the end, arguments unknown
void enter_BF1090(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx;
    const u32 entry = c.esp;
    ecx = memory<u32>(ecx + 8);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x18);
    { leaveTo(c, entry, edx); return; }
}

// BF10A0
u64 Substream_GetLength(Substream* self) {
    const u32 value_18 = self->field_18;
    const u32 value_10 = self->field_10;
    const s32 value = self->field_1C - self->field_14 - (value_18 < value_10);
    return wide(value_18 - value_10, value);
}

// BF10E0
s32 Substream_SeekAbsoluteSource(Substream* self, s32 arg1, s32 arg2, s32 arg3) {
    s32 value_14{};
    u32 value_10{};
    if (arg3 == 0) {
        value_10 = self->field_10;
        value_14 = self->field_14;
    }
    else if (arg3 == 1) {
        value_10 = self->field_20;
        value_14 = self->field_24;
    }
    else {
        value_10 = self->field_18;
        value_14 = self->field_1C;
    }
    const u32 value = s32(value_10) + arg1;
    const s32 value2 = value_14 + arg2 + (value < value_10);
    self->field_20 = value;
    self->field_24 = value2;
    return callVirtual<s32>(self->field_8.get(), 7, {value, value2, 0});
}

// BF1130
Substream* Substream_ConstructAdoptingSource(Substream* self, Object_2* object, u32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    self->field_0 = kTable_LogicalTextureBase;
    self->field_4 = 1;
    const u32 value = s32(arg2) + arg4;
    self->field_10 = arg2;
    self->field_0 = kTable_Substream;
    self->field_8.address = addressOf(object);
    self->field_14 = arg3;
    self->field_18 = value;
    self->field_1C = arg3 + arg5 + (value < arg2);
    callVirtual(object, 7, {arg2, arg3, 0});
    self->field_20 = self->field_10;
    self->field_24 = self->field_14;
    return self;
}

// BF11C0
void Substream_Destroy(Substream* self) {
    self->field_0 = kTable_Substream;
    auto* child_8 = self->field_8.get();
    if (child_8) {
        letGo(child_8);
        self->field_8.address = 0;
    }
    self->field_0 = kTable_PhysicalStream;
    exe::RefCounted_DestroyBase(self);
}

// BF2980
void ErrorContextMap_EraseSubtree(ErrorContextMap* self, Object_4* strings) {
    if (strings->field_1D == 0) {
        for (;;) {
            exe::ErrorContextMap_EraseSubtree(self, strings->field_8);
            auto* child_0 = strings->field_0.get();
            auto* p = &strings->field_10;
            exe::NativeStringVector_Resize(p, 0);
            exe::free(*p);
            exe::free_BF65AC(strings);
            if (child_0->field_1D != 0) break;
            strings = child_0;
        }
    }
}

// BF3430
// to polish: 7 places without a name
s32 NativePhysicalProviderPool_TrimEmptyBlocks(Vtable_D68E68* self) {
    u32 value = 0u;
    s32 value2{};
    while (value < self->field_2C) {
        Object_7* object = pointer<Object_7>(at<s32>(self->field_28, s32(value) * 4));
        if (object->field_1F0 == 8) {
            exe::free_BF65AC(object);
            auto* child_28 = self->field_28.get();
            at<s32>(child_28, s32(value) * 4) = at<s32>(child_28, s32(self->field_2C) * 4 + -4);
            --self->field_2C;
            if (value < self->field_2C) {
                Object_8* object2 = pointer<Object_8>(at<s32>(self->field_28, s32(value) * 4) + 56);
                s32 value3 = 8;
                for (;;) {
                    object2->field_0 = value;
                    object2 = advance(object2, 60);
                    value2 = value3 - 1;
                    if (value3 == 1) break;
                    value3 = value2;
                }
            }
            --value;
        }
        ++value;
    }
    self->field_34 = -1;
    if (self->field_2C == 0u) return 0;
    auto* child_282 = self->field_28.get();
    s32 value4 = 0;
    for (;;) {
        if (child_282->items_0[0]->field_1F0 != 0) {
            self->field_34 = value4;
            return value4;
        }
        ++value4;
        child_282 = advance(child_282, 4);
        if (u32(value4) >= self->field_2C) return value4;
    }
}

// BF34D0
void* PhysicalProviderPool_AcquireSlot(PhysicalProviderPool* self) {
    auto* object = &self->field_C;
    call(imported(kImport_EnterCriticalSection), 0, {object});
    ++object->field_18;
    if (self->field_34 == -1) {
        self->field_34 = self->field_2C;
        auto* allocate2 = as<PhysicalProviderBlock>(allocate(500u));
        Object_12* initializeMetadata{};
        if (!allocate2) {
            initializeMetadata = nullptr;
        }
        else {
            initializeMetadata = exe::PhysicalProviderBlock_InitializeMetadata(allocate2, self->field_34);
        }
        const s32 value_30 = self->field_30;
        if (self->field_2C == value_30) {
            const s32 value = value_30 * 2 + 2;
            self->field_30 = value;
            auto* new_ = exe::operator_new(value * 4);
            auto* p = new_;
            for (u32 i = 0u; i < u32(self->field_2C); ++i) {
                if (p) p[i].address = self->field_28.get()[i].address;
            }
            auto* child_28 = self->field_28.get();
            if (child_28) exe::free(child_28);
            self->field_28.address = addressOf(new_);
        }
        auto* object2 = as<Object_14>(self->field_28.get() + self->field_2C);
        if (object2) object2->field_0.address = addressOf(initializeMetadata);
        ++self->field_2C;
    }
    auto* object3 = self->field_28.get()[self->field_34].get();
    object3->field_1F0 = u16(object3->field_1F0 + 65535);
    const s32 value_1F0 = object3->field_1F0;
    void* p2 = as<void>(advance(object3, at<u16>(object3, u16(value_1F0) * 2 + 480) * 60));
    if (u16(value_1F0) == 0) {
        s32 value2 = self->field_34 + 1;
        self->field_34 = -1;
        if (u32(value2) < u32(self->field_2C)) {
            auto* object4 = as<Object_14>(self->field_28.get() + value2);
            while (object4->field_0->field_1F0 == 0) {
                ++value2;
                object4 = advance(object4, 4);
                if (u32(value2) >= u32(self->field_2C)) {
                    --object->field_18;
                    call(imported(kImport_LeaveCriticalSection), 0, {object});
                    return p2;
                }
            }
            self->field_34 = value2;
        }
    }
    --object->field_18;
    call(imported(kImport_LeaveCriticalSection), 0, {object});
    return p2;
}

// BF36D0
Object_16* PhysicalDirectory_FindIndexedName(PhysicalDirectory* self, Object_16* object, s32 arg2) {
    const s32 lowerBoundIndexedName = exe::PhysicalDirectory_LowerBoundIndexedName(self, arg2);
    Object_17 local{};
    local.field_4 = lowerBoundIndexedName;
    if (addressOf(self) == 0) call(::game::exe::fn::crt::invalidParameter, 0);
    const s32 value_4 = self->field_4;
    local.physicalDirectory_0.address = addressOf(self);
    Object_17 local2{};
    Object_17* object2{};
    if (lowerBoundIndexedName != value_4 && !exe::NativeString_LessCaseInsensitive(arg2, lowerBoundIndexedName + 12)) {
        object2 = &local;
    }
    else {
        local2.field_4 = self->field_4;
        local2.physicalDirectory_0.address = addressOf(self);
        object2 = &local2;
    }
    const s32 value_42 = object2->field_4;
    object->physicalDirectory_0.address = object2->physicalDirectory_0.address;
    object->field_4 = value_42;
    return object;
}

// BF3C10
PhysicalReadRequest* PhysicalReadRequest_CopyConstruct(PhysicalReadRequest* self, Object_20* object) {
    self->field_0 = object->field_0;
    self->field_4 = object->field_4;
    self->field_8 = object->field_8;
    self->field_C = object->field_C;
    self->field_10 = object->field_10;
    self->field_18 = object->field_18;
    auto* string = &self->field_20;
    auto* string2 = &object->field_20;
    self->field_1C = object->field_1C;
    string->length = 0;
    string->characters.address = 0;
    string->assign(*string2);
    auto* string3 = &self->field_28;
    auto* string4 = &object->field_28;
    string3->length = 0;
    string3->characters.address = 0;
    string3->assign(*string4);
    self->field_30 = object->field_30;
    return self;
}

// BF3D00
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list); moved to tools/_retired/laneF_gen
void enter_BF3D00(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    word4 = ebx;
    word8 = ebp;
    wordC = esi;
    esi = ecx;
    word10 = edi;
    edi = arg1;
    eax = memory<u32>(edi);
    memory<u32>(esi) = eax;
    ecx = memory<u32>(edi + 4);
    memory<u32>(esi + 4) = ecx;
    edx = memory<u32>(edi + 8);
    memory<u32>(esi + 8) = edx;
    eax = memory<u32>(edi + 0xC);
    memory<u32>(esi + 0xC) = eax;
    ecx = memory<u32>(edi + 0x10);
    memory<u32>(esi + 0x10) = ecx;
    edx = memory<u32>(edi + 0x18);
    memory<u32>(esi + 0x18) = edx;
    eax = memory<u32>(edi + 0x1C);
    ebx = edi + 0x20;
    ebp = esi + 0x20;
    { const u32 left = ebp, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi + 0x1C) = eax;
    if (zero) goto atBF3D61;
    ecx = memory<u32>(ebx);
    word14 = 1;
    word18 = ecx;
    ecx = ebp;
    enter(c, entry - 0x18, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_PhysicalPendingRecord_Assign + 0x48);  // NativeString_Resize
    if (memory<u32>(ebx) == 0) goto atBF3D61;
    edx = memory<u32>(ebp);
    eax = memory<u32>(ebx + 4);
    ecx = memory<u32>(ebp + 4);
    word14 = edx;
    word18 = eax;
    word1C = ecx;
    enter(c, entry - 0x1C, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_PhysicalPendingRecord_Assign + 0x5E);  // _memcpy
atBF3D61:
    ebx = edi + 0x28;
    ebp = esi + 0x28;
    if (ebp == ebx) goto atBF3D90;
    edx = memory<u32>(ebx);
    word14 = 1;
    word18 = edx;
    ecx = ebp;
    enter(c, entry - 0x18, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_PhysicalPendingRecord_Assign + 0x77);  // NativeString_Resize
    if (memory<u32>(ebx) == 0) goto atBF3D90;
    eax = memory<u32>(ebp);
    ecx = memory<u32>(ebx + 4);
    edx = memory<u32>(ebp + 4);
    word14 = eax;
    word18 = ecx;
    word1C = edx;
    enter(c, entry - 0x1C, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_PhysicalPendingRecord_Assign + 0x8D);  // _memcpy
atBF3D90:
    eax = memory<u32>(edi + 0x30);
    edi = word10;
    memory<u32>(esi + 0x30) = eax;
    eax = esi;
    esi = wordC;
    ebp = word8;
    ebx = word4;
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::files::BSP_Substream_IsSourceOpen), "auto_scene", "Substream_IsSourceOpen", enter_BF1090},
    {EXE_ROW(fn::scene::Substream_GetLength), "auto_scene", "Substream_GetLength", GAME_MEMBER(Substream_GetLength)},
    {EXE_ROW(fn::scene::Substream_SeekAbsoluteSource), "auto_scene", "Substream_SeekAbsoluteSource", GAME_MEMBER(Substream_SeekAbsoluteSource)},
    {EXE_ROW(fn::files::BSP_Substream_ConstructAdoptingSource), "auto_scene", "Substream_ConstructAdoptingSource", GAME_MEMBER(Substream_ConstructAdoptingSource)},
    {EXE_ROW(fn::scene::Substream_Destroy), "auto_scene", "Substream_Destroy", GAME_MEMBER(Substream_Destroy)},
    {EXE_ROW(fn::hud::BSP_ErrorContextMap_EraseSubtree), "auto_scene", "ErrorContextMap_EraseSubtree", GAME_MEMBER(ErrorContextMap_EraseSubtree)},
    {EXE_ROW(fn::scene::NativePhysicalProviderPool_TrimEmptyBlocks), "auto_scene", "NativePhysicalProviderPool_TrimEmptyBlocks", GAME_MEMBER(NativePhysicalProviderPool_TrimEmptyBlocks)},
    {EXE_ROW(fn::other::BSP_PhysicalProviderPool_AcquireSlot), "auto_scene", "PhysicalProviderPool_AcquireSlot", GAME_MEMBER(PhysicalProviderPool_AcquireSlot)},
    {EXE_ROW(fn::scene::PhysicalDirectory_FindIndexedName), "auto_scene", "PhysicalDirectory_FindIndexedName", GAME_MEMBER(PhysicalDirectory_FindIndexedName)},
    {EXE_ROW(fn::other::BSP_PhysicalReadRequest_CopyConstruct), "auto_scene", "PhysicalReadRequest_CopyConstruct", GAME_MEMBER(PhysicalReadRequest_CopyConstruct)},
    {EXE_ROW(fn::other::BSP_PhysicalPendingRecord_Assign), "auto_scene", "PhysicalPendingRecord_Assign", enter_BF3D00},
};
extern "C" const x32::Fn k3a_00BF1130 = GAME_MEMBER(Substream_ConstructAdoptingSource); extern "C" void k3_00BF1130(x32::Cpu& c) { k3a_00BF1130(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BF2980 = GAME_MEMBER(ErrorContextMap_EraseSubtree); extern "C" void k3_00BF2980(x32::Cpu& c) { k3a_00BF2980(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BF34D0 = GAME_MEMBER(PhysicalProviderPool_AcquireSlot); extern "C" void k3_00BF34D0(x32::Cpu& c) { k3a_00BF34D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BF3C10 = GAME_MEMBER(PhysicalReadRequest_CopyConstruct); extern "C" void k3_00BF3C10(x32::Cpu& c) { k3a_00BF3C10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BF3D00 = enter_BF3D00; extern "C" void k3_00BF3D00(x32::Cpu& c) { k3a_00BF3D00(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
