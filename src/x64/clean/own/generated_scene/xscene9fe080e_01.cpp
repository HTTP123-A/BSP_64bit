// xscene9fe080e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscene9fe080e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene9fe080e {
namespace {
// 9FE080
u8 Entity_IsGroupableCombatant(Entity* self) {
    if (!callVirtual<bool>(self, 23 /* IsKindOf */, {24})) return u8(callVirtual<s32>(self, 23 /* IsKindOf */, {6}));
    return u8(u8(exe::PlaneSquadron_LeaderIsUncommittedKamikaze(self) ? -1 : 0) + 1);
}

// 9FE0B0
bool Entity_IsStaticInstallation(Entity* self) {
    if (!callVirtual<bool>(self, 23 /* IsKindOf */, {27}) && !callVirtual<bool>(self, 23 /* IsKindOf */, {69}) && !callVirtual<bool>(self, 23 /* IsKindOf */, {70})) {
        return false;
    }
    return true;
}

// A40AD0
void function_A40AD0() {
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

// A77EF0
// to polish: 4 places without a name
DialogChannelRecord* DialogChannelRecord_Copy(DialogChannelRecord* self, String* string) {
    self->field_0 = 0;
    self->field_4 = 0;
    const s32 value = at<s32>(string, 16);
    self->field_10 = value;
    self->field_8 = table_E12EF0[value];
    as<String>(self)->assign(*string);
    self->field_8 = at<s32>(string, 8);
    self->field_C = at<s32>(string, 12);
    return self;
}

// A78DC0
// to polish: 2 places without a name
void DialogChannelRecords_Reserve(DialogChannelRecords* self, s32 count) {
    if (count < 1) count = 1;
    if (self->field_8 >= count) return;
    auto* new_ = exe::operator_new(count * 20);
    for (s32 i = 0; i < self->field_4; ++i) {
        const s32 value = i * 20;
        auto* dialogChannelRecord = as<DialogChannelRecord>(&new_->items_0[value]);
        if (dialogChannelRecord) exe::DialogChannelRecord_Copy(dialogChannelRecord, &self->field_0->items_0[value]);
    }
    const s32 value2 = 0;
    for (s32 j = 0; j < self->field_4; ++j) {
        auto* child_0 = self->field_0.get();
        SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(at<s32>(child_0, j * 20 + 4));
        auto* p = as<s32>(child_0 + j);
        if (sizedStoragePool) {
            const s32 value3 = *p + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, sizedStoragePool, value3, 1);
        }
    }
    exe::free(self->field_0);
    self->field_0.address = addressOf(new_);
    self->field_8 = count;
}

// A791D0
void DialogStreamTable_Destroy(DialogStreamTable* self) {
    auto* dialogChannelRecords = &self->channels;
    exe::DialogChannelRecords_Resize(dialogChannelRecords, 0);
    exe::free(dialogChannelRecords->field_0);
    exe::RefCounted_DestroyBase(self);
}

// A96450
u8 KeyCharMap_Translate(KeyCharMap* self, s32 value) {
    s32 value3 = u8(value);
    const u32 value_8 = self->field_8;
    u32 value2{};
    if (value_8 == 0u) {
        value2 = 0u;
    }
    else {
        auto* child_C = self->field_C.get();
        value2 = 0u;
        do {
            auto* p = child_C ? child_C : pointer<u8>(game::exe::var::data::data_F8BC02);
            if (p[s32(value2)] == u8(value3)) break;
            ++value2;
        } while (value2 < value_8);
    }
    if (value2 < value_8) value3 = self->field_14.get()[s32(value2)];
    return u8(value3);
}

// A9ABD0
float Node_HierarchyFactor(Node* self) {
    auto* parent = self->parent.get();
    if (!parent) return self->opacity;
    const float hierarchyFactor = exe::Node_HierarchyFactor(parent);
    return hierarchyFactor * self->opacity;
}

// A9F0B0
void* StringMapNodePool_Allocate(StringMapNodePool* self) {
    auto* object = &self->field_C;
    call(imported(kImport_EnterCriticalSection), 0, {object});
    ++object->field_18;
    if (self->field_34 == -1) {
        self->field_34 = self->field_2C;
        auto* allocate2 = as<StringMapNodePool>(allocate(30724u));
        Object_14* initBlock{};
        if (!allocate2) {
            initBlock = nullptr;
        }
        else {
            initBlock = exe::StringMapNodePool_InitBlock(allocate2, self->field_34);
        }
        const s32 value_30 = self->field_30;
        if (self->field_2C == value_30) {
            const s32 value = value_30 * 2 + 2;
            self->field_30 = value;
            auto* new_ = as<Ref<Object_15>>(exe::operator_new(value * 4));
            auto* p = new_;
            for (u32 i = 0u; i < u32(self->field_2C); ++i) {
                if (p) p[i].address = self->field_28.get()[i].address;
            }
            auto* child_28 = self->field_28.get();
            if (child_28) exe::free(child_28);
            self->field_28.address = addressOf(new_);
        }
        auto* object2 = as<Object_16>(self->field_28.get() + self->field_2C);
        if (object2) object2->field_0.address = addressOf(initBlock);
        ++self->field_2C;
    }
    auto* object3 = self->field_28.get()[self->field_34].get();
    object3->field_7800 = u16(object3->field_7800 + 65535);
    const s32 value_7800 = object3->field_7800;
    void* p2 = as<void>(advance(object3, at<u16>(object3, u16(value_7800) * 2 + 28672) * 28));
    if (u16(value_7800) == 0) {
        s32 value2 = self->field_34 + 1;
        self->field_34 = -1;
        if (u32(value2) < u32(self->field_2C)) {
            auto* object4 = as<Object_16>(self->field_28.get() + value2);
            while (object4->field_0->field_7800 == 0) {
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

// A9F460
// to polish: 2 places without a name
String* NativeString_CopyConstruct(String* self, String* string) {
    self->length = 0;
    self->characters.address = 0;
    self->assign(*string);
    at<s32>(self, 8) = 0;
    at<s32>(self, 12) = 0;
    return self;
}

// AB7100
void TMPL_NodeRefRelease(Ref<Node>* self) {
    auto* node = (*self).get();
    if (node) {
        exe::Node_UnlinkAndRelease(node);
        (*self).address = 0;
    }
}

// AD56E0
float Terrain_ZeroSample(u32, u32) {
    return 0.0f;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::Entity_IsGroupableCombatant), "auto_scene", "Entity_IsGroupableCombatant", GAME_MEMBER(Entity_IsGroupableCombatant)},
    {EXE_ROW(fn::mission::isFixed), "auto_scene", "Entity_IsStaticInstallation", GAME_MEMBER(Entity_IsStaticInstallation)},
    {EXE_ROW(fn::scene::fn_A40AD0), "auto_scene", "function_A40AD0", GAME_STDCALL(function_A40AD0)},
    {EXE_ROW(fn::other::BSP_DialogChannelRecord_Copy), "auto_scene", "DialogChannelRecord_Copy", GAME_MEMBER(DialogChannelRecord_Copy)},
    {EXE_ROW(fn::other::BSP_DialogChannelRecords_Reserve), "auto_scene", "DialogChannelRecords_Reserve", GAME_MEMBER(DialogChannelRecords_Reserve)},
    {EXE_ROW(fn::scene::DialogStreamTable_Destroy), "auto_scene", "DialogStreamTable_Destroy", GAME_MEMBER(DialogStreamTable_Destroy)},
    {EXE_ROW(fn::other::BSP_KeyCharMap_Translate), "auto_scene", "KeyCharMap_Translate", GAME_MEMBER(KeyCharMap_Translate)},
    {EXE_ROW(fn::menu::visibilityOfNode), "auto_scene", "Node_HierarchyFactor", GAME_MEMBER(Node_HierarchyFactor)},
    {EXE_ROW(fn::other::BSP_StringMapNodePool_Allocate), "auto_scene", "StringMapNodePool_Allocate", GAME_MEMBER(StringMapNodePool_Allocate)},
    {EXE_ROW(fn::other::BSP_NativeString_CopyConstruct_00a9f460), "auto_scene", "NativeString_CopyConstruct", GAME_MEMBER(NativeString_CopyConstruct)},
    {EXE_ROW(fn::scene::TMPL_NodeRefRelease), "auto_scene", "TMPL_NodeRefRelease", GAME_MEMBER(TMPL_NodeRefRelease)},
    {EXE_ROW(fn::scene::Terrain_ZeroSample), "auto_scene", "Terrain_ZeroSample", GAME_STDCALL(Terrain_ZeroSample)},
};
extern "C" const x32::Fn k3a_00A40AD0 = GAME_STDCALL(function_A40AD0); extern "C" void k3_00A40AD0(x32::Cpu& c) { k3a_00A40AD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A77EF0 = GAME_MEMBER(DialogChannelRecord_Copy); extern "C" void k3_00A77EF0(x32::Cpu& c) { k3a_00A77EF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A78DC0 = GAME_MEMBER(DialogChannelRecords_Reserve); extern "C" void k3_00A78DC0(x32::Cpu& c) { k3a_00A78DC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A9ABD0 = GAME_MEMBER(Node_HierarchyFactor); extern "C" void k3_00A9ABD0(x32::Cpu& c) { k3a_00A9ABD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A9F0B0 = GAME_MEMBER(StringMapNodePool_Allocate); extern "C" void k3_00A9F0B0(x32::Cpu& c) { k3a_00A9F0B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A9F460 = GAME_MEMBER(NativeString_CopyConstruct); extern "C" void k3_00A9F460(x32::Cpu& c) { k3a_00A9F460(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A96450 = GAME_MEMBER(KeyCharMap_Translate); extern "C" void k3_00A96450(x32::Cpu& c) { k3a_00A96450(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
