// xplanes6ceb70e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xplanes6ceb70e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"
#include "own/scene/property_or_zero.h"

namespace game::xplanes6ceb70e {
namespace {
// 6CEB70
void AirOpsSite_Destruct(AirOpsSite* self) {
    self->field_0 = kTable_AirOpsSite;
    const s32 value_34 = self->field_34;
    auto* callbackOwner = &self->field_20;
    if (value_34 != 0) exe::free(value_34);
    exe::CallbackOwner_Destroy(callbackOwner);
    exe::FollowObserverMember_Destroy(&self->field_4);
}

// 6CED40
Object_4* function_6CED40(Object_4* self, Object_4* last, s32* value) {
    if (self == last) return self;
    const s32 value2 = *value;
    while (self->field_0 != value2) {
        ++self;
        if (self == last) return self;
    }
    if (self == last) return self;
    auto* object = advance(self, 4);
    if (object == last) return self;
    for (;;) {
        const s32 value_0 = object->field_0;
        if (value_0 != *value) {
            self->field_0 = value_0;
            ++self;
        }
        ++object;
        if (object == last) return self;
    }
}

// 6CF100
AirOpsSite* AirOpsSite_Construct(AirOpsSite* self) {
    self->field_0 = kTable_AirOpsSite;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_10 = 0;
    self->field_18 = 0;
    self->field_14 = 1;
    self->field_4.field_0 = kTable_MotherShipSite;
    self->field_24 = 0;
    self->field_28 = 0;
    self->field_2C = 0;
    self->field_30 = 0;
    self->field_34 = 0;
    self->field_38 = 0;
    self->field_3C = 0;
    self->field_20.field_0 = kTable_AirOpsSite_;
    const float x = g_F876A4 - 99999.0f;
    self->field_1C = 0;
    self->field_40 = x;
    return self;
}

// 6CF1C0
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list); moved to tools/_retired/laneF_gen
void enter_6CF1C0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    push(c, ecx);
    push(c, ebx);
    push(c, esi);
    esi = memory<u32>(esp + 0x10);
    push(c, edi);
    ebx = ecx;
    esp -= 8;
    eax = esp;
    edx = ebx + 4;
    ecx = esi;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::readyPlane;  // "readyPlane"
    enter(c, esp, game::exe::fn::other::BSP_SaveReader_ReadObserverRef, game::exe::fn::other::BSP_AirOpsSite_ReadState + 0x26);  // SaveReader_ReadObserverRef
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 2;
    ecx = ebx + 0x40;
    memory<u32>(eax + 4) = ecx;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::lastLandingTime;  // "lastLandingTime"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x10);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::other::BSP_AirOpsSite_ReadState + 0x52);
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::planes;  // "planes"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 4);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::other::BSP_AirOpsSite_ReadState + 0x6D);
    edi = 0;
at6CF230:
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 1;
    memory<u32>(eax + 4) = edi;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x14);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::other::BSP_AirOpsSite_ReadState + 0x87);
    if (u8(eax) == 0) goto at6CF283;
    esp -= 8;
    eax = esp;
    memory<u32>(esp + 0x14) = esp;
    edx = esp + 0x1C;
    memory<u32>(eax + 4) = edx;
    ecx = 1;
    memory<u32>(eax) = 4;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x10);
    push(c, edi);
    push(c, ecx);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::other::BSP_AirOpsSite_ReadState + 0xB1);
    eax = memory<u32>(esp + 0x14);
    push(c, eax);
    ecx = ebx + 0x20;
    enter(c, esp, game::exe::fn::other::BSP_AirOpsSite_PushOccupant, game::exe::fn::other::BSP_AirOpsSite_ReadState + 0xBE);  // AirOpsSite_PushOccupant
    edi += 1;
    goto at6CF230;
at6CF283:
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 8);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::other::BSP_AirOpsSite_ReadState + 0xCC);
    edi = pop(c);
    esi = pop(c);
    ebx = pop(c);
    ecx = pop(c);
    c.esp = esp + 8; return;
}

// 6CFA80
AirOpsSite* AirFieldSite_Create(AirFieldSite* self) {
    auto* allocate2 = as<AirOpsSite>(allocate(72u));
    if (!allocate2) return nullptr;
    exe::AirOpsSite_Construct(allocate2);
    allocate2->field_0 = kTable_AirFieldSite;
    allocate2->airFieldSite_44.address = addressOf(self);
    return allocate2;
}

// 6CFAE0
s32 thunk_BSP_AirOpsSiteOccupants_OnNotify(AirOpsSite* self, s32 arg1) {
    return exe::AirOpsSiteOccupants_OnNotify(self, arg1);
}

// 6D1C20
AirField* AirField_Construct(AirField* self, s32 arg1) {
    exe::UnitGameObject_Construct(self, arg1, 0);
    auto* airOpsBlock = &self->hangar;
    exe::AirOpsBlock_ConstructBase(airOpsBlock, self);
    self->table = kTable_AirField;
    self->field_10 = kTable_AirField_;
    self->field_24 = kTable_AirField__;
    self->field_170 = kTable_AirField___;
    self->field_1E4 = kTable_AirField____;
    self->field_310 = kTable_AirField_____;
    self->field_38C = kTable_AirField______;
    airOpsBlock->field_0 = kTable_AirField_______;
    auto* allocate2 = as<CollisionNode>(allocate(352u));
    if (!allocate2) {
        allocate2 = nullptr;
    }
    else {
        allocate2->table = kText_eN;
        exe::CollisionNode_InitFields(allocate2);
        allocate2->airField_4C.address = addressOf(self);
        allocate2->table = kText_eN_;
    }
    self->collisionNode_828.address = addressOf(allocate2);
    self->field_82C = 0;
    self->field_830 = 0;
    self->field_834 = 0;
    self->field_838 = 0;
    self->field_884 = 0;
    self->field_C4 = 69;
    return self;
}

// 6D2E30
void HitRecord_AppendPartHit(HitRecord* self, Object_11* hit) {
    const u32 value_44 = self->field_44;
    if (self->field_40 == value_44) {
        const u32 value = value_44 * 2 + 2;
        self->field_44 = value;
        auto* new_ = exe::operator_new(value * 16);
        auto* object = new_;
        const s32 value2 = 0;
        for (u32 i = 0u; i < self->field_40; ++i) {
            if (object) {
                auto* child_3C = self->field_3C.get();
                auto* object2 = as<Object_14>(&child_3C->items_0[i]);
                object->items_0[i].field_0 = child_3C->items_0[i].field_0;
                object->items_0[i].field_4 = object2->field_4;
                object->items_0[i].field_8 = object2->field_8;
                object->items_0[i].field_C = object2->field_C;
            }
        }
        auto* child_3C2 = self->field_3C.get();
        if (child_3C2) exe::free(child_3C2);
        self->field_3C.address = addressOf(new_);
    }
    auto* object3 = &self->field_3C->items_0[s32(self->field_40)];
    if (object3) {
        object3->field_0 = hit->field_0;
        object3->field_4 = hit->field_4;
        object3->field_8 = hit->field_8;
        object3->field_C = hit->field_C;
    }
    ++self->field_40;
}

// 6D3110
AirField* AirField_Allocate(VehicleClass* self, s32 arg1) {
    auto* new_ = as<AirField>(exe::operator_new(2276));
    std::memset(new_, 0, 2276u);
    AirField* construct{};
    if (!new_) {
        construct = nullptr;
    }
    else {
        construct = exe::AirField_Construct(new_, arg1);
    }
    exe::Unit_SetVehicleClass(construct, self);
    construct->vehicleClass_354.address = addressOf(self);
    return construct;
}

// 6D3B10
void AirField_Destruct(AirField* self) {
    auto* airOpsBlock = &self->hangar;
    self->table = kTable_AirField;
    self->field_10 = kTable_AirField_;
    self->field_24 = kTable_AirField__;
    self->field_170 = kTable_AirField___;
    self->field_1E4 = kTable_AirField____;
    self->field_310 = kTable_AirField_____;
    self->field_38C = kTable_AirField______;
    airOpsBlock->field_0 = kTable_AirField_______;
    if (self->field_82C != 0) {
        self->collisionNode_828->field_F8 = 0;
        exe::free_BF65AC(self->field_82C);
    }
    auto* singleton = exe::SpatialIndex_GetSingleton(0);
    exe::SpatialIndex_DetachNode(singleton, self->collisionNode_828);
    auto* collisionNode_828 = self->collisionNode_828.get();
    if (collisionNode_828) callVirtual(collisionNode_828, 1, {1});
    const s32 value_830 = self->field_830;
    if (value_830 != 0) exe::free(value_830);
    exe::AirOpsBlock_Destruct(airOpsBlock);
    exe::UnitGameObject_Destruct(self);
}

// 6D3C10
Object_18* AirField_ReadRunwayProperties(AirField* self) {
    exe::UnitInstance_InitializeSceneBindings(self);
    auto* child_538 = self->field_538.get();
    Vec3 place{};
    place.x = 0.0f;
    place.y = 0.0f;
    place.z = 0.0f;
    auto* airOpsBlock = &self->hangar;
    exe::AirOpsBlock_CreateHolder(airOpsBlock, &place, child_538->field_138, child_538->field_13C);
    exe::AirOps_LoadFromScene(airOpsBlock, self->field_C0);
    auto* child_C0 = self->field_C0.get();
    const s32 value_4 = child_C0->field_4;
    const s32 value = value_4 - 1;
    if (value_4 == 1) {
        callVirtual(self, 74 /* Forward */, {exe::PropertyBag_GetSkill(self)});
        auto* find = ::scene::orZero(exe::ScenePropertyBag_Find(self->field_C0->scenePropertyBag_8, kText_RunwayWidth), "RunwayWidth");   // memreview
        const float x = find->field_4 != 0 ? find->field_C : float(s32(bitsOf(find->field_C)));
        auto* find2 = ::scene::orZero(exe::ScenePropertyBag_Find(self->field_C0->scenePropertyBag_8, kText_RunwayLength), "RunwayLength");
        const float x2 = find2->field_4 != 0 ? find2->field_C : float(s32(bitsOf(find2->field_C)));
        exe::AirOpsBlock_SetRunwayDimensions(airOpsBlock, x, x2);
    }
    else if (value == 1) {
        auto* scenePropertyBag_8 = child_C0->scenePropertyBag_8.get();
        self->field_58 = scenePropertyBag_8->field_C4;
        exe::AirOpsBlock_SetRunwayDimensions(airOpsBlock, scenePropertyBag_8->field_140, scenePropertyBag_8->field_144);
        callVirtual(self, 74 /* Forward */, {scenePropertyBag_8->field_B8});
    }
    auto* allocate2 = as<AirFieldRunwayShape>(allocate(44u));
    s32 construct{};
    if (!allocate2) {
        construct = 0;
    }
    else {
        auto* child_7AC = self->field_7AC.get();
        const float x3 = !child_7AC ? 0.0f : child_7AC->field_B4;
        const float x4 = !child_7AC ? 0.0f : child_7AC->field_B0;
        construct = exe::AirFieldRunwayShape_Construct(allocate2, self, x4, x3, self->collisionNode_828);
    }
    auto* collisionNode_828 = self->collisionNode_828.get();
    self->field_82C = construct;
    at<s32>(collisionNode_828, collisionNode_828->field_F8 * 4 + 208) = construct;
    ++collisionNode_828->field_F8;
    auto* collisionNode_8282 = self->collisionNode_828.get();
    exe::SpatialNode_UnionShapeBounds(collisionNode_8282);
    auto* singleton = exe::SpatialIndex_GetSingleton(collisionNode_8282);
    exe::SpatialIndex_AttachNode(singleton, self->collisionNode_828, 0, 0, 1);
    auto* child_C02 = self->field_C0.get();
    if (!child_C02) return child_C02;
    const s32 value_42 = child_C02->field_4;
    Object_18* object = pointer<Object_18>(value_42 - 1);
    if (value_42 != 1 || g_E188A8->field_1FE4 == 2) return object;
    auto* allocate3 = as<UnitGunneryAi>(allocate(1368u));
    Object_25* construct2{};
    if (!allocate3) {
        construct2 = nullptr;
    }
    else {
        construct2 = exe::UnitGunneryAi_Construct(allocate3);
    }
    self->field_6DC.address = addressOf(construct2);
    auto* result = callVirtual<Object_18*>(construct2, 1, {&self->field_310});
    return result;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::deck::destructBase), "auto_planes", "AirOpsSite_Destruct", GAME_MEMBER(AirOpsSite_Destruct)},
    {EXE_ROW(fn::planes::function_6CED40), "auto_planes", "function_6CED40", GAME_REGISTERS(function_6CED40)},
    {EXE_ROW(fn::other::BSP_AirOpsSite_Construct), "auto_planes", "AirOpsSite_Construct", GAME_MEMBER(AirOpsSite_Construct)},
    {EXE_ROW(fn::other::BSP_AirOpsSite_ReadState), "auto_planes", "AirOpsSite_ReadState", enter_6CF1C0},
    {EXE_ROW(fn::planes::BSP_AirFieldSite_Create), "auto_planes", "AirFieldSite_Create", GAME_MEMBER(AirFieldSite_Create)},
    {EXE_ROW(fn::planes::thunk_BSP_AirOpsSiteOccupants_OnNotify), "auto_planes", "thunk_BSP_AirOpsSiteOccupants_OnNotify", GAME_MEMBER(thunk_BSP_AirOpsSiteOccupants_OnNotify)},
    {EXE_ROW(fn::planes::BSP_AirField_Construct), "auto_planes", "AirField_Construct", GAME_MEMBER(AirField_Construct)},
    {EXE_ROW(fn::planes::HitRecord_AppendPartHit), "auto_planes", "HitRecord_AppendPartHit", GAME_MEMBER(HitRecord_AppendPartHit)},
    {EXE_ROW(fn::planes::AirField_Allocate), "auto_planes", "AirField_Allocate", GAME_MEMBER(AirField_Allocate)},
    {EXE_ROW(fn::planes::BSP_AirField_Destruct), "auto_planes", "AirField_Destruct", GAME_MEMBER(AirField_Destruct)},
    {EXE_ROW(fn::planes::AirField_ReadRunwayProperties), "auto_planes", "AirField_ReadRunwayProperties", GAME_MEMBER(AirField_ReadRunwayProperties)},
};
extern "C" const x32::Fn k3a_006CF1C0 = enter_6CF1C0; extern "C" void k3_006CF1C0(x32::Cpu& c) { k3a_006CF1C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006D1C20 = GAME_MEMBER(AirField_Construct); extern "C" void k3_006D1C20(x32::Cpu& c) { k3a_006D1C20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006D3B10 = GAME_MEMBER(AirField_Destruct); extern "C" void k3_006D3B10(x32::Cpu& c) { k3a_006D3B10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006CF100 = GAME_MEMBER(AirOpsSite_Construct); extern "C" void k3_006CF100(x32::Cpu& c) { k3a_006CF100(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
