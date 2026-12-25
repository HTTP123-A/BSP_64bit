// by hand: fix_scene, 15.12.2026; the judge: weak
#include "own/scene/property_or_zero.h"
#include "own/auto/checked_iterators.h"
#include "h551440_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h551440 {
namespace {
// memreview: a key that the group of a scene file has not, and every key of such a group, is an empty property (type 0, text "")
template <class Key> SceneProperty* findIn(Word bag, const Key& key, const char* name) { return ::scene::orZero(u32(bag) ? exe::ScenePropertyBag_Find(bag, key) : nullptr, name); }
template <class Key> auto textIn(Word bag, const Key& key, const char* name) {
    SceneProperty* const found = u32(bag) ? exe::ScenePropertyBag_Find(bag, key) : nullptr;
    if (found) return exe::SceneProperty_GetStringValue(found);
    ::scene::orZero(found, name);                                        // the line in the log; that empty one lives outside the game's memory, so no function of the game gets it
    return pointer<Object_12>(u32(game::exe::var::strings::empty));
}

// 551440
// to polish: long
void IdleCamera_LoadShotPairs(IdleCamera* self) {
    Object_5* object = nullptr;
    Ref<ScenePropertyBag> local[2]{};
    Ref<ScenePropertyBag> local2[2]{};
    do {
        const s32 value_E19330 = object->field_E19330;
        checked::checkIteratorRange(object->field_E1932C, value_E19330);
        const s32 value_E1932C = object->field_E1932C;
        checked::checkIteratorRange(value_E1932C, object->field_E19330);
        auto* idleCameraShotVector = &object->field_E19328;
        exe::IdleCameraShotVector_Erase(idleCameraShotVector, local, idleCameraShotVector, value_E1932C, idleCameraShotVector, value_E19330);
        const s32 value_E193B0 = object->field_E193B0;
        checked::checkIteratorRange(object->field_E193AC, value_E193B0);
        const s32 value_E193AC = object->field_E193AC;
        checked::checkIteratorRange(value_E193AC, object->field_E193B0);
        auto* idleCameraShotVector2 = &object->field_E193A8;
        exe::IdleCameraShotVector_Erase(idleCameraShotVector2, local2, idleCameraShotVector2, value_E193AC, idleCameraShotVector2, value_E193B0);
        object = advance(object, 16);
    } while (s32(addressOf(object)) < 128);
    if (self && self->field_4 == 6) {
        auto* scenePropertyBag_C = self->scenePropertyBag_C.get();
        auto* find = findIn(scenePropertyBag_C, kText_Capture1, "Capture1");
        auto* scenePropertyBag_C2 = find->scenePropertyBag_C.get();
        auto* find2 = findIn(scenePropertyBag_C, kText_Capture2, "Capture2");
        auto* scenePropertyBag_C3 = find2->scenePropertyBag_C.get();
        auto* find3 = findIn(scenePropertyBag_C, kText_Capture3, "Capture3");
        auto* scenePropertyBag_C4 = find3->scenePropertyBag_C.get();
        auto* find4 = findIn(scenePropertyBag_C, kText_Capture4, "Capture4");
        auto* scenePropertyBag_C5 = find4->scenePropertyBag_C.get();
        auto* find5 = findIn(scenePropertyBag_C, kText_Duel, "Duel");
        auto* scenePropertyBag_C6 = find5->scenePropertyBag_C.get();
        auto* find6 = findIn(scenePropertyBag_C, kText_Escort, "Escort");
        auto* scenePropertyBag_C7 = find6->scenePropertyBag_C.get();
        auto* find7 = findIn(scenePropertyBag_C, kText_Siege, "Siege");
        auto* scenePropertyBag_C8 = find7->scenePropertyBag_C.get();
        auto* find8 = findIn(scenePropertyBag_C, kText_Competitive, "Competitive");
        auto* scenePropertyBag_C9 = find8->scenePropertyBag_C.get();
        Object_2 local3{};
        local3.scenePropertyBag_C.address = addressOf(scenePropertyBag_C5);
        local3.scenePropertyBag_10.address = addressOf(scenePropertyBag_C6);
        local3.scenePropertyBag_1C.address = addressOf(scenePropertyBag_C9);
        local3.scenePropertyBag_0.address = addressOf(scenePropertyBag_C2);
        local3.field_4.address = addressOf(scenePropertyBag_C3);
        local3.scenePropertyBag_8.address = addressOf(scenePropertyBag_C4);
        local3.scenePropertyBag_14.address = addressOf(scenePropertyBag_C7);
        local3.scenePropertyBag_18.address = addressOf(scenePropertyBag_C8);
        auto* object2 = &local3;
        Object_8* object3 = nullptr;
        struct { IdleCameraShot part; u8 rest[124]; } idleCameraShot_{};
        IdleCameraShot& idleCameraShot = idleCameraShot_.part;
        u32 local4[33]{};
        SceneProperty* find9{};
        char* allocateBlock{};
        Object_9* object4{};
        char* characters{};
        ScenePropertyBag* scenePropertyBag_C10{};
        s32 value{};
        char* allocateBlock2{};
        char* sizedStoragePool_C{};
        char* allocateBlock3{};
        SceneProperty* find10{};
        s32 value_8{};
        Object_12* stringValue{};
        Object_11* object5{};
        ScenePropertyBag* scenePropertyBag_C11{};
        s32 value_10{};
        char* sizedStoragePool_C2{};
        char* sizedStoragePool_14{};
        void* p{};
        char* p2{};
        IdleCameraShotVector* idleCameraShotVector3{};
        Object_12* stringValue2{};
        Object_12* stringValue3{};
        Object_12* object6{};
        s32 value_82{};
        char* allocateBlock4{};
        void* p3{};
        void* p4{};
        s32 value_102{};
        Object_12* stringValue4{};
        s32 value_E193B02{};
        Object_12* object7{};
        Object_12* object8{};
        IdleCameraShotVector* idleCameraShotVector4{};
        char* sizedStoragePool_142{};
        char* characters2{};
        char* p5{};
        char* child_0{};
        char* sizedStoragePool_C3{};
        void* p6{};
        char* characters3{};
        s32 value_E193302{};
        char* child_02{};
        char* child_03{};
        s32 value2{};
        Object_12* object9{};
        s32 length2{};
        s32 value3{};
        s32 value4{};
        char* sizedStoragePool_143{};
        char* characters4{};
        char* child_04{};
        s32 length3{};
        do {
            auto* scenePropertyBag_0 = object2->scenePropertyBag_0.get();
            (*local).address = addressOf(scenePropertyBag_0);
            auto* find11 = findIn(scenePropertyBag_0, kText_Allied, "Allied");
            auto* scenePropertyBag_C12 = find11->scenePropertyBag_C.get();
            s32 value5 = 1;
            do {
                exe::sprintf(&idleCameraShot.field_38, kText_Pair_02d, value5);
                find10 = findIn(scenePropertyBag_C12, &idleCameraShot.field_38, "Pair");
                scenePropertyBag_C11 = find10->scenePropertyBag_C.get();
                (*local2).address = addressOf(scenePropertyBag_C11);
                stringValue3 = textIn(scenePropertyBag_C11, kText_From, "From");
                if (!stringValue3 || stringValue3->field_0 == 0) break;
                idleCameraShot.field_24 = 0;
                idleCameraShot.field_28 = 0;
                idleCameraShot.field_2C = 0;
                idleCameraShot.field_30 = 0;
                idleCameraShotVector4 = as<IdleCameraShotVector>(advance(object3, s32(game::exe::var::data::data_E19328)));
                exe::IdleCameraShotVector_PushBack(idleCameraShotVector4, advance(&idleCameraShot, 28));
                exe::IdleCameraShot_Destroy(advance(&idleCameraShot, 28));
                value_E193302 = object3->field_E19330;
                checked::checkIteratorRange(at<u32>(idleCameraShotVector4, 4), value_E193302);
                checked::checkIterator(idleCameraShotVector4 != nullptr);
                local3.field_24 = value_E193302;
                object5 = pointer<Object_11>(u32(value_E193302) - 28);
                checked::checkIteratorPoint(idleCameraShotVector4, addressOf(object5));
                checked::checkIterator(addressOf(object5) < at<u32>(idleCameraShotVector4, 8));
                p3 = &stringValue3->field_1;
                object7 = stringValue3;
                do {
                    child_02 = pointer<char>(object7->field_0);
                    object7 = advance(object7, 1);
                } while (u8(addressOf(child_02)) != 0);
                value3 = s32(addressOf(object7) - addressOf(p3));
                value_82 = object5->field_8;
                if (value3 != value_82) {
                    if (value3 == 0) {
                        sizedStoragePool_C3 = object5->sizedStoragePool_C.get();
                        if (sizedStoragePool_C3) {
                            exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(sizedStoragePool_C3), sizedStoragePool_C3, value_82 + 1, 1);
                        }
                        object5->sizedStoragePool_C.address = 0;
                        object5->field_8 = 0;
                    }
                    else {
                        allocateBlock2 = exe::SizedStoragePool_AllocateBlock(exe::SizedStoragePool_GetSingleton(child_02), value3 + 1, 1);
                        value_8 = object5->field_8;
                        sizedStoragePool_C2 = object5->sizedStoragePool_C.get();
                        if (sizedStoragePool_C2) {
                            p2 = pointer<char>(value_8 + 1);
                            exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(p2), sizedStoragePool_C2, p2, 1);
                        }
                        object5->sizedStoragePool_C.address = addressOf(allocateBlock2);
                        object5->field_8 = value3;
                        allocateBlock2[value3] = 0;
                    }
                }
                sizedStoragePool_C = object5->sizedStoragePool_C.get();
                if (sizedStoragePool_C) std::memcpy(sizedStoragePool_C, stringValue3, u32(object5->field_8));
                stringValue4 = textIn(*local2, kText_To, "To");
                if (!stringValue4 || stringValue4->field_0 == 0) break;
                p6 = &stringValue4->field_1;
                object9 = stringValue4;
                do {
                    child_04 = pointer<char>(object9->field_0);
                    object9 = advance(object9, 1);
                } while (u8(addressOf(child_04)) != 0);
                value = s32(addressOf(object9) - addressOf(p6));
                value_10 = object5->field_10;
                if (value != value_10) {
                    if (value == 0) {
                        sizedStoragePool_143 = object5->sizedStoragePool_14.get();
                        if (sizedStoragePool_143) {
                            exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(sizedStoragePool_143), sizedStoragePool_143, value_10 + 1, 1);
                        }
                        object5->sizedStoragePool_14.address = 0;
                        object5->field_10 = 0;
                    }
                    else {
                        allocateBlock4 = exe::SizedStoragePool_AllocateBlock(exe::SizedStoragePool_GetSingleton(child_04), value + 1, 1);
                        value_102 = object5->field_10;
                        sizedStoragePool_142 = object5->sizedStoragePool_14.get();
                        if (sizedStoragePool_142) {
                            p5 = pointer<char>(value_102 + 1);
                            exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(p5), sizedStoragePool_142, p5, 1);
                        }
                        object5->sizedStoragePool_14.address = addressOf(allocateBlock4);
                        object5->field_10 = value;
                        allocateBlock4[value] = 0;
                    }
                }
                sizedStoragePool_14 = object5->sizedStoragePool_14.get();
                if (sizedStoragePool_14) std::memcpy(sizedStoragePool_14, stringValue4, u32(object5->field_10));
                ++value5;
                object5->field_18 = 1;
            } while (value5 <= 4);
            auto* find12 = findIn(*local, kText_Japanese, "Japanese");
            (*local).address = find12->scenePropertyBag_C.address;
            s32 value6 = 1;
            do {
                exe::sprintf(local4, kText_Pair_02d, value6);
                find9 = findIn(*local, local4, "Pair");
                scenePropertyBag_C10 = find9->scenePropertyBag_C.get();
                (*local2).address = addressOf(scenePropertyBag_C10);
                stringValue = textIn(scenePropertyBag_C10, kText_From, "From");
                if (!stringValue || stringValue->field_0 == 0) break;
                idleCameraShot.eyeName = 0;
                idleCameraShot.field_C = 0;
                idleCameraShot.targetName = 0;
                idleCameraShot.field_14 = 0;
                idleCameraShotVector3 = &object3->field_E193A8;
                exe::IdleCameraShotVector_PushBack(idleCameraShotVector3, &idleCameraShot);
                exe::IdleCameraShot_Destroy(&idleCameraShot);
                value_E193B02 = object3->field_E193B0;
                checked::checkIteratorRange(at<u32>(idleCameraShotVector3, 4), value_E193B02);
                checked::checkIterator(idleCameraShotVector3 != nullptr);
                local3.field_24 = value_E193B02;
                object4 = pointer<Object_9>(u32(value_E193B02) - 28);
                checked::checkIteratorPoint(idleCameraShotVector3, addressOf(object4));
                checked::checkIterator(addressOf(object4) < at<u32>(idleCameraShotVector3, 8));
                p = &stringValue->field_1;
                object6 = stringValue;
                do {
                    child_0 = pointer<char>(object6->field_0);
                    object6 = advance(object6, 1);
                } while (u8(addressOf(child_0)) != 0);
                value2 = s32(addressOf(object6) - addressOf(p));
                length2 = object4->field_8.length;
                if (value2 != length2) {
                    if (value2 == 0) {
                        characters2 = object4->field_8.characters.get();
                        if (characters2) exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(characters2), characters2, length2 + 1, 1);
                        object4->field_8.characters.address = 0;
                        object4->field_8.length = 0;
                    }
                    else {
                        allocateBlock = exe::SizedStoragePool_AllocateBlock(exe::SizedStoragePool_GetSingleton(child_0), value2 + 1, 1);
                        object4->field_8.destroy();
                        object4->field_8.characters.address = addressOf(allocateBlock);
                        object4->field_8.length = value2;
                        allocateBlock[value2] = 0;
                    }
                }
                characters4 = object4->field_8.characters.get();
                if (characters4) std::memcpy(characters4, stringValue, u32(object4->field_8.length));
                stringValue2 = textIn(*local2, kText_To, "To");
                if (!stringValue2 || stringValue2->field_0 == 0) break;
                p4 = &stringValue2->field_1;
                object8 = stringValue2;
                do {
                    child_03 = pointer<char>(object8->field_0);
                    object8 = advance(object8, 1);
                } while (u8(addressOf(child_03)) != 0);
                value4 = s32(addressOf(object8) - addressOf(p4));
                length3 = object4->field_10.length;
                if (value4 != length3) {
                    if (value4 == 0) {
                        characters3 = object4->field_10.characters.get();
                        if (characters3) exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(characters3), characters3, length3 + 1, 1);
                        object4->field_10.characters.address = 0;
                        object4->field_10.length = 0;
                    }
                    else {
                        allocateBlock3 = exe::SizedStoragePool_AllocateBlock(exe::SizedStoragePool_GetSingleton(child_03), value4 + 1, 1);
                        object4->field_10.destroy();
                        object4->field_10.characters.address = addressOf(allocateBlock3);
                        object4->field_10.length = value4;
                        allocateBlock3[value4] = 0;
                    }
                }
                characters = object4->field_10.characters.get();
                if (characters) std::memcpy(characters, stringValue2, u32(object4->field_10.length));
                ++value6;
                object4->field_18 = 1;
            } while (value6 <= 4);
            object2 = advance(object2, 4);
            object3 = advance(object3, 16);
        } while (s32(addressOf(object3)) < 128);
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::camera::BSP_IdleCamera_LoadShotPairs), "auto_camera_and_input", "IdleCamera_LoadShotPairs", GAME_MEMBER(IdleCamera_LoadShotPairs)},
};
extern "C" const x32::Fn k3a_00551440 = GAME_MEMBER(IdleCamera_LoadShotPairs); extern "C" void k3_00551440(x32::Cpu& c) { k3a_00551440(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
