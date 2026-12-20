// xplanes953740e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xplanes953740e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xplanes953740e {
namespace {
// 953740
s32 SmallReconPlaneClass_IsKindOf(s32 arg1) {
    if (arg1 != 21 && arg1 != 20 && arg1 != 15 && arg1 != 5 && arg1 != 4) return 0;
    return 1;
}

// 953770
VehicleClass* VehicleClass_ConstructLargeReconPlane(VehicleClass* self) {
    exe::plane_class_construct_base(self);
    self->vtable = kTable_VehicleClass;
    self->field_6C = kTable_VehicleClass_;
    return self;
}

// 9537D0
s32 LargeReconPlaneClass_IsKindOf(s32 arg1) {
    if (arg1 != 22 && arg1 != 20 && arg1 != 15 && arg1 != 5 && arg1 != 4) return 0;
    return 1;
}

// 954650
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list), kept below: still called in this file
void enter_954650(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    esp -= 0x50u;
    push(c, esi);
    esi = ecx;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x34);
    ecx = esp + 0xC;
    push(c, ecx);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::planes::Plane_PredictPositionAfter + 0x14);
    if (memory<u8>(esi + 0xC8) != 0) goto at954674;
    ecx = esi;
    enter(c, esp, game::exe::fn::entity::refreshWorld, game::exe::fn::planes::Plane_PredictPositionAfter + 0x24);  // EntityPose_RefreshWorld
at954674:
    fpu.push(memory<float>(esp + 0x10));
    { const u32 bits = memory<u32>(esi + 0xFC); x0 = {}; x0.u[0] = bits; }
    fpu.push(memory<float>(esp + 0xC));
    memory<u32>(esp + 0x3C) = x0.u[0];
    fpu.push(memory<float>(esp + 0x14));
    { const u32 bits = memory<u32>(esi + 0x100); x0 = {}; x0.u[0] = bits; }
    { const double copy = fpu[1]; fpu.push(copy); }
    memory<u32>(esp + 0x40) = x0.u[0];
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    { const u32 bits = memory<u32>(esi + 0x104); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x44) = x0.u[0];
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3820));
    fpu.push(memory<float>(esp + 8));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at9548C3;
    fpu[0] = fpu.root(fpu[0]);  // sqrt
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(memory<float>(esp + 8));
    memory<float>(esp + 4) = float(fpu.pop());
    { const u32 bits = memory<u32>(esp + 4); x0 = {}; x0.u[0] = bits; }
    if (!(x0.f[0] > memory<float>(game::exe::var::rdata::rdata_D7A24C))) goto at9548C5;
    fpu.push(memory<float>(esp + 0xC));
    { const u32 bits = memory<u32>(esi + 0x654); x0 = {}; x0.u[0] = bits; }
    fpu.push(memory<float>(esp + 4));
    memory<u32>(esp + 0x18) = x0.u[0];
    { const double copy = fpu[0]; fpu.push(copy); }
    { const u32 bits = memory<u32>(esi + 0x658); x0 = {}; x0.u[0] = bits; }
    fpu[2] = fpu.div(fpu[2], fpu[0]); fpu.drop();
    memory<u32>(esp + 0x1C) = x0.u[0];
    { const u32 bits = memory<u32>(esi + 0x65C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x20) = x0.u[0];
    ecx = esp + 0x24;
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x30) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    fpu[0] = fpu.div(fpu[0], fpu[1]);
    memory<float>(esp + 0x34) = float(fpu.pop());
    fpu[0] = fpu.div(memory<float>(esp + 0x14), fpu[0]);
    memory<float>(esp + 0x38) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x34));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu.push(memory<float>(esp + 0x1C));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu.push(memory<float>(esp + 0x30));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu.push(memory<float>(esp + 0x18));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[4]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    fpu.push(memory<float>(esp + 0x38));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x20));
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(memory<float>(esp + 8));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    memory<float>(esp + 0x48) = float(fpu.pop());
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[5] = fpu.mul(fpu[5], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[4]);
    memory<float>(esp + 0x4C) = float(fpu.pop());
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    memory<float>(esp + 0x50) = float(fpu.pop());
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x48));
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x4C));
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x20));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x50));
    memory<float>(esp + 0x2C) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::length, game::exe::fn::planes::Plane_PredictPositionAfter + 0x16B);  // Vector3_LengthFloatThreshold
    memory<float>(esp + 8) = float(fpu.pop());
    eax = esp + 0x30;
    fpu.push(memory<float>(esp + 0x24));
    push(c, eax);
    fpu.push(memory<float>(esp + 0xC));
    edx = esp + 0x1C;
    { const double copy = fpu[0]; fpu.push(copy); }
    ecx = esp + 0x4C;
    fpu[2] = fpu.div(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x1C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x2C));
    fpu[0] = fpu.div(fpu[0], fpu[1]);
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu[0] = fpu.div(memory<float>(esp + 0x30), fpu[0]);
    memory<float>(esp + 0x24) = float(fpu.pop());
    enter(c, esp, game::exe::fn::other::BSP_Vector3f_Cross, game::exe::fn::planes::Plane_PredictPositionAfter + 0x1A5);  // Vector3f_Cross
    fpu.push(memory<float>(esp + 8));
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    fpu.push(memory<float>(esp + 4));
    memory<u32>(esp + 0x30) = x0.u[0];
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x34) = x0.u[0];
    { const u32 bits = memory<u32>(eax + 8); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x38) = x0.u[0];
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.div(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D1A630));
    fpu.push(memory<float>(esp + 8));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at9548C1;
    { const double copy = fpu[0]; fpu.push(copy); }
    esi = memory<u32>(esp + 0x58);
    fpu[2] = fpu.div(fpu[2], fpu[0]); fpu.drop();
    push(c, ecx);
    ecx = esp + 0x40;
    edx = esp + 0x34;
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1C));
    fpu.push(memory<float>(esp + 0xC));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x4C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x20));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    memory<float>(esp + 0x50) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x24));
    memory<float>(esp + 0x54) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x4C));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x40));
    memory<float>(esp + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x50));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x44));
    memory<float>(esp + 0x2C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x54));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x48));
    memory<float>(esp + 0x30) = float(fpu.pop());
    fpu[0] = -fpu[0];
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x60));
    memory<float>(esp + 0x60) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x60));
    memory<float>(esp) = float(fpu.pop());
    push(c, ecx);
    push(c, edx);
    edx = esp + 0x30;
    ecx = esi;
    enter(c, esp, game::exe::fn::other::BSP_Vector3f_RotateAboutPoint, game::exe::fn::planes::Plane_PredictPositionAfter + 0x268);  // Vector3f_RotateAboutPoint
    eax = esi;
    esi = pop(c);
    esp += 0x50u;
    c.esp = esp + 0xC; return;
at9548C1:
     fpu.drop();
at9548C3:
     fpu.drop();
at9548C5:
    { const u8 left = memory<u8>(esi + 0xC8), right = 0, result = u8(left - right); zero = result == 0; }
    fpu.push(memory<float>(esp + 0xC));
    fpu.push(memory<float>(esp + 0x5C));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x48) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    memory<float>(esp + 0x4C) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x14));
    memory<float>(esp + 0x50) = float(fpu.pop());
    if (!zero) goto at9548F9;
    ecx = esi;
    enter(c, esp, game::exe::fn::entity::refreshWorld, game::exe::fn::planes::Plane_PredictPositionAfter + 0x2A9);  // EntityPose_RefreshWorld
at9548F9:
    fpu.push(memory<float>(esi + 0x100));
    eax = memory<u32>(esp + 0x58);
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x4C));
    memory<float>(esp + 0x5C) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x104));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x50));
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0xFC));
    esi = pop(c);
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x44));
    memory<float>(eax) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x58));
    memory<float>(eax + 4) = float(fpu.pop());
    fpu.push(memory<float>(esp + 4));
    memory<float>(eax + 8) = float(fpu.pop());
    esp += 0x50u;
    c.esp = esp + 0xC; return;
}


// 955D60
void list_clear_free_values(Object_11* self) {
    while (self->field_0 != 0) {
        auto* child_4 = self->field_4.get();
        const s32 value_8 = child_4->field_8;
        if (value_8 != 0) {
            exe::free(value_8);
            child_4->field_8 = 0;
        }
        auto* child_0 = child_4->field_0.get();
        if (!child_0) {
            self->field_4.address = child_4->field_4.address;
        }
        else {
            child_0->field_4.address = child_4->field_4.address;
        }
        if (!child_4->field_4) {
            self->field_8.address = child_4->field_0.address;
        }
        else {
            child_4->field_4->field_0.address = child_4->field_0.address;
        }
        --self->field_0;
        exe::free(child_4);
    }
}

// 95F1C0
void VehicleClass_DestructBase(VehicleClass* self) {
    self->vtable = kTable_VehicleClass__;
    self->field_6C = kTable_VehicleClass___;
    auto* object = &self->field_110;
    s32 value = 0;
    u32 value2 = 0u;
    for (;;) {
        auto* child_4 = object->field_4.get();
        if (!child_4) break;
        const u32 value3 = (object->field_8 - s32(addressOf(child_4))) / 20;
        if (value2 >= value3) break;
        checked::checkIndex<20>(object, value2);
        auto* child_43 = object->field_4.get();
        if (at<s32>(child_43, value + 16) != 0) {
            checked::checkIndex<20>(object, value2);
            Object_15* object2 = pointer<Object_15>(at<s32>(object->field_4, value + 16));
            letGo(object2);
        }
        ++value2;
        value += 20;
    }
    exe::RefCountedPointerArray_Resize(&self->field_94, 0);
    auto* intrusiveList = &self->field_128;
    if (self->field_128.field_0 != 0) {
        do {
            auto* child_44 = intrusiveList->field_4.get();
            auto* object3 = !child_44 ? nullptr : child_44->field_8.get();
            exe::list_clear_free_values(object3);
            auto* child_45 = intrusiveList->field_4.get();
            auto* child_8 = child_45->field_8.get();
            if (child_8) {
                exe::function_955180(child_8);
                exe::free(child_8);
                child_45->field_8.address = 0;
            }
            auto* child_0 = child_45->field_0.get();
            if (!child_0) {
                intrusiveList->field_4.address = child_45->field_4.address;
            }
            else {
                child_0->field_4.address = child_45->field_4.address;
            }
            if (!child_45->field_4) {
                intrusiveList->field_8.address = child_45->field_0.address;
            }
            else {
                child_45->field_4->field_0.address = child_45->field_0.address;
            }
            --intrusiveList->field_0;
            exe::free(child_45);
        } while (intrusiveList->field_0 != 0);
    }
    auto* vehicleClassModelData_BC = self->vehicleClassModelData_BC.get();
    if (vehicleClassModelData_BC) {
        exe::VehicleClassModelData_Destruct(vehicleClassModelData_BC, self);
        exe::free(vehicleClassModelData_BC);
        self->vehicleClassModelData_BC.address = 0;
    }
    auto* child_80 = self->field_80.get();
    if (child_80) {
        letGo(child_80);
        self->field_80.address = 0;
    }
    auto* picture = self->picture.get();
    if (picture) {
        letGo(picture);
        self->picture.address = 0;
    }
    exe::IntrusiveList_ClearNodes(intrusiveList);
    auto* child_46 = object->field_4.get();
    if (child_46) {
        exe::function_7480A0(child_46, object->field_8, object, self);
        exe::free(object->field_4);
    }
    object->field_4.address = 0;
    object->field_8 = 0;
    object->field_C = 0;
    exe::RefMemberSet_Release(&self->field_E8);
    const s32 value_DC = self->field_DC;
    if (value_DC != 0) {
        const s32 value_E0 = self->field_E0;
        for (Object_21* object4 = pointer<Object_21>(value_DC + 4); addressOf(advance(object4, -4)) != u32(value_E0); object4 = advance(object4, 16)) {
            const s32 value_0 = object4->field_0;
            if (value_0 != 0) exe::free(value_0);
            object4->field_0 = 0;
            object4->field_4 = 0;
            object4->field_8 = 0;
        }
        exe::free(self->field_DC);
    }
    self->field_DC = 0;
    self->field_E0 = 0;
    self->field_E4 = 0;
    auto* child_B4 = self->field_B4.get();
    if (child_B4) {
        letGo(child_B4);
        self->field_B4.address = 0;
    }
    auto* refCountedPointerArray = &self->field_94;
    exe::RefCountedPointerArray_Resize(refCountedPointerArray, 0);
    exe::free_BF6989(refCountedPointerArray->field_0);
    self->field_74.destroy();
    exe::DamageableClass_Destruct(self);
}

// 95FEE0
VehicleClass* VehicleClass_ConstructAirField(VehicleClass* self) {
    exe::VehicleClass_ConstructBase(self);
    self->vtable = kTable_VehicleClass____;
    self->field_6C = kTable_VehicleClass_____;
    return self;
}

// 95FF20
s32 function_95FF20() {
    return kText_MAirfield;
}

// 95FF30
s32 AirfieldClass_IsKindOf(s32 arg1) {
    if (arg1 != 69 && arg1 != 5 && arg1 != 4) return 0;
    return 1;
}

// 999A60
bool PilotParkPredicate_PlaneByte184IsZero(PilotBot* self) {
    return self->field_4->field_184 == 0;
}

// 99A940
Object_24* PilotParkPredicate_ReadPlaneID(PilotBot* self, Object_25* object) {
    Object_24 local{};
    Ref<Object_24> local2{};
    local2.address = addressOf(&local);
    callVirtual(object, 4, {0, kText_planeID, 4, &local2});
    auto* local22 = local2.get();
    self->field_4.address = addressOf(local22);
    return local22;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::planes::SmallReconPlaneClass_IsKindOf), "auto_planes", "SmallReconPlaneClass_IsKindOf", GAME_STDCALL(SmallReconPlaneClass_IsKindOf)},
    {EXE_ROW(fn::planes::VehicleClass_ConstructLargeReconPlane), "auto_planes", "VehicleClass_ConstructLargeReconPlane", GAME_MEMBER(VehicleClass_ConstructLargeReconPlane)},
    {EXE_ROW(fn::planes::LargeReconPlaneClass_IsKindOf), "auto_planes", "LargeReconPlaneClass_IsKindOf", GAME_STDCALL(LargeReconPlaneClass_IsKindOf)},
    {EXE_ROW(fn::planes::Plane_PredictPositionAfter), "auto_planes", "Plane_PredictPositionAfter", enter_954650},
    {EXE_ROW(fn::other::list_clear_free_values_00955d60), "auto_planes", "list_clear_free_values", GAME_MEMBER(list_clear_free_values)},
    {EXE_ROW(fn::other::BSP_VehicleClass_DestructBase), "auto_planes", "VehicleClass_DestructBase", GAME_MEMBER(VehicleClass_DestructBase)},
    {EXE_ROW(fn::planes::BSP_VehicleClass_ConstructAirField), "auto_planes", "VehicleClass_ConstructAirField", GAME_MEMBER(VehicleClass_ConstructAirField)},
    {EXE_ROW(fn::planes::function_95FF20), "auto_planes", "function_95FF20", GAME_STDCALL(function_95FF20)},
    {EXE_ROW(fn::planes::AirfieldClass_IsKindOf), "auto_planes", "AirfieldClass_IsKindOf", GAME_STDCALL(AirfieldClass_IsKindOf)},
    {EXE_ROW(fn::planes::PilotParkPredicate_PlaneByte184IsZero), "auto_planes", "PilotParkPredicate_PlaneByte184IsZero", GAME_MEMBER(PilotParkPredicate_PlaneByte184IsZero)},
    {EXE_ROW(fn::planes::PilotParkPredicate_ReadPlaneID), "auto_planes", "PilotParkPredicate_ReadPlaneID", GAME_MEMBER(PilotParkPredicate_ReadPlaneID)},
};
extern "C" const x32::Fn k3a_00955D60 = GAME_MEMBER(list_clear_free_values); extern "C" void k3_00955D60(x32::Cpu& c) { k3a_00955D60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0095F1C0 = GAME_MEMBER(VehicleClass_DestructBase); extern "C" void k3_0095F1C0(x32::Cpu& c) { k3a_0095F1C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0095FEE0 = GAME_MEMBER(VehicleClass_ConstructAirField); extern "C" void k3_0095FEE0(x32::Cpu& c) { k3a_0095FEE0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
