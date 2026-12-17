// xscript6b85f0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript6b85f0e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript6b85f0e {
namespace {
// 6B85F0
void LuaMachine_Pop(LuaMachine* self, s32 extra, s32 arg1) {
    exe::function_A673E0(self->state, -1 - arg1, extra);
}

// 6B8610
void LuaMachine_RegisterGlobalFunction(LuaMachine* self, s32 arg1, s32 arg2) {
    exe::function_A67B20(self->state, arg2, 0);
    exe::function_A67E40(self->state, -10002, arg1);
}

// 6B86B0
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3); moved to tools/_retired/laneF_gen
void enter_6B86B0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC);
    edx = arg1;
    word4 = esi;
    word8 = edi;
    edi = arg2;
    esi = ecx;
    ecx = memory<u32>(esi + 4);
    wordC = edi;
    enter(c, entry - 0xC, game::exe::fn::other::fn_A6AB10, game::exe::fn::script::BSP_LuaStack_GetCallerInfo + 0x15);
    if (eax != 0) goto at6B86CE;
    edi = word8;
    esi = word4;
    c.esp = entry + 0xC; return;
at6B86CE:
    ecx = memory<u32>(esi + 4);
    wordC = edi;
    edx = game::exe::var::text::nSlu;  // "nSlu"
    enter(c, entry - 0xC, game::exe::fn::other::fn_A6B840, game::exe::fn::script::BSP_LuaStack_GetCallerInfo + 0x2C);
    edi = word8;
    esi = word4;
    c.esp = entry + 0xC; return;
}

// 6B8720
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3), kept below: still called in this file
void enter_6B8720(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    word8 = 0;
    esi = ecx;
    enter(c, entry - 8, game::exe::fn::other::fn_A673D0, game::exe::fn::script::function_6B8720 + 0xA);
    edx = eax;
    ecx = esi;
    enter(c, entry - 8, game::exe::fn::other::fn_A67810, game::exe::fn::script::function_6B8720 + 0x13);
    eax = 0;
    esi = word4;
    c.esp = entry + 4; return;
}


// 6B87C0
LuaStateHolder* CG_scalar_deleting_dtor(LuaStateHolder* self, u32 flags) {
    self->vtable = kTable_LuaStateHolder;
    if (self->field_8 != 0) exe::lua_close(self->code);
    if (flags & 1) exe::free(self);
    return self;
}

// 6B87F0
// to polish: 5 places without a name
void LuaVariantVector_Reserve(LuaVariantVector* self, s32 arg1) {
    if (arg1 < 1) arg1 = 1;
    if (self->capacity >= arg1) return;
    auto* new_ = exe::operator_new(arg1 * 20);
    for (s32 i = 0; i < self->size; ++i) {
        const s32 value = i * 20;
        auto* missionLua = as<MissionLua>(advance(new_, value));
        if (missionLua) exe::variant_copy_construct(missionLua, advance(self->data.get(), value));
    }
    const s32 value2 = 0;
    for (s32 j = 0; j < self->size; ++j) {
        auto* data = self->data.get();
        call(u32(at<s32>(pointer<u8>(at<s32>(data, j * 20)), 0)), advance(data, j * 20), {0});
    }
    exe::free_BF6989(self->data);
    self->data.address = addressOf(new_);
    self->capacity = arg1;
}

// ---- functions whose arguments come in registers
void enter_6B85F0(Cpu& c) { enterPrivate(c, 1, [&] { return LuaMachine_Pop(incoming<LuaMachine*>(c.ecx), incoming<s32>(c.eax), incomingArgument<s32>(c, 0)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::script::BSP_LuaMachine_Pop), "auto_script", "LuaMachine_Pop", enter_6B85F0},
    {EXE_ROW(fn::script::BSP_LuaMachine_RegisterGlobalFunction), "auto_script", "LuaMachine_RegisterGlobalFunction", GAME_MEMBER(LuaMachine_RegisterGlobalFunction)},
    {EXE_ROW(fn::script::BSP_LuaStack_GetCallerInfo), "auto_script", "LuaStack_GetCallerInfo", enter_6B86B0},
    {EXE_ROW(fn::script::function_6B8720), "auto_script", "function_6B8720", enter_6B8720},
    {EXE_ROW(fn::script::CG_scalar_deleting_dtor), "auto_script", "CG_scalar_deleting_dtor", GAME_MEMBER(CG_scalar_deleting_dtor)},
    {EXE_ROW(fn::script::BSP_LuaVariantVector_Reserve), "auto_script", "LuaVariantVector_Reserve", GAME_MEMBER(LuaVariantVector_Reserve)},
};
extern "C" const x32::Fn k3a_006B8610 = GAME_MEMBER(LuaMachine_RegisterGlobalFunction); extern "C" void k3_006B8610(x32::Cpu& c) { k3a_006B8610(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006B86B0 = enter_6B86B0; extern "C" void k3_006B86B0(x32::Cpu& c) { k3a_006B86B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006B87F0 = GAME_MEMBER(LuaVariantVector_Reserve); extern "C" void k3_006B87F0(x32::Cpu& c) { k3a_006B87F0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_006B85F0 = &::game::xscript6b85f0e::enter_6B85F0; extern "C" void k3_006B85F0(x32::Cpu& c) { k3a_006B85F0(c); }   // K3 direct target (batch 6: adapter of this module)
