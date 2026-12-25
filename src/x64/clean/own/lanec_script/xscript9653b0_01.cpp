// xscript9653b0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xscript9653b0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xscript9653b0 {
namespace {
// 9653B0
s32 VehicleClass_GetOrCreateFromLuaIndex(VehicleClass* self) {
    struct { LuaObject part; u8 rest[16]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    struct { LuaObject part; u8 rest[16]; } luaObject3_{};
    LuaObject& luaObject3 = luaObject3_.part;
    const bool isTable = exe::LuaObject_IsTable(exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(g_E188A8 + 6668, &luaObject3), &luaObject2, kText_VehicleClass), &luaObject, self));
    const s32 value = isTable;
    exe::LuaObject_Destruct(&luaObject3, exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Destruct(&luaObject, isTable)));
    if (u8(value) == 0) return 0;
    return exe::VehicleClass_GetOrCreate(self, 1, value);
}

// 968090
s32 EventParam_GetKind_968090() {
    return 0;
}

// 9680F0
s32 EventParam_GetKind_9680F0() {
    return 1;
}

// 968130
s32 EventParam_GetKind_968130() {
    return 2;
}

// 968170
s32 EventParam_GetKind_968170() {
    return 4;
}

// 968290
WarningManager* function_968290(WarningManager* self, u32 arg1) {
    self->periodicAccumulator = kTable_EventParam;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 9682B0
WarningManager* EventParam_ScalarDelete_9682B0(WarningManager* self, u32 arg1) {
    self->periodicAccumulator = kTable_EventParam;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 9682D0
WarningManager* EventParam_ScalarDelete_9682D0(WarningManager* self, u32 arg1) {
    self->periodicAccumulator = kTable_EventParam;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 9682F0
WarningManager* EventParam_ScalarDelete_9682F0(WarningManager* self, u32 arg1) {
    self->periodicAccumulator = kTable_EventParam;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 9687D0
// to be polished: plain form, because: jump at the end, arguments unknown
void enter_9687D0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = arg1;
    eax = memory<u32>(esi + 4);
    { const u32 result = u32(eax); zero = result == 0; }
    word8 = edi;
    edi = ecx;
    if (zero) goto at9687E9;
    ecx = memory<u32>(esi + 8);
    ecx -= eax;
    { const u32 old = u32(s32(ecx)); const u32 result = u32(u32(s32(ecx) >> 2)); ecx = result; zero = result == 0; }
    if (!zero) goto at9687EE;
at9687E9:
    enter(c, entry - 8, game::exe::fn::crt::invalidParameter, game::exe::fn::script::fn_9687D0 + 0x1E);  // LIBCRT_unmatched_00bf6713
at9687EE:
    esi = memory<u32>(esi + 4);
    eax = memory<u32>(esi);
    edx = memory<u32>(edi + 0xC);
    ecx = edi + 0xC;
    edi = word8;
    esi = word4;
    arg1 = eax;
    edx = memory<u32>(edx);
    { leaveTo(c, entry, edx); return; }
}

// 9688C0
s32 LeakSubscription_Matches(LeakSubscription* self, Object_5* object) {
    checked::checkIndex<4>(object, 0);
    if (call<bool>(u32(*self->entity.get()), &self->entity, {object->field_4->field_0})) {
        checked::checkIndex<4>(object, 1);
        if (call<bool>(u32(*self->duration.get()), &self->duration, {object->field_4->field_4})) return 1;
    }
    return 0;
}

// 9689C0
s32 RepairSubscription_Matches(RepairSubscription* self, Object_8* object) {
    checked::checkIndex<4>(object, 0);
    if (call<bool>(u32(*self->entity.get()), &self->entity, {object->field_4->field_0})) {
        checked::checkIndex<4>(object, 1);
        if (call<bool>(u32(*self->repairSetting.get()), &self->repairSetting, {object->field_4->field_4})) return 1;
    }
    return 0;
}

// 968A40
s32 ZoneSubscription_Matches(ZoneSubscription* self, Object_11* object) {
    checked::checkIndex<4>(object, 0);
    if (call<bool>(u32(*self->entity.get()), &self->entity, {object->field_4->field_0})) {
        checked::checkIndex<4>(object, 1);
        if (call<bool>(u32(*self->zoneName.get()), &self->zoneName, {object->field_4->field_4})) {
            checked::checkIndex<4>(object, 2);
            if (call<bool>(u32(*self->enter.get()), &self->enter, {object->field_4->field_8})) return 1;
        }
    }
    return 0;
}

// 968AF0
s32 EventSubscription_MatchFourParameters(CommandEventSubscription* self, Object_14* object) {
    checked::checkIndex<4>(object, 0);
    if (call<bool>(u32(*self->entity.get()), &self->entity, {object->field_4->field_0})) {
        checked::checkIndex<4>(object, 1);
        if (call<bool>(u32(*self->target.get()), &self->target, {object->field_4->field_4})) {
            checked::checkIndex<4>(object, 2);
            if (call<bool>(u32(*self->command.get()), &self->command, {object->field_4->field_8})) {
                checked::checkIndex<4>(object, 3);
                if (call<bool>(u32(*self->status.get()), &self->status, {object->field_4->field_C})) return 1;
            }
        }
    }
    return 0;
}

// 968BD0
s32 TargetSubscription_Matches(TargetSubscription* self, Object_17* object) {
    checked::checkIndex<4>(object, 0);
    if (call<bool>(u32(*self->entity.get()), &self->entity, {object->field_4->field_0})) {
        checked::checkIndex<4>(object, 1);
        if (call<bool>(u32(*self->target.get()), &self->target, {object->field_4->field_4})) return 1;
    }
    return 0;
}

// 968C50
s32 AmmoTypeSubscription_Matches(AmmoTypeSubscription* self, Object_20* object) {
    checked::checkIndex<4>(object, 0);
    if (call<bool>(u32(*self->entity.get()), &self->entity, {object->field_4->field_0})) {
        checked::checkIndex<4>(object, 1);
        if (call<bool>(u32(*self->ammoType.get()), &self->ammoType, {object->field_4->field_4})) return 1;
    }
    return 0;
}

// 968CD0
s32 StockSubscription_Matches(StockSubscription* self, Object_23* object) {
    checked::checkIndex<4>(object, 0);
    if (call<bool>(u32(*self->entity.get()), &self->entity, {object->field_4->field_0})) {
        checked::checkIndex<4>(object, 1);
        if (call<bool>(u32(*self->vehicleClass.get()), &self->vehicleClass, {object->field_4->field_4})) {
            checked::checkIndex<4>(object, 2);
            if (call<bool>(u32(*self->stock.get()), &self->stock, {object->field_4->field_8})) return 1;
        }
    }
    return 0;
}

// 968D80
s32 GuiSubscription_Matches(GuiSubscription* self, Object_26* object) {
    checked::checkIndex<4>(object, 0);
    if (call<bool>(u32(*self->guiName.get()), &self->guiName, {object->field_4->field_0})) {
        checked::checkIndex<4>(object, 1);
        if (call<bool>(u32(*self->enter.get()), &self->enter, {object->field_4->field_4})) return 1;
    }
    return 0;
}

// 968E80
s32 PlayerSubscription_Matches(PlayerSubscription* self, Object_29* object) {
    checked::checkIndex<4>(object, 0);
    if (call<bool>(u32(*self->playerIndex.get()), &self->playerIndex, {object->field_4->field_0})) {
        checked::checkIndex<4>(object, 1);
        if (call<bool>(u32(*self->event.get()), &self->event, {object->field_4->field_4})) return 1;
    }
    return 0;
}

// 968F00
s32 function_968F00(MusicOverSubscription* self, Object_32* object) {
    checked::checkIndex<4>(object, 0);
    return call<s32>(u32(*self->conditions.get()), &self->conditions, {*object->field_4.get()});
}

// 968F40
s32 ChatSubscription_Matches(ChatSubscription* self, Object_34* object) {
    checked::checkIndex<4>(object, 0);
    if (call<bool>(u32(*self->playerIndex.get()), &self->playerIndex, {object->field_4->field_0})) {
        checked::checkIndex<4>(object, 1);
        if (call<bool>(u32(*self->message.get()), &self->message, {object->field_4->field_4})) {
            checked::checkIndex<4>(object, 2);
            if (call<bool>(u32(*self->messageType.get()), &self->messageType, {object->field_4->field_8})) return 1;
        }
    }
    return 0;
}

// 969070
s32 ShipLandedSubscription_Matches(ShipLandedSubscription* self, Object_37* object) {
    checked::checkIndex<4>(object, 0);
    return call<s32>(u32(*self->entity.get()), &self->entity, {*object->field_4.get()});
}

// 96DCA0
s32 function_96DCA0() {
    return 3;
}

// 96F220
float function_96F220() {
    return 0.0f;
}

// 973B80
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_973B80(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, game::exe::fn::other::BSP_EntityWarning_Destruct, game::exe::fn::shared::fn_973B80 + 0x8);  // EntityWarning_Destruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at973B98;
    word8 = esi;
    enter(c, entry - 8, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_973B80 + 0x15);  // _free
at973B98:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::BSP_VehicleClass_GetOrCreateFromLuaIndex), "lanec_script", "VehicleClass_GetOrCreateFromLuaIndex", GAME_MEMBER(VehicleClass_GetOrCreateFromLuaIndex)},
    {EXE_ROW(fn::script::EventParam_GetKind_968090), "lanec_script", "EventParam_GetKind_968090", GAME_STDCALL(EventParam_GetKind_968090)},
    {EXE_ROW(fn::script::EventParam_GetKind_9680F0), "lanec_script", "EventParam_GetKind_9680F0", GAME_STDCALL(EventParam_GetKind_9680F0)},
    {EXE_ROW(fn::script::EventParam_GetKind_968130), "lanec_script", "EventParam_GetKind_968130", GAME_STDCALL(EventParam_GetKind_968130)},
    {EXE_ROW(fn::script::EventParam_GetKind_968170), "lanec_script", "EventParam_GetKind_968170", GAME_STDCALL(EventParam_GetKind_968170)},
    {EXE_ROW(fn::script::function_968290), "lanec_script", "function_968290", GAME_MEMBER(function_968290)},
    {EXE_ROW(fn::script::EventParam_ScalarDelete_9682B0), "lanec_script", "EventParam_ScalarDelete_9682B0", GAME_MEMBER(EventParam_ScalarDelete_9682B0)},
    {EXE_ROW(fn::script::EventParam_ScalarDelete_9682D0), "lanec_script", "EventParam_ScalarDelete_9682D0", GAME_MEMBER(EventParam_ScalarDelete_9682D0)},
    {EXE_ROW(fn::script::EventParam_ScalarDelete_9682F0), "lanec_script", "EventParam_ScalarDelete_9682F0", GAME_MEMBER(EventParam_ScalarDelete_9682F0)},
    {s32(game::exe::fn::script::fn_9687D0), "lanec_script", "sub_9687D0", enter_9687D0},
    {EXE_ROW(fn::script::LeakSubscription_Matches), "lanec_script", "LeakSubscription_Matches", GAME_MEMBER(LeakSubscription_Matches)},
    {EXE_ROW(fn::script::RepairSubscription_Matches), "lanec_script", "RepairSubscription_Matches", GAME_MEMBER(RepairSubscription_Matches)},
    {EXE_ROW(fn::script::ZoneSubscription_Matches), "lanec_script", "ZoneSubscription_Matches", GAME_MEMBER(ZoneSubscription_Matches)},
    {EXE_ROW(fn::script::EventSubscription_MatchFourParameters), "lanec_script", "EventSubscription_MatchFourParameters", GAME_MEMBER(EventSubscription_MatchFourParameters)},
    {EXE_ROW(fn::script::TargetSubscription_Matches), "lanec_script", "TargetSubscription_Matches", GAME_MEMBER(TargetSubscription_Matches)},
    {EXE_ROW(fn::script::AmmoTypeSubscription_Matches), "lanec_script", "AmmoTypeSubscription_Matches", GAME_MEMBER(AmmoTypeSubscription_Matches)},
    {EXE_ROW(fn::script::StockSubscription_Matches), "lanec_script", "StockSubscription_Matches", GAME_MEMBER(StockSubscription_Matches)},
    {EXE_ROW(fn::script::GuiSubscription_Matches), "lanec_script", "GuiSubscription_Matches", GAME_MEMBER(GuiSubscription_Matches)},
    {EXE_ROW(fn::script::PlayerSubscription_Matches), "lanec_script", "PlayerSubscription_Matches", GAME_MEMBER(PlayerSubscription_Matches)},
    {EXE_ROW(fn::script::function_968F00), "lanec_script", "function_968F00", GAME_MEMBER(function_968F00)},
    {EXE_ROW(fn::script::ChatSubscription_Matches), "lanec_script", "ChatSubscription_Matches", GAME_MEMBER(ChatSubscription_Matches)},
    {EXE_ROW(fn::script::ShipLandedSubscription_Matches), "lanec_script", "ShipLandedSubscription_Matches", GAME_MEMBER(ShipLandedSubscription_Matches)},
    {EXE_ROW(fn::script::function_96DCA0), "lanec_script", "function_96DCA0", GAME_STDCALL(function_96DCA0)},
    {EXE_ROW(fn::script::function_96F220), "lanec_script", "function_96F220", GAME_STDCALL(function_96F220)},
    {s32(game::exe::fn::shared::fn_973B80), "lanec_script", "sub_973B80", enter_973B80},
};
extern "C" const x32::Fn k3a_009653B0 = GAME_MEMBER(VehicleClass_GetOrCreateFromLuaIndex); extern "C" void k3_009653B0(x32::Cpu& c) { k3a_009653B0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
