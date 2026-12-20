// xships82ec10e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xships82ec10e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships82ec10e {
namespace {
// 82EC10
void ShipTrafficRecord_CopyConstructAt(ShipTrafficRecord* self, Object_2* object) {
    if (self) {
        exe::TrafficRecord_Copy(self, object);
        self->field_4C = object->field_4C;
    }
}

// 82F260
void function_82F260(ShipIdleRecord* shipIdleRecord, ShipIdleRecord* shipIdleRecord2) {
    for (; shipIdleRecord != shipIdleRecord2; shipIdleRecord += 7) exe::ShipIdleRecord_Destruct(shipIdleRecord);
}

// 82F390
void function_82F390(TrafficRecord* trafficRecord, TrafficRecord* trafficRecord2) {
    for (; trafficRecord != trafficRecord2; trafficRecord += 20) exe::TrafficRecord_Destruct(trafficRecord);
}

// 82F3C0
Object_6* function_82F3C0(Object_5* self, Object_6* object, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    checked::checkIteratorOwner(arg2, arg4);
    if (arg3 != arg5) {
        auto* result = exe::STL_UncheckedCopyIdleRecords(arg5, self->shipIdleRecord_8, arg3);
        auto* shipIdleRecord_8 = self->shipIdleRecord_8.get();
        for (auto* shipIdleRecord = result; shipIdleRecord != shipIdleRecord_8; shipIdleRecord += 7) {
            exe::ShipIdleRecord_Destruct(shipIdleRecord);
        }
        self->shipIdleRecord_8.address = addressOf(result);
    }
    object->field_0 = arg2;
    object->field_4 = arg3;
    return object;
}

// 82F440
s32 function_82F440(u32 value, s32 arg1, s32 arg2, s32 arg3) {
    exe::STL_UninitializedFillNTrafficRecords(arg1, arg2, arg3, value, arg3, value & 0xFFFFFF00u);
    return arg2 * 80 + arg1;
}

// 82F4E0
Object_8* function_82F4E0(Object_7* self, Object_8* object, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    checked::checkIteratorOwner(arg2, arg4);
    if (arg3 != arg5) {
        auto* result = exe::STL_UncheckedCopyTrafficRecords(arg5, self->trafficRecord_8, arg3);
        auto* trafficRecord_8 = self->trafficRecord_8.get();
        for (auto* trafficRecord = result; trafficRecord != trafficRecord_8; trafficRecord += 20) {
            exe::TrafficRecord_Destruct(trafficRecord);
        }
        self->trafficRecord_8.address = addressOf(result);
    }
    object->field_0 = arg2;
    object->field_4 = arg3;
    return object;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::ShipTrafficRecord_CopyConstructAt), "auto_ships", "ShipTrafficRecord_CopyConstructAt", GAME_REGISTERS(ShipTrafficRecord_CopyConstructAt)},
    {EXE_ROW(fn::ships::fn_82F260), "auto_ships", "function_82F260", GAME_STDCALL(function_82F260)},
    {EXE_ROW(fn::ships::fn_82F390), "auto_ships", "function_82F390", GAME_STDCALL(function_82F390)},
    {EXE_ROW(fn::ships::fn_82F3C0), "auto_ships", "function_82F3C0", GAME_MEMBER(function_82F3C0)},
    {EXE_ROW(fn::ships::fn_82F440), "auto_ships", "function_82F440", GAME_MEMBER(function_82F440)},
    {EXE_ROW(fn::ships::fn_82F4E0), "auto_ships", "function_82F4E0", GAME_MEMBER(function_82F4E0)},
};
extern "C" const x32::Fn k3a_0082F260 = GAME_STDCALL(function_82F260); extern "C" void k3_0082F260(x32::Cpu& c) { k3a_0082F260(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0082F390 = GAME_STDCALL(function_82F390); extern "C" void k3_0082F390(x32::Cpu& c) { k3a_0082F390(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0082F3C0 = GAME_MEMBER(function_82F3C0); extern "C" void k3_0082F3C0(x32::Cpu& c) { k3a_0082F3C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0082F440 = GAME_MEMBER(function_82F440); extern "C" void k3_0082F440(x32::Cpu& c) { k3a_0082F440(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0082F4E0 = GAME_MEMBER(function_82F4E0); extern "C" void k3_0082F4E0(x32::Cpu& c) { k3a_0082F4E0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
