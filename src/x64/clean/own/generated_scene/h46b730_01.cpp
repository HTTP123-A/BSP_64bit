// by hand: fix_scene, 15.12.2026; the judge: weak
#include "own/auto/checked_iterators.h"
#include "h46b730_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h46b730 {
namespace {
// 46B730
// to polish: long
void SceneDatabase_KillPass(SceneDatabase* self) {
    exe::Manager21D0_DeleteKind1And2Objects(g_E188A8->sounds);
    struct { PointerVector part; u8 rest[4]; } pointerVector_{};
    PointerVector& pointerVector = pointerVector_.part;
    pointerVector.field_4.address = 0;
    pointerVector.field_8.address = 0;
    pointerVector.field_C = 0;
    auto* sizedStoragePool_44 = (*g_E188A8->world->field_8.get()).get();
    Object_5 local2{};
    String string{};
    String string2{};
    Object_7 local3{};
    Ref<MissionEntity>* child_4{};
    if (!sizedStoragePool_44) {
        child_4 = nullptr;
    }
    else {
        SizedStoragePool* sizedStoragePool_48{};
        s32 value{};
        SizedStoragePool* sizedStoragePool_482{};
        char* child_42{};
        Object_4* object{};
        Ref<MissionEntity>* child_43{};
        s32 value2{};
        Object_13* child_8{};
        s32 i{};
        do {
            local2.sizedStoragePool_0.address = sizedStoragePool_44->sizedStoragePool_C4.address;
            auto* object2 = &self->field_158;
            exe::STL_inst(object2, &local3, &local2);
            auto* child_44 = object2->field_4.get();
            ::game::checked::checkIteratorOwner(part<u32>(local3, 0), addressOf(object2));
            if (local3.field_4.get() == child_44) {
                local2.sizedStoragePool_0.address = addressOf(sizedStoragePool_44);
                exe::PointerVector_PushBack(&pointerVector, &local2);
            }
            else {
                for (i = 0; i < sizedStoragePool_44->field_50; ++i) {
                    if (i >= 0 && sizedStoragePool_44->field_50 > i) {
                        sizedStoragePool_48 = sizedStoragePool_44->sizedStoragePool_48.get();
                        if (sizedStoragePool_48) {
                            value = i;
                            while (value != 0) {
                                sizedStoragePool_48 = sizedStoragePool_48->sizedStoragePool_44.get();
                                --value;
                                if (!sizedStoragePool_48) break;
                            }
                        }
                    }
                    else {
                        sizedStoragePool_48 = nullptr;
                    }
                    object = &self->field_158;
                    local2.sizedStoragePool_0.address = sizedStoragePool_48->sizedStoragePool_C4.address;
                    exe::STL_inst(object, &string2, &local2);
                    child_42 = object->field_4.get();
                    ::game::checked::checkIteratorOwner(u32(string2.length), addressOf(object));
                    if (string2.characters.get() == child_42) {
                        if (i >= 0 && sizedStoragePool_44->field_50 > i) {
                            sizedStoragePool_482 = sizedStoragePool_44->sizedStoragePool_48.get();
                            if (sizedStoragePool_482) {
                                value2 = i;
                                while (value2 != 0) {
                                    sizedStoragePool_482 = sizedStoragePool_482->sizedStoragePool_44.get();
                                    --value2;
                                    if (!sizedStoragePool_482) break;
                                }
                            }
                        }
                        else {
                            sizedStoragePool_482 = nullptr;
                        }
                        child_43 = pointerVector.field_4.get();
                        child_8 = pointerVector.field_8.get();
                        local2.sizedStoragePool_0.address = addressOf(sizedStoragePool_482);
                        if (child_43 && u32(s32(addressOf(child_8) - addressOf(child_43)) >> 2) < u32(pointerVector.field_C - s32(addressOf(child_43)) >> 2)) {
                            child_8->sizedStoragePool_0.address = addressOf(sizedStoragePool_482);
                            pointerVector.field_8.address = addressOf(&child_8->field_4);
                        }
                        else {
                            ::game::checked::checkIteratorRange(addressOf(child_43), addressOf(child_8));
                            exe::function_4322D0(&pointerVector, &string, &pointerVector, child_8, &local2);
                        }
                    }
                }
            }
            sizedStoragePool_44 = sizedStoragePool_44->sizedStoragePool_44.get();
        } while (sizedStoragePool_44);
        child_4 = pointerVector.field_4.get();
    }
    for (u32 j = 0u; child_4 && j < u32(s32(pointerVector.field_8.address - addressOf(child_4)) >> 2); ++j) {
        exe::MissionEntity_Kill(child_4[j], 2);
        child_4 = pointerVector.field_4.get();
    }
    exe::Game_RunExtraFixedStep(addressOf(child_4) & 0xFFFFFF00u);
    exe::EntityWorld_FlushActivations(g_E188A8->world);
    exe::Game_RunExtraFixedStep(0);
    callVirtual(g_E188A8->world.get(), 3, {0});
    exe::Game_RunExtraFixedStep(0);
    callVirtual(g_E188A8->world.get(), 3, {0});
    exe::Game_RunExtraFixedStep(0);
    callVirtual(g_E188A8->world.get(), 3, {0});
    exe::Game_RunExtraFixedStep(0);
    auto* game2 = g_E188A8.get();
    exe::Game_SetGameMode(game2, 8, 0);
    auto* child_45 = self->field_24.field_4.get();
    ::game::checked::checkIteratorRange(addressOf(child_45), self->field_24.field_8.address);
    local3.field_4.address = addressOf(child_45);
    s32 local{};
    u32 local4[2]{};
    Object_2* object3{};
    for (;;) {
        auto* child_82 = self->field_24.field_8.get();
        object3 = &self->field_24;
        ::game::checked::checkIteratorRange(object3->field_4.address, addressOf(child_82));
        ::game::checked::checkIterator(addressOf(object3) == addressOf(object3));
        if (child_45 == child_82) break;
        ::game::checked::checkIterator(addressOf(child_45) < object3->field_8.address);
        Object_14* object4 = pointer<Object_14>(at<s32>(child_45, 0));
        const s32 value_C = object4->field_C;
        string.length = 0;
        string.characters.address = 0;
        exe::NativeString_Resize(&string, s32(std::strlen(as<char>(pointer<void>(value_C)))), 1);
        auto* characters = string.characters.get();
        const s32 length2 = string.length;
        if (characters) std::memcpy(characters, pointer<void>(value_C), u32(length2 + 1));
        auto* node = exe::SceneClassMap_FindNode(&self->field_34, &string, &local2.field_4);
        auto* sizedStoragePool_8 = node->sizedStoragePool_8.get();
        local2.sizedStoragePool_0.address = addressOf(sizedStoragePool_8);
        if (characters) {
            exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(sizedStoragePool_8), characters, length2 + 1, 1);
        }
        auto* child_46 = self->field_158.field_4.get();
        auto* object5 = &self->field_158;
        local = local2.sizedStoragePool_0->config;
        Object_16* inst = pointer<Object_16>(exe::STL_inst(object5, local4, &local));
        ::game::checked::checkIteratorOwner(part<u32>(*inst, 0), addressOf(object5));
        if (inst->field_4.get() == child_46) {
            local = 0;
            string2.length = 0;
            string2.characters.address = 0;
            exe::NativeString_Resize(&string2, 0, 1);
            auto* characters2 = string2.characters.get();
            const s32 length3 = string2.length;
            if (characters2) std::memcpy(characters2, pointer<void>(game::exe::var::strings::empty), u32(length3 + 1));
            s32 stricmp{};
            if (object4->field_54 == 0) {
                stricmp = length3 != 0 ? -1 : 0;
            }
            else if (length3 == 0) {
                stricmp = 1;
            }
            else {
                stricmp = exe::stricmp(object4->field_58, characters2);
            }
            const bool yes = stricmp != 0;
            if (characters2) exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(0), characters2, length3 + 1, 1);
            if (yes) {
                s32 value_58 = object4->field_58;
                if (value_58 == 0) value_58 = game::exe::var::data::data_E18560;
                local = exe::EntityRegistry_FindEntityByName(g_E188A8->world, value_58);
            }
            auto* sizedStoragePool_0 = local2.sizedStoragePool_0.get();
            const s32 value_8 = object4->field_8;
            auto* result = callRegisters<Object_17*>(u32(sizedStoragePool_0->field_4), sizedStoragePool_0->config, value_8, {local, &object4->field_14, object4->field_4, 0});
            auto* allocate2 = as<SizedStoragePool>(allocate(12u));
            local2.sizedStoragePool_0.address = addressOf(allocate2);
            s32 construct{};
            if (!allocate2) {
                construct = 0;
            }
            else {
                construct = exe::ScenePropertyBagRef_Construct(allocate2, object4->field_4);
            }
            if (result) result->field_C0 = construct;                     // memreview: 0 = its class makes no unit
        }
        ::game::checked::checkIterator(local3.field_4.address < self->field_24.field_8.address);
        local3.field_4.address += 4;
        child_45 = local3.field_4.get();
    }
    exe::SEntity_InitAll(0);
    exe::SEntity_InitAll(0);
    exe::SceneDatabase_ResolveDeferredReferences(self);
    exe::Game_RunExtraFixedStep(1);
    exe::EntityWorld_FlushActivations(g_E188A8->world);
    exe::Game_RunExtraFixedStep(1);
    callVirtual(g_E188A8->world.get(), 3, {0});
    exe::Game_RunExtraFixedStep(1);
    callVirtual(g_E188A8->world.get(), 3, {0});
    exe::Game_RunExtraFixedStep(1);
    callVirtual(g_E188A8->world.get(), 3, {0});
    exe::Game_RunExtraFixedStep(1);
    auto* child_47 = object3->field_4.get();
    ::game::checked::checkIteratorRange(addressOf(child_47), object3->field_8.address);
    for (;;) {
        auto* child_83 = object3->field_8.get();
        ::game::checked::checkIteratorRange(object3->field_4.address, addressOf(child_83));
        ::game::checked::checkIterator(addressOf(object3) == addressOf(object3));
        if (child_47 == child_83) break;
        ::game::checked::checkIterator(addressOf(child_47) < object3->field_8.address);
        Object_14* object6 = pointer<Object_14>(at<s32>(child_47, 0));
        if (object6) callVirtual(object6, 0, {1});
        ::game::checked::checkIterator(addressOf(child_47) < object3->field_8.address);
        child_47 = advance(child_47, 4);
    }
    auto* child_84 = object3->field_8.get();
    ::game::checked::checkIteratorRange(object3->field_4.address, addressOf(child_84));
    auto* child_48 = object3->field_4.get();
    ::game::checked::checkIteratorRange(addressOf(child_48), object3->field_8.address);
    if (child_48 != child_84) {
        const s32 value3 = s32(object3->field_8.address - addressOf(child_84)) >> 2;
        const s32 value4 = value3 * 4;
        auto* p = child_48 + value4;
        if (value3 > 0) exe::memmove_s(child_48, value4, child_84, value4);
        object3->field_8.address = addressOf(p);
    }
    auto* child_49 = pointerVector.field_4.get();
    if (child_49) exe::free(child_49);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_SceneDatabase_KillPass), "auto_scene", "SceneDatabase_KillPass", GAME_MEMBER(SceneDatabase_KillPass)},
};
extern "C" const x32::Fn k3a_0046B730 = GAME_MEMBER(SceneDatabase_KillPass); extern "C" void k3_0046B730(x32::Cpu& c) { k3a_0046B730(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
