// xsave706060e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xsave706060e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xsave706060e {
namespace {
// 706060
MessageRef* MessageRef_ReadArchive(MessageRef* self, Object_2* object) {
    Object_4 local2{};
    local2.field_4 = 0;
    local2.field_8 = 0;
    Object_3 local{};
    local.field_8 = 0;
    local.field_C.address = addressOf(&local2.field_4);
    local.field_0 = 0;
    local.field_4 = kText_msg;
    local2.field_0.address = addressOf(&local);
    callVirtual(object, 4, {local.field_0, local.field_4, local.field_8, local.field_C});
    callVirtual(object, 4, {0, kText_whoSaysThat, 1, &local2});
    const s32 resolveNamed = exe::MessageRecord_ResolveNamed(g_E188A8->messageRecord_21DC, &local2.field_4, 1);
    auto* child_0 = local2.field_0.get();
    self->field_4 = resolveNamed;
    const s32 value_8 = local2.field_8;
    self->field_0 = kTable_VoiceLine;
    self->field_8.address = addressOf(child_0);
    if (value_8 != 0) {
        SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(local2.field_4 + 1);
        auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, value_8, sizedStoragePool, 1);
    }
    return self;
}

// 736C30
s32 PakArchiveRegistry_GetSingleton() {
    const s32 global_10904D8 = g_10904D8;
    if (global_10904D8 != 0) return global_10904D8;
    auto* manager = exe::SingletonLifetime_GetManager();
    auto* child_10 = manager->field_10.get();
    if (child_10) {
        call(imported(kImport_EnterCriticalSection), 0, {child_10});
        ++child_10->field_18;
    }
    if (g_10904D8 == 0) {
        auto* allocate2 = as<PakArchiveRegistry>(allocate(28u));
        s32 ctor{};
        if (!allocate2) {
            ctor = 0;
        }
        else {
            ctor = exe::PakArchiveRegistry_Ctor(allocate2);
        }
        g_10904D8 = ctor;
        const s32 global_10904D82 = g_10904D8;
        const s32 value = global_10904D82 == 0 ? 0 : global_10904D82 + 8;
        exe::SingletonLifetime_Register(exe::SingletonLifetime_GetManager(), value);
    }
    if (child_10) {
        --child_10->field_18;
        call(imported(kImport_LeaveCriticalSection), 0, {child_10});
    }
    const s32 global_10904D83 = g_10904D8;
    return global_10904D83;
}

// 74A1F0
s32 LandingShip_Serialize(LandingShip* self, Object_11* object) {
    exe::ShipUnit_DescribeState(self, object);
    callVirtual(object, 1, {0, kText_landingship});
    callVirtual(object, 3, {0, kText_nyitva, 3, self->field_1188});
    callVirtual(object, 3, {0, kText_horgony, 3, self->field_1189});
    callVirtual(object, 3, {0, kText_partraszallas, 3, self->field_118A});
    callVirtual(object, 3, {0, kText_gyorsPartraszallas, 3, self->field_118B});
    callVirtual(object, 3, {0, kText_partraszalltunk, 3, self->field_118C});
    callVirtual(object, 3, {0, kText_rampaElfordulas, 2, self->field_11A4});
    callVirtual(object, 3, {0, kText_lastTalaj, 2, self->field_11A8});
    callVirtual(object, 3, {0, kText_nyitzarTimer, 2, self->field_11AC});
    if (self->field_1189 != 0) {
        callVirtual(object, 3, {0, kText_horgonyPont, 5, &self->field_11B4});
        callVirtual(object, 3, {0, kText_horgonyMatrix, 7, &self->field_11C0});
    }
    return callVirtual<s32>(object, 2);
}

// 74D3B0
s32 LandVehicle_Serialize(LandVehicle* self, Object_13* object) {
    exe::VehicleUnit_LoadArchiveCommon(self, object);
    callVirtual(object, 1, {0, kText_landVehicle});
    callVirtual(object, 3, {0, kText_convoyID, 4, self->field_738});
    callVirtual(object, 3, {0, kText_convoyPosition, 1, self->field_73C});
    return callVirtual<s32>(object, 2);
}

// 758DC0
s32 MotherShip_Serialize(MotherShip* self, Object_11* object) {
    self->field_11A8 = 1;
    exe::ShipUnit_DescribeState(self, object);
    callVirtual(object, 1, {0, kText_airBase});
    exe::AirOpsBlock_DeclareLuaProperties(&self->field_1188, object);
    callVirtual(object, 2);
    callVirtual(object, 1, {0, kText_motherShip});
    return callVirtual<s32>(object, 2);
}

// 7AE650
u32 Point3Vector_SaveToArchive(Point3Vector* self, Object_17* archive) {
    const u32 size = exe::STL_CheckedVector12_Size(self);
    if (size == 0u) return size;
    u32 value = 0u;
    s32 value2 = 0;
    for (;;) {
        checked::checkIndex<12>(self, value);
        callVirtual(archive, 3, {1, value, 5, self->field_4 + value2});
        ++value;
        value2 += 12;
        const u32 size2 = exe::STL_CheckedVector12_Size(self);
        if (value >= size2) return size2;
    }
}

// 7AF020
s32 Point3PtrArray_LoadFromArchive(Point3PtrArray* self, Object_19* archive) {
    s32 value = 0;
    u32 local[3]{};
    for (;;) {
        const s32 result = callVirtual<s32>(archive, 5, {1, value});
        if (u8(result) == 0) return result;
        callVirtual(archive, 4, {1, value, 5, local});
        callVirtual(self, 2 /* AddPoint */, {local});
        ++value;
    }
}

// 7B2EC0
// to polish: block left with break
PathSource* PathSource_CreateFromArchiveKind(PathSource* self, Object_21* object) {
    String string{};
    Object_23* allocate2{};
    do {
        string.length = 0;
        string.characters.address = 0;
        callVirtual(object, 4, {0, kText_type, 0, &string});
        auto* characters = string.characters.get();
        if (characters && exe::stricmp(characters, kText_entity) == 0) {
            allocate2 = as<Object_23>(allocate(12u));
            if (allocate2) {
                allocate2->table = kTable_LogicalTextureBase;
                allocate2->field_4 = 1;
                allocate2->table = kTable_EntityPathSource;
                allocate2->field_8 = 0;
                break;
            }
        }
        else if (exe::NativeString_EqualsCStringInsensitive(&string, kText_simple)) {
            auto* allocate3 = as<OwnedPointsPathSource>(allocate(24u));
            if (allocate3) {
                allocate2 = exe::OwnedPointsPathSource_ConstructEmpty(allocate3);
                break;
            }
        }
        allocate2 = nullptr;
    } while (false);
    callVirtual(allocate2, 7, {object});
    self->vtable00.address = addressOf(allocate2);
    string.destroy();
    return self;
}

// 7C2AF0
void PlaneStateRecord_Serialize(PlaneStateRecord* self, Object_27* object, s32 arg2) {
    if (self->field_9D != 0) {
        self->field_38 = floatOf(object->field_9E4);
        self->field_3C = floatOf(object->field_9E8);
        self->field_40 = floatOf(object->field_9EC);
        self->field_44 = floatOf(object->field_9F0);
        self->field_48 = floatOf(object->field_9F4);
        self->field_4C = object->field_9F8;
        self->field_A5 = 1;
        self->field_A4 = 1;
        self->field_A3 = 1;
        self->field_A1 = 1;
        self->field_A2 = 1;
        self->field_2C = object->field_6A4;
        auto* object2 = &self->field_20;
        self->field_30 = object->field_6A8;
        self->field_34 = object->field_6AC;
        exe::Matrix_ExtractNormalizedBasisAngles(&object->field_674, object2, &object2->field_4, &object2->field_8);
        self->field_A8 = 1;
        self->field_A7 = 1;
        self->field_A6 = 1;
        u32 local[15]{};
        exe::PlaneStateRecord_Copy(advance(self, 80), exe::PlaneFlightController_WriteStateRecord(&object->field_AB0, local));
        self->field_AB = 1;
        self->field_AA = 1;
        self->field_A9 = 1;
        self->field_AE = 1;
        self->field_AD = 1;
        self->field_AC = 1;
    }
    auto* orCreate = exe::PlaneStateRecord_GetOrCreate(arg2);
    self->field_1C.address = addressOf(orCreate);
    if (orCreate) {
        if (self->field_A2 == 0) {
            self->field_48 = orCreate->field_10;
        }
        else {
            orCreate->field_10 = self->field_48;
        }
        if (self->field_A1 == 0) {
            self->field_44 = self->field_1C->field_C;
        }
        else {
            self->field_1C->field_C = self->field_44;
        }
        if (self->field_A3 == 0) {
            self->field_38 = self->field_1C->field_0;
        }
        else {
            self->field_1C->field_0 = self->field_38;
        }
        if (self->field_A4 == 0) {
            self->field_3C = self->field_1C->field_4;
        }
        else {
            self->field_1C->field_4 = self->field_3C;
        }
        if (self->field_A5 == 0) {
            self->field_40 = self->field_1C->field_8;
        }
        else {
            self->field_1C->field_8 = self->field_40;
        }
        if (self->field_A6 == 0) {
            self->field_20.field_0 = self->field_1C->field_48;
        }
        else {
            self->field_1C->field_48 = self->field_20.field_0;
        }
        if (self->field_A7 == 0) {
            self->field_20.field_4 = self->field_1C->field_4C;
        }
        else {
            self->field_1C->field_4C = self->field_20.field_4;
        }
        if (self->field_A8 == 0) {
            self->field_20.field_8 = self->field_1C->field_50;
        }
        else {
            self->field_1C->field_50 = self->field_20.field_8;
        }
        if (self->field_A0 != 0) {
            if (self->field_A9 == 0) {
                self->field_5C = self->field_1C->field_60;
            }
            else {
                self->field_1C->field_60 = self->field_5C;
            }
            if (self->field_AA == 0) {
                self->field_60 = self->field_1C->field_64;
            }
            else {
                self->field_1C->field_64 = self->field_60;
            }
            if (self->field_AB == 0) {
                self->field_64 = self->field_1C->field_68;
            }
            else {
                self->field_1C->field_68 = self->field_64;
            }
            if (self->field_AC == 0) {
                self->field_68 = self->field_1C->field_78;
            }
            else {
                self->field_1C->field_78 = self->field_68;
            }
            if (self->field_AD == 0) {
                self->field_6C = self->field_1C->field_7C;
            }
            else {
                self->field_1C->field_7C = self->field_6C;
            }
            if (self->field_AE == 0) {
                self->field_70 = self->field_1C->field_80;
            }
            else {
                self->field_1C->field_80 = self->field_70;
            }
        }
    }
}

// 7C9860
// to be polished: plain form, because: plain form asked for
void enter_7C9860(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool zero = false;
    eax = memory<u32>(x32::g_fs);
    push(c, 0xFFFFFFFFu);
    push(c, game::exe::fn::eh::BSP_Plane_SaveToArchive);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    push(c, ebx);
    push(c, esi);
    esi = memory<u32>(esp + 0x18);
    push(c, edi);
    push(c, esi);
    edi = ecx;
    enter(c, esp, game::exe::fn::files::BSP_VehicleUnit_LoadArchiveCommon, game::exe::fn::planes::BSP_Plane_SaveToArchive + 0x24);  // VehicleUnit_LoadArchiveCommon
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::plane;  // "_plane"
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 4);
    ecx = esi;
    memory<u32>(esp + 0x24) = esp;
    enter(c, esp, edx, game::exe::fn::planes::BSP_Plane_SaveToArchive + 0x43);
    ecx = memory<u32>(edi + 0xC54);
    esp -= 8;
    eax = esp;
    memory<u32>(eax + 4) = ecx;
    memory<u32>(esp + 0x24) = esp;
    memory<u32>(eax) = 1;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::originalEquipmentIndex;  // "originalEquipmentIndex"
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0xC);
    ecx = esi;
    memory<u32>(esp + 0x2C) = esp;
    enter(c, esp, edx, game::exe::fn::planes::BSP_Plane_SaveToArchive + 0x7A);
    ecx = memory<u32>(edi + 0xC58);
    esp -= 8;
    eax = esp;
    memory<u32>(eax + 4) = ecx;
    memory<u32>(esp + 0x24) = esp;
    memory<u32>(eax) = 1;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::forcedDrop;  // "forcedDrop"
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0xC);
    ecx = esi;
    memory<u32>(esp + 0x2C) = esp;
    enter(c, esp, edx, game::exe::fn::planes::BSP_Plane_SaveToArchive + 0xB1);
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::bulletBase;  // "_bulletBase"
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 4);
    ecx = esi;
    memory<u32>(esp + 0x24) = esp;
    enter(c, esp, edx, game::exe::fn::planes::BSP_Plane_SaveToArchive + 0xD0);
    push(c, esi);
    ecx = edi + 0x72C;
    enter(c, esp, game::exe::fn::saved::writeFlight, game::exe::fn::planes::BSP_Plane_SaveToArchive + 0xDC);  // BulletBase_WriteState
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 8);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::planes::BSP_Plane_SaveToArchive + 0xE5);
    ecx = memory<u32>(edi + 0x9D4);
    if (ecx == 0) goto at7C99E5;
    esp -= 8;
    eax = esp;
    memory<u32>(esp + 0x24) = esp;
    edx = 0;
    ebx = game::exe::var::text::squadron;  // "squadron"
    memory<u32>(eax + 4) = ecx;
    memory<u32>(eax) = 4;
    eax = memory<u32>(esi);
    push(c, ebx);
    push(c, edx);
    edx = memory<u32>(eax + 0xC);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::planes::BSP_Plane_SaveToArchive + 0x117);
    ecx = memory<u32>(edi + 0x9D0);
    esp -= 8;
    eax = esp;
    memory<u32>(eax + 4) = ecx;
    memory<u32>(esp + 0x24) = esp;
    memory<u32>(eax) = 1;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::formationIndex;  // "formationIndex"
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0xC);
    ecx = esi;
    memory<u32>(esp + 0x2C) = esp;
    enter(c, esp, edx, game::exe::fn::planes::BSP_Plane_SaveToArchive + 0x14E);
    ecx = memory<u32>(edi + 0x9D8);
    esp -= 8;
    eax = esp;
    memory<u32>(eax + 4) = ecx;
    memory<u32>(esp + 0x24) = esp;
    memory<u32>(eax) = 1;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::squadronIndex;  // "squadronIndex"
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0xC);
    ecx = esi;
    memory<u32>(esp + 0x2C) = esp;
    enter(c, esp, edx, game::exe::fn::planes::BSP_Plane_SaveToArchive + 0x185);
at7C99E5:
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::control;  // "control"
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 4);
    ecx = esi;
    memory<u32>(esp + 0x24) = esp;
    enter(c, esp, edx, game::exe::fn::planes::BSP_Plane_SaveToArchive + 0x1A4);
    { const u32 bits = memory<u32>(edi + 0x9F0); x0 = {}; x0.u[0] = bits; }
    esp -= 8;
    eax = esp;
    memory<u32>(esp + 0x24) = esp;
    memory<u32>(eax) = 2;
    memory<u32>(eax + 4) = x0.u[0];
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::pwrInput;  // "pwrInput"
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0xC);
    ecx = esi;
    memory<u32>(esp + 0x2C) = esp;
    enter(c, esp, edx, game::exe::fn::planes::BSP_Plane_SaveToArchive + 0x1DF);
    { const u32 bits = memory<u32>(edi + 0x9E4); x0 = {}; x0.u[0] = bits; }
    esp -= 8;
    eax = esp;
    memory<u32>(esp + 0x24) = esp;
    memory<u32>(eax) = 2;
    memory<u32>(eax + 4) = x0.u[0];
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::yawInput;  // "yawInput"
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0xC);
    ecx = esi;
    memory<u32>(esp + 0x2C) = esp;
    enter(c, esp, edx, game::exe::fn::planes::BSP_Plane_SaveToArchive + 0x21A);
    { const u32 bits = memory<u32>(edi + 0x9EC); x0 = {}; x0.u[0] = bits; }
    esp -= 8;
    eax = esp;
    memory<u32>(esp + 0x24) = esp;
    memory<u32>(eax) = 2;
    memory<u32>(eax + 4) = x0.u[0];
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::rollInput;  // "rollInput"
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0xC);
    ecx = esi;
    memory<u32>(esp + 0x2C) = esp;
    enter(c, esp, edx, game::exe::fn::planes::BSP_Plane_SaveToArchive + 0x255);
    { const u32 bits = memory<u32>(edi + 0x9E8); x0 = {}; x0.u[0] = bits; }
    esp -= 8;
    eax = esp;
    memory<u32>(esp + 0x24) = esp;
    memory<u32>(eax) = 2;
    memory<u32>(eax + 4) = x0.u[0];
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::pitchInput;  // "pitchInput"
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0xC);
    ecx = esi;
    memory<u32>(esp + 0x2C) = esp;
    enter(c, esp, edx, game::exe::fn::planes::BSP_Plane_SaveToArchive + 0x290);
    { const u32 bits = memory<u32>(edi + 0x9F4); x0 = {}; x0.u[0] = bits; }
    esp -= 8;
    eax = esp;
    memory<u32>(esp + 0x24) = esp;
    memory<u32>(eax) = 2;
    memory<u32>(eax + 4) = x0.u[0];
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::airBrakeInput;  // "airBrakeInput"
    eax = memory<u32>(esi);
    memory<u32>(esp + 0x2C) = esp;
    edx = memory<u32>(eax + 0xC);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::planes::BSP_Plane_SaveToArchive + 0x2CB);
    setLow(ecx, memory<u8>(edi + 0x9FA));
    esp -= 8;
    eax = esp;
    memory<u8>(eax + 4) = u8(u8(ecx));
    memory<u32>(esp + 0x24) = esp;
    memory<u32>(eax) = 3;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::gunFire;  // "gunFire"
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0xC);
    ecx = esi;
    memory<u32>(esp + 0x2C) = esp;
    enter(c, esp, edx, game::exe::fn::planes::BSP_Plane_SaveToArchive + 0x302);
    setLow(ecx, memory<u8>(edi + 0x9F9));
    esp -= 8;
    eax = esp;
    memory<u8>(eax + 4) = u8(u8(ecx));
    memory<u32>(esp + 0x24) = esp;
    memory<u32>(eax) = 3;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::turboInput;  // "turboInput"
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0xC);
    ecx = esi;
    memory<u32>(esp + 0x2C) = esp;
    enter(c, esp, edx, game::exe::fn::planes::BSP_Plane_SaveToArchive + 0x339);
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 8);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::planes::BSP_Plane_SaveToArchive + 0x342);
    edx = memory<u32>(esi);
    ecx = game::exe::var::text::dynamics;  // "dynamics"
    eax = 0;
    push(c, ecx);
    push(c, eax);
    eax = memory<u32>(edx + 4);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::planes::BSP_Plane_SaveToArchive + 0x354);
    push(c, esi);
    ecx = edi + 0xAB0;
    enter(c, esp, game::exe::fn::render::BSP_PlaneFlightController_SaveToArchive, game::exe::fn::planes::BSP_Plane_SaveToArchive + 0x360);  // PlaneFlightController_SaveToArchive
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 8);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::planes::BSP_Plane_SaveToArchive + 0x369);
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::ctrlParams;  // "ctrlParams"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 4);
    ecx = esi;
    memory<u32>(esp + 0x24) = esp;
    enter(c, esp, eax, game::exe::fn::planes::BSP_Plane_SaveToArchive + 0x388);
    { const u32 bits = memory<u32>(edi + 0xBB8); x0 = {}; x0.u[0] = bits; }
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 2;
    memory<u32>(eax + 4) = x0.u[0];
    memory<u32>(esp + 0x24) = esp;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::rollF;  // "rollF"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0xC);
    ecx = esi;
    memory<u32>(esp + 0x2C) = esp;
    enter(c, esp, eax, game::exe::fn::planes::BSP_Plane_SaveToArchive + 0x3C3);
    { const u32 bits = memory<u32>(edi + 0xBB0); x0 = {}; x0.u[0] = bits; }
    esp -= 8;
    eax = esp;
    memory<u32>(esp + 0x24) = esp;
    memory<u32>(eax) = 2;
    memory<u32>(eax + 4) = x0.u[0];
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::yawF;  // "yawF"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0xC);
    ecx = esi;
    memory<u32>(esp + 0x2C) = esp;
    enter(c, esp, eax, game::exe::fn::planes::BSP_Plane_SaveToArchive + 0x3FE);
    { const u32 bits = memory<u32>(edi + 0xBC0); x0 = {}; x0.u[0] = bits; }
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 2;
    memory<u32>(eax + 4) = x0.u[0];
    memory<u32>(esp + 0x24) = esp;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::airBrakeF;  // "airBrakeF"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0xC);
    ecx = esi;
    memory<u32>(esp + 0x2C) = esp;
    enter(c, esp, eax, game::exe::fn::planes::BSP_Plane_SaveToArchive + 0x439);
    { const u32 bits = memory<u32>(edi + 0xBBC); x0 = {}; x0.u[0] = bits; }
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 2;
    memory<u32>(eax + 4) = x0.u[0];
    memory<u32>(esp + 0x24) = esp;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::pwrF;  // "pwrF"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0xC);
    ecx = esi;
    memory<u32>(esp + 0x2C) = esp;
    enter(c, esp, eax, game::exe::fn::planes::BSP_Plane_SaveToArchive + 0x474);
    { const u32 bits = memory<u32>(edi + 0xBB4); x0 = {}; x0.u[0] = bits; }
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 2;
    memory<u32>(eax + 4) = x0.u[0];
    memory<u32>(esp + 0x24) = esp;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::pitchF;  // "pitchF"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0xC);
    ecx = esi;
    memory<u32>(esp + 0x2C) = esp;
    enter(c, esp, eax, game::exe::fn::planes::BSP_Plane_SaveToArchive + 0x4AF);
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 8);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::planes::BSP_Plane_SaveToArchive + 0x4B8);
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::controlFactors;  // "controlFactors"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 4);
    ecx = esi;
    memory<u32>(esp + 0x24) = esp;
    enter(c, esp, eax, game::exe::fn::planes::BSP_Plane_SaveToArchive + 0x4D7);
    { const u32 bits = memory<u32>(edi + 0xBCC); x0 = {}; x0.u[0] = bits; }
    esp -= 8;
    eax = esp;
    memory<u32>(esp + 0x24) = esp;
    memory<u32>(eax) = 2;
    memory<u32>(eax + 4) = x0.u[0];
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::rollFactor;  // "rollFactor"
    edx = memory<u32>(esi);
    memory<u32>(esp + 0x2C) = esp;
    ecx = esi;
    eax = memory<u32>(edx + 0xC);
    enter(c, esp, eax, game::exe::fn::planes::BSP_Plane_SaveToArchive + 0x512);
    { const u32 bits = memory<u32>(edi + 0xBD0); x0 = {}; x0.u[0] = bits; }
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 2;
    memory<u32>(eax + 4) = x0.u[0];
    memory<u32>(esp + 0x24) = esp;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::pitchFactor;  // "pitchFactor"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0xC);
    ecx = esi;
    memory<u32>(esp + 0x2C) = esp;
    enter(c, esp, eax, game::exe::fn::planes::BSP_Plane_SaveToArchive + 0x54D);
    { const u32 bits = memory<u32>(edi + 0xBD4); x0 = {}; x0.u[0] = bits; }
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 2;
    memory<u32>(eax + 4) = x0.u[0];
    memory<u32>(esp + 0x24) = esp;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::pwrFactor;  // "pwrFactor"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0xC);
    ecx = esi;
    memory<u32>(esp + 0x2C) = esp;
    enter(c, esp, eax, game::exe::fn::planes::BSP_Plane_SaveToArchive + 0x588);
    { const u32 bits = memory<u32>(edi + 0xBD8); x0 = {}; x0.u[0] = bits; }
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 2;
    memory<u32>(eax + 4) = x0.u[0];
    memory<u32>(esp + 0x24) = esp;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::engFactor0;  // "engFactor0"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0xC);
    ecx = esi;
    memory<u32>(esp + 0x2C) = esp;
    enter(c, esp, eax, game::exe::fn::planes::BSP_Plane_SaveToArchive + 0x5C3);
    { const u32 bits = memory<u32>(edi + 0xBDC); x0 = {}; x0.u[0] = bits; }
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 2;
    memory<u32>(eax + 4) = x0.u[0];
    memory<u32>(esp + 0x24) = esp;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::engFactor1;  // "engFactor1"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0xC);
    ecx = esi;
    memory<u32>(esp + 0x2C) = esp;
    enter(c, esp, eax, game::exe::fn::planes::BSP_Plane_SaveToArchive + 0x5FE);
    { const u32 bits = memory<u32>(edi + 0xBE0); x0 = {}; x0.u[0] = bits; }
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 2;
    memory<u32>(eax + 4) = x0.u[0];
    memory<u32>(esp + 0x24) = esp;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::engFactor2;  // "engFactor2"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0xC);
    ecx = esi;
    memory<u32>(esp + 0x2C) = esp;
    enter(c, esp, eax, game::exe::fn::planes::BSP_Plane_SaveToArchive + 0x639);
    { const u32 bits = memory<u32>(edi + 0xBE4); x0 = {}; x0.u[0] = bits; }
    esp -= 8;
    memory<u32>(esp + 0x24) = esp;
    eax = esp;
    memory<u32>(eax) = 2;
    memory<u32>(eax + 4) = x0.u[0];
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::engFactor3;  // "engFactor3"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0xC);
    ecx = esi;
    memory<u32>(esp + 0x2C) = esp;
    enter(c, esp, eax, game::exe::fn::planes::BSP_Plane_SaveToArchive + 0x674);
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 8);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::planes::BSP_Plane_SaveToArchive + 0x67D);
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::controlShake;  // "controlShake"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 4);
    ecx = esi;
    memory<u32>(esp + 0x24) = esp;
    enter(c, esp, eax, game::exe::fn::planes::BSP_Plane_SaveToArchive + 0x69C);
    { const u32 bits = memory<u32>(edi + 0xBE8); x0 = {}; x0.u[0] = bits; }
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 2;
    memory<u32>(eax + 4) = x0.u[0];
    memory<u32>(esp + 0x24) = esp;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::rollShake;  // "rollShake"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0xC);
    ecx = esi;
    memory<u32>(esp + 0x2C) = esp;
    enter(c, esp, eax, game::exe::fn::planes::BSP_Plane_SaveToArchive + 0x6D7);
    { const u32 bits = memory<u32>(edi + 0xBEC); x0 = {}; x0.u[0] = bits; }
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 2;
    memory<u32>(eax + 4) = x0.u[0];
    memory<u32>(esp + 0x24) = esp;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::pitchShake;  // "pitchShake"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0xC);
    ecx = esi;
    memory<u32>(esp + 0x2C) = esp;
    enter(c, esp, eax, game::exe::fn::planes::BSP_Plane_SaveToArchive + 0x712);
    { const u32 bits = memory<u32>(edi + 0xBF0); x0 = {}; x0.u[0] = bits; }
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 2;
    memory<u32>(eax + 4) = x0.u[0];
    memory<u32>(esp + 0x24) = esp;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::pwrShake;  // "pwrShake"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0xC);
    ecx = esi;
    memory<u32>(esp + 0x2C) = esp;
    enter(c, esp, eax, game::exe::fn::planes::BSP_Plane_SaveToArchive + 0x74D);
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 8);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::planes::BSP_Plane_SaveToArchive + 0x756);
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A260));
    push(c, ecx);
    ecx = edi;
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::planes::lookForSite, game::exe::fn::planes::BSP_Plane_SaveToArchive + 0x767);  // Plane_LandingSiteProbe
    setLow(ecx, memory<u8>(edi + 0xC25));
    esp -= 8;
    memory<u32>(esp + 0x24) = esp;
    eax = esp;
    memory<u8>(eax + 4) = u8(u8(ecx));
    memory<u32>(eax) = 3;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::bombing;  // "bombing"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0xC);
    ecx = esi;
    memory<u32>(esp + 0x2C) = esp;
    enter(c, esp, eax, game::exe::fn::planes::BSP_Plane_SaveToArchive + 0x79E);
    { const u32 bits = memory<u32>(edi + 0xC28); x0 = {}; x0.u[0] = bits; }
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 2;
    memory<u32>(eax + 4) = x0.u[0];
    memory<u32>(esp + 0x24) = esp;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::bombDelay;  // "bombDelay"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0xC);
    ecx = esi;
    memory<u32>(esp + 0x2C) = esp;
    enter(c, esp, eax, game::exe::fn::planes::BSP_Plane_SaveToArchive + 0x7D9);
    setLow(ecx, memory<u8>(edi + 0xC0C));
    esp -= 8;
    eax = esp;
    memory<u8>(eax + 4) = u8(u8(ecx));
    memory<u32>(eax) = 3;
    memory<u32>(esp + 0x24) = esp;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::playerControllable;  // "playerControllable"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0xC);
    ecx = esi;
    memory<u32>(esp + 0x2C) = esp;
    enter(c, esp, eax, game::exe::fn::planes::BSP_Plane_SaveToArchive + 0x810);
    ecx = memory<u32>(edi + 0xC20);
    esp -= 8;
    eax = esp;
    memory<u32>(eax + 4) = ecx;
    memory<u32>(eax) = 1;
    memory<u32>(esp + 0x24) = esp;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::numBombsTriggered;  // "numBombsTriggered"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0xC);
    ecx = esi;
    memory<u32>(esp + 0x2C) = esp;
    enter(c, esp, eax, game::exe::fn::planes::BSP_Plane_SaveToArchive + 0x847);
    setLow(ecx, memory<u8>(edi + 0xC35));
    esp -= 8;
    eax = esp;
    memory<u8>(eax + 4) = u8(u8(ecx));
    memory<u32>(eax) = 3;
    memory<u32>(esp + 0x24) = esp;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::lastGunState;  // "lastGunState"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0xC);
    ecx = esi;
    memory<u32>(esp + 0x2C) = esp;
    enter(c, esp, eax, game::exe::fn::planes::BSP_Plane_SaveToArchive + 0x87E);
    setLow(ecx, memory<u8>(edi + 0xC40));
    esp -= 8;
    eax = esp;
    memory<u32>(esp + 0x24) = esp;
    esp -= 8;
    memory<u32>(eax) = 3;
    memory<u8>(eax + 4) = u8(u8(ecx));
    memory<u32>(esp + 0x2C) = esp;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::shootingListIn;  // "shootingListIn"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0xC);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::planes::BSP_Plane_SaveToArchive + 0x8B5);
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::failures;  // "failures"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 4);
    ecx = esi;
    memory<u32>(esp + 0x24) = esp;
    enter(c, esp, eax, game::exe::fn::planes::BSP_Plane_SaveToArchive + 0x8D4);
    ebx = 0;
    goto at7CA140;
at7CA140:
    setLow(ecx, memory<u8>(ebx + edi + 0xC36));
    esp -= 8;
    eax = esp;
    memory<u8>(eax + 4) = u8(u8(ecx));
    memory<u32>(eax) = 3;
    memory<u32>(esp + 0x24) = esp;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 1;
    memory<u32>(eax + 4) = ebx;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0xC);
    ecx = esi;
    memory<u32>(esp + 0x2C) = esp;
    enter(c, esp, eax, game::exe::fn::planes::BSP_Plane_SaveToArchive + 0x914);
    ebx += 1;
    if (s32(ebx) < 4) goto at7CA140;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 8);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::planes::BSP_Plane_SaveToArchive + 0x925);
    setLow(ecx, memory<u8>(edi + 0xC3A));
    esp -= 8;
    eax = esp;
    memory<u8>(eax + 4) = u8(u8(ecx));
    memory<u32>(eax) = 3;
    memory<u32>(esp + 0x24) = esp;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::someFailure;  // "someFailure"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0xC);
    ecx = esi;
    memory<u32>(esp + 0x2C) = esp;
    enter(c, esp, eax, game::exe::fn::planes::BSP_Plane_SaveToArchive + 0x95C);
    ebx = memory<u32>(edi + 0x900);
    esp -= 8;
    eax = esp;
    edx = game::exe::var::text::planestate;  // "planestate"
    ecx = 0;
    push(c, edx);
    memory<u32>(eax) = 1;
    memory<u32>(eax + 4) = ebx;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0xC);
    push(c, ecx);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::planes::BSP_Plane_SaveToArchive + 0x982);
    { const u32 bits = memory<u32>(edi + 0x908); x0 = {}; x0.u[0] = bits; }
    esp -= 8;
    eax = esp;
    memory<u32>(esp + 0x24) = esp;
    memory<u32>(eax) = 2;
    memory<u32>(eax + 4) = x0.u[0];
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::planeflown;  // "planeflown"
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0xC);
    ecx = esi;
    memory<u32>(esp + 0x2C) = esp;
    enter(c, esp, edx, game::exe::fn::planes::BSP_Plane_SaveToArchive + 0x9BD);
    setLow(ecx, memory<u8>(edi + 0x904));
    esp -= 8;
    eax = esp;
    memory<u8>(eax + 4) = u8(u8(ecx));
    memory<u32>(esp + 0x24) = esp;
    memory<u32>(eax) = 3;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::planelanded;  // "planelanded"
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0xC);
    ecx = esi;
    memory<u32>(esp + 0x2C) = esp;
    enter(c, esp, edx, game::exe::fn::planes::BSP_Plane_SaveToArchive + 0x9F4);
    { const u32 bits = memory<u32>(edi + 0x90C); x0 = {}; x0.u[0] = bits; }
    esp -= 8;
    eax = esp;
    memory<u32>(esp + 0x24) = esp;
    memory<u32>(eax) = 2;
    memory<u32>(eax + 4) = x0.u[0];
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::planewaterfill;  // "planewaterfill"
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0xC);
    ecx = esi;
    memory<u32>(esp + 0x2C) = esp;
    enter(c, esp, edx, game::exe::fn::planes::BSP_Plane_SaveToArchive + 0xA2F);
    push(c, 0xBCu);
    enter(c, esp, game::exe::fn::crt::newMemory, game::exe::fn::planes::BSP_Plane_SaveToArchive + 0xA39);  // operator_new_00bf681b
    esp += 4;
    memory<u32>(esp + 0x1C) = eax;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0x14) = 0;
    if (zero) goto at7CA2B5;
    ecx = eax;
    enter(c, esp, game::exe::fn::planes::BSP_PilotBot_Construct, game::exe::fn::planes::BSP_Plane_SaveToArchive + 0xA53);  // PilotBot_Construct
    goto at7CA2B7;
at7CA2B5:
    eax = 0;
at7CA2B7:
    memory<u32>(edi + 0xDF4) = eax;
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 4);
    ecx = edi + 0x310;
    push(c, ecx);
    ecx = eax;
    memory<u32>(esp + 0x18) = 0xFFFFFFFFu;
    enter(c, esp, edx, game::exe::fn::planes::BSP_Plane_SaveToArchive + 0xA75);
    fpu.push(0.0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = edi;
    enter(c, esp, game::exe::fn::planes::updateAngles, game::exe::fn::planes::BSP_Plane_SaveToArchive + 0xA82);  // Plane_UpdatePoseDerivedState
    ebx = memory<u32>(edi + 0xC08);
    esp -= 8;
    eax = esp;
    edx = game::exe::var::text::gearsState;  // "gearsState"
    ecx = 0;
    push(c, edx);
    memory<u32>(eax) = 1;
    memory<u32>(eax + 4) = ebx;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0xC);
    push(c, ecx);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::planes::BSP_Plane_SaveToArchive + 0xAA8);
    esp -= 0xCu;
    ecx = esp;
    memory<u32>(esp + 0x28) = esp;
    esp -= 8;
    eax = esp;
    memory<u32>(esp + 0x30) = esp;
    push(c, ecx);
    ecx = esi;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::partAnims;  // "partAnims"
    enter(c, esp, game::exe::fn::files::BSP_ArchiveWriterRef_Open, game::exe::fn::planes::BSP_Plane_SaveToArchive + 0xACF);  // ArchiveWriterRef_Open
    ecx = memory<u32>(edi + 0xDEC);
    enter(c, esp, game::exe::fn::models::BSP_ActuatorBlock_SaveToArchive, game::exe::fn::planes::BSP_Plane_SaveToArchive + 0xADA);  // ActuatorBlock_SaveToArchive
    ebx = memory<u32>(edi + 0xDF8);
    esp -= 8;
    eax = esp;
    edx = game::exe::var::text::aiBayDoorState;  // "aiBayDoorState"
    ecx = 0;
    push(c, edx);
    memory<u32>(eax) = 1;
    memory<u32>(eax + 4) = ebx;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0xC);
    push(c, ecx);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::planes::BSP_Plane_SaveToArchive + 0xB00);
    setLow(ecx, memory<u8>(edi + 0xDF0));
    esp -= 8;
    eax = esp;
    memory<u8>(eax + 4) = u8(u8(ecx));
    memory<u32>(esp + 0x24) = esp;
    memory<u32>(eax) = 3;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::bayDoorTrgState;  // "bayDoorTrgState"
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0xC);
    ecx = esi;
    memory<u32>(esp + 0x2C) = esp;
    enter(c, esp, edx, game::exe::fn::planes::BSP_Plane_SaveToArchive + 0xB37);
    esp -= 0xCu;
    ecx = esp;
    memory<u32>(esp + 0x28) = esp;
    esp -= 8;
    eax = esp;
    memory<u32>(esp + 0x30) = esp;
    push(c, ecx);
    ecx = esi;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::rotorManager;  // "rotorManager"
    enter(c, esp, game::exe::fn::files::BSP_ArchiveWriterRef_Open, game::exe::fn::planes::BSP_Plane_SaveToArchive + 0xB5E);  // ArchiveWriterRef_Open
    ecx = edi + 0xC98;
    enter(c, esp, game::exe::fn::planes::BSP_PlaneStateBlock_SaveToArchive, game::exe::fn::planes::BSP_Plane_SaveToArchive + 0xB69);  // PlaneStateBlock_SaveToArchive
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 8);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::planes::BSP_Plane_SaveToArchive + 0xB72);
    ecx = memory<u32>(esp + 0xC);
    edi = pop(c);
    esi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    ebx = pop(c);
    esp += 0xCu;
    c.esp = esp + 8; return;
}

// 7D9B70
void PlaneFlightController_SaveToArchive(PlaneFlightController* self, Object_31* object) {
    callVirtual(object, 3, {0, s32(game::exe::var::rdata::rdata_D06864), 5, &self->field_18});
    callVirtual(object, 3, {0, kText_Om, 5, &self->field_24});
    callVirtual(object, 3, {0, kText_Turbo, 3, self->field_4});
}

x32::Rep rows[] = {
    {EXE_ROW(fn::save::MessageRef_ReadArchive), "auto_save", "MessageRef_ReadArchive", GAME_REGISTERS(MessageRef_ReadArchive)},
    {EXE_ROW(fn::files::BSP_PakArchiveRegistry_GetSingleton), "auto_save", "PakArchiveRegistry_GetSingleton", GAME_STDCALL(PakArchiveRegistry_GetSingleton)},
    {EXE_ROW(fn::save::LandingShip_Serialize), "auto_save", "LandingShip_Serialize", GAME_MEMBER(LandingShip_Serialize)},
    {EXE_ROW(fn::save::LandVehicle_Serialize), "auto_save", "LandVehicle_Serialize", GAME_MEMBER(LandVehicle_Serialize)},
    {EXE_ROW(fn::save::MotherShip_Serialize), "auto_save", "MotherShip_Serialize", GAME_MEMBER(MotherShip_Serialize)},
    {EXE_ROW(fn::save::Point3Vector_SaveToArchive), "auto_save", "Point3Vector_SaveToArchive", GAME_MEMBER(Point3Vector_SaveToArchive)},
    {EXE_ROW(fn::save::Point3PtrArray_LoadFromArchive), "auto_save", "Point3PtrArray_LoadFromArchive", GAME_MEMBER(Point3PtrArray_LoadFromArchive)},
    {EXE_ROW(fn::save::PathSource_CreateFromArchiveKind), "auto_save", "PathSource_CreateFromArchiveKind", GAME_REGISTERS(PathSource_CreateFromArchiveKind)},
    {EXE_ROW(fn::planes::BSP_PlaneStateRecord_Serialize), "auto_save", "PlaneStateRecord_Serialize", GAME_MEMBER(PlaneStateRecord_Serialize)},
    {s32(game::exe::fn::planes::BSP_Plane_SaveToArchive), "auto_save", "Plane_SaveToArchive", enter_7C9860},
    {EXE_ROW(fn::render::BSP_PlaneFlightController_SaveToArchive), "auto_save", "PlaneFlightController_SaveToArchive", GAME_MEMBER(PlaneFlightController_SaveToArchive)},
};
extern "C" const x32::Fn k3a_00736C30 = GAME_STDCALL(PakArchiveRegistry_GetSingleton); extern "C" void k3_00736C30(x32::Cpu& c) { k3a_00736C30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007C2AF0 = GAME_MEMBER(PlaneStateRecord_Serialize); extern "C" void k3_007C2AF0(x32::Cpu& c) { k3a_007C2AF0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
