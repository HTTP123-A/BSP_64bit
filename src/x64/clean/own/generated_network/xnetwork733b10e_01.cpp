// xnetwork733b10e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork733b10e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xlayout733b10e {
namespace {
// 733B10
SessionMessage* SessionMessage_MISSIONINFO_Construct(SessionMessage* self, String* string) {
    exe::SessionMessage_ConstructBase(self, 53);
    self->field_4 = 1;
    auto* string2 = &self->name;
    self->vtable = kTable_SessionMessage53;
    string2->length = 0;
    string2->characters.address = 0;
    string2->assign(*string);
    return self;
}

// 735510
s32 XLiveApplication_SetContextSix(XLiveApplication* self) {
    return exe::function_A4D3F2(self, 32769, 6);
}

// 735520
s32 XLiveApplication_SetContextFour(XLiveApplication* self) {
    return exe::function_A4D3F2(self, 32769, 4);
}

// 741180
void SessionMessage_LANDCONVOY_CREATE_Destruct(SessionMessage* self) {
    self->vtable = kTable_SessionMessage;
    exe::free(self->field_128);
    exe::NetEntityCreateMessage_Destruct(self);
}

// 741420
s32 SessionMessage_LANDCONVOY_CREATE_IsType(s32 type) {
    if (type != 207 && type != 71 && type != 70) return 0;
    return 1;
}

// 741450
void SessionMessage_LANDCONVOY_CREATE_Write(SessionMessage* self, BitCursor* bitCursor) {
    exe::NetEntityCreateMessage_Write(self, bitCursor);
    exe::BitCursor_WriteWordBits(bitCursor, self->field_110, 13);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->field_114, 8);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->field_118, 8);
    exe::BitCursor_WriteNumericFloat(bitCursor, self->field_11C, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_WriteNumericFloat(bitCursor, self->field_120, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_WriteNumericFloat(bitCursor, self->field_124, 0, 1, 0x7f7fffff, 32);
    for (u32 i = 0u; i < u32(self->field_114 * self->field_118); ++i) {
        exe::BitCursor_WriteWordBits(bitCursor, self->field_128.get()[i], 12);
    }
    exe::BitCursor_WriteBoolean(bitCursor, self->field_12C);
    exe::BitCursor_WriteNumericFloat(bitCursor, self->field_130, 0, 1, 0x7f7fffff, 32);
}

// 741570
void SessionMessage_LANDCONVOY_CREATE_Read(SessionMessage* self, s32 arg1) {
    exe::NetEntityCreateMessage_Read(self, arg1);
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadWordBits(bitCursor, &self->field_110, 13);
    auto* p = &self->field_114;
    exe::BitCursor_ReadUnsignedDword(bitCursor, p, 8);
    auto* p2 = &self->field_118;
    exe::BitCursor_ReadUnsignedDword(bitCursor, p2, 8);
    exe::BitCursor_ReadNumericFloat(bitCursor, &self->field_11C, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_ReadNumericFloat(bitCursor, &self->field_120, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_ReadNumericFloat(bitCursor, &self->field_124, 0, 1, 0x7f7fffff, 32);
    const s32 value = *p2 * *p;
    self->field_128.address = addressOf(exe::operator_new((highProductUnsigned(u32(value), 2u) != 0u ? -1 : 0) | value * 2));
    for (u32 i = 0u; i < u32(*p2 * *p); ++i) exe::BitCursor_ReadWordBits(bitCursor, self->field_128.get() + i, 12);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_12C);
    exe::BitCursor_ReadNumericFloat(bitCursor, &self->field_130, 0, 1, 0x7f7fffff, 32);
}

// 741A40
SessionMessage* SessionMessage_LANDCONVOY_CREATE_Construct(SessionMessage* self, s32 arg1, Object_5* object) {
    exe::NetEntityCreateMessage_Construct(self, 207, arg1, object, 1);
    self->vtable = kTable_SessionMessage;
    self->field_128.address = 0;
    self->field_110 = 0;
    auto* pathObject_344 = object->pathObject_344.get();
    if (pathObject_344) {
        auto* entity = exe::PathObject_GetEntity(pathObject_344);
        self->field_110 = entity->field_174;
    }
    const s32 value_358 = object->field_358;
    self->field_114 = value_358;
    const s32 value_354 = object->field_354;
    self->field_118 = value_354;
    const s32 value = value_354 * value_358;
    self->field_11C = object->field_360;
    self->field_120 = object->field_364;
    self->field_124 = object->field_35C;
    self->field_128.address = addressOf(exe::operator_new((highProductUnsigned(u32(value), 2u) != 0u ? -1 : 0) | value * 2));
    for (u32 i = 0u; i < u32(self->field_118 * self->field_114); ++i) {
        auto* child_398 = object->field_398.get();
        if (!child_398[i]) {
            self->field_128.get()[i] = 0;
        }
        else {
            const s32 value_174 = object->field_398.get()[i]->field_174;
            self->field_128.get()[i] = u16(value_174);
        }
    }
    self->field_12C = object->field_3A9;
    self->field_130 = object->field_368;
    return self;
}

// 743B70
// to polish: 8 places without a name
Object_21* SessionMessage_LANDCONVOY_CREATE_CreateEntity(SessionMessage* self) {
    auto* new_ = as<LandConvoy>(exe::operator_new(972));
    std::memset(new_, 0, 972u);
    Object_11 local{};
    local.field_0 = addressOf(new_);
    Object_21* construct{};
    if (!new_) {
        construct = nullptr;
    }
    else {
        construct = exe::LandConvoy_Construct(new_, part<u16>(self->name.characters, 0));
    }
    const s32 value_110 = self->field_110;
    char* p{};
    if (value_110 >= g_F89A10) {
        p = pointer<char>(at<s32>(g_F89AA8, (value_110 - g_F89A60) * 16 + 12));
    }
    else {
        p = pointer<char>(at<s32>(g_F89A54, (value_110 - g_F89A0C) * 16 + 12));
    }
    s32 pathInterfaceForKind{};
    if (!p) {
        pathInterfaceForKind = 0;
    }
    else {
        pathInterfaceForKind = exe::Entity_PathInterfaceForKind(p);
    }
    construct->field_344 = pathInterfaceForKind;
    construct->field_358 = self->field_114;
    construct->field_354 = self->field_118;
    construct->field_360 = self->field_11C;
    construct->field_364 = self->field_120;
    construct->field_35C = self->field_124;
    auto* object = &construct->field_394;
    for (u32 i = 0u; i < u32(self->field_118 * self->field_114); ++i) {
        const s32 value = self->field_128.get()[i];
        char* p2{};
        if (value >= g_F89A10) {
            p2 = pointer<char>(at<s32>(g_F89AA8, (value - g_F89A60) * 16 + 12));
        }
        else {
            p2 = pointer<char>(at<s32>(g_F89A54, (value - g_F89A0C) * 16 + 12));
        }
        const s32 value_4 = object->field_4;
        local.field_0 = addressOf(p2);
        const u32 value2 = value_4 != 0 ? u32(s32(object->field_8.address) - value_4 >> 2) : 0u;
        if (value_4 != 0 && value2 < u32(object->field_C - value_4 >> 2)) {
            auto* child_8 = object->field_8.get();
            child_8->entity_0.address = addressOf(p2);
            object->field_8.address = addressOf(&child_8->field_4);
        }
        else {
            auto* child_82 = object->field_8.get();
            exe::function_743350(object, &local.field_4, object, child_82, &local);
        }
    }
    construct->field_3A9 = self->field_12C;
    construct->field_368 = self->field_130;
    return construct;
}


x32::Rep rows[] = {
    {EXE_ROW(fn::script::BSP_SessionMessage_MISSIONINFO_Construct), "auto_network", "SessionMessage_MISSIONINFO_Construct", GAME_MEMBER(SessionMessage_MISSIONINFO_Construct)},
    {EXE_ROW(fn::hud::BSP_XLiveApplication_SetContextSix), "auto_network", "XLiveApplication_SetContextSix", GAME_MEMBER(XLiveApplication_SetContextSix)},
    {EXE_ROW(fn::hud::BSP_XLiveApplication_SetContextFour), "auto_network", "XLiveApplication_SetContextFour", GAME_MEMBER(XLiveApplication_SetContextFour)},
    {EXE_ROW(fn::network::SessionMessage_LANDCONVOY_CREATE_Destruct), "auto_network", "SessionMessage_LANDCONVOY_CREATE_Destruct", GAME_MEMBER(SessionMessage_LANDCONVOY_CREATE_Destruct)},
    {EXE_ROW(fn::network::SessionMessage_LANDCONVOY_CREATE_IsType), "auto_network", "SessionMessage_LANDCONVOY_CREATE_IsType", GAME_STDCALL(SessionMessage_LANDCONVOY_CREATE_IsType)},
    {EXE_ROW(fn::network::SessionMessage_LANDCONVOY_CREATE_Write), "auto_network", "SessionMessage_LANDCONVOY_CREATE_Write", GAME_MEMBER(SessionMessage_LANDCONVOY_CREATE_Write)},
    {EXE_ROW(fn::network::SessionMessage_LANDCONVOY_CREATE_Read), "auto_network", "SessionMessage_LANDCONVOY_CREATE_Read", GAME_MEMBER(SessionMessage_LANDCONVOY_CREATE_Read)},
    {EXE_ROW(fn::network::BSP_SessionMessage_LANDCONVOY_CREATE_Construct), "auto_network", "SessionMessage_LANDCONVOY_CREATE_Construct", GAME_MEMBER(SessionMessage_LANDCONVOY_CREATE_Construct)},
    {EXE_ROW(fn::network::SessionMessage_LANDCONVOY_CREATE_CreateEntity), "auto_network", "SessionMessage_LANDCONVOY_CREATE_CreateEntity", GAME_MEMBER(SessionMessage_LANDCONVOY_CREATE_CreateEntity)},
};
extern "C" const x32::Fn k3a_00733B10 = GAME_MEMBER(SessionMessage_MISSIONINFO_Construct); extern "C" void k3_00733B10(x32::Cpu& c) { k3a_00733B10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00741A40 = GAME_MEMBER(SessionMessage_LANDCONVOY_CREATE_Construct); extern "C" void k3_00741A40(x32::Cpu& c) { k3a_00741A40(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
