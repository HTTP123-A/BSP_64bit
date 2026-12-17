// xscene4d6f70e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscene4d6f70e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene4d6f70e {
namespace {
// 4D6F70
// to polish: 7 places without a name
StringAliasRecord* StringAliasRecord_CopyConstruct(StringAliasRecord* self, String* string) {
    self->field_0 = 0;
    self->field_4 = 0;
    as<String>(self)->assign(*string);
    exe::PooledStringList_CopyConstruct(&self->field_8, advance(string, 8));
    self->field_14 = at<s32>(string, 20);
    self->field_18 = at<s32>(string, 24);
    self->field_1C = at<s32>(string, 28);
    self->field_20 = at<s32>(string, 32);
    self->field_24 = at<s32>(string, 36);
    self->field_28 = at<s32>(string, 40);
    return self;
}

// 4DA180
void NativeResourceRecordVector_Reserve(Object_4* self, s32 arg1) {
    if (arg1 < 64) arg1 = 64;
    if (self->field_8 >= arg1) return;
    const s32 new_ = exe::operator_new(arg1 * 44);
    for (s32 i = 0; i < self->field_4; ++i) {
        const s32 value = i * 44;
        StringAliasRecord* stringAliasRecord = pointer<StringAliasRecord>(value + new_);
        if (stringAliasRecord) exe::StringAliasRecord_CopyConstruct(stringAliasRecord, self->field_0 + value);
    }
    const s32 value2 = 0;
    for (s32 j = 0; j < self->field_4; ++j) exe::StringAliasRecord_Destroy(self->field_0 + j * 44);
    exe::free(self->field_0);
    self->field_0 = new_;
    self->field_8 = arg1;
}

// 4DA2A0
SceneRecord* SceneRecord_Construct(SceneRecord* self) {
    self->missionId = kTable_SceneRecord;
    exe::function_BF7CD1(&self->field_4, 288, 8, kFunction_SceneRecordPlayerSlot_Construct, kFunction_SceneRecordPlayerSlot_Destroy);
    self->scenePath = 0;
    self->field_910 = 0;
    self->field_918 = 0;
    self->field_91C = 0;
    self->field_920 = 0;
    self->field_924 = 0;
    exe::function_BF7CD1(&self->scriptNames, 8, 11, kFunction_NativeStringHeader_InitializeEmpty, kFunction_NativeString_DestroyStorage);
    self->localeTableList = 0;
    self->field_984 = 0;
    exe::SceneEnvironmentBlock_ConstructDefault(&self->field_990);
    self->field_C24 = 0;
    self->field_C28 = 0;
    self->field_C2C = 0;
    self->field_C30 = 0;
    self->field_C34 = 0;
    self->field_C38 = 0;
    self->field_C3C = 0;
    self->field_C40 = 0;
    auto* string = &self->field_C54;
    string->length = 0;
    string->characters.address = 0;
    self->field_C64 = 0;
    self->field_C68 = 0;
    self->field_C6C = 0;
    self->int_ = 0;
    self->field_C74 = 0;
    auto* object = &self->field_C78;
    auto* allocate18 = exe::RawTreeNode_Allocate18();
    object->field_4.address = addressOf(allocate18);
    allocate18->field_15 = 1;
    auto* child_4 = object->field_4.get();
    child_4->field_4.address = addressOf(child_4);
    auto* child_42 = object->field_4.get();
    child_42->field_0.address = addressOf(child_42);
    auto* child_43 = object->field_4.get();
    child_43->field_8.address = addressOf(child_43);
    object->field_8 = 0;
    self->field_D50 = 0;
    self->field_D54 = 0;
    self->field_D58 = 0;
    exe::function_4CCB00(&self->field_D5C);
    exe::LightingConfiguration_ConstructDefault(&self->field_F48);
    self->field_100C = 0.6108653f;
    self->field_1010 = 0.6108653f;
    exe::CloudLightColours_ConstructDefault(&self->field_1014);
    self->field_1044 = 0;
    self->field_1048 = 0;
    self->field_104C = 0;
    self->field_1050 = 0;
    self->field_1058 = 0;
    self->field_105C = 0;
    self->field_1060 = 0;
    self->field_1068 = 0;
    self->field_106C = 0;
    self->field_1070 = 0;
    self->field_1074 = 0;
    self->field_1078 = 0;
    self->field_107C = 0;
    self->field_1080 = 0;
    self->field_1084 = 0;
    self->field_1088 = 0;
    self->field_108C = 0;
    self->field_1090 = 0;
    self->field_1094 = 0;
    self->filePresent = 1;
    self->field_988 = 0;
    exe::NativeString_Resize(string, 7, 0);
    auto* characters = string->characters.get();
    if (characters) std::memcpy(characters, pointer<void>(kText_sky_001), u32(string->length));
    self->field_908 = 3;
    self->field_98C = 0;
    std::memset(&self->field_4, 0, 2304u);
    auto* allocate2 = as<SceneRecordTextureLayer>(allocate(160u));
    s32 constructDefaultA{};
    if (!allocate2) {
        constructDefaultA = 0;
    }
    else {
        constructDefaultA = exe::SceneRecordTextureLayer_ConstructDefaultA(allocate2);
    }
    self->field_C18 = constructDefaultA;
    auto* allocate3 = as<SceneRecordTextureLayer>(allocate(160u));
    s32 constructDefaultB{};
    if (!allocate3) {
        constructDefaultB = 0;
    }
    else {
        constructDefaultB = exe::SceneRecordTextureLayer_ConstructDefaultB(allocate3);
    }
    const s32 value = g_E18B04 & 1;
    self->field_C5C = 0.0f;
    self->field_C1C = constructDefaultB;
    self->field_904 = 1;
    self->field_905 = 0;
    self->field_C60 = 1.0f;
    if (value == 0) {
        global<u32>(game::exe::var::data::data_E18B04) |= 1;
        g_E18AF4 = 1.0f;
        g_E18AF8 = 1.0f;
        g_E18AFC = 1.0f;
        g_E18B00 = 1.0f;
    }
    self->field_C44 = global<s32>(game::exe::var::data::data_E18AF4);
    self->field_C48 = global<s32>(game::exe::var::data::data_E18AF8);
    self->field_C4C = global<s32>(game::exe::var::data::data_E18AFC);
    self->field_C50 = global<s32>(game::exe::var::data::data_E18B00);
    self->field_C20 = 0;
    self->field_1098 = -1;
    return self;
}

// 4DDB20
Object_12* ResourceCache_RetainResource(Object_12* actualResource) {
    hold(actualResource);
    return actualResource;
}

// 4E2770
void Game_SetPendingScene(Game* self, s32 extra, s32 arg1, s32 arg2) {
    exe::SceneRecordList_DestroyAll(&self->field_5F0);
    auto* string = &self->field_600;
    self->mission = 0;
    exe::NativeString_Resize(string, 0, 0);
    auto* characters = string->characters.get();
    if (characters) std::memcpy(characters, pointer<void>(game::exe::var::strings::empty), u32(string->length));
    exe::Game_BuildSceneRecord(self, extra, arg1, 0, -1, arg2);
    exe::Game_SelectSceneRecord(self, 0);
}

// 4E5B20
SceneCommandRecord* SceneCommandRecord_CopyConstruct(SceneCommandRecord* self, Object_16* object) {
    self->owner = kText__0gN;
    self->field_4 = object->field_4;
    self->field_8 = object->field_8;
    self->field_C = object->field_C;
    self->field_C = object->field_C;
    self->field_C = object->field_C;
    part<u8>(self->field_C, 0) = part<u8>(object->field_C, 0);
    self->field_C = object->field_C;
    self->field_C = object->field_C;
    self->field_10 = object->field_10;
    self->field_14 = object->field_14;
    self->field_18 = object->field_18;
    self->field_1C = object->field_1C;
    self->field_20 = object->field_20;
    self->field_24 = object->field_24;
    self->field_28 = object->field_28;
    self->field_2C = object->field_2C;
    self->field_30 = object->field_30;
    self->field_34 = object->field_34;
    return self;
}

// 4E68A0
Object_17* SceneObjectRecord_Create() {
    auto* allocate2 = as<Object_17>(allocate(72u));
    if (!allocate2) return nullptr;
    allocate2->field_0 = 0.0f;
    allocate2->field_4 = 0.0f;
    allocate2->field_8 = 0.0f;
    allocate2->field_C = 0.0f;
    allocate2->field_10 = 0.0f;
    allocate2->field_14 = 0.0f;
    allocate2->field_18 = 0.0f;
    allocate2->field_1C = 0.0f;
    allocate2->field_20 = 0;
    allocate2->field_24 = 0;
    allocate2->field_28 = 0.0f;
    allocate2->field_2C = 0.0f;
    allocate2->field_30 = 0.0f;
    allocate2->field_34 = 0.0f;
    allocate2->field_38 = 0.0f;
    allocate2->field_3C = 0.3f;
    allocate2->field_40 = 0.3f;
    allocate2->field_44 = 0.0f;
    return allocate2;
}

// 4E6B30
void SceneUnit_ApplyCommandProperty(SceneUnit* self, ScenePropertyBag* scenePropertyBag) {
    auto* find = exe::ScenePropertyBag_Find(scenePropertyBag, kText_Command);
    if (find && find->type == 6) {
        auto* scenePropertyBag_C = find->scenePropertyBag_C.get();
        auto* find2 = exe::ScenePropertyBag_Find(scenePropertyBag_C, kText_Command);
        auto* find3 = exe::ScenePropertyBag_Find(scenePropertyBag_C, kText_CommandTarget);
        if (find2) {
            u8* stringValue{};
            u8* stringValue2{};
            if (find3) {
                auto* stringValue3 = exe::SceneProperty_GetStringValue(find3);
                auto* p = stringValue3 + 1;
                u8* p2{};
                for (;;) {
                    p2 = stringValue3 + 1;
                    if (*stringValue3 == 0) break;
                    stringValue3 = p2;
                }
                if (p2 != p) {
                    stringValue2 = exe::SceneProperty_GetStringValue(find3);
                    stringValue = exe::SceneProperty_GetStringValue(find2);
                    exe::SceneDatabase_QueueEntityCommand(g_E18680, self, stringValue, stringValue2);
                    return;
                }
            }
            stringValue2 = pointer<u8>(game::exe::var::strings::empty);
            stringValue = exe::SceneProperty_GetStringValue(find2);
            exe::SceneDatabase_QueueEntityCommand(g_E18680, self, stringValue, stringValue2);
        }
    }
}

// 4E7690
void PatchIndexList_Reserve(PatchIndexList* self, s32 newCapacity) {
    auto* child_0 = self->field_0.get();
    const s32 value = !child_0 ? 0 : child_0->field_8;
    if (newCapacity <= value) {
        child_0->field_8 = newCapacity;
        return;
    }
    Object_22* new_ = pointer<Object_22>(exe::operator_new(newCapacity * 2 + 24));
    auto* child_02 = self->field_0.get();
    const s32 value2 = addressOf(advance(new_, 24)) & 0xFFFFFFF0u;
    if (child_02) {
        const s32 value_8 = child_02->field_8;
        if (value_8 != 0) std::memcpy(pointer<void>(value2), pointer<void>(child_02->field_0), u32(value_8 * 2));
    }
    new_->field_0 = value2;
    auto* child_03 = self->field_0.get();
    const s32 value3 = !child_03 ? 0 : child_03->field_4;
    new_->field_4 = value3;
    new_->field_8 = newCapacity;
    exe::free(self->field_0);
    self->field_0.address = addressOf(new_);
}

// 4E7730
void SharedArray1C_Reserve(SharedArray1C* self, s32 arg1) {
    auto* child_0 = self->field_0.get();
    const s32 value = !child_0 ? 0 : child_0->field_8;
    if (arg1 <= value) {
        child_0->field_8 = arg1;
        return;
    }
    Object_24* new_ = pointer<Object_24>(exe::operator_new(arg1 * 28 + 24));
    auto* child_02 = self->field_0.get();
    const s32 value2 = addressOf(advance(new_, 24)) & 0xFFFFFFF0u;
    if (child_02) {
        const s32 value_8 = child_02->field_8;
        if (value_8 != 0) std::memcpy(pointer<void>(value2), pointer<void>(child_02->field_0), u32(value_8 * 28));
    }
    new_->field_0 = value2;
    auto* child_03 = self->field_0.get();
    const s32 value3 = !child_03 ? 0 : child_03->field_4;
    new_->field_4 = value3;
    new_->field_8 = arg1;
    exe::free(self->field_0);
    self->field_0.address = addressOf(new_);
}

// 4E7820
void SharedArray4_Reserve(SharedArray4* self, s32 arg1) {
    auto* child_0 = self->field_0.get();
    const s32 value = !child_0 ? 0 : child_0->field_8;
    if (arg1 <= value) {
        child_0->field_8 = arg1;
        return;
    }
    Object_26* new_ = pointer<Object_26>(exe::operator_new(arg1 * 4 + 24));
    auto* child_02 = self->field_0.get();
    const s32 value2 = addressOf(advance(new_, 24)) & 0xFFFFFFF0u;
    if (child_02) {
        const s32 value_8 = child_02->field_8;
        if (value_8 != 0) std::memcpy(pointer<void>(value2), pointer<void>(child_02->field_0), u32(value_8 * 4));
    }
    new_->field_0 = value2;
    auto* child_03 = self->field_0.get();
    const s32 value3 = !child_03 ? 0 : child_03->field_4;
    new_->field_4 = value3;
    new_->field_8 = arg1;
    exe::free(self->field_0);
    self->field_0.address = addressOf(new_);
}

// 4E7C00
void* EnumNodePool_Allocate14h(EnumNodePool* self) {
    auto* object = &self->field_C;
    call(imported(kImport_EnterCriticalSection), 0, {object});
    ++object->field_18;
    if (self->field_34 == -1) {
        self->field_34 = self->field_2C;
        auto* allocate2 = as<EnumNodePage>(allocate(1412u));
        Object_30* construct64x14h{};
        if (!allocate2) {
            construct64x14h = nullptr;
        }
        else {
            construct64x14h = exe::EnumNodePage_Construct64x14h(allocate2, self->field_34);
        }
        const s32 value_30 = self->field_30;
        if (self->field_2C == value_30) {
            const s32 value = value_30 * 2 + 2;
            self->field_30 = value;
            Ref<Object_31>* new_ = pointer<Ref<Object_31>>(exe::operator_new(value * 4));
            auto* p = new_;
            for (u32 i = 0u; i < u32(self->field_2C); ++i) {
                if (p) p[i].address = self->field_28.get()[i].address;
            }
            auto* child_28 = self->field_28.get();
            if (child_28) exe::free(child_28);
            self->field_28.address = addressOf(new_);
        }
        auto* object2 = as<Object_32>(self->field_28.get() + self->field_2C);
        if (object2) object2->field_0.address = addressOf(construct64x14h);
        ++self->field_2C;
    }
    auto* object3 = self->field_28.get()[self->field_34].get();
    object3->field_580 = u16(object3->field_580 + 65535);
    const s32 value_580 = object3->field_580;
    void* p2 = as<void>(advance(object3, at<u16>(object3, u16(value_580) * 2 + 1280) * 20));
    if (u16(value_580) == 0) {
        s32 value2 = self->field_34 + 1;
        self->field_34 = -1;
        if (u32(value2) < u32(self->field_2C)) {
            auto* object4 = as<Object_32>(self->field_28.get() + value2);
            while (object4->field_0->field_580 == 0) {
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

// ---- functions whose arguments come in registers
void enter_4E2770(Cpu& c) { enterPrivate(c, 2, [&] { return Game_SetPendingScene(incoming<Game*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<s32>(c, 0), incomingArgument<s32>(c, 1)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_StringAliasRecord_CopyConstruct), "auto_scene", "StringAliasRecord_CopyConstruct", GAME_MEMBER(StringAliasRecord_CopyConstruct)},
    {EXE_ROW(fn::files::BSP_NativeResourceRecordVector_Reserve), "auto_scene", "NativeResourceRecordVector_Reserve", GAME_MEMBER(NativeResourceRecordVector_Reserve)},
    {EXE_ROW(fn::scene::SceneRecord_Construct), "auto_scene", "SceneRecord_Construct", GAME_MEMBER(SceneRecord_Construct)},
    {EXE_ROW(fn::scene::ResourceCache_RetainResource), "auto_scene", "ResourceCache_RetainResource", GAME_STDCALL(ResourceCache_RetainResource)},
    {s32(game::exe::fn::other::BSP_Game_SetPendingScene), "auto_scene", "Game_SetPendingScene", enter_4E2770},
    {EXE_ROW(fn::scene::SceneCommandRecord_CopyConstruct), "auto_scene", "SceneCommandRecord_CopyConstruct", GAME_MEMBER(SceneCommandRecord_CopyConstruct)},
    {EXE_ROW(fn::scene::SceneObjectRecord_Create), "auto_scene", "SceneObjectRecord_Create", GAME_STDCALL(SceneObjectRecord_Create)},
    {EXE_ROW(fn::other::BSP_SceneUnit_ApplyCommandProperty), "auto_scene", "SceneUnit_ApplyCommandProperty", GAME_REGISTERS(SceneUnit_ApplyCommandProperty)},
    {EXE_ROW(fn::scene::PatchIndexList_Reserve), "auto_scene", "PatchIndexList_Reserve", GAME_MEMBER(PatchIndexList_Reserve)},
    {EXE_ROW(fn::scene::SharedArray1C_Reserve), "auto_scene", "SharedArray1C_Reserve", GAME_MEMBER(SharedArray1C_Reserve)},
    {EXE_ROW(fn::scene::SharedArray4_Reserve), "auto_scene", "SharedArray4_Reserve", GAME_MEMBER(SharedArray4_Reserve)},
    {EXE_ROW(fn::other::BSP_EnumNodePool_Allocate14h), "auto_scene", "EnumNodePool_Allocate14h", GAME_MEMBER(EnumNodePool_Allocate14h)},
};
extern "C" const x32::Fn k3a_004D6F70 = GAME_MEMBER(StringAliasRecord_CopyConstruct); extern "C" void k3_004D6F70(x32::Cpu& c) { k3a_004D6F70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004DA180 = GAME_MEMBER(NativeResourceRecordVector_Reserve); extern "C" void k3_004DA180(x32::Cpu& c) { k3a_004DA180(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004E6B30 = GAME_REGISTERS(SceneUnit_ApplyCommandProperty); extern "C" void k3_004E6B30(x32::Cpu& c) { k3a_004E6B30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004E7C00 = GAME_MEMBER(EnumNodePool_Allocate14h); extern "C" void k3_004E7C00(x32::Cpu& c) { k3a_004E7C00(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_004E2770 = &::game::xscene4d6f70e::enter_4E2770; extern "C" void k3_004E2770(x32::Cpu& c) { k3a_004E2770(c); }   // K3 direct target (batch 6: adapter of this module)
