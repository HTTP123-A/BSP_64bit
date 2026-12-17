// xnetwork8e6e00e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork8e6e00e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork8e6e00e {
namespace {
// 8E6E00
SessionMessage67* SessionMessage67_ConstructFromClass(SessionMessage67* self, s32 playerSlot, Object_3* item, s32 op, Object_4* unit1, Object_5* unit2) {
    exe::SessionMessage_ConstructBase(self, 67);
    self->field_4 = 1;
    auto* string = &self->field_1C;
    self->field_0 = kText__0Xv;
    string->length = 0;
    string->characters.address = 0;
    self->field_18 = playerSlot;
    auto* child_4 = item->field_4.get();
    string->assign(*child_4);
    self->field_24 = item->field_C;
    self->field_28 = op;
    const s32 value = !unit2 ? 0 : unit2->field_174;
    self->field_2C = u16(value);
    const s32 value2 = !unit1 ? 0 : unit1->field_174;
    self->field_2E = u16(value2);
    return self;
}

// 8E6ED0
SessionMessage67* SessionMessage67_ConstructFromName(SessionMessage67* self, s32 playerSlot, String* nameStr, s32 usesLeft, s32 op, Object_6* unit1, Object_7* unit2) {
    exe::SessionMessage_ConstructBase(self, 67);
    self->field_4 = 1;
    auto* string = &self->field_1C;
    self->field_0 = kText__0Xv;
    string->length = 0;
    string->characters.address = 0;
    self->field_18 = playerSlot;
    string->assign(*nameStr);
    self->field_24 = usesLeft;
    self->field_28 = op;
    const s32 value = !unit2 ? 0 : unit2->field_174;
    self->field_2C = u16(value);
    const s32 value2 = !unit1 ? 0 : unit1->field_174;
    self->field_2E = u16(value2);
    return self;
}

// 8E6FB0
SessionMessage68* SessionMessage68_ConstructFromModifier(SessionMessage68* self, Object_9* modifier, s32 op) {
    exe::SessionMessage_ConstructBase(self, 68);
    self->field_4 = 1;
    auto* string = &self->field_3C;
    self->field_0 = kText_Yv;
    string->length = 0;
    string->characters.address = 0;
    self->field_18 = modifier->field_4;
    self->field_20 = modifier->field_14;
    self->field_24 = modifier->field_C;
    self->field_26 = modifier->field_E;
    self->field_28 = modifier->field_10;
    self->field_30 = modifier->field_8;
    self->field_34 = modifier->field_18;
    auto* string2 = &modifier->field_20;
    self->field_2C = modifier->field_1C;
    string->assign(*string2);
    if (op == 0) {
        auto* child_0 = modifier->field_0.get();
        if (child_0) {
            auto* child_8 = child_0->field_8.get();
            if (child_8) {
                auto* child_4 = child_8->field_4.get();
                if (child_4) {
                    self->field_1C = child_4->field_174;
                    self->field_38 = op;
                    return self;
                }
            }
        }
    }
    self->field_1C = 0;
    self->field_38 = op;
    return self;
}

// 8EB7E0
void SessionMessage69_Read(SessionMessage69* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->field_10, 8);
    struct { Object_15 part; u8 rest[8]; } local_{};
    Object_15& local = local_.part;
    local.field_10.length = 0;
    local.field_10.characters.address = 0;
    exe::BitCursor_ReadSignedDword(bitCursor, &local.field_8, 8);
    local.field_4 = 0;
    if (local.field_8 > 0) {
        auto* object = &self->field_18;
        local.field_C.address = addressOf(&self->field_28);
        s32 value{};
        do {
            exe::BitCursor_ReadWordBits(bitCursor, &local, 12);
            const s32 value_4 = object->field_4;
            const u32 value2 = value_4 != 0 ? u32(s32(object->field_8.address) - value_4 >> 1) : 0u;
            if (value_4 != 0 && value2 < u32(object->field_C - value_4 >> 1)) {
                auto* child_8 = object->field_8.get();
                child_8->field_0 = local.field_0;
                object->field_8.address = addressOf(&child_8->field_2);
            }
            else {
                auto* child_82 = object->field_8.get();
                exe::STL_CheckedWordVector_InsertOne(object, &local.field_18, object, child_82, &local);
            }
            exe::BitCursor_ReadOwnedString(bitCursor, &local.field_10);
            exe::STL_CheckedNativeStringVector_Append(local.field_C, &local.field_10);
            value = local.field_4 + 1;
            local.field_4 = value;
        } while (value < local.field_8);
    }
    local.field_10.destroy();
}

// 9064F0
void SessionMessage21_Write(LuaBinding* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->field_10, 8);
    exe::BitCursor_WriteSignedDwordBits(bitCursor, self->count, 6);
    exe::BitCursor_WriteSignedDwordBits(bitCursor, self->maximum00d7a248, 8);
    const s32 maximum00d7a248 = self->maximum00d7a248;
    s32 value_184{};
    s32 value{};
    switch (maximum00d7a248) {
    case 0: {
        exe::BitCursor_WriteSignedDwordBits(bitCursor, self->field_2C, 3);
        exe::BitCursor_WriteSignedDwordBits(bitCursor, self->field_30, 4);
        exe::BitCursor_WriteSignedDwordBits(bitCursor, self->field_34, 4);
        exe::BitCursor_WriteSignedDwordBits(bitCursor, self->field_78, 5);
        exe::BitCursor_WriteSignedDwordBits(bitCursor, self->field_68, 3);
        exe::BitCursor_WriteSignedDwordBits(bitCursor, self->field_6C, 3);
        exe::BitCursor_WriteSignedDwordBits(bitCursor, self->field_74, 4);
        exe::BitCursor_WriteSignedDwordBits(bitCursor, self->field_70, 4);
        exe::BitCursor_WriteSignedDwordBits(bitCursor, self->field_38, 32);
        exe::BitCursor_WriteSignedDwordBits(bitCursor, self->field_3C, 32);
        exe::BitCursor_WriteSignedDwordBits(bitCursor, self->field_40, 32);
        exe::BitCursor_WriteSignedDwordBits(bitCursor, self->field_44, 32);
        exe::BitCursor_WriteSignedDwordBits(bitCursor, self->field_48, 32);
        exe::BitCursor_WriteSignedDwordBits(bitCursor, self->field_4C, 32);
        exe::BitCursor_WriteSignedDwordBits(bitCursor, self->field_50, 32);
        exe::BitCursor_WriteNumericFloat(bitCursor, self->field_28, 0, 1, 0x7f7fffff, 32);
        exe::BitCursor_WriteNumericFloat(bitCursor, self->field_20, 0, 1, 0x7f7fffff, 32);
        exe::BitCursor_WriteNumericFloat(bitCursor, self->field_24, 0, 1, 0x7f7fffff, 32);
        exe::BitCursor_WriteSignedDwordBits(bitCursor, self->field_54, 6);
        exe::BitCursor_WriteSignedDwordBits(bitCursor, self->field_58, 6);
        exe::BitCursor_WriteSignedDwordBits(bitCursor, self->field_5C, 6);
        exe::BitCursor_WriteSignedDwordBits(bitCursor, self->field_60, 6);
        exe::BitCursor_WriteSignedDwordBits(bitCursor, self->field_64, 32);
        return;
    }
    case 1: {
        exe::BitCursor_WriteNumericFloat(bitCursor, self->field_28, 0, 1, 0x7f7fffff, 32);
        return;
    }
    case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10: case 19: case 20: {
        exe::BitCursor_WriteByteLengthString(bitCursor, &self->field_7C);
        exe::BitCursor_WriteSignedDwordBits(bitCursor, self->field_188, 32);
        return;
    }
    case 11: case 12: case 13: case 14: {
        exe::BitCursor_WriteSignedDwordBits(bitCursor, self->field_180, 6);
        exe::BitCursor_WriteSignedDwordBits(bitCursor, self->field_17C, 3);
        value_184 = self->field_184;
        value = 6;
        break;
    }
    case 15: {
        exe::BitCursor_WriteSignedDwordBits(bitCursor, self->field_180, 6);
        exe::BitCursor_WriteNumericFloat(bitCursor, self->field_18C, 0, 1, 0x7f7fffff, 32);
        return;
    }
    case 16: {
        exe::BitCursor_WriteSignedDwordBits(bitCursor, self->field_180, 6);
        value_184 = self->field_17C;
        value = 3;
        break;
    }
    case 17: {
        exe::BitCursor_WriteSignedDwordBits(bitCursor, self->field_180, 6);
        exe::BitCursor_WriteSignedDwordBits(bitCursor, self->field_188, 32);
        return;
    }
    case 18: {
        exe::BitCursor_WriteSignedDwordBits(bitCursor, self->field_50, 32);
        return;
    }
    case 21: case 22: case 23: {
        exe::BitCursor_WriteByteLengthString(bitCursor, &self->field_7C);
        return;
    }
    default: {
        return;
    }
    }
    exe::BitCursor_WriteSignedDwordBits(bitCursor, value_184, value);
    exe::BitCursor_WriteSignedDwordBits(bitCursor, self->field_188, 32);
}

// 906AF0
void SessionMessage22_Write(LuaBinding* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->field_10, 8);
    exe::BitCursor_WriteSignedDwordBits(bitCursor, self->maximum00d7a248, 4);
    const s32 maximum00d7a248 = self->maximum00d7a248;
    switch (maximum00d7a248) {
    case 0: case 1: case 2: case 3: case 4: case 5: {
        exe::BitCursor_WriteByteLengthString(bitCursor, &self->count);
        return;
    }
    case 6: {
        exe::BitCursor_WriteSignedDwordBits(bitCursor, self->field_11C, 8);
        exe::BitCursor_WriteSignedDwordBits(bitCursor, self->field_120, 8);
        exe::BitCursor_WriteSignedDwordBits(bitCursor, self->field_124, 8);
        exe::BitCursor_WriteSignedDwordBits(bitCursor, self->field_128, 8);
        exe::BitCursor_WriteSignedDwordBits(bitCursor, self->field_12C, 8);
        exe::BitCursor_WriteSignedDwordBits(bitCursor, self->field_130, 8);
        const s32 value_120 = self->field_120;
        const s32 value = self->field_12C + self->field_11C + self->field_130 + value_120;
        const s32 value2 = value + self->field_124 + self->field_128;
        for (s32 i = 0; i < value2; ++i) exe::BitCursor_WriteUnsignedDwordBits(bitCursor, s8(at<u8>(&self->count, i)), 8);
        break;
    }
    case 7: {
        exe::BitCursor_WriteByteBits(bitCursor, self->field_134, 3);
        return;
    }
    }
}

// 906C20
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3), kept below: still called in this file
void enter_906C20(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    word4 = ecx;
    word8 = ebx;
    ebx = arg1;
    wordC = edi;
    edi = ecx;
    word10 = 8;
    eax = edi + 0x10;
    ebx += 4;
    word14 = eax;
    ecx = ebx;
    enter(c, entry - 0x14, game::exe::fn::other::BSP_BitCursor_ReadUnsignedByte, game::exe::fn::network::SessionMessage22_Read + 0x19);  // BitCursor_ReadUnsignedByte
    word10 = 4;
    ecx = entry + 4;
    word14 = ecx;
    ecx = ebx;
    enter(c, entry - 0x14, game::exe::fn::reader::word, game::exe::fn::network::SessionMessage22_Read + 0x27);  // BitCursor_ReadSignedDword
    eax = arg1;
    { const u32 left = eax, right = 7, result = u32(left - right); carry = left < right; zero = result == 0; }
    memory<u32>(edi + 0x18) = eax;
    if (!carry && !zero) goto at906D2F;
    switch (eax) {
    case 0: case 1: case 2: case 3: case 4: case 5: goto at906C74;
    case 6: goto at906C85;
    case 7: goto at906C5E;
    default: x32::trap(c, game::exe::fn::network::SessionMessage22_Read + 0x37); return;
    }
at906C5E:
    word10 = 3;
    edi += 0x134u;
    word14 = edi;
    ecx = ebx;
    enter(c, entry - 0x14, game::exe::fn::other::BSP_BitCursor_ReadUnsignedByte, game::exe::fn::network::SessionMessage22_Read + 0x4E);  // BitCursor_ReadUnsignedByte
    edi = wordC;
    ebx = word8;
    ecx = word4;
    c.esp = entry + 8; return;
at906C74:
    edi += 0x1Cu;
    word10 = edi;
    ecx = ebx;
    enter(c, entry - 0x10, game::exe::fn::other::BSP_BitCursor_ReadByteLengthString, game::exe::fn::network::SessionMessage22_Read + 0x5F);  // BitCursor_ReadByteLengthString
    edi = wordC;
    ebx = word8;
    ecx = word4;
    c.esp = entry + 8; return;
at906C85:
    word10 = ebp;
    word14 = esi;
    word18 = 8;
    ebp = edi + 0x11C;
    word1C = ebp;
    ecx = ebx;
    enter(c, entry - 0x1C, game::exe::fn::reader::word, game::exe::fn::network::SessionMessage22_Read + 0x77);  // BitCursor_ReadSignedDword
    eax = edi + 0x120;
    word18 = 8;
    word1C = eax;
    ecx = ebx;
    enter(c, entry - 0x1C, game::exe::fn::reader::word, game::exe::fn::network::SessionMessage22_Read + 0x87);  // BitCursor_ReadSignedDword
    eax = edi + 0x124;
    word18 = 8;
    word1C = eax;
    ecx = ebx;
    enter(c, entry - 0x1C, game::exe::fn::reader::word, game::exe::fn::network::SessionMessage22_Read + 0x97);  // BitCursor_ReadSignedDword
    word18 = 8;
    esi = edi + 0x128;
    word1C = esi;
    ecx = ebx;
    enter(c, entry - 0x1C, game::exe::fn::reader::word, game::exe::fn::network::SessionMessage22_Read + 0xA7);  // BitCursor_ReadSignedDword
    eax = edi + 0x12C;
    word18 = 8;
    word1C = eax;
    ecx = ebx;
    enter(c, entry - 0x1C, game::exe::fn::reader::word, game::exe::fn::network::SessionMessage22_Read + 0xB7);  // BitCursor_ReadSignedDword
    eax = edi + 0x130;
    word18 = 8;
    word1C = eax;
    ecx = ebx;
    enter(c, entry - 0x1C, game::exe::fn::reader::word, game::exe::fn::network::SessionMessage22_Read + 0xC7);  // BitCursor_ReadSignedDword
    esi = memory<u32>(esi);
    esi += memory<u32>(edi + 0x124);
    esi += memory<u32>(edi + 0x130);
    esi += memory<u32>(edi + 0x120);
    esi += memory<u32>(edi + 0x12C);
    esi += memory<u32>(ebp);
    ebp = 0;
    if (s32(esi) <= 0) goto at906D2D;
    ebx = ebx;
at906D10:
    word18 = 8;
    edx = entry - 4;
    word1C = edx;
    ecx = ebx;
    enter(c, entry - 0x1C, game::exe::fn::other::BSP_BitCursor_ReadUnsignedDword, game::exe::fn::network::SessionMessage22_Read + 0xFE);  // BitCursor_ReadUnsignedDword
    setLow(eax, part<u8>(word4, 0));
    memory<u8>(edi + ebp + 0x1C) = u8(u8(eax));
    ebp += 1;
    if (s32(ebp) < s32(esi)) goto at906D10;
at906D2D:
    esi = word14;
    ebp = word10;
at906D2F:
    edi = wordC;
    ebx = word8;
    ecx = word4;
    c.esp = entry + 8; return;
}


// 90BF50
s32 MissionProgress_SumMultiScores(MissionProgress* self) {
    auto* child_0 = self->sumOnline.field_4->field_0.get();
    auto* object = &self->sumOnline;
    Object_21 local{};
    local.field_4.address = addressOf(child_0);
    local.field_0.address = addressOf(object);
    s32 value = 0;
    for (;;) {
        auto* child_4 = object->field_4.get();
        if (child_0 == child_4) return value;
        value += child_0->field_14;
        exe::STL_NativeStringIntTree_IncrementIterator(&local);
        child_0 = local.field_4.get();
    }
}

// 927850
bool UnitHasRoleSlotValue(BSP* self, s32 value) {
    auto* object = &self->field_1AC;
    s32 value2 = 0;
    for (;;) {
        if (object->field_0 == value) return true;
        ++value2;
        object = advance(object, 4);
        if (value2 >= 9) return false;
    }
}

// 9278A0
void UnitSetRole(Landscape* self, s32 arg1) {
    self->field_180 = arg1;
    callVirtual(self, 82 /* SetRoleAvailability */, {511, arg1});
}

// 92D700
Vec3* MotionProxyAngularVelocity(BSP* self, Vec3* to) {
    u32 local[3]{};
    auto* result = exe::function_C31F20(self->field_2C, local);
    to->x = result->x;
    to->y = result->y;
    to->z = result->z;
    return to;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::mission::messagePowerup), "auto_network", "SessionMessage67_ConstructFromClass", GAME_MEMBER(SessionMessage67_ConstructFromClass)},
    {EXE_ROW(fn::network::BSP_SessionMessage67_ConstructFromName), "auto_network", "SessionMessage67_ConstructFromName", GAME_MEMBER(SessionMessage67_ConstructFromName)},
    {EXE_ROW(fn::mission::messageModifier), "auto_network", "SessionMessage68_ConstructFromModifier", GAME_MEMBER(SessionMessage68_ConstructFromModifier)},
    {EXE_ROW(fn::network::SessionMessage69_Read), "auto_network", "SessionMessage69_Read", GAME_MEMBER(SessionMessage69_Read)},
    {EXE_ROW(fn::network::SessionMessage21_Write), "auto_network", "SessionMessage21_Write", GAME_MEMBER(SessionMessage21_Write)},
    {EXE_ROW(fn::network::SessionMessage22_Write), "auto_network", "SessionMessage22_Write", GAME_MEMBER(SessionMessage22_Write)},
    {EXE_ROW(fn::network::SessionMessage22_Read), "auto_network", "SessionMessage22_Read", enter_906C20},
    {EXE_ROW(fn::script::BSP_MissionProgress_SumMultiScores), "auto_network", "MissionProgress_SumMultiScores", GAME_MEMBER(MissionProgress_SumMultiScores)},
    {EXE_ROW(fn::other::BSP_UnitHasRoleSlotValue), "auto_network", "UnitHasRoleSlotValue", GAME_MEMBER(UnitHasRoleSlotValue)},
    {EXE_ROW(fn::other::BSP_UnitSetRole), "auto_network", "UnitSetRole", GAME_MEMBER(UnitSetRole)},
    {EXE_ROW(fn::other::BSP_MotionProxyAngularVelocity), "auto_network", "MotionProxyAngularVelocity", GAME_MEMBER(MotionProxyAngularVelocity)},
};
extern "C" const x32::Fn k3a_008E6E00 = GAME_MEMBER(SessionMessage67_ConstructFromClass); extern "C" void k3_008E6E00(x32::Cpu& c) { k3a_008E6E00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008E6ED0 = GAME_MEMBER(SessionMessage67_ConstructFromName); extern "C" void k3_008E6ED0(x32::Cpu& c) { k3a_008E6ED0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0090BF50 = GAME_MEMBER(MissionProgress_SumMultiScores); extern "C" void k3_0090BF50(x32::Cpu& c) { k3a_0090BF50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009278A0 = GAME_MEMBER(UnitSetRole); extern "C" void k3_009278A0(x32::Cpu& c) { k3a_009278A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0092D700 = GAME_MEMBER(MotionProxyAngularVelocity); extern "C" void k3_0092D700(x32::Cpu& c) { k3a_0092D700(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
