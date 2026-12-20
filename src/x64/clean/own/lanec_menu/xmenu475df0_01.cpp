// xmenu475df0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu475df0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu475df0 {
namespace {
// 475DF0
bool Vector4_ExactEquals(Vector4* self, Object_5* b) {
    if (self->field_0 == b->field_0 && self->field_4 == b->field_4 && self->field_8 == b->field_8 && self->field_C == b->field_C) {
        return true;
    }
    return false;
}

// 4BF5A0
Object_41* function_4BF5A0(Object_41* self) {
    checked::checkIterator(at<u32>(self, 0) != 0);
    checked::checkIterator(at<u32>(self, 4) != at<u32>(at<u32>(self, 0), 4));
    self->field_4.address = self->field_4->field_0.address;
    return self;
}

// 546840
Object_7* STL_IntSet_Find_N14(Object_6* self, Object_7* output, s32* code) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_11 == 0) {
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
        } while (child_42->field_11 == 0);
    }
    auto* child_43 = self->field_4.get();
    Object_8 local{};
    local.field_4.address = addressOf(child_4);
    local.field_0.address = addressOf(self);
    Object_8 local2{};
    Object_8* object{};
    if (child_4 != child_43 && *code >= child_4->field_C) {
        object = &local;
    }
    else {
        local2.field_0.address = addressOf(self);
        local2.field_4.address = addressOf(child_43);
        object = &local2;
    }
    auto* child_44 = object->field_4.get();
    output->field_0.address = object->field_0.address;
    output->field_4.address = addressOf(child_44);
    return output;
}

// 556B10
String* STL_NativeStringRange_UninitializedCopy(s32 value, s32 extra, String* string, u32, u32, u32) {
    for (;;) {
        if (value == extra) return string;
        exe::NativeString_ConstructCopy(string, value);
        ++string;
        value += 8;
    }
}

// 557BC0
Object_31* STL_CheckedNativeStringVector_CopyConstruct(Object_31* self, Object_32* source) {
    const u32 value_4 = source->field_4;
    const u32 value = value_4 != 0u ? u32(source->field_8 - s32(value_4) >> 3) : 0u;
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    if (value == 0u) return self;
    if (value > 0x1FFFFFFFu) exe::STL_xlen_throw();
    const s32 allocate2 = exe::STL_allocator_allocate(value);
    self->field_4 = allocate2;
    self->field_8 = allocate2;
    self->field_C = allocate2 + s32(value * 8);
    const s32 value_8 = source->field_8;
    checked::checkIteratorRange(source->field_4, value_8);
    const u32 value_42 = source->field_4;
    checked::checkIteratorRange(value_42, source->field_8);
    const s32 value2 = value_42 & 0xFFFFFF00u;
    self->field_8 = exe::STL_NativeStringRange_UninitializedCopy(value_42, value_8, self->field_4, self, value2, value2);
    return self;
}

// 5A1220
// to polish: block left with break
Object_21* HudMapScreen_FindIconCarryingUnit(HudMapScreen* self, s32 arg1) {
    auto* object = &self->field_4F4;
    auto* child_0 = self->field_4F4.field_4->field_0.get();
    Object_19 local{};
    local.field_4.address = addressOf(child_0);
    local.field_0.address = addressOf(object);
    s32 usableHangarObject{};
    for (;;) {
        auto* child_4 = object->field_4.get();
        checked::checkIteratorOwner(local.field_0.address, addressOf(object));
        if (child_0 == child_4) return nullptr;
        checked::checkIteratorNode(local.field_0.address, addressOf(child_0));
        do {
            if (!callVirtual<bool>(child_0->field_10->airField_4.get(), 23 /* IsKindOf */, {70})) {
                checked::checkIterator(addressOf(child_0) != at<u32>(local.field_0.address, 4));
                if (!callVirtual<bool>(child_0->field_10->airField_4.get(), 23 /* IsKindOf */, {69})) break;
                checked::checkIterator(addressOf(child_0) != at<u32>(local.field_0.address, 4));
                usableHangarObject = exe::AirField_FindUsableHangarObject(child_0->field_10->airField_4);
            }
            else {
                checked::checkIterator(addressOf(child_0) != at<u32>(local.field_0.address, 4));
                usableHangarObject = exe::Shipyard_FirstLiveHangarObject(child_0->field_10->airField_4);
            }
            if (usableHangarObject == arg1) {
                checked::checkIterator(addressOf(child_0) != at<u32>(local.field_0.address, 4));
                return child_0->field_10.get();
            }
        } while (false);
        exe::function_535110(&local);
        child_0 = local.field_4.get();
    }
}

// 637660
s32 function_637660(Object_10* self, s32 index) {
    checked::checkIndex<44>(self, index);
    return index * 44 + self->field_4;
}

// 637850
s32 function_637850(Object_11* self, s32 index) {
    checked::checkIndex<4>(self, index);
    return self->field_4 + index * 4;
}

// 63AC70
Object_13* function_63AC70(Object_12* self, Object_13* out) {
    const s32 value_4 = self->field_4;
    const u32 value_8 = at<u32>(self, 8);
    out->field_0.address = 0;
    checked::checkIteratorRange(value_4, value_8);
    out->field_0.address = addressOf(self);
    out->field_4 = value_4;
    return out;
}

// 63ACE0
u32 function_63ACE0(Object_14* self) {
    checked::checkIterator(self->field_0.address != 0);
    const u32 value_4 = self->field_4;
    checked::checkIterator(value_4 < self->field_0->field_8);
    return value_4;
}

// 63B5E0
void function_63B5E0(Object_1* self) {
    exe::function_63AD70(self, self->field_4->field_4);
    auto* child_4 = self->field_4.get();
    child_4->field_4.address = addressOf(child_4);
    auto* child_42 = self->field_4.get();
    self->field_8 = 0;
    child_42->field_0.address = addressOf(child_42);
    auto* child_43 = self->field_4.get();
    child_43->field_8.address = addressOf(child_43);
}

// 64A960
void HudShipScreen45_UpdateFormationIcon(HudShipScreen45* self) {
    auto* unit_184 = self->unit_184.get();
    if (!unit_184) return;
    if (callVirtual<bool>(unit_184, 23, {8}) || self->unit_184->formation == 0) {
        callVirtual(self->field_F8.get(), 13, {0});
        return;
    }
    callVirtual(self->field_F8.get(), 13, {1});
    auto* unit_1842 = self->unit_184.get();
    Object_25* table = pointer<Object_25>(self->field_F8->table);
    auto* formationLeader = exe::Unit_FormationLeader(unit_1842);
    call(u32(table->field_88), self->field_F8, {formationLeader != unit_1842, 0, 1.0f});
}

// 71EA00
Entity* Entity_AsKind0F(Entity* self) {
    if (self && callVirtual<bool>(self, 23 /* IsKindOf */, {15})) return self;
    return nullptr;
}

// 728110
s32 function_728110(Object_3* self, s32 arg1) {
    checked::checkIndex<4>(self, arg1);
    return self->field_4 + arg1 * 4;
}

// 93A3F0
// to polish: 2 places without a name
float RepairTask_EngineJamSeconds(RepairTask* self) {
    u32 value = 0u;
    s32 value2 = 0;
    float x_C = 0.0f;
    for (;;) {
        auto* byte44 = self->byte44.get();
        if (!byte44 || value >= u32(self->field_1C - s32(addressOf(byte44)) >> 4)) return x_C;
        checked::checkIndexShift<4>(advance(self, 0x14), value);
        auto* byte442 = self->byte44.get();
        const s32 value3 = at<s32>(byte442, value2 + 8);
        auto* object = as<Object_27>(advance(byte442, value2));
        if (value3 != 0 && exe::stricmp(value3, kText_EngineJam) == 0) x_C = object->field_C;
        ++value;
        value2 += 16;
    }
}

// A68AF0
// to polish: 2 places without a name
void luaD_seterrorobj(Object_36* self, s32 extra, Object_37* object) {
    const s32 value = extra - 2;
    switch (value) {
    case 0: case 1: {
        auto* child_8 = self->field_8.get();
        auto* object2 = as<Object_39>(advance(child_8, -16));
        object->field_0 = at<s32>(child_8, -16);
        object->field_4 = object2->field_4;
        object->field_8 = object2->field_8;
        break;
    }
    case 2: {
        object->field_0 = exe::function_A6FD10(self, kText_not_enough_memory, 17);
        object->field_8 = 4;
        self->field_8.address = addressOf(as<Object_38>(object->items_10));
        return;
    }
    case 3: {
        object->field_0 = exe::function_A6FD10(self, kText_error_in_error_handling, 23);
        object->field_8 = 4;
        self->field_8.address = addressOf(as<Object_38>(object->items_10));
        return;
    }
    }
    self->field_8.address = addressOf(as<Object_38>(object->items_10));
}

// A696F0
s32 luaD_pcall(Object_36* self, s32 extra, s32 arg1, s32 arg2, s32 arg3) {
    const s32 value_34 = self->field_34;
    const s32 value = s32(self->field_14.address) - self->field_28;
    const u32 value2 = self->field_37 * 0x1000000;
    const s32 value_74 = self->field_74;
    self->field_74 = arg3;
    const s32 result = exe::function_A68B80(self, extra, arg1);
    if (result != 0) {
        Object_37* object = pointer<Object_37>(self->field_20 + arg2);
        exe::luaF_close(self, object);
        exe::luaD_seterrorobj(self, result, object);
        const s32 value_28 = self->field_28;
        Object_40* object2 = pointer<Object_40>(value + value_28);
        self->field_34 = u16(value_34);
        self->field_14.address = addressOf(object2);
        self->field_C = object2->field_0;
        self->field_18 = object2->field_C;
        self->field_37 = u8(value2 >> 24);
        if (self->field_30 > 20000) {
            const s32 value3 = (s32(addressOf(object2)) - value_28) / 24;
            if (value3 + 1 < 20000) exe::luaD_reallocCI(self, 20000);
        }
    }
    self->field_74 = value_74;
    return result;
}

// B76890
// to polish: 5 places without a name
void PostprocessPairs_Reserve(PostprocessPairs* self, s32 arg1) {
    if (arg1 < 1) arg1 = 1;
    if (self->field_8 >= arg1) return;
    auto* new_ = exe::operator_new(arg1 * 8);
    auto* object = new_;
    for (s32 i = 0; i < self->field_4; ++i) {
        if (object) {
            auto* child_0 = self->field_0.get();
            at<s32>(object, i * 8) = at<s32>(child_0, i * 8);
            at<s32>(object, i * 8 + 4) = at<s32>(child_0, i * 8 + 4);
        }
    }
    exe::free(self->field_0);
    self->field_0.address = addressOf(new_);
    self->field_8 = arg1;
}

// B86890
void ResourceItem_DestroyReferenceBase(ResourceItem* self) {
    self->table = kTable_PhysicalStream;
    exe::RefCounted_DestroyBase(self);
}

// B8A180
void* SkinItem_GetName(SkinItem* self) {
    return &self->field_8;
}

// B8A190
void* SkinItem_GetTranslation(SkinItem* self) {
    return &self->field_10;
}

// B8A1A0
void* SkinItem_GetAngles(SkinItem* self) {
    return &self->field_1C;
}

// BDAE40
s32 function_BDAE40(Object_43* self) {
    checked::checkIterator(at<u32>(self, 0) != 0);
    checked::checkIterator(at<u32>(self, 4) != at<u32>(at<u32>(self, 0), 4));
    return self->field_4 + 8;
}

// BDEB40
void VFS_BuildSuccessfulSearchDiagnostic(VFS* self, s32 extra, s32 arg1, s32 arg2) {
    if (g_109CEE8 != 0 && self->field_79 != 0) {
        struct { StringBuilder part; u8 rest[20]; } stringBuilder_{};
        StringBuilder& stringBuilder = stringBuilder_.part;
        exe::StringBuilder_AppendCString(exe::StringBuilder_AppendHeader(exe::StringBuilder_AppendCString(exe::StringBuilder_AppendHeader(exe::StringBuilder_AppendCString(exe::StringBuilder_Construct(&stringBuilder), extra, kText_SRCH), arg1), extra, s32(game::exe::var::rdata::rdata_CF100C)), arg2), extra, s32(game::exe::var::rdata::rdata_CFD358));
        exe::StringBuilder_Destroy(&stringBuilder);
    }
}

// BE5E90
Object_34* FileStore_FindNativeOpenName(FileStore* self, Object_34* object, s32 arg2) {
    const s32 lowerBoundNativeName = exe::FileStore_LowerBoundNativeName(self, arg2);
    Object_35 local{};
    local.field_4 = lowerBoundNativeName;
    checked::checkIterator(self != nullptr);
    const s32 value_4 = self->field_4;
    local.fileStore_0.address = addressOf(self);
    Object_35 local2{};
    Object_35* object2{};
    if (lowerBoundNativeName != value_4 && !exe::NativeString_LessCaseInsensitive(arg2, lowerBoundNativeName + 12)) {
        object2 = &local;
    }
    else {
        local2.field_4 = self->field_4;
        local2.fileStore_0.address = addressOf(self);
        object2 = &local2;
    }
    const s32 value_42 = object2->field_4;
    object->fileStore_0.address = object2->fileStore_0.address;
    object->field_4 = value_42;
    return object;
}

// ---- functions whose arguments come in registers
void enter_BDEB40(Cpu& c) { enterPrivate(c, 2, [&] { return VFS_BuildSuccessfulSearchDiagnostic(incoming<VFS*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<s32>(c, 0), incomingArgument<s32>(c, 1)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_Vector4_ExactEquals), "lanec_menu", "Vector4_ExactEquals", GAME_MEMBER(Vector4_ExactEquals)},
    {EXE_ROW(fn::menu::function_4BF5A0), "lanec_menu", "function_4BF5A0", GAME_MEMBER(function_4BF5A0)},
    {EXE_ROW(fn::other::STL_IntSet_Find_N14_00546840), "lanec_menu", "STL_IntSet_Find_N14", GAME_MEMBER(STL_IntSet_Find_N14)},
    {EXE_ROW(fn::app::STL_NativeStringRange_UninitializedCopy_00556b10), "lanec_menu", "STL_NativeStringRange_UninitializedCopy", GAME_REGISTERS(STL_NativeStringRange_UninitializedCopy)},
    {EXE_ROW(fn::other::STL_CheckedNativeStringVector_CopyConstruct_0055), "lanec_menu", "STL_CheckedNativeStringVector_CopyConstruct", GAME_MEMBER(STL_CheckedNativeStringVector_CopyConstruct)},
    {EXE_ROW(fn::weapons::BSP_HudMapScreen_FindIconCarryingUnit), "lanec_menu", "HudMapScreen_FindIconCarryingUnit", GAME_MEMBER(HudMapScreen_FindIconCarryingUnit)},
    {EXE_ROW(fn::menu::fn_637660), "lanec_menu", "function_637660", GAME_MEMBER(function_637660)},
    {EXE_ROW(fn::menu::fn_637850), "lanec_menu", "function_637850", GAME_MEMBER(function_637850)},
    {EXE_ROW(fn::menu::fn_63AC70), "lanec_menu", "function_63AC70", GAME_MEMBER(function_63AC70)},
    {EXE_ROW(fn::menu::fn_63ACE0), "lanec_menu", "function_63ACE0", GAME_MEMBER(function_63ACE0)},
    {EXE_ROW(fn::menu::function_63B5E0), "lanec_menu", "function_63B5E0", GAME_MEMBER(function_63B5E0)},
    {EXE_ROW(fn::ships::BSP_HudShipScreen45_UpdateFormationIcon), "lanec_menu", "HudShipScreen45_UpdateFormationIcon", GAME_MEMBER(HudShipScreen45_UpdateFormationIcon)},
    {EXE_ROW(fn::menu::Entity_AsKind0F), "lanec_menu", "Entity_AsKind0F", GAME_MEMBER(Entity_AsKind0F)},
    {EXE_ROW(fn::menu::function_728110), "lanec_menu", "function_728110", GAME_MEMBER(function_728110)},
    {EXE_ROW(fn::planes::BSP_RepairTask_EngineJamSeconds), "lanec_menu", "RepairTask_EngineJamSeconds", GAME_MEMBER(RepairTask_EngineJamSeconds)},
    {EXE_ROW(fn::script::luaD_seterrorobj), "lanec_menu", "luaD_seterrorobj", GAME_REGISTERS(luaD_seterrorobj)},
    {EXE_ROW(fn::script::luaD_pcall), "lanec_menu", "luaD_pcall", GAME_REGISTERS(luaD_pcall)},
    {EXE_ROW(fn::other::BSP_PostprocessPairs_Reserve), "lanec_menu", "PostprocessPairs_Reserve", GAME_MEMBER(PostprocessPairs_Reserve)},
    {EXE_ROW(fn::physics::endResource), "lanec_menu", "ResourceItem_DestroyReferenceBase", GAME_MEMBER(ResourceItem_DestroyReferenceBase)},
    {EXE_ROW(fn::models::BSP_SkinItem_GetName), "lanec_menu", "SkinItem_GetName", GAME_MEMBER(SkinItem_GetName)},
    {EXE_ROW(fn::models::BSP_SkinItem_GetTranslation), "lanec_menu", "SkinItem_GetTranslation", GAME_MEMBER(SkinItem_GetTranslation)},
    {EXE_ROW(fn::models::BSP_SkinItem_GetAngles), "lanec_menu", "SkinItem_GetAngles", GAME_MEMBER(SkinItem_GetAngles)},
    {EXE_ROW(fn::menu::function_BDAE40), "lanec_menu", "function_BDAE40", GAME_MEMBER(function_BDAE40)},
    {s32(game::exe::fn::files::BSP_VFS_BuildSuccessfulSearchDiagnostic), "lanec_menu", "VFS_BuildSuccessfulSearchDiagnostic", enter_BDEB40},
    {EXE_ROW(fn::files::BSP_FileStore_FindNativeOpenName), "lanec_menu", "FileStore_FindNativeOpenName", GAME_MEMBER(FileStore_FindNativeOpenName)},
};
extern "C" const x32::Fn k3a_00546840 = GAME_MEMBER(STL_IntSet_Find_N14); extern "C" void k3_00546840(x32::Cpu& c) { k3a_00546840(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00556B10 = GAME_REGISTERS(STL_NativeStringRange_UninitializedCopy); extern "C" void k3_00556B10(x32::Cpu& c) { k3a_00556B10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00557BC0 = GAME_MEMBER(STL_CheckedNativeStringVector_CopyConstruct); extern "C" void k3_00557BC0(x32::Cpu& c) { k3a_00557BC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00637660 = GAME_MEMBER(function_637660); extern "C" void k3_00637660(x32::Cpu& c) { k3a_00637660(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00637850 = GAME_MEMBER(function_637850); extern "C" void k3_00637850(x32::Cpu& c) { k3a_00637850(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0063AC70 = GAME_MEMBER(function_63AC70); extern "C" void k3_0063AC70(x32::Cpu& c) { k3a_0063AC70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0063ACE0 = GAME_MEMBER(function_63ACE0); extern "C" void k3_0063ACE0(x32::Cpu& c) { k3a_0063ACE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A68AF0 = GAME_REGISTERS(luaD_seterrorobj); extern "C" void k3_00A68AF0(x32::Cpu& c) { k3a_00A68AF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A696F0 = GAME_REGISTERS(luaD_pcall); extern "C" void k3_00A696F0(x32::Cpu& c) { k3a_00A696F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B76890 = GAME_MEMBER(PostprocessPairs_Reserve); extern "C" void k3_00B76890(x32::Cpu& c) { k3a_00B76890(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B86890 = GAME_MEMBER(ResourceItem_DestroyReferenceBase); extern "C" void k3_00B86890(x32::Cpu& c) { k3a_00B86890(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B8A180 = GAME_MEMBER(SkinItem_GetName); extern "C" void k3_00B8A180(x32::Cpu& c) { k3a_00B8A180(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B8A190 = GAME_MEMBER(SkinItem_GetTranslation); extern "C" void k3_00B8A190(x32::Cpu& c) { k3a_00B8A190(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B8A1A0 = GAME_MEMBER(SkinItem_GetAngles); extern "C" void k3_00B8A1A0(x32::Cpu& c) { k3a_00B8A1A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BE5E90 = GAME_MEMBER(FileStore_FindNativeOpenName); extern "C" void k3_00BE5E90(x32::Cpu& c) { k3a_00BE5E90(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
