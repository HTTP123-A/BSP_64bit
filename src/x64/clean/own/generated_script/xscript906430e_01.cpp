// xscript906430e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript906430e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript906430e {
namespace {
// 906430
void MissionResult_CallNamedScript(MissionResult* self) {
    auto* p = &self->field_147C;
    if (self->field_147C != 0) exe::MissionLuaHost_CallNamedThreadSafe(g_E188A8->missionLuaHost_1A08, 0, p, 0, 0, -1);
}

// 90C480
s32 write_extended_mission_score(BSP* self, Object_4* object) {
    callVirtual(object, 1, {0, kText_sum});
    exe::MissionScoreRecord_WriteArchive(self, object);
    callVirtual(object, 2);
    return callVirtual<s32>(object, 3, {0, kText_count, 1, self->field_284});
}

// 91CC70
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3), kept below: still called in this file
void enter_91CC70(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    push(c, esi);
    esi = memory<u32>(esp + 8);
    edx = memory<u32>(esi);
    push(c, edi);
    edi = ecx;
    ecx = game::exe::var::text::sum;  // "sum"
    eax = 0;
    push(c, ecx);
    push(c, eax);
    eax = memory<u32>(edx + 4);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::script::read_extended_mission_score + 0x1A);
    push(c, esi);
    ecx = edi;
    enter(c, esp, game::exe::fn::script::BSP_MissionScoreRecord_ReadArchive, game::exe::fn::script::read_extended_mission_score + 0x22);  // MissionScoreRecord_ReadArchive
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 8);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::script::read_extended_mission_score + 0x2B);
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 1;
    edi += 0x284u;
    memory<u32>(eax + 4) = edi;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::count;  // "count"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x10);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::script::read_extended_mission_score + 0x5A);
    edi = pop(c);
    esi = pop(c);
    c.esp = esp + 8; return;
}


// 9222E0
void WatchRegistryRemove(BSP* self, s32 arg1, char* to) {
    String& string = argumentObject<String>(1);
    exe::function_5FE8B0(&self->order, &string);
    string.destroy();
}

// 922DE0
BSP* SpawnDescriptorCopy(BSP* self, Object_7* object) {
    self->model = kTable_BSP;
    const s32 value_4 = object->field_4;
    self->order = value_4;
    if (value_4 == 1) {
        self->scenePropertyBag_8.address = addressOf(exe::ScenePropertyBag_Clone(object->scenePropertyBag_8));
        return self;
    }
    if (value_4 != 2 && value_4 == 3) self->scenePropertyBag_8.address = object->scenePropertyBag_8.address;
    return self;
}

// 922E50
void SpawnDescriptorDestruct(BSP* self) {
    self->model = kTable_BSP;
    if (self->order == 1) {
        auto* scenePropertyBag_8 = self->scenePropertyBag_8.get();
        if (scenePropertyBag_8) callVirtual(scenePropertyBag_8, 0, {1});
    }
    if (self->order == 2) {
        auto* scenePropertyBag_82 = self->scenePropertyBag_8.get();
        if (scenePropertyBag_82) callVirtual(scenePropertyBag_82, 0, {1});
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::BSP_MissionResult_CallNamedScript), "auto_script", "MissionResult_CallNamedScript", GAME_MEMBER(MissionResult_CallNamedScript)},
    {EXE_ROW(fn::script::write_extended_mission_score), "auto_script", "write_extended_mission_score", GAME_MEMBER(write_extended_mission_score)},
    {EXE_ROW(fn::script::read_extended_mission_score), "auto_script", "read_extended_mission_score", enter_91CC70},
    {EXE_ROW(fn::other::BSP_WatchRegistryRemove), "auto_script", "WatchRegistryRemove", GAME_MEMBER(WatchRegistryRemove)},
    {EXE_ROW(fn::script::BSP_SpawnDescriptorCopy), "auto_script", "SpawnDescriptorCopy", GAME_MEMBER(SpawnDescriptorCopy)},
    {EXE_ROW(fn::script::SpawnDescriptorDestruct), "auto_script", "SpawnDescriptorDestruct", GAME_MEMBER(SpawnDescriptorDestruct)},
};
extern "C" const x32::Fn k3a_00906430 = GAME_MEMBER(MissionResult_CallNamedScript); extern "C" void k3_00906430(x32::Cpu& c) { k3a_00906430(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009222E0 = GAME_MEMBER(WatchRegistryRemove); extern "C" void k3_009222E0(x32::Cpu& c) { k3a_009222E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00922DE0 = GAME_MEMBER(SpawnDescriptorCopy); extern "C" void k3_00922DE0(x32::Cpu& c) { k3a_00922DE0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
