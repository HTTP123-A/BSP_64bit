// xscript889940e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xscript889940e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript889940e {
namespace {
// 889940
BSP* byte_message_9f_construct(BSP* self, s32 arg1) {
    exe::SessionMessage_ConstructBase(self, 159);
    self->field_18 = 0;
    self->field_1A = 0;
    self->field_1C = u8(arg1);
    self->order = 1;
    self->model = kTable_SessionMessage;
    return self;
}

// 88A330
void Entity_SetThinkScriptName(Entity* self, String* scriptName) {
    if (self->field_1D8 == 0 && scriptName) exe::EntityList_PushBackEntity(game::exe::var::data::data_F89ABC, self);
    const s32 value_1D8 = self->field_1D8;
    if (value_1D8 != 0) {
        exe::free(value_1D8);
        self->field_1D8 = 0;
    }
    if (scriptName) self->field_1D8 = exe::NativeString_Duplicate(scriptName);
    self->field_1DC = 0;
}

// 88A810
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list); moved to tools/_retired/laneF_gen
void enter_88A810(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_LuaObject_ReadCommandTarget;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word30 = ebx;
    word34 = esi;
    word38 = edi;
    edi = edx;
    word3C = game::exe::var::text::ID;
    eax = entry - 0x20;
    esi = ecx;
    word40 = eax;
    ecx = edi;
    enter(c, entry - 0x40, game::exe::fn::lua::byText, game::exe::fn::ai::BSP_LuaObject_ReadCommandTarget + 0x30);  // LuaObject_GetByLiteral
    ebx = 0;
    ecx = entry - 0x20;
    word4 = ebx;
    enter(c, entry - 0x38, game::exe::fn::planes::luaIsNil, game::exe::fn::ai::BSP_LuaObject_ReadCommandTarget + 0x3F);  // LuaObject_IsNil
    if (u8(eax) != 0) goto at88A89B;
    ecx = edi;
    enter(c, entry - 0x38, game::exe::fn::script::BSP_ObjectHandle_FromLuaTable, game::exe::fn::ai::BSP_LuaObject_ReadCommandTarget + 0x4A);  // ObjectHandle_FromLuaTable
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    { const u32 bits = memory<u32>(game::exe::var::nowhere); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 8) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::data::data_F87578); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0xC) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::data::data_F8757C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x10) = x0.u[0];
    memory<u16>(esi) = u16(u16(ebx));
    memory<u32>(esi + 4) = eax;
    if (zero) goto at88A8C1;
    memory<u8>(esi) = u8(1);
    eax = memory<u16>(eax + 0x174);
    memory<u16>(esi + 2) = u16(u16(eax));
    goto at88A8C7;
at88A89B:
    edx = edi;
    ecx = entry - 0x2C;
    enter(c, entry - 0x38, game::exe::fn::script::BSP_LuaObject_ReadVector3, game::exe::fn::ai::BSP_LuaObject_ReadCommandTarget + 0x96);  // LuaObject_ReadVector3
    memory<u16>(esi) = u16(u16(ebx));
    memory<u8>(esi + 1) = u8(1);
    fpu.push(memory<float>(eax));
    memory<float>(esi + 8) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    memory<float>(esi + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    memory<float>(esi + 0x10) = float(fpu.pop());
    memory<u32>(esi + 4) = ebx;
at88A8C1:
    memory<u16>(esi + 2) = u16(u16(ebx));
    memory<u8>(esi) = u8(u8(ebx));
at88A8C7:
    x0 = {};
    ecx = entry - 0x20;
    word4 = 0xFFFFFFFFu;
    memory<u32>(esi + 0x14) = x0.u[0];
    enter(c, entry - 0x38, game::exe::fn::lua::end, game::exe::fn::ai::BSP_LuaObject_ReadCommandTarget + 0xD0);  // LuaObject_Destruct
    ecx = wordC;
    edi = word38;
    eax = esi;
    esi = word34;
    ebx = word30;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
}

// 88A900
s32 lua_table_collect_ptr_fields(Object_6* self, LuaObject* luaObject) {
    LuaObject luaObject2{};
    exe::LuaObject_Construct(&luaObject2);
    LuaObject luaObject3{};
    exe::LuaObject_Construct(&luaObject3);
    exe::LuaObject_IterateFirst(luaObject, &luaObject2, &luaObject3);
    Object_5* isUnbound = pointer<Object_5>(exe::LuaObject_IsUnbound(&luaObject2));
    LuaObject luaObject4{};
    while (u8(addressOf(isUnbound)) == 0) {
        auto* toUserdata = exe::LuaObject_ToUserdata(exe::LuaObject_GetByName(&luaObject3, &luaObject4, kText_Ptr));
        exe::LuaObject_Destruct(&luaObject4, toUserdata);
        const s32 value_8 = self->field_8;
        if (self->field_4 == value_8) {
            s32 value = value_8 * 2;
            if (value <= 1) value = 1;
            exe::TMPL_PtrArray_Reserve(self, value);
        }
        Ref<Object_5>* p = pointer<Ref<Object_5>>(self->field_0 + self->field_4 * 4);
        if (p) (*p).address = addressOf(toUserdata);
        ++self->field_4;
        exe::LuaObject_IterateNext(luaObject, &luaObject2, &luaObject3);
        isUnbound = pointer<Object_5>(exe::LuaObject_IsUnbound(&luaObject2));
    }
    exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Destruct(&luaObject3, isUnbound));
    return 1;
}

// 88B120
void variant_map_walk(Object_7* self) {
    auto* child_0 = self->field_4->field_0.get();
    MissionLuaVariant missionLuaVariant{};
    missionLuaVariant.field_4.address = addressOf(child_0);
    missionLuaVariant.field_0.address = addressOf(self);
    for (;;) {
        auto* child_4 = self->field_4.get();
        checked::checkIteratorOwner(missionLuaVariant.field_0.address, addressOf(self));
        if (child_0 == child_4) return;
        checked::checkIteratorNode(missionLuaVariant.field_0.address, addressOf(child_0));
        exe::variant_walk(&child_0->field_1C);
        exe::MissionLuaVariant_AdvancePair(&missionLuaVariant);
        child_0 = missionLuaVariant.field_4.get();
    }
}

// 88B190
void variant_walk(Object_10* self) {
    const s32 value_4 = self->field_4;
    if (value_4 != 0 && value_4 != 1 && value_4 == 5) exe::variant_map_walk(self->field_8);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::byte_message_9f_construct), "auto_script", "byte_message_9f_construct", GAME_MEMBER(byte_message_9f_construct)},
    {EXE_ROW(fn::entity::setThinkScriptName), "auto_script", "Entity_SetThinkScriptName", GAME_MEMBER(Entity_SetThinkScriptName)},
    {EXE_ROW(fn::ai::BSP_LuaObject_ReadCommandTarget), "auto_script", "LuaObject_ReadCommandTarget", enter_88A810},
    {EXE_ROW(fn::script::lua_table_collect_ptr_fields), "auto_script", "lua_table_collect_ptr_fields", GAME_REGISTERS(lua_table_collect_ptr_fields)},
    {EXE_ROW(fn::other::variant_map_walk_0088b120), "auto_script", "variant_map_walk", GAME_MEMBER(variant_map_walk)},
    {EXE_ROW(fn::other::variant_walk_0088b190), "auto_script", "variant_walk", GAME_MEMBER(variant_walk)},
};
extern "C" const x32::Fn k3a_0088A330 = GAME_MEMBER(Entity_SetThinkScriptName); extern "C" void k3_0088A330(x32::Cpu& c) { k3a_0088A330(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0088A810 = enter_88A810; extern "C" void k3_0088A810(x32::Cpu& c) { k3a_0088A810(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0088B120 = GAME_MEMBER(variant_map_walk); extern "C" void k3_0088B120(x32::Cpu& c) { k3a_0088B120(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0088B190 = GAME_MEMBER(variant_walk); extern "C" void k3_0088B190(x32::Cpu& c) { k3a_0088B190(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
