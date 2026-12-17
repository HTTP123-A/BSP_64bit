// xsave7db430e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsave7db430e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsave7db430e {
namespace {
// 7DB430
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list); moved to tools/_retired/laneF_gen
void enter_7DB430(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    push(c, esi);
    push(c, edi);
    edi = memory<u32>(esp + 0xC);
    esi = ecx;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 5;
    ecx = esi + 0x18;
    memory<u32>(eax + 4) = ecx;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::rdata::rdata_D06864;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x10);
    ecx = edi;
    enter(c, esp, eax, game::exe::fn::render::BSP_PlaneFlightController_LoadFromArchive + 0x34);
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 5;
    ecx = esi + 0x24;
    memory<u32>(eax + 4) = ecx;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::Om;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x10);
    ecx = edi;
    enter(c, esp, eax, game::exe::fn::render::BSP_PlaneFlightController_LoadFromArchive + 0x60);
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 3;
    ecx = esi + 4;
    memory<u32>(eax + 4) = ecx;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::Turbo;  // "Turbo"
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x10);
    ecx = edi;
    enter(c, esp, eax, game::exe::fn::render::BSP_PlaneFlightController_LoadFromArchive + 0x8C);
    ecx = esi;
    enter(c, esp, game::exe::fn::planes::refreshLocal, game::exe::fn::render::BSP_PlaneFlightController_LoadFromArchive + 0x93);  // PlaneFlightController_RefreshBodyFrame
    ecx = esi;
    enter(c, esp, game::exe::fn::planes::toWorldVelocity, game::exe::fn::render::BSP_PlaneFlightController_LoadFromArchive + 0x9A);  // PlaneFlightController_BodyToWorldVelocity
    edi = pop(c);
    esi = pop(c);
    c.esp = esp + 8; return;
}

// 7DE880
void ActuatorChannel_LoadFromArchive(ActuatorChannel* self, s32 arg1, s32 arg2, Object_4* object) {
    ArchiveReaderRef& archiveReaderRef = argumentObject<ArchiveReaderRef>(1);
    callVirtual(archiveReaderRef.field_8.get(), 4, {0, kText_targst, 3, &self->opening});
    callVirtual(archiveReaderRef.field_8.get(), 4, {0, kText_curst, 2, &self->position});
    exe::ArchiveReaderRef_Destroy(&archiveReaderRef);
}

// 7DE900
void ActuatorChannel_SaveToArchive(ActuatorChannel* self, s32 arg1, s32 arg2, Object_6* object) {
    ArchiveWriterRef& archiveWriterRef = argumentObject<ArchiveWriterRef>(1);
    callVirtual(archiveWriterRef.field_8.get(), 3, {0, kText_targst, 3, self->opening});
    callVirtual(archiveWriterRef.field_8.get(), 3, {0, kText_curst, 2, self->position});
    exe::ArchiveWriterRef_Destroy(&archiveWriterRef);
}

// 7DEA60
void ActuatorBlock_LoadFromArchive(ActuatorBlock* self, s32 arg1, s32 arg2, Object_4* object) {
    ArchiveReaderRef& archiveReaderRef = argumentObject<ArchiveReaderRef>(1);
    auto* p = &self->field_7C;
    callVirtual(archiveReaderRef.field_8.get(), 4, {0, kText_animFrame, 2, p});
    Object_9 local{};
    exe::ArchiveReaderRef_Open(&archiveReaderRef, &local, 0, kText_gears);
    exe::ActuatorChannel_LoadFromArchive(&self->field_28, local.field_0, local.field_4, local.field_8);
    exe::ArchiveReaderRef_Open(&archiveReaderRef, &local, 0, kText_wings);
    exe::ActuatorChannel_LoadFromArchive(&self->field_44, local.field_0, local.field_4, local.field_8);
    exe::ArchiveReaderRef_Open(&archiveReaderRef, &local, 0, kText_baydoor);
    exe::ActuatorChannel_LoadFromArchive(&self->field_60, local.field_0, local.field_4, local.field_8);
    *p = -1.0f;
    exe::ActuatorBlock_PushPartAnimFrame(self);
    exe::ArchiveReaderRef_Destroy(&archiveReaderRef);
}

// 7DEB70
void ActuatorBlock_SaveToArchive(ActuatorBlock* self, s32 arg1, s32 arg2, Object_6* object) {
    ArchiveWriterRef& archiveWriterRef = argumentObject<ArchiveWriterRef>(1);
    callVirtual(archiveWriterRef.field_8.get(), 3, {0, kText_animFrame, 2, self->field_7C});
    Object_10 local{};
    exe::ArchiveWriterRef_Open(&archiveWriterRef, &local, 0, kText_gears);
    exe::ActuatorChannel_SaveToArchive(&self->field_28, local.field_0, local.field_4, local.field_8);
    exe::ArchiveWriterRef_Open(&archiveWriterRef, &local, 0, kText_wings);
    exe::ActuatorChannel_SaveToArchive(&self->field_44, local.field_0, local.field_4, local.field_8);
    exe::ArchiveWriterRef_Open(&archiveWriterRef, &local, 0, kText_baydoor);
    exe::ActuatorChannel_SaveToArchive(&self->field_60, local.field_0, local.field_4, local.field_8);
    exe::ArchiveWriterRef_Destroy(&archiveWriterRef);
}

// 7E0740
void PlaneLerpValue_LoadFromArchive(PlaneLerpValue* self, s32 arg1, s32 arg2, Object_4* object) {
    ArchiveReaderRef& archiveReaderRef = argumentObject<ArchiveReaderRef>(1);
    callVirtual(archiveReaderRef.field_8.get(), 4, {0, kText_currentValue, 2, self});
    callVirtual(archiveReaderRef.field_8.get(), 4, {0, kText_rate, 2, &self->field_4});
    callVirtual(archiveReaderRef.field_8.get(), 4, {0, kText_targetValue, 2, &self->field_8});
    exe::ArchiveReaderRef_Destroy(&archiveReaderRef);
}

// 7E07E0
void PlaneLerpValue_SaveToArchive(PlaneLerpValue* self, s32 arg1, s32 arg2, Object_6* object) {
    ArchiveWriterRef& archiveWriterRef = argumentObject<ArchiveWriterRef>(1);
    callVirtual(archiveWriterRef.field_8.get(), 3, {0, kText_currentValue, 2, self->field_0});
    callVirtual(archiveWriterRef.field_8.get(), 3, {0, kText_rate, 2, self->field_4});
    callVirtual(archiveWriterRef.field_8.get(), 3, {0, kText_targetValue, 2, self->field_8});
    exe::ArchiveWriterRef_Destroy(&archiveWriterRef);
}

// 7E08B0
void PlaneLerpPair_LoadFromArchive(PlaneLerpPair* self, s32 arg1, s32 arg2, Object_4* object) {
    ArchiveReaderRef& archiveReaderRef = argumentObject<ArchiveReaderRef>(1);
    Object_9 local{};
    exe::ArchiveReaderRef_Open(&archiveReaderRef, &local, 0, kText_volume);
    exe::PlaneLerpValue_LoadFromArchive(&self->field_20, local.field_0, local.field_4, local.field_8);
    exe::ArchiveReaderRef_Open(&archiveReaderRef, &local, 0, kText_pitch);
    exe::PlaneLerpValue_LoadFromArchive(&self->field_14, local.field_0, local.field_4, local.field_8);
    exe::ArchiveReaderRef_Destroy(&archiveReaderRef);
}

// 7E0960
void PlaneLerpPair_SaveToArchive(PlaneLerpPair* self, s32 arg1, s32 arg2, Object_6* object) {
    ArchiveWriterRef& archiveWriterRef = argumentObject<ArchiveWriterRef>(1);
    Object_10 local{};
    exe::ArchiveWriterRef_Open(&archiveWriterRef, &local, 0, kText_volume);
    exe::PlaneLerpValue_SaveToArchive(&self->field_20, local.field_0, local.field_4, local.field_8);
    exe::ArchiveWriterRef_Open(&archiveWriterRef, &local, 0, kText_pitch);
    exe::PlaneLerpValue_SaveToArchive(&self->field_14, local.field_0, local.field_4, local.field_8);
    exe::ArchiveWriterRef_Destroy(&archiveWriterRef);
}

// 7E0A10
void PlaneTimedFlag_LoadFromArchive(PlaneTimedFlag* self, s32 arg1, s32 arg2, Object_4* object) {
    ArchiveReaderRef& archiveReaderRef = argumentObject<ArchiveReaderRef>(1);
    callVirtual(archiveReaderRef.field_8.get(), 4, {0, kText_value, 3, &self->field_4});
    callVirtual(archiveReaderRef.field_8.get(), 4, {0, kText_timeOut, 2, self});
    callVirtual(archiveReaderRef.field_8.get(), 4, {0, kText_timer, 2, &self->field_8});
    exe::ArchiveReaderRef_Destroy(&archiveReaderRef);
}

// 7E0AB0
void PlaneTimedFlag_SaveToArchive(PlaneTimedFlag* self, s32 arg1, s32 arg2, Object_6* object) {
    ArchiveWriterRef& archiveWriterRef = argumentObject<ArchiveWriterRef>(1);
    callVirtual(archiveWriterRef.field_8.get(), 3, {0, kText_value, 3, self->field_4});
    callVirtual(archiveWriterRef.field_8.get(), 3, {0, kText_timeOut, 2, self->field_0});
    callVirtual(archiveWriterRef.field_8.get(), 3, {0, kText_timer, 2, self->field_8});
    exe::ArchiveWriterRef_Destroy(&archiveWriterRef);
}

// 7E0B80
void PlaneStateBlock_LoadFromArchive(PlaneStateBlock* self, s32 arg1, s32 arg2, Object_4* object) {
    ArchiveReaderRef& archiveReaderRef = argumentObject<ArchiveReaderRef>(1);
    callVirtual(archiveReaderRef.field_8.get(), 4, {0, kText_running, 3, &self->field_14});
    Object_9 local{};
    exe::ArchiveReaderRef_Open(&archiveReaderRef, &local, 0, kText_flying);
    exe::PlaneTimedFlag_LoadFromArchive(&self->field_24, local.field_0, local.field_4, local.field_8);
    callVirtual(archiveReaderRef.field_8.get(), 4, {0, kText_RPM, 2, &self->field_30});
    callVirtual(archiveReaderRef.field_8.get(), 4, {0, kText_startStopTimer, 2, &self->field_40});
    exe::ArchiveReaderRef_Open(&archiveReaderRef, &local, 0, kText_runningSound);
    exe::PlaneLerpPair_LoadFromArchive(&self->field_48, local.field_0, local.field_4, local.field_8);
    exe::ArchiveReaderRef_Open(&archiveReaderRef, &local, 0, kText_deadmeatSound);
    exe::PlaneLerpPair_LoadFromArchive(&self->field_74, local.field_0, local.field_4, local.field_8);
    exe::ArchiveReaderRef_Open(&archiveReaderRef, &local, 0, kText_windSound);
    exe::PlaneLerpPair_LoadFromArchive(&self->field_A0, local.field_0, local.field_4, local.field_8);
    exe::ArchiveReaderRef_Open(&archiveReaderRef, &local, 0, kText_fallSound);
    exe::PlaneLerpPair_LoadFromArchive(&self->field_CC, local.field_0, local.field_4, local.field_8);
    callVirtual(archiveReaderRef.field_8.get(), 1, {0, kText_engines});
    callVirtual(archiveReaderRef.field_8.get(), 2);
    exe::ArchiveReaderRef_Destroy(&archiveReaderRef);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_PlaneFlightController_LoadFromArchive), "auto_save", "PlaneFlightController_LoadFromArchive", enter_7DB430},
    {EXE_ROW(fn::models::BSP_ActuatorChannel_LoadFromArchive), "auto_save", "ActuatorChannel_LoadFromArchive", GAME_MEMBER(ActuatorChannel_LoadFromArchive)},
    {EXE_ROW(fn::models::BSP_ActuatorChannel_SaveToArchive), "auto_save", "ActuatorChannel_SaveToArchive", GAME_MEMBER(ActuatorChannel_SaveToArchive)},
    {EXE_ROW(fn::models::BSP_ActuatorBlock_LoadFromArchive), "auto_save", "ActuatorBlock_LoadFromArchive", GAME_MEMBER(ActuatorBlock_LoadFromArchive)},
    {EXE_ROW(fn::models::BSP_ActuatorBlock_SaveToArchive), "auto_save", "ActuatorBlock_SaveToArchive", GAME_MEMBER(ActuatorBlock_SaveToArchive)},
    {EXE_ROW(fn::planes::BSP_PlaneLerpValue_LoadFromArchive), "auto_save", "PlaneLerpValue_LoadFromArchive", GAME_MEMBER(PlaneLerpValue_LoadFromArchive)},
    {EXE_ROW(fn::planes::BSP_PlaneLerpValue_SaveToArchive), "auto_save", "PlaneLerpValue_SaveToArchive", GAME_MEMBER(PlaneLerpValue_SaveToArchive)},
    {EXE_ROW(fn::planes::BSP_PlaneLerpPair_LoadFromArchive), "auto_save", "PlaneLerpPair_LoadFromArchive", GAME_MEMBER(PlaneLerpPair_LoadFromArchive)},
    {EXE_ROW(fn::planes::BSP_PlaneLerpPair_SaveToArchive), "auto_save", "PlaneLerpPair_SaveToArchive", GAME_MEMBER(PlaneLerpPair_SaveToArchive)},
    {EXE_ROW(fn::planes::BSP_PlaneTimedFlag_LoadFromArchive), "auto_save", "PlaneTimedFlag_LoadFromArchive", GAME_MEMBER(PlaneTimedFlag_LoadFromArchive)},
    {EXE_ROW(fn::planes::BSP_PlaneTimedFlag_SaveToArchive), "auto_save", "PlaneTimedFlag_SaveToArchive", GAME_MEMBER(PlaneTimedFlag_SaveToArchive)},
    {EXE_ROW(fn::planes::BSP_PlaneStateBlock_LoadFromArchive), "auto_save", "PlaneStateBlock_LoadFromArchive", GAME_MEMBER(PlaneStateBlock_LoadFromArchive)},
};
extern "C" const x32::Fn k3a_007DE880 = GAME_MEMBER(ActuatorChannel_LoadFromArchive); extern "C" void k3_007DE880(x32::Cpu& c) { k3a_007DE880(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007DE900 = GAME_MEMBER(ActuatorChannel_SaveToArchive); extern "C" void k3_007DE900(x32::Cpu& c) { k3a_007DE900(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007E0740 = GAME_MEMBER(PlaneLerpValue_LoadFromArchive); extern "C" void k3_007E0740(x32::Cpu& c) { k3a_007E0740(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007E07E0 = GAME_MEMBER(PlaneLerpValue_SaveToArchive); extern "C" void k3_007E07E0(x32::Cpu& c) { k3a_007E07E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007E08B0 = GAME_MEMBER(PlaneLerpPair_LoadFromArchive); extern "C" void k3_007E08B0(x32::Cpu& c) { k3a_007E08B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007E0960 = GAME_MEMBER(PlaneLerpPair_SaveToArchive); extern "C" void k3_007E0960(x32::Cpu& c) { k3a_007E0960(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007E0A10 = GAME_MEMBER(PlaneTimedFlag_LoadFromArchive); extern "C" void k3_007E0A10(x32::Cpu& c) { k3a_007E0A10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007E0AB0 = GAME_MEMBER(PlaneTimedFlag_SaveToArchive); extern "C" void k3_007E0AB0(x32::Cpu& c) { k3a_007E0AB0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
