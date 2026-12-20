// xshared7ed000e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xshared7ed000e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xshared7ed000e {
namespace {
// 7ED000
void plane_squadron_noop(u32, u32, u32, u32, u32, u32, u32, u32, u32, u32) {

}

// 7EE0E0
bool function_7EE0E0(Object_1* self, Object_2* object) {
    auto* child_4 = object->field_4.get();
    if (child_4 && callVirtual<bool>(child_4, 23, {41})) {
        const float result = callVirtualFloat(object->field_4.get(), 21);
        const float x = result + self->field_40C;
        self->field_40C = x;
        if (x > self->field_410) self->field_410 = x;
    }
    return true;
}

// 7EF450
SessionMessage* function_7EF450(SessionMessage* self, u32 arg1) {
    self->vtable = kTable_SessionMessage;
    exe::free(self->field_118);
    exe::NetEntityCreateMessage_Destruct(self);
    if (arg1 & 1) exe::free(self);
    return self;
}

// 7EF6F0
void LeaderPromotionMessage_Write(LeaderPromotionMessage* self, BitCursor* bitCursor) {
    exe::SessionMessage_WriteExtendedHeader(self, bitCursor);
    exe::BitCursor_WriteSignedDwordBits(bitCursor, self->field_1C, 3);
}

// 7F8920
s32 function_7F8920(ProfileManager* self) {
    if (g_F87455 != 0 && g_109CECC->field_8 == 0) {
        g_F87455 = 0;
        exe::ProfileManager_GetSingleton(self);
        exe::ProfileManager_ClearCheckpointAndRewrite();
    }
    const s32 global_F87458 = g_F87458;
    g_F87458 = 0;
    if (global_F87458 == 0) return global_F87458;
    return call<s32>(u32(global_F87458), 0);
}

// 7F8D60
bool function_7F8D60(Object_9* self, s32 arg1) {
    const s32 value_98 = self->field_98;
    void* p = &self->field_94;
    u32 local[2]{};
    auto* result = exe::function_7F8980(p, local, arg1);
    checked::checkIteratorOwner(at<u32>(result, 0), addressOf(p));
    return result->field_4 != value_98;
}

// 8036F0
s32 recon_default_style() {
    if (g_F874DC & 1) return s32(game::exe::var::units::defaultColour);
    global<u32>(game::exe::var::data::data_F874DC) |= 1;
    g_F874CC = 0.0f;
    g_F874D0 = 0.0f;
    g_F874D4 = 0.0f;
    g_F874D8 = 1.0f;
    return s32(game::exe::var::units::defaultColour);
}

// 804EE0
ReconDetectionRecord* function_804EE0(ReconDetectionRecord* self, u32 arg1) {
    self->level = kTable_ReconDetectionRecord;
    exe::ObserverLink_DestroyBase(&self->field_14);
    if (arg1 & 1) exe::free(self);
    return self;
}

// 805950
Recon* function_805950(Recon* self, u32 arg1) {
    auto* reconList = &self->members;
    self->prev = kTable_Recon;
    exe::ReconList_Clear(reconList);
    exe::ReconList_Clear(reconList);
    if (arg1 & 1) exe::free(self);
    return self;
}

// 80F6E0
EntityPath* function_80F6E0(EntityPath* self, s32 extra, u32 arg1) {
    auto* entityPath = advance(self, -16);
    exe::EntityPath_Destruct(entityPath, extra);
    if (arg1 & 1) exe::free_BF6989(entityPath);
    return entityPath;
}

// 80F6F0
EntityPath* function_80F6F0(EntityPath* self, s32 extra, u32 arg1) {
    auto* entityPath = advance(self, -368);
    exe::EntityPath_Destruct(entityPath, extra);
    if (arg1 & 1) exe::free_BF6989(entityPath);
    return entityPath;
}

// 80F700
EntityPath* function_80F700(EntityPath* self, s32 extra, u32 arg1) {
    auto* entityPath = advance(self, -36);
    exe::EntityPath_Destruct(entityPath, extra);
    if (arg1 & 1) exe::free_BF6989(entityPath);
    return entityPath;
}

// ---- functions whose arguments come in registers
void enter_80F6E0(Cpu& c) { enterPrivate(c, 1, [&] { return function_80F6E0(incoming<EntityPath*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<u32>(c, 0)); }); }
void enter_80F6F0(Cpu& c) { enterPrivate(c, 1, [&] { return function_80F6F0(incoming<EntityPath*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<u32>(c, 0)); }); }
void enter_80F700(Cpu& c) { enterPrivate(c, 1, [&] { return function_80F700(incoming<EntityPath*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<u32>(c, 0)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::mixed::plane_squadron_noop), "auto_mixed", "plane_squadron_noop", GAME_STDCALL(plane_squadron_noop)},
    {EXE_ROW(fn::mixed::function_7EE0E0), "auto_mixed", "function_7EE0E0", GAME_MEMBER(function_7EE0E0)},
    {EXE_ROW(fn::mixed::function_7EF450), "auto_mixed", "function_7EF450", GAME_MEMBER(function_7EF450)},
    {EXE_ROW(fn::mixed::LeaderPromotionMessage_Write), "auto_mixed", "LeaderPromotionMessage_Write", GAME_MEMBER(LeaderPromotionMessage_Write)},
    {EXE_ROW(fn::mission::profileWritten), "auto_mixed", "function_7F8920", GAME_MEMBER(function_7F8920)},
    {EXE_ROW(fn::script::hasCheckpointCall), "auto_mixed", "function_7F8D60", GAME_MEMBER(function_7F8D60)},
    {EXE_ROW(fn::mixed::recon_default_style), "auto_mixed", "recon_default_style", GAME_STDCALL(recon_default_style)},
    {EXE_ROW(fn::mixed::function_804EE0), "auto_mixed", "function_804EE0", GAME_MEMBER(function_804EE0)},
    {EXE_ROW(fn::mixed::function_805950), "auto_mixed", "function_805950", GAME_MEMBER(function_805950)},
    {s32(game::exe::fn::shared::fn_80F6E0), "auto_mixed", "function_80F6E0", enter_80F6E0},
    {s32(game::exe::fn::shared::fn_80F6F0), "auto_mixed", "function_80F6F0", enter_80F6F0},
    {s32(game::exe::fn::shared::fn_80F700), "auto_mixed", "function_80F700", enter_80F700},
};
extern "C" const x32::Fn k3a_007F8D60 = GAME_MEMBER(function_7F8D60); extern "C" void k3_007F8D60(x32::Cpu& c) { k3a_007F8D60(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
