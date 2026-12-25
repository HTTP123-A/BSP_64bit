// xscene46bd10e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xscene46bd10e_calls.h"
#include "own/scene/property_or_zero.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene46bd10e {
namespace {
// 46BD10
// to polish: 9 places without a name
void SceneDatabase_ReleaseRecordsAndPending(SceneDatabase* self) {
    char* sizedStoragePool_4 = pointer<char>(at<s32>(self->field_18.sizedStoragePool_4.get(), 0));
    auto* object = &self->field_18;
    Object_7 local{};
    local.sizedStoragePool_4.address = addressOf(sizedStoragePool_4);
    local.field_0.address = addressOf(object);
    for (;;) {
        auto* sizedStoragePool_42 = object->sizedStoragePool_4.get();
        ::game::checked::checkIteratorOwner(local.field_0.address, addressOf(object));
        if (sizedStoragePool_4 == sizedStoragePool_42) break;
        ::game::checked::checkIteratorNode(local.field_0.address, addressOf(sizedStoragePool_4));
        Object_8* object2 = pointer<Object_8>(at<s32>(sizedStoragePool_4, 20));
        if (object2) callVirtual(object2, 0, {1});
        exe::STL_TreeIter_Inc(&local);
        sizedStoragePool_4 = local.sizedStoragePool_4.get();
    }
    auto* child_4 = self->field_24.field_4.get();
    auto* object3 = &self->field_24;
    ::game::checked::checkIteratorRange(addressOf(child_4), object3->field_8.address);
    for (;;) {
        auto* child_8 = object3->field_8.get();
        ::game::checked::checkIteratorRange(object3->field_4.address, addressOf(child_8));
        ::game::checked::checkIterator(addressOf(object3) == addressOf(object3));
        if (child_4 == child_8) break;
        ::game::checked::checkIterator(addressOf(child_4) < object3->field_8.address);
        auto* child_0 = child_4->field_0.get();
        if (child_0) callVirtual(child_0, 0, {1});
        ::game::checked::checkIterator(addressOf(child_4) < object3->field_8.address);
        child_4 = advance(child_4, 4);
    }
    exe::STL_Tree_Erase(object, at<s32>(object->sizedStoragePool_4.get(), 4));
    auto* sizedStoragePool_43 = object->sizedStoragePool_4.get();
    at<s32>(sizedStoragePool_43, 4) = addressOf(sizedStoragePool_43);
    auto* sizedStoragePool_44 = object->sizedStoragePool_4.get();
    object->field_8 = 0;
    at<s32>(sizedStoragePool_44, 0) = addressOf(sizedStoragePool_44);
    auto* sizedStoragePool_45 = object->sizedStoragePool_4.get();
    at<s32>(sizedStoragePool_45, 8) = addressOf(sizedStoragePool_45);
    auto* child_82 = object3->field_8.get();
    ::game::checked::checkIteratorRange(object3->field_4.address, addressOf(child_82));
    auto* child_42 = object3->field_4.get();
    ::game::checked::checkIteratorRange(addressOf(child_42), object3->field_8.address);
    if (child_42 == child_82) return;
    const s32 value = s32(object3->field_8.address - addressOf(child_82)) >> 2;
    const s32 value2 = value * 4;
    auto* object4 = advance(child_42, value2);
    if (value > 0) exe::memmove_s(child_42, value2, child_82, value2);
    object3->field_8.address = addressOf(object4);
}

// 46BE90
// to polish: block left with break
void SceneEntity_RegisterHiddenStockUnit(SceneEntity* self, ScenePropertyBag* vehicleClass) {
    Ref<ScenePropertyBag> local{};
    local.address = addressOf(vehicleClass);
    String string{};
    string.length = 0;
    auto* local2 = local.get();
    if (local2 != pointer<ScenePropertyBag>(0x2AC)) {
        u32 value{};
        u32 value2{};
        do {
            auto* classIdToName = exe::SceneDatabase_ClassIdToName(g_E18680, local2);
            if (!classIdToName) {
                value2 = 0u;
            }
            else {
                if (exe::NativeString_EqualsCStringInsensitive(exe::NativeString_Assign(&string, classIdToName), kText_SpawnPoint)) {
                    value2 = 1u;
                    value = 0x1000000u;
                    break;
                }
                value2 = 1u;
            }
            value = 0u;
        } while (false);
        if (value2 & 1) string.destroy();
        if (value >> 24 == 0u) exe::function_442190(&self->field_8, &local);
    }
}

// 46BF20
void SceneEntity_RegisterStockFromTypeProperty(SceneEntity* self, SceneEntity* sceneEntity, ScenePropertyBag* scenePropertyBag, EntityPose* entityPose) {
    if (exe::ScenePropertyBag_Find(scenePropertyBag, kText_Type) && exe::SceneDatabase_ClassNameToId(self, sceneEntity, entityPose) != pointer<EntityPose>(0x47)) {
        auto* find = exe::ScenePropertyBag_Find(scenePropertyBag, kText_Type);
        exe::SceneEntity_RegisterHiddenStockUnit(self, find->scenePropertyBag_C);
    }
}

// 46BF70
// to polish: block left with break, long
void SceneEntity_RegisterMultiplayerStock(SceneEntity* self, ScenePropertyBag* scenePropertyBag, EntityPose* entityPose) {
    String string{};
    String string2{};
    String string3{};
    u32 value{};
    EntityPose* entityPose2{};
    do {
        string.length = 0;
        auto* assign = exe::NativeString_Assign(&string3, entityPose);
        auto* characters = assign->characters.get();
        string.length = 1;
        if (characters && exe::stricmp(characters, kText_AirField) == 0) {
            entityPose2 = pointer<EntityPose>(0x1);
        }
        else {
            if (!exe::NativeString_EqualsCStringInsensitive(exe::NativeString_Assign(&string2, entityPose), kText_MotherShipGen)) {
                entityPose2 = pointer<EntityPose>(0x3);
                value = 0u;
                break;
            }
            entityPose2 = pointer<EntityPose>(0x3);
        }
        value = 0x1000000u;
    } while (false);
    if (addressOf(entityPose2) & 2) {
        auto* characters2 = string2.characters.get();
        entityPose2 = pointer<EntityPose>(addressOf(entityPose2) & 0xFFFFFFFDu);
        string.length = addressOf(entityPose2);
        if (characters2) {
            const s32 value2 = string2.length + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters2);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters2, value2, 1);
        }
    }
    if (addressOf(entityPose2) & 1) string3.destroy();
    u32 local2[8]{};
    if (value >> 24 != 0u) {
        s32 value3 = 1;
        do {
            exe::FormatToBuffer32(local2, kText_PlaneStock_d, value3);
            auto* find = exe::ScenePropertyBag_Find(scenePropertyBag, local2);
            if (find && find->field_4 == 6) {
                auto* scenePropertyBag_C = find->scenePropertyBag_C.get();
                if (scenePropertyBag_C) {
                    auto* find2 = ::scene::orZero(exe::ScenePropertyBag_Find(scenePropertyBag_C, kText_Type), "Type");
                    auto* scenePropertyBag_C2 = find2->scenePropertyBag_C.get();
                    auto* find3 = ::scene::orZero(exe::ScenePropertyBag_Find(scenePropertyBag_C, kText_Count), "Count");
                    if (find3->scenePropertyBag_C) {
                        auto* find4 = ::scene::orZero(exe::ScenePropertyBag_Find(scenePropertyBag, kText_Hidden), "Hidden");
                        if (part<u8>(find4->scenePropertyBag_C, 0) == 0) {
                            exe::VehicleClassStockQueue_Append(scenePropertyBag_C2);
                        }
                        else {
                            exe::SceneEntity_RegisterHiddenStockUnit(self, scenePropertyBag_C2);
                        }
                    }
                }
            }
            ++value3;
        } while (value3 <= 12);
        auto* find5 = ::scene::orZero(exe::ScenePropertyBag_Find(scenePropertyBag, kText_NumSlots), "NumSlots");
        auto* scenePropertyBag_C3 = find5->scenePropertyBag_C.get();
        s32 value4 = 0;
        while (value4 < s32(addressOf(scenePropertyBag_C3))) {
            ++value4;
            exe::FormatToBuffer32(local2, kText_Slot_d, value4);
            auto* find6 = exe::ScenePropertyBag_Find(scenePropertyBag, local2);
            if (find6 && find6->field_4 == 6) {
                auto* scenePropertyBag_C4 = find6->scenePropertyBag_C.get();
                if (scenePropertyBag_C4) {
                    auto* find7 = ::scene::orZero(exe::ScenePropertyBag_Find(scenePropertyBag_C4, kText_Type), "Type");
                    auto* scenePropertyBag_C5 = find7->scenePropertyBag_C.get();
                    auto* find8 = ::scene::orZero(exe::ScenePropertyBag_Find(scenePropertyBag_C4, kText_Count), "Count");
                    if (find8->scenePropertyBag_C) {
                        auto* find9 = ::scene::orZero(exe::ScenePropertyBag_Find(scenePropertyBag, kText_Hidden), "Hidden");
                        if (part<u8>(find9->scenePropertyBag_C, 0) == 0) {
                            exe::VehicleClassStockQueue_Append(scenePropertyBag_C5);
                        }
                        else {
                            exe::SceneEntity_RegisterHiddenStockUnit(self, scenePropertyBag_C5);
                        }
                    }
                }
            }
        }
    }
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, s32(std::strlen(as<char>(entityPose))), 1);
    auto* characters3 = string.characters.get();
    if (characters3) {
        const s32 value5 = string.length + 1;
        std::memcpy(characters3, entityPose, u32(value5));
        const s32 stricmp = exe::stricmp(characters3, kText_Shipyard);
        auto* singleton2 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters3, value5, 1);
        if (stricmp == 0) {
            s32 value6 = 1;
            do {
                exe::FormatToBuffer32(local2, kText_Stock_d, value6);
                auto* find10 = exe::ScenePropertyBag_Find(scenePropertyBag, local2);
                if (find10 && find10->field_4 == 6) {
                    auto* scenePropertyBag_C6 = find10->scenePropertyBag_C.get();
                    if (scenePropertyBag_C6) {
                        auto* find11 = ::scene::orZero(exe::ScenePropertyBag_Find(scenePropertyBag_C6, kText_Type), "Type");
                        if (s32(find11->scenePropertyBag_C.address) > 0) {
                            auto* find12 = ::scene::orZero(exe::ScenePropertyBag_Find(scenePropertyBag_C6, kText_Type), "Type");
                            auto* scenePropertyBag_C7 = find12->scenePropertyBag_C.get();
                            auto* find13 = ::scene::orZero(exe::ScenePropertyBag_Find(scenePropertyBag, kText_Hidden), "Hidden");
                            if (part<u8>(find13->scenePropertyBag_C, 0) == 0) {
                                exe::VehicleClassStockQueue_Append(scenePropertyBag_C7);
                            }
                            else {
                                exe::SceneEntity_RegisterHiddenStockUnit(self, scenePropertyBag_C7);
                            }
                        }
                    }
                }
                ++value6;
            } while (value6 <= 20);
        }
    }
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, s32(std::strlen(as<char>(entityPose))), 1);
    auto* characters4 = string.characters.get();
    if (characters4) {
        const s32 value7 = string.length + 1;
        std::memcpy(characters4, entityPose, u32(value7));
        const s32 stricmp2 = exe::stricmp(characters4, kText_SpawnPoint);
        auto* singleton3 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, characters4, value7, 1);
        if (stricmp2 == 0) {
            auto* find14 = exe::ScenePropertyBag_Find(scenePropertyBag, kText_JapanList);
            auto* scenePropertyBag2 = find14 && find14->field_4 == 6 ? find14->scenePropertyBag_C.get() : nullptr;
            s32 value8 = 1;
            u32 local[8]{};
            for (;;) {
                exe::FormatToBuffer32(local, kText_Stock_d, value8);
                auto* find15 = scenePropertyBag2 ? exe::ScenePropertyBag_Find(scenePropertyBag2, local) : nullptr;
                if (!find15 || find15->field_4 != 6) break;
                auto* scenePropertyBag_C8 = find15->scenePropertyBag_C.get();
                if (!scenePropertyBag_C8) break;
                auto* find16 = ::scene::orZero(exe::ScenePropertyBag_Find(scenePropertyBag_C8, kText_Count), "Count");
                if (find16->scenePropertyBag_C) {
                    auto* find17 = ::scene::orZero(exe::ScenePropertyBag_Find(scenePropertyBag_C8, kText_Type), "Type");
                    auto* scenePropertyBag_C9 = find17->scenePropertyBag_C.get();
                    if (exe::Game_GetEffectiveGameMode(g_E188A8) != 4) exe::VehicleClassStockQueue_Append(scenePropertyBag_C9);
                }
                ++value8;
            }
            auto* find18 = exe::ScenePropertyBag_Find(scenePropertyBag, kText_AlliedList);
            auto* scenePropertyBag3 = find18 && find18->field_4 == 6 ? find18->scenePropertyBag_C.get() : nullptr;
            for (;;) {
                exe::FormatToBuffer32(local, kText_Stock_d, value8);
                auto* find19 = scenePropertyBag3 ? exe::ScenePropertyBag_Find(scenePropertyBag3, local) : nullptr;
                if (!find19 || find19->field_4 != 6) break;
                auto* scenePropertyBag_C10 = find19->scenePropertyBag_C.get();
                if (!scenePropertyBag_C10) break;
                auto* find20 = ::scene::orZero(exe::ScenePropertyBag_Find(scenePropertyBag_C10, kText_Count), "Count");
                if (find20->scenePropertyBag_C) {
                    auto* find21 = ::scene::orZero(exe::ScenePropertyBag_Find(scenePropertyBag_C10, kText_Type), "Type");
                    auto* scenePropertyBag_C11 = find21->scenePropertyBag_C.get();
                    if (exe::Game_GetEffectiveGameMode(g_E188A8) != 4) exe::VehicleClassStockQueue_Append(scenePropertyBag_C11);
                }
                ++value8;
            }
        }
    }
}

// 46C550
// to polish: long
u8 SceneEntity_ShouldGenerate(SceneEntity* self, EntityPose* entityPose, char* to, EntityPose* entityPose2, Matrix* matrix, ScenePropertyBag* scenePropertyBag, s32 arg6, EntityPose* entityPose3, char* to2, SceneDatabase* sceneDatabase, s32 arg10, s32 arg11, s32 arg12, s32 arg13, s32 arg14, s32 arg15, s32 arg16, s32 arg17, s32 arg18, s32 arg19, s32 arg20, s32 arg21, s32 arg22, s32 arg23) {
    Object_19& local3 = argumentObject<Object_19>(3);
    String& string = argumentObject<String>(7);
    struct { Object_20 part; u8 rest[3]; } local4_{};
    Object_20& local4 = local4_.part;
    at<s32>(&local4, 0) = arg23;
    auto* scenePropertyBag_8 = local3.scenePropertyBag_8.get();
    auto* matrix_4 = local3.matrix_4.get();
    Object_18 local{};
    local.field_8 = matrix_4->place;
    local.field_10 = matrix_4->field_38;
    if (!exe::ScenePropertyBag_Find(scenePropertyBag_8, kText_MultiType)) {
        auto* find = ::scene::orZero(exe::ScenePropertyBag_Find(scenePropertyBag_8, kText_Party), "Party");   // memreview: no template need bring it
        auto* entityPose_0 = local3.entityPose_0.get();
        auto* scenePropertyBag_C = find->scenePropertyBag_C.get();
        EntityPose* result{};
        if (!entityPose_0) {
            result = pointer<EntityPose>(game::exe::var::strings::empty);
        }
        else {
            result = callVirtual<EntityPose*>(entityPose_0, 4);
        }
        exe::NativeString_Assign(&string, result);
        if (local4.field_0 == 0) {
            const s32 allocate2 = addressOf(allocate(92u));
            at<s32>(&local4, 0) = allocate2;
            s32 construct{};
            if (allocate2 == 0) {
                construct = 0;
            }
            else {
                construct = exe::SceneHiddenEntityRecord_Construct(allocate2, exe::ScenePropertyBag_Clone(scenePropertyBag_8), entityPose, to, scenePropertyBag_C, matrix_4, &string);
            }
            at<s32>(&local4, 0) = construct;
            exe::STL_Vector_PushBack(&self->field_24, &local4);
        }
        string.destroy();
        return 1;
    }
    auto* find2 = exe::ScenePropertyBag_Find(scenePropertyBag_8, kText_MultiType);
    auto* entityPose_02 = local3.entityPose_0.get();
    local3.scenePropertyBag_8.address = find2->scenePropertyBag_C.address;
    if (!entityPose_02) {
        u32 local2[16]{};
        auto* multiply4x4 = exe::Matrix_Multiply4x4(matrix_4, local2, &string);
        local.field_8 = multiply4x4->field_30;
        local.field_10 = multiply4x4->field_38;
    }
    else {
        if (entityPose_02->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_02, find2);
        local.field_8 = entityPose_02->field_FC + local.field_8;
        local.field_10 = entityPose_02->field_104 + local.field_10;
    }
    auto* classNameToId = exe::SceneDatabase_ClassNameToId(self, self, entityPose);
    auto* object = &self->field_164;
    local3.entityPose_0.address = addressOf(classNameToId);
    string.characters.address = object->sizedStoragePool_4.address;
    auto* inst = exe::STL_inst(object, &local, &local3);
    ::game::checked::checkIteratorOwner(part<u32>(*inst, 0), addressOf(object));
    if (inst->sizedStoragePool_4.get() != string.characters.get()) return 1;
    const s32 effectiveGameMode = exe::Game_GetEffectiveGameMode(g_E188A8);
    switch (effectiveGameMode) {
    case 0: {
        auto* game2 = g_E188A8.get();
        const float x_8 = local.field_8;
        if (game2->field_7068 > x_8 && x_8 > game2->field_705C) {
            const float x_10 = local.field_10;
            if (x_10 > game2->field_7070 && game2->field_7064 > x_10) {
                auto* find3 = exe::ScenePropertyBag_Find(local3.scenePropertyBag_8, kText_MultiIslandCapture1v1);
                return part<u8>(find3->scenePropertyBag_C, 0);
            }
        }
        break;
    }
    case 1: {
        auto* game3 = g_E188A8.get();
        const float x_82 = local.field_8;
        if (game3->field_7080 > x_82 && x_82 > game3->field_7074) {
            const float x_102 = local.field_10;
            if (x_102 > game3->field_7088 && game3->field_707C > x_102) {
                auto* find4 = exe::ScenePropertyBag_Find(local3.scenePropertyBag_8, kText_MultiIslandCapture2v2);
                return part<u8>(find4->scenePropertyBag_C, 0);
            }
        }
        break;
    }
    case 2: {
        auto* game4 = g_E188A8.get();
        const float x_83 = local.field_8;
        if (game4->field_7098 > x_83 && x_83 > game4->field_708C) {
            const float x_103 = local.field_10;
            if (x_103 > game4->field_70A0 && game4->field_7094 > x_103) {
                auto* find5 = exe::ScenePropertyBag_Find(local3.scenePropertyBag_8, kText_MultiIslandCapture3v3);
                return part<u8>(find5->scenePropertyBag_C, 0);
            }
        }
        break;
    }
    case 3: {
        auto* game5 = g_E188A8.get();
        const float x_84 = local.field_8;
        if (game5->field_70B0 > x_84 && x_84 > game5->field_70A4) {
            const float x_104 = local.field_10;
            if (x_104 > game5->field_70B8 && game5->field_70AC > x_104) {
                auto* find6 = exe::ScenePropertyBag_Find(local3.scenePropertyBag_8, kText_MultiIslandCapture4v4);
                return part<u8>(find6->scenePropertyBag_C, 0);
            }
        }
        break;
    }
    case 4: {
        auto* game6 = g_E188A8.get();
        const float x_85 = local.field_8;
        if (game6->field_70F8 > x_85 && x_85 > game6->field_70EC) {
            const float x_105 = local.field_10;
            if (x_105 > game6->field_7100 && game6->field_70F4 > x_105) {
                auto* find7 = exe::ScenePropertyBag_Find(local3.scenePropertyBag_8, kText_MultiDuel);
                return part<u8>(find7->scenePropertyBag_C, 0);
            }
        }
        break;
    }
    case 5: {
        auto* game7 = g_E188A8.get();
        const float x_86 = local.field_8;
        if (game7->field_7110 > x_86 && x_86 > game7->field_7104) {
            const float x_106 = local.field_10;
            if (x_106 > game7->field_7118 && game7->field_710C > x_106) {
                auto* find8 = exe::ScenePropertyBag_Find(local3.scenePropertyBag_8, kText_MultiEscort);
                return part<u8>(find8->scenePropertyBag_C, 0);
            }
        }
        break;
    }
    case 6: {
        auto* game8 = g_E188A8.get();
        const float x_87 = local.field_8;
        if (game8->field_70C8 > x_87 && x_87 > game8->field_70BC) {
            const float x_107 = local.field_10;
            if (x_107 > game8->field_70D0 && game8->field_70C4 > x_107) {
                auto* find9 = exe::ScenePropertyBag_Find(local3.scenePropertyBag_8, kText_MultiSiege);
                return part<u8>(find9->scenePropertyBag_C, 0);
            }
        }
        break;
    }
    case 7: {
        auto* game9 = g_E188A8.get();
        const float x_88 = local.field_8;
        if (game9->field_70E0 > x_88 && x_88 > game9->field_70D4) {
            const float x_108 = local.field_10;
            if (x_108 > game9->field_70E8 && game9->field_70DC > x_108) {
                auto* find10 = exe::ScenePropertyBag_Find(local3.scenePropertyBag_8, kText_MultiCompetitive);
                return part<u8>(find10->scenePropertyBag_C, 0);
            }
        }
        break;
    }
    case 8: {
        auto* find11 = exe::ScenePropertyBag_Find(scenePropertyBag_8, kText_GenerateInGame);
        if (part<u8>(find11->scenePropertyBag_C, 0) != 0) {
            exe::ScenePropertyBag_Find(scenePropertyBag_8, kText_Party);
            EntityPose* result2{};
            if (!entityPose_02) {
                result2 = pointer<EntityPose>(game::exe::var::strings::empty);
            }
            else {
                result2 = callVirtual<EntityPose*>(entityPose_02, 4);
            }
            exe::NativeString_Assign(&string, result2);
            exe::SceneEntity_RegisterStockFromTypeProperty(self, scenePropertyBag_8, entityPose);
            exe::NativeString_DestroyStorage(&string);
            return 1;
        }
        break;
    }
    case 9: {
        auto* find12 = exe::ScenePropertyBag_Find(scenePropertyBag_8, kText_GenerateInGame);
        if (part<u8>(find12->scenePropertyBag_C, 0) != 0) {
            auto* find13 = ::scene::orZero(exe::ScenePropertyBag_Find(scenePropertyBag_8, kText_Party), "Party");
            auto* scenePropertyBag_C2 = find13->scenePropertyBag_C.get();
            EntityPose* result3{};
            if (!entityPose_02) {
                result3 = pointer<EntityPose>(game::exe::var::strings::empty);
            }
            else {
                result3 = callVirtual<EntityPose*>(entityPose_02, 4);
            }
            exe::NativeString_Assign(&string, result3);
            if (local4.field_0 == 0) {
                auto* allocate3 = as<EntityPose>(allocate(92u));
                local3.entityPose_0.address = addressOf(allocate3);
                s32 construct2{};
                if (!allocate3) {
                    construct2 = 0;
                }
                else {
                    auto* matrix_42 = local3.matrix_4.get();
                    construct2 = exe::SceneHiddenEntityRecord_Construct(allocate3, exe::ScenePropertyBag_Clone(scenePropertyBag_8), entityPose, to, scenePropertyBag_C2, matrix_42, &string);
                }
                local3.entityPose_0.address = construct2;
                exe::STL_Vector_PushBack(&self->field_24, &local3);
            }
            exe::SceneEntity_RegisterStockFromTypeProperty(self, scenePropertyBag_8, entityPose);
            exe::NativeString_DestroyStorage(&string);
            if (local4.field_0 != 0) return 1;
        }
        auto* find14 = exe::ScenePropertyBag_Find(scenePropertyBag_8, kText_GenerateInEngineMovie);
        return part<u8>(find14->scenePropertyBag_C, 0);
    }
    case 10: {
        return 1;
    }
    }
    return 0;
}

// 46D930
Object_29* SceneDatabase_CreateEntityByName(SceneDatabase* self, EntityPose* entityPose, char* to, SceneDatabase* sceneDatabase) {
    String& string2 = argumentObject<String>(1);
    String string{};
    exe::NativeString_Assign(&string, string2.length);
    auto* object = &self->field_18;
    Object_25 local2{};
    exe::STL_MapNativeStringPtr_Find(object, &local2, &string);
    string.destroy();
    auto* sizedStoragePool_4 = object->sizedStoragePool_4.get();
    const u32 owner = part<u32>(local2, 0);
    ::game::checked::checkIteratorOwner(owner, addressOf(object));
    auto* sizedStoragePool_42 = local2.sizedStoragePool_4.get();
    if (sizedStoragePool_42 != sizedStoragePool_4) {
        ::game::checked::checkIteratorNode(owner, addressOf(sizedStoragePool_42));
        Object_8* object2 = pointer<Object_8>(at<s32>(sizedStoragePool_42, 20));
        exe::NativeString_Assign(&string, object2->entityPose_C);
        auto* node = exe::SceneClassMap_FindNode(&self->field_34, &string, &string2);
        auto* child_8 = node->field_8.get();
        string.destroy();
        if (object2->field_54 == 0) {
            string2.length = 0;
        }
        else {
            s32 value_58 = object2->field_58;
            if (value_58 == 0) value_58 = game::exe::var::data::data_E18560;
            string2.length = addressOf(exe::EntityRegistry_FindEntityByName(g_E188A8->world, value_58));
        }
        EntityPose* length2 = pointer<EntityPose>(string2.length);
        Object_26 local3{};
        local3.field_0 = 1.0f;
        local3.field_4 = 0.0f;
        local3.field_8 = 0.0f;
        local3.field_C = 0.0f;
        local3.field_10 = 0.0f;
        local3.field_14 = 1.0f;
        local3.field_18 = 0.0f;
        local3.field_1C = 0.0f;
        local3.field_20 = 0.0f;
        local3.field_24 = 0.0f;
        local3.field_28 = 1.0f;
        local3.field_2C = 0.0f;
        local3.field_30 = 0.0f;
        local3.field_34 = 0.0f;
        local3.field_38 = 0.0f;
        local3.field_3C = 1.0f;
        Object_24 local{};
        std::memcpy(&local, &local3, 64u);
        auto* scenePropertyBag_4 = object2->scenePropertyBag_4.get();
        auto* characters = string2.characters.get();
        auto* matrix = &object2->field_14;
        auto* classIdToName = exe::SceneDatabase_ClassIdToName(g_E18680, child_8->scenePropertyBag_0);
        auto* entityPose_0 = local.entityPose_0.get();
        auto* sizedStoragePool_43 = local.sizedStoragePool_4.get();
        auto* sceneDatabase_8 = local.sceneDatabase_8.get();
        const s32 value_C = local.field_C;
        const s32 value_10 = local.field_10;
        const s32 value_14 = local.field_14;
        const s32 value_18 = local.field_18;
        const s32 value_1C = local.field_1C;
        const s32 value_20 = local.field_20;
        const s32 value_24 = local.field_24;
        const s32 value_28 = local.field_28;
        const s32 value_2C = local.field_2C;
        const s32 value_30 = local.field_30;
        const s32 value_34 = local.field_34;
        const s32 value_38 = local.field_38;
        const s32 value_3C = local.field_3C;
        if (exe::SceneEntity_ShouldGenerate(self, classIdToName, characters, length2, matrix, scenePropertyBag_4, 0, entityPose_0, sizedStoragePool_43, sceneDatabase_8, value_C, value_10, value_14, value_18, value_1C, value_20, value_24, value_28, value_2C, value_30, value_34, value_38, value_3C, 0)) {
            auto* result = callRegisters<Object_29*>(u32(child_8->field_4), child_8->scenePropertyBag_0, characters, {string2.length, &object2->field_14, object2->scenePropertyBag_4, 0});
            if (!result) return nullptr;                                  // memreview: its class makes no unit
            SceneDatabase* sceneDatabase2 = pointer<SceneDatabase>(at<s32>(&string2, 8));
            if (!sceneDatabase2) {
                auto* allocate2 = as<EntityPose>(allocate(12u));
                string2.length = addressOf(allocate2);
                s32 construct{};
                if (!allocate2) {
                    construct = 0;
                }
                else {
                    construct = exe::ScenePropertyBagRef_Construct(allocate2, object2->scenePropertyBag_4);
                }
                result->field_C0 = construct;
            }
            else {
                auto* clone = exe::ScenePropertyBag_Clone(object2->scenePropertyBag_4);
                exe::ScenePropertyBag_MergeFrom(clone, sceneDatabase2, 1);
                auto* allocate3 = as<EntityPose>(allocate(12u));
                string2.length = addressOf(allocate3);
                s32 construct2{};
                if (!allocate3) {
                    construct2 = 0;
                }
                else {
                    construct2 = exe::ScenePropertyBagRef_Construct(allocate3, clone);
                }
                result->field_C0 = construct2;
                if (clone) callVirtual(clone, 0, {1});
            }
            exe::SEntity_InitAll(0, object2);
            return result;
        }
    }
    return nullptr;
}

// 46DC10
Object_32* SceneDatabase_CreateHiddenEntityAt(SceneDatabase* self, EntityPose* entityPose, char* to, Vec3* to2, float x4) {
    struct { String part; u8 rest[4]; } string2_{};
    String& string2 = string2_.part;
    at<s32>(&string2, 8) = addressOf(self);
    String string{};
    exe::NativeString_Assign(&string, entityPose);
    auto* object = &self->field_18;
    exe::STL_MapNativeStringPtr_Find(object, &string2, &string);
    string.destroy();
    auto* sizedStoragePool_4 = object->sizedStoragePool_4.get();
    const u32 owner = part<u32>(string2, 0);
    ::game::checked::checkIteratorOwner(owner, addressOf(object));
    auto* characters = string2.characters.get();
    if (characters != sizedStoragePool_4) {
        ::game::checked::checkIteratorNode(owner, addressOf(characters));
        Object_8* object2 = pointer<Object_8>(at<s32>(characters, 20));
        exe::NativeString_Assign(&string2, object2->entityPose_C);
        auto* node = exe::SceneClassMap_FindNode(&self->field_34, &string2, &string);
        auto* child_8 = node->field_8.get();
        string2.destroy();
        if (object2->field_54 == 0) {
            string.length = 0;
        }
        else {
            s32 value_58 = object2->field_58;
            if (value_58 == 0) value_58 = game::exe::var::data::data_E18560;
            string.length = addressOf(exe::EntityRegistry_FindEntityByName(g_E188A8->world, value_58));
        }
        const float x = to2->x;
        struct { Matrix part; u8 rest[4]; } matrix_{};
        Matrix& matrix = matrix_.part;
        std::memcpy(&matrix, &object2->field_14, 64u);
        matrix.place = x;
        matrix.field_34 = to2->y;
        matrix.field_38 = to2->z;
        Object_30 local{};
        if (6.2831855f > x4) {
            local.field_40 = bitsOf(0.0f);
            local.field_3C = bitsOf(x4);
            local.field_38 = bitsOf(0.0f);
            exe::Matrix_SetRotationFromEuler(&matrix, local.field_38, local.field_3C, local.field_40);
        }
        EntityPose* length2 = pointer<EntityPose>(string.length);
        local.field_40 = 0;
        Object_31 local2{};
        local2.field_0 = 1.0f;
        local2.field_4 = 0.0f;
        local2.field_8 = 0.0f;
        local2.field_C = 0.0f;
        local2.field_10 = 0.0f;
        local2.field_14 = 1.0f;
        local2.field_18 = 0.0f;
        local2.field_1C = 0.0f;
        local2.field_20 = 0.0f;
        local2.field_24 = 0.0f;
        local2.field_28 = 1.0f;
        local2.field_2C = 0.0f;
        local2.field_30 = 0.0f;
        local2.field_34 = 0.0f;
        local2.field_38 = 0.0f;
        local2.field_3C = 1.0f;
        std::memcpy(&local, &local2, 64u);
        auto* scenePropertyBag_4 = object2->scenePropertyBag_4.get();
        auto* classIdToName = exe::SceneDatabase_ClassIdToName(g_E18680, child_8->scenePropertyBag_0);
        SceneDatabase* sceneDatabase = pointer<SceneDatabase>(at<s32>(&string2, 8));
        auto* entityPose_0 = local.entityPose_0.get();
        auto* sizedStoragePool_42 = local.sizedStoragePool_4.get();
        auto* sceneDatabase_8 = local.sceneDatabase_8.get();
        const s32 value_C = local.field_C;
        const s32 value_10 = local.field_10;
        const s32 value_14 = local.field_14;
        const s32 value_18 = local.field_18;
        const s32 value_1C = local.field_1C;
        const s32 value_20 = local.field_20;
        const s32 value_24 = local.field_24;
        const s32 value_28 = local.field_28;
        const s32 value_2C = local.field_2C;
        const s32 value_30 = local.field_30;
        const s32 value_34 = local.field_34;
        const s32 value_38 = local.field_38;
        const s32 value_3C = local.field_3C;
        const s32 value_40 = local.field_40;
        if (exe::SceneEntity_ShouldGenerate(sceneDatabase, classIdToName, to, length2, &matrix, scenePropertyBag_4, 0, entityPose_0, sizedStoragePool_42, sceneDatabase_8, value_C, value_10, value_14, value_18, value_1C, value_20, value_24, value_28, value_2C, value_30, value_34, value_38, value_3C, value_40)) {
            auto* result = callRegisters<Object_32*>(u32(child_8->field_4), child_8->scenePropertyBag_0, to, {string.length, &matrix, object2->scenePropertyBag_4, 0});
            if (!result) return nullptr;                                  // memreview: its class makes no unit
            auto* allocate2 = as<SceneDatabase>(allocate(12u));
            at<s32>(&string2, 8) = addressOf(allocate2);
            s32 construct{};
            if (!allocate2) {
                construct = 0;
            }
            else {
                construct = exe::ScenePropertyBagRef_Construct(allocate2, object2->scenePropertyBag_4);
            }
            result->field_C0 = construct;
            exe::SEntity_InitAll(0, object2);
            return result;
        }
    }
    return nullptr;
}

// 46F160
SceneDatabase* SceneDatabase_Construct(SceneDatabase* self) {
    self->table = kTable_SceneDatabase;
    Object_33 local{};
    local.sceneDatabase_4.address = addressOf(self);
    self->field_C = 0;
    self->field_10 = 0;
    self->field_14 = 0;
    auto* object = &self->field_18;
    auto* buyHeadNode = exe::STL_Tree_BuyHeadNode();
    object->sizedStoragePool_4.address = addressOf(buyHeadNode);
    buyHeadNode[25] = 1;
    auto* sizedStoragePool_4 = object->sizedStoragePool_4.get();
    at<s32>(sizedStoragePool_4, 4) = addressOf(sizedStoragePool_4);
    auto* sizedStoragePool_42 = object->sizedStoragePool_4.get();
    at<s32>(sizedStoragePool_42, 0) = addressOf(sizedStoragePool_42);
    auto* sizedStoragePool_43 = object->sizedStoragePool_4.get();
    at<s32>(sizedStoragePool_43, 8) = addressOf(sizedStoragePool_43);
    object->field_8 = 0;
    self->field_24.field_4.address = 0;
    self->field_24.field_8.address = 0;
    self->field_30 = 0;
    self->field_34.key = kTable_SceneDatabase_;
    self->field_38 = 0;
    std::memset(&self->field_3C, 0, 256u);
    self->field_13C = 0;
    self->field_140 = 0;
    self->field_144 = 0;
    self->field_148 = 0;
    self->field_14C = 0;
    self->field_150 = 0;
    self->field_154 = 0;
    auto* object2 = &self->field_158;
    auto* buyHeadNode2 = exe::STL_Tree_BuyHeadNode_4682B0();
    object2->field_4.address = addressOf(buyHeadNode2);
    buyHeadNode2->field_11 = 1;
    auto* child_4 = object2->field_4.get();
    child_4->field_4.address = addressOf(child_4);
    auto* child_42 = object2->field_4.get();
    child_42->field_0.address = addressOf(child_42);
    auto* child_43 = object2->field_4.get();
    child_43->field_8.address = addressOf(child_43);
    object2->field_8 = 0;
    auto* object3 = &self->field_164;
    auto* buyHeadNode3 = as<Object_35>(exe::STL_Tree_BuyHeadNode_4682B0());
    object3->field_4.address = addressOf(buyHeadNode3);
    buyHeadNode3->field_11 = 1;
    auto* child_44 = object3->field_4.get();
    child_44->field_4.address = addressOf(child_44);
    auto* child_45 = object3->field_4.get();
    child_45->field_0.address = addressOf(child_45);
    auto* child_46 = object3->field_4.get();
    child_46->field_8.address = addressOf(child_46);
    object3->field_8 = 0;
    self->field_4 = 1;
    local.field_0 = 68;
    u32 local2[3]{};
    exe::STL_Tree_InsertUnique(object2, local2, &local);
    local.field_0 = 94;
    exe::STL_Tree_InsertUnique(object2, local2, &local);
    local.field_0 = 29;
    exe::STL_Tree_InsertUnique(object2, local2, &local);
    local.field_0 = 71;
    exe::STL_Tree_InsertUnique(object2, local2, &local);
    local.field_0 = 61;
    exe::STL_Tree_InsertUnique(object2, local2, &local);
    local.field_0 = 71;
    exe::STL_Tree_InsertUnique(object3, local2, &local);
    local.field_0 = 61;
    exe::STL_Tree_InsertUnique(object3, local2, &local);
    return self;
}

// 46F350
void SceneDatabase_CreateSingleton() {
    auto* allocate2 = as<SceneDatabase>(allocate(368u));
    if (!allocate2) {
        g_E18680.address = 0;
        return;
    }
    g_E18680.address = addressOf(exe::SceneDatabase_Construct(allocate2));
}

// 46F3E0
void SceneDatabase_DestroySingleton() {
    auto* sceneDatabase = g_E18680.get();
    if (sceneDatabase) {
        callVirtual(sceneDatabase, 0, {1});
        g_E18680.address = 0;
    }
}

// 470370
void HitRecord_SetEntity(HitRecord* self, s32 arg1) {
    self->unit = arg1;
}

// 4707D0
s32 function_4707D0(Object_37* self) {
    return self->field_178;
}

// ---- functions whose arguments come in registers
void enter_46BF20(Cpu& c) { enterPrivate(c, 2, [&] { return SceneEntity_RegisterStockFromTypeProperty(incoming<SceneEntity*>(c.ecx), incoming<SceneEntity*>(c.ebx), incomingArgument<ScenePropertyBag*>(c, 0), incomingArgument<EntityPose*>(c, 1)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_SceneDatabase_ReleaseRecordsAndPending), "auto_scene", "SceneDatabase_ReleaseRecordsAndPending", GAME_MEMBER(SceneDatabase_ReleaseRecordsAndPending)},
    {EXE_ROW(fn::mission::addToStock), "auto_scene", "SceneEntity_RegisterHiddenStockUnit", GAME_MEMBER(SceneEntity_RegisterHiddenStockUnit)},
    {s32(game::exe::fn::other::BSP_SceneEntity_RegisterStockFromTypeProperty), "auto_scene", "SceneEntity_RegisterStockFromTypeProperty", enter_46BF20},
    {EXE_ROW(fn::scene::SceneEntity_RegisterMultiplayerStock), "auto_scene", "SceneEntity_RegisterMultiplayerStock", GAME_MEMBER(SceneEntity_RegisterMultiplayerStock)},
    {EXE_ROW(fn::other::BSP_SceneEntity_ShouldGenerate), "auto_scene", "SceneEntity_ShouldGenerate", GAME_MEMBER(SceneEntity_ShouldGenerate)},
    {EXE_ROW(fn::other::BSP_SceneDatabase_CreateEntityByName), "auto_scene", "SceneDatabase_CreateEntityByName", GAME_MEMBER(SceneDatabase_CreateEntityByName)},
    {EXE_ROW(fn::mission::createUnit), "auto_scene", "SceneDatabase_CreateHiddenEntityAt", GAME_MEMBER(SceneDatabase_CreateHiddenEntityAt)},
    {EXE_ROW(fn::other::BSP_SceneDatabase_Construct), "auto_scene", "SceneDatabase_Construct", GAME_MEMBER(SceneDatabase_Construct)},
    {EXE_ROW(fn::app::BSP_SceneDatabase_CreateSingleton), "auto_scene", "SceneDatabase_CreateSingleton", GAME_STDCALL(SceneDatabase_CreateSingleton)},
    {EXE_ROW(fn::app::BSP_SceneDatabase_DestroySingleton), "auto_scene", "SceneDatabase_DestroySingleton", GAME_STDCALL(SceneDatabase_DestroySingleton)},
    {EXE_ROW(fn::other::BSP_HitRecord_SetEntity), "auto_scene", "HitRecord_SetEntity", GAME_MEMBER(HitRecord_SetEntity)},
    {EXE_ROW(fn::scene::function_4707D0), "auto_scene", "function_4707D0", GAME_MEMBER(function_4707D0)},
};
extern "C" const x32::Fn k3a_0046C550 = GAME_MEMBER(SceneEntity_ShouldGenerate); extern "C" void k3_0046C550(x32::Cpu& c) { k3a_0046C550(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0046BD10 = GAME_MEMBER(SceneDatabase_ReleaseRecordsAndPending); extern "C" void k3_0046BD10(x32::Cpu& c) { k3a_0046BD10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0046BE90 = GAME_MEMBER(SceneEntity_RegisterHiddenStockUnit); extern "C" void k3_0046BE90(x32::Cpu& c) { k3a_0046BE90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0046F160 = GAME_MEMBER(SceneDatabase_Construct); extern "C" void k3_0046F160(x32::Cpu& c) { k3a_0046F160(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0046F350 = GAME_STDCALL(SceneDatabase_CreateSingleton); extern "C" void k3_0046F350(x32::Cpu& c) { k3a_0046F350(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0046F3E0 = GAME_STDCALL(SceneDatabase_DestroySingleton); extern "C" void k3_0046F3E0(x32::Cpu& c) { k3a_0046F3E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00470370 = GAME_MEMBER(HitRecord_SetEntity); extern "C" void k3_00470370(x32::Cpu& c) { k3a_00470370(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_0046BF20 = &::game::xscene46bd10e::enter_46BF20; extern "C" void k3_0046BF20(x32::Cpu& c) { k3a_0046BF20(c); }   // K3 direct target (batch 6: adapter of this module)
