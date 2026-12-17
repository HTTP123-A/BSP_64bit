// xnetwork764490e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork764490e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork764490e {
namespace {
// 764490
SessionMessage* SessionMessage_HIGHLVLAI_SPAWNBANN_Construct(SessionMessage* self) {
    self->field_4 = 3;
    self->mode = 0;
    self->source = 0;
    self->vtable = kTable_SessionMessage;
    self->kind = 215;
    auto* object_2 = g_E188A8.get();
    const s32 value_18EC = object_2->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->sender = at<s32>(object_2, value_18EC * 4 + 6348);
        self->field_4 = 1;
        self->vtable = kTable_LuaBinding;
        return self;
    }
    self->sender = 0;
    self->field_4 = 1;
    self->vtable = kTable_LuaBinding;
    return self;
}

// 764510
s32 SessionMessage_HIGHLVLAI_SPAWNBANN_IsType(LuaBinding* self, s32 arg1) {
    if (arg1 != 215 && arg1 != self->field_10) return 0;
    return 1;
}

// 7645B0
SessionMessage* SessionMessage_SHIP_ERASEWRECK_Construct(SessionMessage* self) {
    self->field_4 = 3;
    self->mode = 0;
    self->source = 0;
    self->vtable = kTable_SessionMessage;
    self->kind = 156;
    auto* object_2 = g_E188A8.get();
    const s32 value_18EC = object_2->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->sender = at<s32>(object_2, value_18EC * 4 + 6348);
    }
    else {
        self->sender = 0;
    }
    self->name = 0;
    self->field_1A = 0;
    part<u8>(self->direction, 0) = 0;
    self->field_4 = 1;
    self->vtable = kText_PFv;
    return self;
}

// 764610
s32 SessionMessage_SHIP_ERASEWRECK_IsType(s32 type) {
    if (type != 156 && type != 73 && type != 70) return 0;
    return 1;
}

// 764670
SessionMessage36* SessionMessage36_Construct(SessionMessage36* self) {
    self->field_4 = 3;
    self->field_8 = 0;
    self->field_C = 0;
    self->slots = kTable_SessionMessage;
    self->field_10 = 36;
    auto* object_2 = g_E188A8.get();
    const s32 value_18EC = object_2->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->numeric = at<s32>(object_2, value_18EC * 4 + 6348);
        self->field_4 = 1;
        self->slots = kTable_SessionMessage36;
        return self;
    }
    self->numeric = 0;
    self->field_4 = 1;
    self->slots = kTable_SessionMessage36;
    return self;
}

// 7646E0
bool SessionMessage36_IsType(s32 arg1) {
    return arg1 == 36;
}

// 7647A0
void SessionMessage36_Write(SessionMessage36* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->field_10, 8);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->maximum00d7a248, 3);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->field_1C, 2);
    exe::BitCursor_WriteNumericFloat(bitCursor, self->field_20.field_0, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_WriteNumericFloat(bitCursor, self->field_24, 0, 1, 0x7f7fffff, 32);
}

// 764820
void SessionMessage36_Read(SessionMessage36* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->field_10, 8);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->maximum00d7a248, 3);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->field_1C, 2);
    auto* object = &self->field_20;
    exe::BitCursor_ReadNumericFloat(bitCursor, object, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_ReadNumericFloat(bitCursor, advance(object, 4), 0, 1, 0x7f7fffff, 32);
}

// 7648B0
SessionMessage* SessionMessage_WATERMINE_ARM_Construct(SessionMessage* self) {
    self->field_4 = 3;
    self->mode = 0;
    self->source = 0;
    self->vtable = kTable_SessionMessage;
    self->kind = 181;
    auto* object_2 = g_E188A8.get();
    const s32 value_18EC = object_2->field_18EC;
    if (value_18EC >= 0 && value_18EC <= 7) {
        self->sender = at<s32>(object_2, value_18EC * 4 + 6348);
    }
    else {
        self->sender = 0;
    }
    self->name = 0;
    self->field_1A = 0;
    self->vtable = kText_Iv;
    self->field_4 = 1;
    return self;
}

// 764920
s32 SessionMessage_WATERMINE_ARM_IsType(s32 type) {
    if (type != 181 && type != 70) return 0;
    return 1;
}

// 764960
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3); moved to tools/_retired/laneF_gen
void enter_764960(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1], &x2 = c.x[2];
    const Fpu fpu{c};
    bool carry = false, zero = false, less = false;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    u32 &word1C = memory<u32>(entry - 0x1C);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_SessionMessage_CAMERA_Construct;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    edx = 0;
    word18 = esi;
    esi = ecx;
    memory<u32>(esi + 4) = 3;
    memory<u32>(esi + 8) = edx;
    memory<u32>(esi + 0xC) = edx;
    memory<u32>(esi) = game::exe::var::rdata::rdata_D02C68;
    memory<u8>(esi + 0x10) = u8(0x55u);
    ecx = memory<u32>(game::exe::var::theGame);
    eax = memory<u32>(ecx + 0x18EC);
    { const u32 left = eax, right = edx, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    word10 = esi;
    if (less) goto at7649B9;
    if (s32(eax) > 7) goto at7649B9;
    eax = memory<u32>(ecx + eax * 4 + 0x18CC);
    memory<u32>(esi + 0x14) = eax;
    goto at7649BC;
at7649B9:
    memory<u32>(esi + 0x14) = edx;
at7649BC:
    word1C = edi;
    edi = arg1;
    memory<u32>(esi) = game::exe::var::rdata::rdata_D02F4C;
    memory<u32>(esi + 4) = edx;
    { const u8 result = u8(memory<u8>(edi + 0x5C) & 2); zero = result == 0; }
    word4 = edx;
    if (!zero) goto at7649DB;
    ecx = edi;
    enter(c, entry - 0x1C, game::exe::fn::node::refreshWorld, game::exe::fn::other::fn_7649AC + 0x2F);  // Transform_RefreshWorldMatrix
at7649DB:
    { const u32 bits = memory<u32>(edi + 0x120); x0 = {}; x0.u[0] = bits; }
    { const u32 bits = memory<u32>(edi + 0x124); x1 = {}; x1.u[0] = bits; }
    { const u32 bits = memory<u32>(edi + 0x128); x2 = {}; x2.u[0] = bits; }
    memory<u32>(esi + 0x18) = x0.u[0];
    memory<u32>(esi + 0x1C) = x1.u[0];
    memory<u32>(esi + 0x20) = x2.u[0];
    if ((memory<u8>(edi + 0x5C) & 2) != 0) goto at764A0F;
    ecx = edi;
    enter(c, entry - 0x1C, game::exe::fn::node::refreshWorld, game::exe::fn::other::fn_7649AC + 0x63);  // Transform_RefreshWorldMatrix
at764A0F:
    fpu.push(memory<float>(edi + 0x110));
    ecx = edi;
    memory<float>(esi + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x114));
    memory<float>(esi + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x118));
    memory<float>(esi + 0x2C) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x1C4));
    part<float>(word14, 0) = float(fpu.pop());
    enter(c, entry - 0x1C, game::exe::fn::scene::cameraAngle, game::exe::fn::other::fn_7649AC + 0x8F);  // Camera_GetFovAspectProduct
    part<float>(arg1, 0) = float(fpu.pop());
    edi = word1C;
    fpu.push(part<float>(word14, 0));
    fpu.push(part<float>(arg1, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at764A56;
    { const u32 bits = arg1; x0 = {}; x0.u[0] = bits; }
    goto at764A5C;
at764A56:
    { const u32 bits = word14; x0 = {}; x0.u[0] = bits; }
at764A5C:
    setLow(eax, part<u8>(arg2, 0));
    ecx = wordC;
    memory<u8>(esi + 0x34) = u8(u8(eax));
    memory<u32>(esi + 0x30) = x0.u[0];
    eax = esi;
    esi = word18;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0xC; return;
}

// 764C80
SessionMessage88* SessionMessage88_Construct(SessionMessage88* self) {
    self->field_8 = 0;
    self->field_C = 0;
    self->field_14 = 0;
    self->field_10 = 0;
    self->field_18 = 0;
    self->field_1A = 0;
    self->field_4 = 1;
    self->field_1C = 0;
    self->field_0 = kText_Mv;
    self->field_2C = g_F87574;
    self->field_30 = g_F87578;
    self->field_34 = g_F8757C;
    self->field_24 = 0;
    self->field_28 = 0;
    part<u8>(self->field_24, 0) = 0;
    self->field_26 = 0;
    self->field_38 = 0.0f;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::SessionMessage_HIGHLVLAI_SPAWNBANN_Construct), "auto_network", "SessionMessage_HIGHLVLAI_SPAWNBANN_Construct", GAME_MEMBER(SessionMessage_HIGHLVLAI_SPAWNBANN_Construct)},
    {EXE_ROW(fn::network::SessionMessage_HIGHLVLAI_SPAWNBANN_IsType), "auto_network", "SessionMessage_HIGHLVLAI_SPAWNBANN_IsType", GAME_MEMBER(SessionMessage_HIGHLVLAI_SPAWNBANN_IsType)},
    {EXE_ROW(fn::network::SessionMessage_SHIP_ERASEWRECK_Construct), "auto_network", "SessionMessage_SHIP_ERASEWRECK_Construct", GAME_MEMBER(SessionMessage_SHIP_ERASEWRECK_Construct)},
    {EXE_ROW(fn::network::SessionMessage_SHIP_ERASEWRECK_IsType), "auto_network", "SessionMessage_SHIP_ERASEWRECK_IsType", GAME_STDCALL(SessionMessage_SHIP_ERASEWRECK_IsType)},
    {EXE_ROW(fn::network::SessionMessage36_Construct), "auto_network", "SessionMessage36_Construct", GAME_MEMBER(SessionMessage36_Construct)},
    {EXE_ROW(fn::network::SessionMessage36_IsType), "auto_network", "SessionMessage36_IsType", GAME_STDCALL(SessionMessage36_IsType)},
    {EXE_ROW(fn::network::SessionMessage36_Write), "auto_network", "SessionMessage36_Write", GAME_MEMBER(SessionMessage36_Write)},
    {EXE_ROW(fn::network::SessionMessage36_Read), "auto_network", "SessionMessage36_Read", GAME_MEMBER(SessionMessage36_Read)},
    {EXE_ROW(fn::ocean::BSP_SessionMessage_WATERMINE_ARM_Construct), "auto_network", "SessionMessage_WATERMINE_ARM_Construct", GAME_MEMBER(SessionMessage_WATERMINE_ARM_Construct)},
    {EXE_ROW(fn::network::SessionMessage_WATERMINE_ARM_IsType), "auto_network", "SessionMessage_WATERMINE_ARM_IsType", GAME_STDCALL(SessionMessage_WATERMINE_ARM_IsType)},
    {EXE_ROW(fn::camera::BSP_SessionMessage_CAMERA_Construct), "auto_network", "SessionMessage_CAMERA_Construct", enter_764960},
    {EXE_ROW(fn::network::SessionMessage88_Construct), "auto_network", "SessionMessage88_Construct", GAME_MEMBER(SessionMessage88_Construct)},
};
extern "C" const x32::Fn k3a_00764960 = enter_764960; extern "C" void k3_00764960(x32::Cpu& c) { k3a_00764960(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007648B0 = GAME_MEMBER(SessionMessage_WATERMINE_ARM_Construct); extern "C" void k3_007648B0(x32::Cpu& c) { k3a_007648B0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
