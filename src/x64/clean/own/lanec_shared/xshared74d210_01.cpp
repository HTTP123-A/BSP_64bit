// xshared74d210_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared74d210_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xshared74d210 {
namespace {
// 74D210
LandVehicle* function_74D210(LandVehicle* self, u32 arg1) {
    self->field_0 = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 74D710
s32 SessionMessage_GRNDVEHICLE_CREATE_CreateEntity(SessionMessage* self, s32 extra) {
    auto* orCreate = exe::VehicleClass_GetOrCreate(self->field_1E, 1, extra);
    const s32 result = callVirtual<s32>(orCreate, 10, {self->direction});
    const s32 value_C0 = self->field_C0;
    String* string = pointer<String>(result + 340);
    s32 value{};
    if (value_C0 == 0) {
        value = 0;
    }
    else {
        value = s32(std::strlen(as<char>(pointer<void>(value_C0))));
    }
    exe::NativeString_Resize(string, value, 0);
    auto* characters = string->characters.get();
    if (characters) std::memcpy(characters, pointer<void>(value_C0), u32(string->length));
    return result;
}

// 74DD40
s32 function_74DD40() {
    return 14;
}

// 74DD50
s32 SensorCategory_SurfaceLandVehicle() {
    return 1;
}

// 74DDF0
bool LandVehicle_InLocalObjectiveSet(LandVehicle* self) {
    auto* object_5 = g_E188A8.get();
    return exe::function_8DDF00(object_5->items_21A4[object_5->field_18EC], self);
}

// 74E170
void* plane_observer(BSP* self) {
    if (!self) return nullptr;
    return &self->field_72C;
}

// 74E180
void GameEntity_PlaceInWorldThunk(GameEntity* self, s32 arg1, s32 arg2, s32 arg3) {
    exe::GameEntity_PlaceInWorld(self, arg1, arg2, arg3);
}

// 74E190
s32 SensorCategory_Air() {
    return 0;
}

// 74E1D0
bool function_74E1D0() {
    return true;
}

// 74E2B0
s32 ReconPlaneClass_ReconCategory11() {
    return 11;
}

// 74E340
s32 LargeReconPlaneClass_ReconCategory11() {
    return 11;
}

// 74E4C0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_74E4C0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, game::exe::fn::planes::BSP_PlaneUnitInstance_Destruct, game::exe::fn::shared::fn_74E4C0 + 0x8);  // PlaneUnitInstance_Destruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at74E4D8;
    word8 = esi;
    enter(c, entry - 8, game::exe::fn::crt::free, game::exe::fn::shared::fn_74E4C0 + 0x15);  // _free_00bf6989
at74E4D8:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 74EDA0
SessionMessage* function_74EDA0(SessionMessage* self, u32 arg1) {
    self->vtable = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 751240
s32 STL_inst_751240(s32 arg1, s32 arg2, s32 arg3) {
    if (arg1 != arg2) {
        do {
            arg2 -= 24;
            arg3 -= 24;
            exe::function_A53330(arg3, arg2);
            exe::function_A53330(arg3 + 12, arg2 + 12);
        } while (arg2 != arg1);
    }
    return arg3;
}

// 7519D0
Metric* metric_int_data_deleting_dtor(Metric* self, u32 arg1) {
    self->field_0 = kTable_ZMemoryPooledObject_iostdnet;
    if (arg1 & 1) exe::function_A51E70(self);
    return self;
}

// 7519F0
Metric* metric_bool_data_deleting_dtor(Metric* self, u32 arg1) {
    self->field_0 = kTable_ZMemoryPooledObject_iostdnet;
    if (arg1 & 1) exe::function_A51E70(self);
    return self;
}

// 751A80
void STL_inst_751A80(s32 i, s32 arg2, s32 arg3) {
    const s32 value = arg3 + 12;
    for (; i != arg2; i += 24) {
        exe::function_A53330(i, arg3);
        exe::function_A53330(i + 12, value);
    }
}

// 751B10
void STL_inst_751B10(s32 arg1, s32 arg2, s32 arg3) {
    exe::STL_inst(arg1, arg2, arg3);
}

// 7522A0
IHashable_iostdnet* STL_inst_7522A0(s32 value, s32 extra, IHashable_iostdnet* iHashable_iostdnet, u32, u32, u32) {
    for (;;) {
        if (value == extra) return iHashable_iostdnet;
        if (iHashable_iostdnet) {
            exe::function_A529D0(iHashable_iostdnet, value);
            exe::function_A529D0(advance(iHashable_iostdnet, 12), value + 12);
        }
        iHashable_iostdnet = advance(iHashable_iostdnet, 24);
        value += 24;
    }
}

// 752970
void STL_inst_752970(IHashable_iostdnet* self, s32 extra, s32 arg1, u32, u32, u32) {
    for (;;) {
        if (extra == 0) return;
        if (self) {
            exe::function_A529D0(self, arg1);
            exe::function_A529D0(advance(self, 12), arg1 + 12);
        }
        --extra;
        self = advance(self, 24);
    }
}

// 752C00
void SessionMessage_METRICSSESSION_Write(SessionMessage* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->kind, 8);
    exe::BitCursor_WriteOwnedString(bitCursor, &self->name);
}

// 752C30
void SessionMessage_METRICSSESSION_Read(SessionMessage* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->kind, 8);
    exe::BitCursor_ReadOwnedString(bitCursor, &self->name);
}

// 752CE0
s32 STL_inst_752CE0(u32 value, s32 arg1, s32 arg2, s32 arg3) {
    exe::STL_inst_752970(arg1, arg2, arg3, value, arg3, value & 0xFFFFFF00u);
    return arg1 + arg2 * 24;
}

// 754E60
Object_14* STL_inst_754E60(s32 arg1, s32 arg2, s32 arg3, Object_13* object, s32 arg5) {
    auto* allocate2 = as<Object_14>(allocate(36u));
    if (!allocate2) return allocate2;
    allocate2->field_0 = arg1;
    allocate2->field_4 = arg2;
    allocate2->field_8 = arg3;
    allocate2->field_C = object->field_0;
    exe::STL_inst_754380(&allocate2->field_10, &object->field_4);
    allocate2->field_20 = u8(arg5);
    allocate2->field_21 = 0;
    return allocate2;
}

// ---- functions whose arguments come in registers
void enter_74D710(Cpu& c) { enterPrivate(c, 0, [&] { return SessionMessage_GRNDVEHICLE_CREATE_CreateEntity(incoming<SessionMessage*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::function_74D210), "lanec_shared", "function_74D210", GAME_MEMBER(function_74D210)},
    {s32(game::exe::fn::network::BSP_SessionMessage_GRNDVEHICLE_CREATE_CreateEnti), "lanec_shared", "SessionMessage_GRNDVEHICLE_CREATE_CreateEntity", enter_74D710},
    {EXE_ROW(fn::shared::function_74DD40), "lanec_shared", "function_74DD40", GAME_STDCALL(function_74DD40)},
    {EXE_ROW(fn::shared::SensorCategory_SurfaceLandVehicle), "lanec_shared", "SensorCategory_SurfaceLandVehicle", GAME_STDCALL(SensorCategory_SurfaceLandVehicle)},
    {EXE_ROW(fn::shared::LandVehicle_InLocalObjectiveSet), "lanec_shared", "LandVehicle_InLocalObjectiveSet", GAME_MEMBER(LandVehicle_InLocalObjectiveSet)},
    {EXE_ROW(fn::shared::plane_observer), "lanec_shared", "plane_observer", GAME_MEMBER(plane_observer)},
    {EXE_ROW(fn::shared::GameEntity_PlaceInWorldThunk), "lanec_shared", "GameEntity_PlaceInWorldThunk", GAME_MEMBER(GameEntity_PlaceInWorldThunk)},
    {EXE_ROW(fn::shared::SensorCategory_Air), "lanec_shared", "SensorCategory_Air", GAME_STDCALL(SensorCategory_Air)},
    {EXE_ROW(fn::shared::function_74E1D0), "lanec_shared", "function_74E1D0", GAME_STDCALL(function_74E1D0)},
    {EXE_ROW(fn::shared::ReconPlaneClass_ReconCategory11), "lanec_shared", "ReconPlaneClass_ReconCategory11", GAME_STDCALL(ReconPlaneClass_ReconCategory11)},
    {EXE_ROW(fn::shared::LargeReconPlaneClass_ReconCategory11), "lanec_shared", "LargeReconPlaneClass_ReconCategory11", GAME_STDCALL(LargeReconPlaneClass_ReconCategory11)},
    {s32(game::exe::fn::shared::fn_74E4C0), "lanec_shared", "sub_74E4C0", enter_74E4C0},
    {EXE_ROW(fn::shared::function_74EDA0), "lanec_shared", "function_74EDA0", GAME_MEMBER(function_74EDA0)},
    {EXE_ROW(fn::other::STL_inst_00751240), "lanec_shared", "STL_inst_751240", GAME_CDECL(STL_inst_751240)},
    {EXE_ROW(fn::shared::metric_int_data_deleting_dtor), "lanec_shared", "metric_int_data_deleting_dtor", GAME_MEMBER(metric_int_data_deleting_dtor)},
    {EXE_ROW(fn::shared::metric_bool_data_deleting_dtor), "lanec_shared", "metric_bool_data_deleting_dtor", GAME_MEMBER(metric_bool_data_deleting_dtor)},
    {EXE_ROW(fn::other::STL_inst_00751a80), "lanec_shared", "STL_inst_751A80", GAME_CDECL(STL_inst_751A80)},
    {EXE_ROW(fn::shared::STL_inst_751B10), "lanec_shared", "STL_inst_751B10", GAME_CDECL(STL_inst_751B10)},
    {EXE_ROW(fn::other::STL_inst_007522a0), "lanec_shared", "STL_inst_7522A0", GAME_REGISTERS(STL_inst_7522A0)},
    {EXE_ROW(fn::other::STL_inst_00752970), "lanec_shared", "STL_inst_752970", GAME_REGISTERS(STL_inst_752970)},
    {EXE_ROW(fn::shared::SessionMessage_METRICSSESSION_Write), "lanec_shared", "SessionMessage_METRICSSESSION_Write", GAME_MEMBER(SessionMessage_METRICSSESSION_Write)},
    {EXE_ROW(fn::shared::SessionMessage_METRICSSESSION_Read), "lanec_shared", "SessionMessage_METRICSSESSION_Read", GAME_MEMBER(SessionMessage_METRICSSESSION_Read)},
    {EXE_ROW(fn::other::STL_inst_00752ce0), "lanec_shared", "STL_inst_752CE0", GAME_MEMBER(STL_inst_752CE0)},
    {EXE_ROW(fn::shared::STL_inst_754E60), "lanec_shared", "STL_inst_754E60", GAME_STDCALL(STL_inst_754E60)},
};
extern "C" const x32::Fn k3a_00751240 = GAME_CDECL(STL_inst_751240); extern "C" void k3_00751240(x32::Cpu& c) { k3a_00751240(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00751A80 = GAME_CDECL(STL_inst_751A80); extern "C" void k3_00751A80(x32::Cpu& c) { k3a_00751A80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007522A0 = GAME_REGISTERS(STL_inst_7522A0); extern "C" void k3_007522A0(x32::Cpu& c) { k3a_007522A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00752970 = GAME_REGISTERS(STL_inst_752970); extern "C" void k3_00752970(x32::Cpu& c) { k3a_00752970(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00752CE0 = GAME_MEMBER(STL_inst_752CE0); extern "C" void k3_00752CE0(x32::Cpu& c) { k3a_00752CE0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
