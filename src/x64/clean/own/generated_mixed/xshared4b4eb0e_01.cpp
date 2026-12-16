// xshared4b4eb0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared4b4eb0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xshared4b4eb0e {
namespace {
// 4B4EB0
void Singleton00E19A64_DestructBase(Singleton00E19A64* self) {
    g_E19A64 = 0;
    self->field_0 = kText_A;
}

// 4B4ED0
void Singleton00F8998C_DestructBase(Singleton00F8998C* self) {
    g_F8998C = 0;
    self->field_0 = kText_A;
}

// 4B4FE0
s32 function_4B4FE0() {
    return g_F871B4;
}

// 4B6580
s32 opaque_word_at_04(BSP* self) {
    return self->order;
}

// 4B7A00
void FrameJobOwner_UnwindBase(FrameJobOwner* self) {
    g_109CF08 = 0;
    self->field_0 = kText_A;
}

// 4B7EC0
ParentList* ParentList_InitializeRawHeaderStorage(ParentList* self) {
    self->field_0 = 0;
    self->field_4 = 0;
    self->field_8 = 0;
    return self;
}

// 4B7EF0
void ObserverLink_DestroyBase(ObserverLink* self) {
    self->field_0 = kTable_ObserverHandle;
    auto* object = self->object.get();
    if (object) exe::Observer_UnregisterPair(object, self);
    exe::CallbackOwner_Destroy(self);
}

// 4BCA80
void ControlledListener_Publish(ControlledListener* self) {
    g_E188DC.address = addressOf(self);
    exe::RenderResources_SetListenerHandle(g_F8D39C, self);
}

// 4BD080
Object_10* CG_scalar_deleting_dtor_004c10b0_Adjustor4(RenderWorldViewJob* self, u32 arg1) {
    auto* object = as<Object_10>(advance(self, -4));
    auto* p = !object ? nullptr : &object->field_4;
    g_E18AD8 = 0;
    *p = kText_A;
    if (arg1 & 1) exe::free(object);
    return object;
}

// 4BD0B0
Object_12* CG_scalar_deleting_dtor_004c10f0_Adjustor4(RenderCameraUpdateJob* self, u32 arg1) {
    auto* object = as<Object_12>(advance(self, -4));
    auto* p = !object ? nullptr : &object->field_4;
    g_E18ADC = 0;
    *p = kText_A;
    if (arg1 & 1) exe::free(object);
    return object;
}

// 4BD350
void thunk_BSP_ObserverLink_DestroyBase(ObserverLink* self) {
    exe::ObserverLink_DestroyBase(self);
}

// 4BF9A0
GameSingleton* GameSingleton_00e19a64_ConstructBase(GameSingleton* self) {
    self->field_0 = kTable_GameSingleton;
    self->field_44 = 0;
    exe::LuaMW_RunInitScriptOnce(self);
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::mixed::Singleton00E19A64_DestructBase), "auto_mixed", "Singleton00E19A64_DestructBase", GAME_MEMBER(Singleton00E19A64_DestructBase)},
    {EXE_ROW(fn::mixed::Singleton00F8998C_DestructBase), "auto_mixed", "Singleton00F8998C_DestructBase", GAME_MEMBER(Singleton00F8998C_DestructBase)},
    {EXE_ROW(fn::mixed::function_4B4FE0), "auto_mixed", "function_4B4FE0", GAME_STDCALL(function_4B4FE0)},
    {EXE_ROW(fn::mixed::opaque_word_at_04), "auto_mixed", "opaque_word_at_04", GAME_MEMBER(opaque_word_at_04)},
    {EXE_ROW(fn::mixed::FrameJobOwner_UnwindBase), "auto_mixed", "FrameJobOwner_UnwindBase", GAME_MEMBER(FrameJobOwner_UnwindBase)},
    {EXE_ROW(fn::app::BSP_ParentList_InitializeRawHeaderStorage), "auto_mixed", "ParentList_InitializeRawHeaderStorage", GAME_MEMBER(ParentList_InitializeRawHeaderStorage)},
    {EXE_ROW(fn::mission::endLink), "auto_mixed", "ObserverLink_DestroyBase", GAME_MEMBER(ObserverLink_DestroyBase)},
    {EXE_ROW(fn::shipUnit::endControl), "auto_mixed", "ControlledListener_Publish", GAME_MEMBER(ControlledListener_Publish)},
    {EXE_ROW(fn::mixed::CG_scalar_deleting_dtor_004c10b0_Adjustor4), "auto_mixed", "CG_scalar_deleting_dtor_004c10b0_Adjustor4", GAME_MEMBER(CG_scalar_deleting_dtor_004c10b0_Adjustor4)},
    {EXE_ROW(fn::mixed::CG_scalar_deleting_dtor_004c10f0_Adjustor4), "auto_mixed", "CG_scalar_deleting_dtor_004c10f0_Adjustor4", GAME_MEMBER(CG_scalar_deleting_dtor_004c10f0_Adjustor4)},
    {EXE_ROW(fn::other::thunk_BSP_ObserverLink_DestroyBase_004bd350), "auto_mixed", "thunk_BSP_ObserverLink_DestroyBase", GAME_MEMBER(thunk_BSP_ObserverLink_DestroyBase)},
    {EXE_ROW(fn::mixed::GameSingleton_00e19a64_ConstructBase), "auto_mixed", "GameSingleton_00e19a64_ConstructBase", GAME_MEMBER(GameSingleton_00e19a64_ConstructBase)},
};
extern "C" const x32::Fn k3a_004B7EF0 = GAME_MEMBER(ObserverLink_DestroyBase); extern "C" void k3_004B7EF0(x32::Cpu& c) { k3a_004B7EF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004BCA80 = GAME_MEMBER(ControlledListener_Publish); extern "C" void k3_004BCA80(x32::Cpu& c) { k3a_004BCA80(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
