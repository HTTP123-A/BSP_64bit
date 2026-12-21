#include "own/camera_input/lens.h"
// xscene7fd1c0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xscene7fd1c0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene7fd1c0e {
namespace {
// 7FD1C0
// to polish: block left with break, long
Object_2* function_7FD1C0(Out_of_range_std* self, Object_2* object, s32 arg2, Object_3* object2) {
    Object_7& local = argumentObject<Object_7>(2);
    auto* child_4 = local.field_4.get();
    CharacterString characterString{};
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    if (child_4->field_29D != 0) {
        characterString.field_18 = 15;
        characterString.field_14 = 0;
        characterString.field_4 = 0;
        exe::CharacterString_AssignCounted(&characterString, kText_invalid_map_set_T_iterator, 27);
        child_4 = exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
        logic_error_std.field_0 = kTable_out_of_range_std;
        exe::throwException(&logic_error_std, s32(game::exe::var::rdata::logicErrorThrowInfo));
    }
    Object_3* child_8{};
    Object_3* child_43{};
    do {
        exe::function_581290(&local);
        auto* child_0 = child_4->field_0.get();
        if (child_0->field_29D == 0) {
            if (child_4->field_8->field_29D == 0) {
                auto* child_42 = local.field_4.get();
                child_8 = child_42->field_8.get();
                if (child_42 != child_4) {
                    child_0->field_4.address = addressOf(child_42);
                    child_42->field_0.address = child_4->field_0.address;
                    if (child_42 == child_4->field_8.get()) {
                        child_43 = child_42;
                    }
                    else {
                        child_43 = child_42->field_4.get();
                        if (child_8->field_29D == 0) child_8->field_4.address = addressOf(child_43);
                        child_43->field_0.address = addressOf(child_8);
                        child_42->field_8.address = child_4->field_8.address;
                        child_4->field_8->field_4.address = addressOf(child_42);
                    }
                    auto* child_44 = self->field_4.get();
                    if (child_44->field_4.get() == child_4) {
                        child_44->field_4.address = addressOf(child_42);
                    }
                    else {
                        auto* child_45 = child_4->field_4.get();
                        if (child_45->field_0.get() == child_4) {
                            child_45->field_0.address = addressOf(child_42);
                        }
                        else {
                            child_45->field_8.address = addressOf(child_42);
                        }
                    }
                    child_42->field_4.address = child_4->field_4.address;
                    const s32 value_29C = child_42->field_29C;
                    child_42->field_29C = child_4->field_29C;
                    child_4->field_29C = u8(value_29C);
                    break;
                }
            }
            else {
                child_8 = child_0;
            }
        }
        else {
            child_8 = child_4->field_8.get();
        }
        child_43 = child_4->field_4.get();
        if (child_8->field_29D == 0) child_8->field_4.address = addressOf(child_43);
        auto* child_46 = self->field_4.get();
        if (child_46->field_4.get() == child_4) {
            child_46->field_4.address = addressOf(child_8);
        }
        else if (child_43->field_0.get() == child_4) {
            child_43->field_0.address = addressOf(child_8);
        }
        else {
            child_43->field_8.address = addressOf(child_8);
        }
        auto* child_47 = self->field_4.get();
        if (child_47->field_0.get() == child_4) {
            Object_3* isNil29D{};
            if (child_8->field_29D == 0) {
                isNil29D = exe::STL_Tree_Min_IsNil29D(child_8);
            }
            else {
                isNil29D = child_43;
            }
            child_47->field_0.address = addressOf(isNil29D);
        }
        auto* child_48 = self->field_4.get();
        if (child_48->field_8.get() == child_4) {
            if (child_8->field_29D == 0) {
                child_48->field_8.address = addressOf(exe::STL_Tree_Max_IsNil29D(child_8));
            }
            else {
                child_48->field_8.address = addressOf(child_43);
            }
        }
    } while (false);
    if (child_4->field_29C == 1) {
        if (child_8 == self->field_4->field_4.get()) {
            child_8->field_29C = 1;
        }
        else {
            bool leave = false;
            Object_3* child_03{};
            Object_3* child_82{};
            Object_3* child_02{};
            while (child_8->field_29C == 1) {
                do {
                    child_02 = child_43->field_0.get();
                    if (child_8 == child_02) {
                        child_02 = child_43->field_8.get();
                        if (child_02->field_29C == 0) {
                            child_02->field_29C = 1;
                            child_43->field_29C = 0;
                            exe::function_581010(self, child_43);
                            child_02 = child_43->field_8.get();
                        }
                        if (child_02->field_29D != 0) break;
                        child_03 = child_02->field_0.get();
                        if (child_03->field_29C != 1 || child_02->field_8->field_29C != 1) {
                            if (child_02->field_8->field_29C == 1) {
                                child_03->field_29C = 1;
                                child_02->field_29C = 0;
                                exe::function_57DEC0(self, child_02);
                                child_02 = child_43->field_8.get();
                            }
                            child_02->field_29C = child_43->field_29C;
                            child_43->field_29C = 1;
                            child_02->field_8->field_29C = 1;
                            exe::function_581010(self, child_43);
                            child_8->field_29C = 1;
                            leave = true;
                            break;
                        }
                    }
                    else {
                        if (child_02->field_29C == 0) {
                            child_02->field_29C = 1;
                            child_43->field_29C = 0;
                            exe::function_57DEC0(self, child_43);
                            child_02 = child_43->field_0.get();
                        }
                        if (child_02->field_29D != 0) break;
                        child_82 = child_02->field_8.get();
                        if (child_82->field_29C != 1 || child_02->field_0->field_29C != 1) {
                            if (child_02->field_0->field_29C == 1) {
                                child_82->field_29C = 1;
                                child_02->field_29C = 0;
                                exe::function_581010(self, child_02);
                                child_02 = child_43->field_0.get();
                            }
                            child_02->field_29C = child_43->field_29C;
                            child_43->field_29C = 1;
                            child_02->field_0->field_29C = 1;
                            exe::function_57DEC0(self, child_43);
                            child_8->field_29C = 1;
                            leave = true;
                            break;
                        }
                    }
                    child_02->field_29C = 0;
                } while (false);
                if (leave) break;
                auto* child_49 = child_43->field_4.get();
                if (child_43 == self->field_4->field_4.get()) {
                    child_8 = child_43;
                    child_8->field_29C = 1;
                    leave = true;
                    break;
                }
                child_8 = child_43;
                child_43 = child_49;
            }
            if (!leave) child_8->field_29C = 1;
        }
    }
    exe::MissionScorePair_Destroy(&child_4->field_C);
    exe::free(child_4);
    const s32 value_8 = self->field_8;
    if (value_8 != 0) self->field_8 = value_8 - 1;
    auto* child_410 = local.field_4.get();
    object->field_0 = local.field_0;
    object->field_4.address = addressOf(child_410);
    return object;
}

// 7FFD60
void RaceRecords_DeleteAll() {
    auto* object_9 = g_F87464.get();
    ::game::checked::checkIteratorRange(addressOf(object_9), addressOf(g_F87468.get()));
    for (;;) {
        auto* object_92 = g_F87468.get();
        ::game::checked::checkIteratorRange(addressOf(g_F87464.get()), addressOf(object_92));
        if (object_9 == object_92) return;
        ::game::checked::checkIterator(addressOf(object_9) < addressOf(g_F87468.get()));
        auto* child_0 = object_9->field_0.get();
        if (child_0) {
            callVirtual(child_0, 0, {1});
            object_9->field_0.address = 0;
        }
        ::game::checked::checkIterator(addressOf(object_9) < addressOf(g_F87468.get()));
        object_9 = advance(object_9, 4);
    }
}

// 80D690
EntityPath* EntityPath_Construct(EntityPath* self) {
    exe::SceneNode_Construct(self);
    auto* pathComponent = &self->field_170;
    exe::PathComponent_Construct(pathComponent, self);
    pathComponent->vtable00 = kTable_EntityPath;
    self->field_0 = kTable_EntityPath_;
    self->field_10 = kTable_EntityPath__;
    self->field_24 = kTable_EntityPath___;
    self->field_C4 = 72;
    return self;
}

// 80D700
void EntityPath_Destruct(EntityPath* self) {
    auto* pathComponent = &self->field_170;
    self->field_0 = kTable_EntityPath_;
    self->field_10 = kTable_EntityPath__;
    self->field_24 = kTable_EntityPath___;
    pathComponent->vtable00 = kTable_EntityPath;
    exe::PathComponent_Destruct(pathComponent);
    exe::Entity_DestructBase(self);
}

// 82DF00
TrafficRecord* TrafficRecord_Assign(TrafficRecord* self, Object_16* object) {
    self->unit = object->field_0;
    self->timer108 = object->field_4;
    self->dir10c = object->field_8;
    self->field_C = object->field_C;
    self->field_10 = object->field_10;
    self->heading118 = object->field_14;
    self->distance11c = object->field_18;
    auto* object2 = &object->field_34;
    auto* object3 = &self->field_34;
    self->weight120 = object->field_1C;
    self->field_20 = object->field_20;
    self->field_24 = object->field_24;
    self->field_28 = object->field_28;
    self->field_2C = object->field_2C;
    self->field_30 = object->field_30;
    u32 local[2]{};
    if (object3 != object2) {
        auto* child_4 = object3->field_4.get();
        exe::function_492A00(object3, local, object3, *child_4, object3, child_4);
        exe::function_48D080(object3, object2);
    }
    auto* object4 = &object->field_40;
    auto* object5 = &self->field_40;
    if (object5 != object4) {
        auto* child_42 = object5->field_4.get();
        exe::STL_StringScalarTree_EraseRange_N1C(object5, local, object5, *child_42, object5, child_42);
        exe::function_499680(object5, object4);
    }
    return self;
}

// 835620
s32 director_archive_enter(WeaponDirectorBase* self, Object_18* object) {
    return callVirtual<s32>(object, 1, {self});
}

// 835690
s32 director_archive_leave(WeaponDirector* self, Object_20* object) {
    return callVirtual<s32>(object, 2, {self});
}

// 8438B0
void EntityOrder_ApplyFireTargetOrder(EntityOrder* self, EntityOrderMessage* entityOrderMessage) {
    const s32 targetObject = entityOrderMessage->targetObject;
    const s32 value_26 = entityOrderMessage->field_26;
    CommandTarget commandTarget{};
    commandTarget.place = entityOrderMessage->field_2C;
    commandTarget.field_C = entityOrderMessage->field_30;
    const float trailing = entityOrderMessage->trailing;
    commandTarget.isUnit = u16(targetObject);
    const s32 position = entityOrderMessage->position;
    commandTarget.field_10 = trailing;
    const float x_38 = entityOrderMessage->field_38;
    commandTarget.unitId = u16(value_26);
    commandTarget.unit = position;
    commandTarget.radius = x_38;
    const s32 commandFromOrdinal = exe::EntityOrderMessage_CommandFromOrdinal(entityOrderMessage);
    if (commandFromOrdinal == game::exe::var::orders) {
        const s32 resolveObject = exe::CommandTarget_ResolveObject(&commandTarget);
        exe::WeaponDirector_SetFireTarget(self->weaponDirector_7A0, resolveObject, 1);
        return;
    }
    if (commandFromOrdinal == game::exe::var::ai::stopOrder || commandFromOrdinal == game::exe::var::planes::orderCancel) {
        exe::WeaponDirector_SetFireTarget(self->weaponDirector_7A0, 0, 1);
    }
}

// 852860
bool Entity_IsBelowAltitudeThird(Entity* self, s32 extra) {
    if (self->worldIsFresh == 0) exe::EntityPose_RefreshWorld(self, extra);
    if (!(self->field_100 > (self->field_1204 + self->field_1200) / 3.0f)) return true;
    return false;
}

// 8658E0
void WorldAtmosphere_ReleaseNode(WorldAtmosphere* self) {
    if (self->node_38) {
        auto* node_38 = self->node_38.get();
        if (node_38) {
            exe::Node_UnlinkAndRelease(node_38);
            self->node_38.address = 0;
        }
    }
}

// 865900
void WorldAtmosphere_ApplyPreset(WorldAtmosphere* self, Object_28* object) {
    Color color{};
    color.field_0.address = addressOf(object);
    if (self->node_38) {
        auto* node_38 = self->node_38.get();
        if (node_38) {
            exe::Node_UnlinkAndRelease(node_38);
            self->node_38.address = 0;
        }
    }
    auto* child_0 = color.field_0.get();
    if (child_0->field_60 != 0) {
        self->field_20 = child_0->field_68;
        self->field_24 = child_0->field_6C;
        self->field_28 = child_0->field_70;
        self->field_C = float(child_0->field_64);
        self->field_18 = child_0->field_78;
        self->field_1C = child_0->field_7C - child_0->field_78;
        self->field_34 = child_0->field_74;
        self->node_38.address = addressOf(exe::RainEmitter_Build(&self->field_4));
    }
    auto* object_31 = g_E188A8.get();
    if (!object_31 || !object_31->camera_19FC) return;
    exe::SystemFogOwner_SetScalar68(optics::fogAddress(object_31->camera_19FC.get()), child_0->field_D0);
    exe::SystemFogOwner_SetScalar78(optics::fogAddress(g_E188A8->camera_19FC.get()), child_0->field_DC);
    exe::SystemFogOwner_SetScalar6C(optics::fogAddress(g_E188A8->camera_19FC.get()), child_0->field_D4);
    exe::SystemFogOwner_SetScalar70(optics::fogAddress(g_E188A8->camera_19FC.get()), child_0->field_D8);
    exe::SystemFogOwner_SetScalar74(optics::fogAddress(g_E188A8->camera_19FC.get()), child_0->field_E0);
    void* p = &child_0->field_80;
    exe::SystemFogOwner_SetColor08(optics::fogAddress(g_E188A8->camera_19FC.get()), p);
    auto* object2 = &child_0->field_90;
    s32 value = 0;
    do {
        exe::SystemFogOwner_SetDirectionalColor28(optics::fogAddress(g_E188A8->camera_19FC.get()), object2, value);
        ++value;
        object2 = advance(object2, 16);
    } while (value < 4);
    auto* convertFloatRgbaToArgb = exe::Color_ConvertFloatRgbaToArgb(&color, p);
    exe::Camera_SetClearColorWord(g_E188A8->camera_19FC, *convertFloatRgbaToArgb);
    const s32 value_25C = child_0->field_25C;
    exe::CloudManager_SetWindEnabled(exe::Atmosphere_GetCloudManager(g_E188A8->atmosphere_19E8), value_25C);
}

// 8713E0
BSP* construct_native_particle_resource_cache(BSP* self) {
    self->model = kTable_ParticleResourceCache;
    self->order = 0;
    self->field_8 = 0;
    self->particles = 0;
    self->capacity = 0;
    return self;
}

// ---- functions whose arguments come in registers
void enter_852860(Cpu& c) { enterPrivate(c, 0, [&] { return Entity_IsBelowAltitudeThird(incoming<Entity*>(c.ecx), incoming<s32>(c.eax)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::function_7FD1C0), "auto_scene", "function_7FD1C0", GAME_MEMBER(function_7FD1C0)},
    {EXE_ROW(fn::other::BSP_RaceRecords_DeleteAll), "auto_scene", "RaceRecords_DeleteAll", GAME_STDCALL(RaceRecords_DeleteAll)},
    {EXE_ROW(fn::other::BSP_EntityPath_Construct), "auto_scene", "EntityPath_Construct", GAME_MEMBER(EntityPath_Construct)},
    {EXE_ROW(fn::other::BSP_EntityPath_Destruct), "auto_scene", "EntityPath_Destruct", GAME_MEMBER(EntityPath_Destruct)},
    {EXE_ROW(fn::other::BSP_TrafficRecord_Assign), "auto_scene", "TrafficRecord_Assign", GAME_MEMBER(TrafficRecord_Assign)},
    {EXE_ROW(fn::scene::director_archive_enter), "auto_scene", "director_archive_enter", GAME_MEMBER(director_archive_enter)},
    {EXE_ROW(fn::scene::director_archive_leave), "auto_scene", "director_archive_leave", GAME_MEMBER(director_archive_leave)},
    {EXE_ROW(fn::scene::EntityOrder_ApplyFireTargetOrder), "auto_scene", "EntityOrder_ApplyFireTargetOrder", GAME_MEMBER(EntityOrder_ApplyFireTargetOrder)},
    {s32(game::exe::fn::entity::isBelowAltitudeThird), "auto_scene", "Entity_IsBelowAltitudeThird", enter_852860},
    {EXE_ROW(fn::scene::WorldAtmosphere_ReleaseNode), "auto_scene", "WorldAtmosphere_ReleaseNode", GAME_MEMBER(WorldAtmosphere_ReleaseNode)},
    {EXE_ROW(fn::scene::WorldAtmosphere_ApplyPreset), "auto_scene", "WorldAtmosphere_ApplyPreset", GAME_MEMBER(WorldAtmosphere_ApplyPreset)},
    {EXE_ROW(fn::scene::construct_native_particle_resource_cache), "auto_scene", "construct_native_particle_resource_cache", GAME_MEMBER(construct_native_particle_resource_cache)},
};
extern "C" const x32::Fn k3a_007FFD60 = GAME_STDCALL(RaceRecords_DeleteAll); extern "C" void k3_007FFD60(x32::Cpu& c) { k3a_007FFD60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0080D690 = GAME_MEMBER(EntityPath_Construct); extern "C" void k3_0080D690(x32::Cpu& c) { k3a_0080D690(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0082DF00 = GAME_MEMBER(TrafficRecord_Assign); extern "C" void k3_0082DF00(x32::Cpu& c) { k3a_0082DF00(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00852860 = &::game::xscene7fd1c0e::enter_852860; extern "C" void k3_00852860(x32::Cpu& c) { k3a_00852860(c); }   // K3 direct target (batch 6: adapter of this module)
