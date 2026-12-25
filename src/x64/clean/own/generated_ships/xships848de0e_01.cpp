// xships848de0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xships848de0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "own/scene/property_or_zero.h"
#include "../auto/plain_support.h"

namespace game::xships848de0e {
namespace {
struct Key { u32 word[4]; };                                               // a key of a scene file: its value is word 3

// 848DE0
Object_2* function_848DE0(Object_1* self, Object_2* object, s32 arg2, s32 arg3, s32 arg4) {
    const s32 value_4 = self->field_4;
    s32 value{};
    s32 value_42{};
    s32 value2{};
    if (value_4 != 0) {
        const s32 value_8 = self->field_8;
        const s32 value3 = value_8 - value_4;
        const s32 value4 = value3 / 28;
        if (value4 != 0) {
            checked::checkIteratorRange(value_4, value_8);
            checked::checkIteratorOwner(arg2, addressOf(self));
            const s32 value5 = arg3 - value_4;
            const s32 value6 = value5 / 28;
            value = value6;
        }
    }
    exe::STL_Vector_InsertN(self, arg2, arg3, 1, arg4);
    value_42 = self->field_4;
    checked::checkIteratorRange(value_42, self->field_8);
    value2 = s32(u32(value_42) + u32(value) * 28);
    checked::checkIteratorPoint(self, value2);
    object->field_4 = value2;
    object->field_0.address = addressOf(self);
    return object;
}

// 848EA0
void function_848EA0(Object_3* self, ScenePropertyBag* scenePropertyBag, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11, s32 arg12, s32 arg13, s32 arg14, s32 arg15, s32 arg16, s32 arg17, s32 arg18, s32 arg19, s32 arg20) {
    UnitSlotEntry& unitSlotEntry = argumentObject<UnitSlotEntry>(2);
    const s32 value_4 = self->field_4;
    u32 value{};
    if (value_4 == 0) {
        value = 0u;
    }
    else {
        const u32 value2 = (self->field_8 - value_4) / 76;
        value = value2;
    }
    if (value >= addressOf(scenePropertyBag)) {
        if (value_4 != 0) {
            const s32 value_8 = self->field_8;
            const u32 value3 = (value_8 - value_4) / 76;
            if (addressOf(scenePropertyBag) < value3) {
                checked::checkIteratorRange(value_4, value_8);
                const s32 value_42 = self->field_4;
                checked::checkIteratorRange(value_42, at<u32>(self, 8));
                const s32 value4 = s32(u32(value_42) + addressOf(scenePropertyBag) * 76);
                Object_5 local{};
                local.field_4 = value_42;
                checked::checkIteratorPoint(self, value4);
                exe::function_848220(self, &local, self, value4, self, value_8);
            }
        }
    }
    else {
        s32 value5{};
        if (value_4 == 0) {
            value5 = 0;
        }
        else {
            const s32 value6 = (self->field_8 - value_4) / 76;
            value5 = value6;
        }
        const s32 value_82 = self->field_8;
        checked::checkIteratorRange(value_4, value_82);
        exe::STL_Vector_InsertN_848A10(self, self, value_82, s32(addressOf(scenePropertyBag)) - value5, &unitSlotEntry);
    }
    exe::UnitSlotEntry_Destroy(&unitSlotEntry);
}

// 849570
s32 function_849570(u32 value, s32 arg1, s32 arg2, s32 arg3) {
    exe::STL_UninitializedFillNShipyardStock(arg1, arg2, arg3, value, arg3, value & 0xFFFFFF00u);
    return arg2 * 32 + arg1;
}

// 8495B0
void function_8495B0(s32 arg1, s32 arg2, s32 arg3) {
    exe::STL_CopyBackwardShipyardStock(arg1, arg2, arg3);
}

// 849A30
// to be polished: plain form, because: a value that is never set
void enter_849A30(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1];
    const Fpu fpu{c};
    bool carry = false, zero = false, less = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40);
    u32 &word44 = memory<u32>(entry - 0x44), &word48 = memory<u32>(entry - 0x48), &word4C = memory<u32>(entry - 0x4C), &word50 = memory<u32>(entry - 0x50);
    u32 &word54 = memory<u32>(entry - 0x54), &word58 = memory<u32>(entry - 0x58), &word5C = memory<u32>(entry - 0x5C), &word60 = memory<u32>(entry - 0x60);
    u32 &word64 = memory<u32>(entry - 0x64), &word68 = memory<u32>(entry - 0x68), &word6C = memory<u32>(entry - 0x6C), &word70 = memory<u32>(entry - 0x70);
    u32 &word74 = memory<u32>(entry - 0x74), &word78 = memory<u32>(entry - 0x78), &word7C = memory<u32>(entry - 0x7C), &word80 = memory<u32>(entry - 0x80);
    u32 &word84 = memory<u32>(entry - 0x84), &word88 = memory<u32>(entry - 0x88), &word8C = memory<u32>(entry - 0x8C), &word90 = memory<u32>(entry - 0x90);
    u32 &word94 = memory<u32>(entry - 0x94), &word98 = memory<u32>(entry - 0x98), &word9C = memory<u32>(entry - 0x9C), &wordA0 = memory<u32>(entry - 0xA0);
    u32 &wordA4 = memory<u32>(entry - 0xA4), &wordA8 = memory<u32>(entry - 0xA8), &wordAC = memory<u32>(entry - 0xAC), &wordB0 = memory<u32>(entry - 0xB0);
    u32 &wordB4 = memory<u32>(entry - 0xB4), &wordB8 = memory<u32>(entry - 0xB8), &wordBC = memory<u32>(entry - 0xBC), &wordC0 = memory<u32>(entry - 0xC0);
    u32 &wordC4 = memory<u32>(entry - 0xC4), &wordC8 = memory<u32>(entry - 0xC8), &wordCC = memory<u32>(entry - 0xCC), &wordD0 = memory<u32>(entry - 0xD0);
    u32 &wordD4 = memory<u32>(entry - 0xD4), &wordD8 = memory<u32>(entry - 0xD8), &wordDC = memory<u32>(entry - 0xDC), &word120 = memory<u32>(entry - 0x120);
    word4 = 0xFFFFFFFFu;
    eax = memory<u32>(x32::g_fs);
    word8 = game::exe::fn::eh::BSP_Shipyard_SceneAttach;
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    wordC4 = ebx;
    wordC8 = ebp;
    wordCC = esi;
    wordD0 = edi;
    esi = ecx;
    enter(c, entry - 0xD0, game::exe::fn::units::initializeScene, game::exe::fn::ships::BSP_Shipyard_SceneAttach + 0x26);  // UnitInstance_InitializeSceneBindings
    eax = memory<u32>(esi + 0xC0);
    eax = memory<u32>(eax + 4);
    eax -= 1;
    if (eax != 0) goto at849EDD;
    if (memory<u8>(esi + 0xC8) != u8(eax)) goto at849A77;
    ecx = esi;
    enter(c, entry - 0xD0, game::exe::fn::entity::refreshWorld, game::exe::fn::ships::BSP_Shipyard_SceneAttach + 0x47);  // EntityPose_RefreshWorld
at849A77:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CF8F3C); x0 = {}; x0.u[0] = bits; }
    edi = esi + 0xCC;
    eax = edi;
    wordB8 = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CEB4D4); x0 = {}; x0.u[0] = bits; }
    wordD4 = eax;
    ecx = entry - 0xAC;
    wordB4 = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE65D8); x0 = {}; x0.u[0] = bits; }
    wordD8 = ecx;
    ecx = entry - 0xB8;
    wordB0 = x0.u[0];
    enter(c, entry - 0xD8, game::exe::fn::ship::showImpact, game::exe::fn::ships::BSP_Shipyard_SceneAttach + 0x88);  // Vector3f_TransformAffinePoint
    { const u32 bits = wordAC; x0 = {}; x0.u[0] = bits; }
    eax = memory<u32>(esi + 0xC0);
    word78 = x0.u[0];
    { const u32 bits = wordA8; x0 = {}; x0.u[0] = bits; }
    word74 = x0.u[0];
    { const u32 bits = wordA4; x0 = {}; x0.u[0] = bits; }
    edx = entry - 0x78;
    wordD4 = edx;
    word70 = x0.u[0];
    edx = memory<u32>(eax + 8);
    wordD8 = game::exe::var::text::ManagerCameraPos;  // "ManagerCameraPos"
    ecx = entry - 0x9C;
    enter(c, entry - 0xD8, game::exe::fn::other::BSP_ScenePosition_FromNamedEntity, game::exe::fn::ships::BSP_Shipyard_SceneAttach + 0xC8);  // ScenePosition_FromNamedEntity
    if (memory<u8>(esi + 0xC8) != 0) goto at849B08;
    ecx = esi;
    enter(c, entry - 0xD0, game::exe::fn::entity::refreshWorld, game::exe::fn::ships::BSP_Shipyard_SceneAttach + 0xD8);  // EntityPose_RefreshWorld
at849B08:
    x0 = {};
    eax = edi;
    wordD4 = eax;
    ecx = entry - 0xB8;
    wordD8 = ecx;
    ecx = entry - 0xAC;
    wordAC = x0.u[0];
    wordA8 = x0.u[0];
    wordA4 = x0.u[0];
    enter(c, entry - 0xD8, game::exe::fn::ship::showImpact, game::exe::fn::ships::BSP_Shipyard_SceneAttach + 0xFE);  // Vector3f_TransformAffinePoint
    { const u32 bits = wordB8; x0 = {}; x0.u[0] = bits; }
    eax = memory<u32>(esi + 0xC0);
    word84 = x0.u[0];
    { const u32 bits = wordB4; x0 = {}; x0.u[0] = bits; }
    word80 = x0.u[0];
    { const u32 bits = wordB0; x0 = {}; x0.u[0] = bits; }
    edx = entry - 0x84;
    wordD4 = edx;
    word7C = x0.u[0];
    edx = memory<u32>(eax + 8);
    wordD8 = game::exe::var::text::ManagerLookAtPos;  // "ManagerLookAtPos"
    ecx = entry - 0x90;
    enter(c, entry - 0xD8, game::exe::fn::other::BSP_ScenePosition_FromNamedEntity, game::exe::fn::ships::BSP_Shipyard_SceneAttach + 0x13E);  // ScenePosition_FromNamedEntity
    fpu.push(part<float>(word9C, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.sub(fpu[0], part<float>(word90, 0));
    part<float>(wordA0, 0) = float(fpu.pop());
    fpu.push(part<float>(word98, 0));
    fpu[0] = fpu.sub(fpu[0], part<float>(word8C, 0));
    part<float>(wordBC, 0) = float(fpu.pop());
    fpu.push(part<float>(word94, 0));
    fpu[0] = fpu.sub(fpu[0], part<float>(word88, 0));
    part<float>(wordC0, 0) = float(fpu.pop());
    fpu.push(part<float>(wordBC, 0));
    fpu.push(part<float>(wordA0, 0));
    fpu.push(part<float>(wordC0, 0));
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(wordC0, 0) = float(fpu.pop());
    fpu.push(part<float>(wordC0, 0));
    fpu.push(1.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at849BCC;
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A210));
    part<float>(word9C, 0) = float(fpu.pop());
    goto at849BCE;
at849BCC:
     fpu.drop();
at849BCE:
    if (memory<u8>(esi + 0x10C) != 0) goto at849BF2;
    ecx = esi;
    enter(c, entry - 0xD0, game::exe::fn::entity::refreshWorld, game::exe::fn::ships::BSP_Shipyard_SceneAttach + 0x1AE);  // EntityPose_RefreshWorld
    ecx = esi + 0x110;
    edx = edi;
    memory<u8>(esi + 0x10C) = u8(1);
    enter(c, entry - 0xD0, game::exe::fn::math::invertAffine, game::exe::fn::ships::BSP_Shipyard_SceneAttach + 0x1C2);  // Matrix_BuildOrthogonalScaledAffineInverse
at849BF2:
    ebx = esi + 0x110;
    wordD4 = ebx;
    ecx = entry - 0xB8;
    wordD8 = ecx;
    ecx = entry - 0x9C;
    enter(c, entry - 0xD8, game::exe::fn::ship::showImpact, game::exe::fn::ships::BSP_Shipyard_SceneAttach + 0x1D7);  // Vector3f_TransformAffinePoint
    if (memory<u8>(esi + 0x10C) != 0) goto at849C27;
    ecx = esi;
    enter(c, entry - 0xD0, game::exe::fn::entity::refreshWorld, game::exe::fn::ships::BSP_Shipyard_SceneAttach + 0x1E7);  // EntityPose_RefreshWorld
    edx = edi;
    ecx = ebx;
    memory<u8>(esi + 0x10C) = u8(1);
    enter(c, entry - 0xD0, game::exe::fn::math::invertAffine, game::exe::fn::ships::BSP_Shipyard_SceneAttach + 0x1F7);  // Matrix_BuildOrthogonalScaledAffineInverse
at849C27:
    wordD4 = ebx;
    edx = entry - 0xAC;
    wordD8 = edx;
    ecx = entry - 0x90;
    enter(c, entry - 0xD8, game::exe::fn::ship::showImpact, game::exe::fn::ships::BSP_Shipyard_SceneAttach + 0x206);  // Vector3f_TransformAffinePoint
    x0 = {};
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x1 = {}; x1.u[0] = bits; }
    eax = entry - 0x6C;
    edi = esi + 0x730;
    wordD4 = eax;
    ecx = edi;
    word6C = x1.u[0];
    word68 = x0.u[0];
    word64 = x0.u[0];
    word60 = x0.u[0];
    word5C = x0.u[0];
    word58 = x1.u[0];
    word54 = x0.u[0];
    word50 = x0.u[0];
    word4C = x0.u[0];
    word48 = x0.u[0];
    word44 = x1.u[0];
    word40 = x0.u[0];
    word3C = x0.u[0];
    word38 = x0.u[0];
    word34 = x0.u[0];
    word30 = x1.u[0];
    enter(c, entry - 0xD4, game::exe::fn::other::BSP_Matrix_Copy4x4X87, game::exe::fn::ships::BSP_Shipyard_SceneAttach + 0x2A1);  // Matrix_Copy4x4X87
    fpu.push(part<float>(wordAC, 0));
    fpu[0] = fpu.sub(fpu[0], part<float>(wordB8, 0));
    x0 = {};
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x1 = {}; x1.u[0] = bits; }
    ecx = edi;
    part<float>(wordC0, 0) = float(fpu.pop());
    fpu.push(part<float>(wordA8, 0));
    fpu[0] = fpu.sub(fpu[0], part<float>(wordB4, 0));
    part<float>(wordA0, 0) = float(fpu.pop());
    fpu.push(part<float>(wordA4, 0));
    fpu[0] = fpu.sub(fpu[0], part<float>(wordB0, 0));
    part<float>(wordBC, 0) = float(fpu.pop());
    fpu.push(part<float>(wordC0, 0));
    memory<float>(esi + 0x750) = float(fpu.pop());
    fpu.push(part<float>(wordA0, 0));
    memory<float>(esi + 0x754) = float(fpu.pop());
    fpu.push(part<float>(wordBC, 0));
    memory<float>(esi + 0x758) = float(fpu.pop());
    memory<u32>(esi + 0x740) = x0.u[0];
    memory<u32>(esi + 0x744) = x1.u[0];
    memory<u32>(esi + 0x748) = x0.u[0];
    enter(c, entry - 0xD0, game::exe::fn::math::makeSquare, game::exe::fn::ships::BSP_Shipyard_SceneAttach + 0x30D);  // Matrix_OrthonormalizeBasisRows
    { const u32 bits = wordB8; x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x760) = x0.u[0];
    { const u32 bits = wordB4; x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x764) = x0.u[0];
    { const u32 bits = wordB0; x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x768) = x0.u[0];
    edi = memory<u32>(esi);
    ecx = esi;
    edi += 0x128u;
    enter(c, entry - 0xD0, game::exe::fn::other::BSP_PropertyBag_GetSkill, game::exe::fn::ships::BSP_Shipyard_SceneAttach + 0x346);  // PropertyBag_GetSkill
    edx = memory<u32>(edi);
    wordD4 = eax;
    ecx = esi;
    enter(c, entry - 0xD4, edx, game::exe::fn::ships::BSP_Shipyard_SceneAttach + 0x34D);
    eax = memory<u32>(esi + 0xC0);
    ecx = memory<u32>(eax + 8);
    enter(c, entry - 0xD0, game::exe::fn::ships::BSP_Shipyard_RegisterStockFromProperties, game::exe::fn::ships::BSP_Shipyard_SceneAttach + 0x35B);  // Shipyard_RegisterStockFromProperties
    eax = 1;
    wordBC = eax;
at849D94:
    wordD4 = eax;
    ecx = entry - 0x6C;
    wordD8 = game::exe::var::text::Stock_d;  // "Stock %d"
    wordDC = ecx;
    enter(c, entry - 0xDC, game::exe::fn::other::BSP_FormatToBuffer32, game::exe::fn::ships::BSP_Shipyard_SceneAttach + 0x374);  // FormatToBuffer32
    edx = memory<u32>(esi + 0xC0);
    ecx = memory<u32>(edx + 8);
    eax = entry - 0x6C;
    wordD4 = eax;
    enter(c, entry - 0xD4, game::exe::fn::scenePropertyBag::find, game::exe::fn::ships::BSP_Shipyard_SceneAttach + 0x38A);  // ScenePropertyBag_Find
    ebp = 0;
    if (eax == ebp) goto at849E5E;
    if (memory<u32>(eax + 4) != 6) goto at849E5E;
    edi = memory<u32>(eax + 0xC);
    if (edi == ebp) goto at849E5E;
    wordD4 = game::exe::var::text::Count;  // "Count"
    ecx = edi;
    enter(c, entry - 0xD4, game::exe::fn::scenePropertyBag::find, game::exe::fn::ships::BSP_Shipyard_SceneAttach + 0x3B5);  // ScenePropertyBag_Find
    ebx = ::scene::orZero(pointer<Key>(eax), "Count")->word[3];   // memreview: a Stock group need not have its keys
    wordD4 = game::exe::var::planes::nameType;  // "Type"
    ecx = edi;
    enter(c, entry - 0xD4, game::exe::fn::scenePropertyBag::find, game::exe::fn::ships::BSP_Shipyard_SceneAttach + 0x3C4);  // ScenePropertyBag_Find
    ecx = ::scene::orZero(pointer<Key>(eax), "Type")->word[3];
    if (s32(ecx) <= 0) goto at849E04;
    setLow(edx, 1);
    enter(c, entry - 0xD0, game::exe::fn::unitClass::byNumber, game::exe::fn::ships::BSP_Shipyard_SceneAttach + 0x3D2);  // VehicleClass_GetOrCreate
    ebp = eax;
at849E04:
    if (ebx == 0) goto at849E5C;
    if (ebp == 0) goto at849E5C;
    wordD4 = game::exe::var::text::Names;  // "Names"
    ecx = edi;
    enter(c, entry - 0xD4, game::exe::fn::scenePropertyBag::find, game::exe::fn::ships::BSP_Shipyard_SceneAttach + 0x3E8);  // ScenePropertyBag_Find
    ecx = eax;
    if (eax == 0) {
        x32::glog("scene: a stock of a shipyard without its \"Names\", its ships have none");
        eax = game::exe::var::strings::empty;
    }
    else enter(c, entry - 0xD0, game::exe::fn::sceneProperty::getStringValue, game::exe::fn::ships::BSP_Shipyard_SceneAttach + 0x3EF);  // SceneProperty_GetStringValue
    wordD4 = eax;
    wordD8 = ebx;
    wordDC = ebp;
    ecx = entry - 0x2C;
    enter(c, entry - 0xDC, game::exe::fn::ships::BSP_ShipyardStockRecord_Construct, game::exe::fn::ships::BSP_Shipyard_SceneAttach + 0x3FE);  // ShipyardStockRecord_Construct
    wordD4 = eax;
    ecx = esi + 0x770;
    word4 = 0;
    enter(c, entry - 0xD4, game::exe::fn::other::fn_8499A0, game::exe::fn::ships::BSP_Shipyard_SceneAttach + 0x415);
    ecx = entry - 0x2C;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0xD0, game::exe::fn::other::BSP_StringVectorHolder_Destruct_006683D0, game::exe::fn::ships::BSP_Shipyard_SceneAttach + 0x42C);  // StringVectorHolder_Destruct_006683D0
at849E5C:
    ebp = 0;
at849E5E:
    eax = wordBC;
    eax += 1;
    { const u32 left = eax, right = 0xCu, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    wordBC = eax;
    if (less || zero) goto at849D94;
    ecx = memory<u32>(esi + 0xC0);
    ecx = memory<u32>(ecx + 8);
    wordD4 = game::exe::var::text::NumSlots;  // "NumSlots"
    enter(c, entry - 0xD4, game::exe::fn::scenePropertyBag::find, game::exe::fn::ships::BSP_Shipyard_SceneAttach + 0x455);  // ScenePropertyBag_Find
    ecx = ::scene::orZero(pointer<Key>(eax), "NumSlots")->word[3];
    eax = (entry - 0x11C);
    memory<u32>(eax) = game::exe::var::rdata::rdata_CF6544;
    memory<u32>(eax + 4) = ebp;
    memory<u32>(eax + 8) = ebp;
    memory<u32>(eax + 0xC) = 0xFFFFFFFFu;
    memory<u32>(eax + 0x28) = 0xFu;
    memory<u32>(eax + 0x24) = ebp;
    memory<u8>(eax + 0x14) = u8(0);
    memory<u32>(eax + 0x2C) = ebp;
    memory<u32>(eax + 0x30) = ebp;
    wordC0 = (entry - 0x11C);
    memory<u32>(eax + 0x38) = ebp;
    memory<u32>(eax + 0x3C) = ebp;
    memory<u32>(eax + 0x40) = ebp;
    word120 = ecx;
    ecx = esi + 0x790;
    memory<u32>(eax + 0x48) = ebp;
    memory<u8>(eax + 0x44) = u8(1);
    memory<u32>(eax + 0x34) = game::exe::vtable::EntityWatcherC;
    enter(c, entry - 0x120, game::exe::fn::ships::fn_848EA0, game::exe::fn::ships::BSP_Shipyard_SceneAttach + 0x4AB);
    goto at849EDF;
at849EDD:
    ebp = 0;
at849EDF:
    eax = memory<u32>(esi + 0xC0);
    if (eax == ebp) goto at849F4C;
    eax = memory<u32>(eax + 4);
    eax -= 1;
    if (eax != 0) goto at849F4C;
    edx = memory<u32>(game::exe::var::theGame);
    if (memory<u32>(edx + 0x1FE4) == 2) goto at849F4C;
    wordD4 = 0x558u;
    enter(c, entry - 0xD4, game::exe::fn::crt::newMemory, game::exe::fn::ships::BSP_Shipyard_SceneAttach + 0x4DA);  // operator_new_00bf681b
    wordC0 = eax;
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    word4 = 1;
    if (zero) goto at849F29;
    ecx = eax;
    enter(c, entry - 0xD0, game::exe::fn::units::gunners, game::exe::fn::ships::BSP_Shipyard_SceneAttach + 0x4F7);  // UnitGunneryAi_Construct
    goto at849F2B;
at849F29:
    eax = 0;
at849F2B:
    memory<u32>(esi + 0x6DC) = eax;
    edx = memory<u32>(eax);
    esi += 0x310u;
    ecx = eax;
    eax = memory<u32>(edx + 4);
    wordD4 = esi;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0xD4, eax, game::exe::fn::ships::BSP_Shipyard_SceneAttach + 0x51C);
at849F4C:
    ecx = wordC;
    edi = wordD0;
    esi = wordCC;
    ebp = wordC8;
    memory<u32>(x32::g_fs) = ecx;
    ebx = wordC4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::fn_848DE0), "auto_ships", "function_848DE0", GAME_MEMBER(function_848DE0)},
    {EXE_ROW(fn::ships::fn_848EA0), "auto_ships", "function_848EA0", GAME_MEMBER(function_848EA0)},
    {EXE_ROW(fn::ships::fn_849570), "auto_ships", "function_849570", GAME_MEMBER(function_849570)},
    {EXE_ROW(fn::ships::fn_8495B0), "auto_ships", "function_8495B0", GAME_CDECL(function_8495B0)},
    {s32(game::exe::fn::ships::BSP_Shipyard_SceneAttach), "auto_ships", "Shipyard_SceneAttach", enter_849A30},
};
extern "C" const x32::Fn k3a_00848DE0 = GAME_MEMBER(function_848DE0); extern "C" void k3_00848DE0(x32::Cpu& c) { k3a_00848DE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00849570 = GAME_MEMBER(function_849570); extern "C" void k3_00849570(x32::Cpu& c) { k3a_00849570(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008495B0 = GAME_CDECL(function_8495B0); extern "C" void k3_008495B0(x32::Cpu& c) { k3a_008495B0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
