// xnetwork6f4270e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork6f4270e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xnetwork6f4270e {
namespace {
// 6F4270
void SessionMessage_COMMANDBUILDING_INFERIORLIST_Read(SessionMessage* self, s32 arg1) {
    Object_3 local2{};
    local2.field_0 = arg1;
    const s32 value_0 = local2.field_0;
    exe::SessionMessage_ReadExtendedHeader(self, value_0);
    BitCursor* bitCursor = pointer<BitCursor>(value_0 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &local2, 8);
    if (part<u8>(local2.field_0, 0) != 0) {
        auto* wordArray = &self->direction;
        s32 value = 0;
        u16 local[2]{};
        s32 value2{};
        do {
            exe::BitCursor_ReadWordBits(bitCursor, local, 12);
            const s32 value_8 = wordArray->field_8;
            if (wordArray->field_4 == value_8) {
                s32 value3 = value_8 * 2;
                if (value3 <= 1) value3 = 1;
                exe::WordArray_Reserve(wordArray, value3);
            }
            u16* p = pointer<u16>(wordArray->field_0 + wordArray->field_4 * 2);
            if (p) *p = *local;
            value2 = part<u8>(local2.field_0, 0);
            ++wordArray->field_4;
            ++value;
        } while (value < value2);
    }
}

// 6F4300
void SessionMessage_COMMANDBUILDING_INFERIORLIST_DestructBody(SessionMessage* self) {
    auto* wordArray = &self->direction;
    exe::WordArray_Resize(wordArray, 0);
    exe::free(wordArray->field_0);
    self->vtable = kTable_SessionMessageRoot;
}

// 6FC9F0
Object_6* SessionMessage_DEPTHCHARGE_CREATE_ApplyFields(DepthCharge* self, Object_6* entity) {
    entity->field_468 = self->field_120;
    entity->field_470 = self->field_124;
    return entity;
}

// 6FCB30
s32 SessionMessage_DEPTHCHARGE_CREATE_IsType(s32 arg1) {
    if (arg1 != 183 && arg1 != 71 && arg1 != 70) return 0;
    return 1;
}

// 6FCB60
void SessionMessage_DEPTHCHARGE_CREATE_Write(DepthCharge* self, BitCursor* bitStream) {
    exe::SessionMessage_BOMB_CREATE_Write(self, bitStream);
    exe::BitCursor_WriteNumericFloat(bitStream, self->field_120, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_WriteNumericFloat(bitStream, self->field_124, 0, 1, 0x7f7fffff, 32);
}

// 6FCBC0
void SessionMessage_DEPTHCHARGE_CREATE_Read(DepthCharge* self, s32 arg1) {
    exe::SessionMessage_BOMB_CREATE_Read(self, arg1);
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadNumericFloat(bitCursor, &self->field_120, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_ReadNumericFloat(bitCursor, &self->field_124, 0, 1, 0x7f7fffff, 32);
}

// 70E890
// to be polished: plain form, because: plain form asked for
void enter_70E890(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0];
    bool zero = false, less = false;
    esp -= 8;
    push(c, ebx);
    push(c, ebp);
    push(c, esi);
    push(c, edi);
    ebp = ecx;
    esi = memory<u32>(ebp + 0x14);
    esp -= 8;
    eax = esp;
    memory<u32>(eax + 4) = esi;
    esi = memory<u32>(esp + 0x24);
    edx = game::exe::var::text::leader;  // "leader"
    memory<u32>(esp + 0x1C) = esp;
    ecx = 0;
    push(c, edx);
    memory<u32>(eax) = 4;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0xC);
    push(c, ecx);
    ecx = esi;
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, edx, game::exe::fn::other::BSP_ObserverMember_WriteRef_0070e890 + 0x38);
    ecx = memory<u32>(ebp + 0x4FC);
    esp -= 8;
    eax = esp;
    memory<u32>(eax + 4) = ecx;
    memory<u32>(eax) = 1;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::strings::type;  // "type"
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0xC);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::other::BSP_ObserverMember_WriteRef_0070e890 + 0x67);
    ecx = memory<u32>(ebp + 0x500);
    esp -= 8;
    eax = esp;
    memory<u32>(eax + 4) = ecx;
    memory<u32>(eax) = 1;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::shape;  // "shape"
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0xC);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::other::BSP_ObserverMember_WriteRef_0070e890 + 0x96);
    { const u32 bits = memory<u32>(ebp + 0x504); x0 = {}; x0.u[0] = bits; }
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 2;
    memory<u32>(eax + 4) = x0.u[0];
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::maxSpeed;  // "maxSpeed"
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0xC);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::other::BSP_ObserverMember_WriteRef_0070e890 + 0xC9);
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::unitList;  // "unitList"
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 4);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::other::BSP_ObserverMember_WriteRef_0070e890 + 0xE4);
    { const u32 left = memory<u32>(ebp + 0x4F8), right = 0, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(esp + 0x1C) = 0;
    if (less || zero) goto at70EADE;
    ebp += 0x38u;
at70E98C:
    ecx = memory<u32>(esp + 0x1C);
    esp -= 8;
    eax = esp;
    memory<u32>(eax + 4) = ecx;
    memory<u32>(eax) = 1;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 4);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::other::BSP_ObserverMember_WriteRef_0070e890 + 0x117);
    ecx = memory<u32>(ebp - 0x20);
    esp -= 8;
    eax = esp;
    memory<u32>(eax + 4) = ecx;
    memory<u32>(eax) = 4;
    edx = memory<u32>(esi);
    memory<u32>(esp + 0x1C) = esp;
    eax = game::exe::var::text::unitID;  // "unitID"
    push(c, eax);
    eax = 0;
    push(c, eax);
    eax = memory<u32>(edx + 0xC);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::other::BSP_ObserverMember_WriteRef_0070e890 + 0x13E);
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 5;
    ecx = ebp - 0x1C;
    memory<u32>(eax + 4) = ecx;
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::relativePosition;  // "relativePosition"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0xC);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::other::BSP_ObserverMember_WriteRef_0070e890 + 0x16A);
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::text::dist;  // "dist"
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 4);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::other::BSP_ObserverMember_WriteRef_0070e890 + 0x185);
    edi = 0;
    ebx = ebp;
    esp = esp;
at70EA20:
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 1;
    memory<u32>(eax + 4) = edi;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 4);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::other::BSP_ObserverMember_WriteRef_0070e890 + 0x1A7);
    { const u32 bits = memory<u32>(ebx - 0x10); x0 = {}; x0.u[0] = bits; }
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 2;
    memory<u32>(eax + 4) = x0.u[0];
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::rdata::rdata_CEB488;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0xC);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::other::BSP_ObserverMember_WriteRef_0070e890 + 0x1D7);
    { const u32 bits = memory<u32>(ebx); x0 = {}; x0.u[0] = bits; }
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 2;
    memory<u32>(eax + 4) = x0.u[0];
    esp -= 8;
    eax = esp;
    memory<u32>(eax) = 0;
    memory<u32>(eax + 4) = game::exe::var::rdata::rdata_CFD718;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0xC);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::other::BSP_ObserverMember_WriteRef_0070e890 + 0x206);
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 8);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::other::BSP_ObserverMember_WriteRef_0070e890 + 0x20F);
    edi += 1;
    ebx += 4;
    if (s32(edi) < 4) goto at70EA20;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 8);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::other::BSP_ObserverMember_WriteRef_0070e890 + 0x227);
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 8);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::other::BSP_ObserverMember_WriteRef_0070e890 + 0x230);
    eax = memory<u32>(esp + 0x1C);
    ecx = memory<u32>(esp + 0x10);
    eax += 1;
    ebp += 0x34u;
    { const u32 left = eax, right = memory<u32>(ecx + 0x4F8), result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(esp + 0x1C) = eax;
    if (less) goto at70E98C;
at70EADE:
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 8);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::other::BSP_ObserverMember_WriteRef_0070e890 + 0x257);
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp += 8;
    c.esp = esp + 8; return;
}

// 71C640
s32 SessionMessage90_MatchesType(s32 arg1) {
    if (arg1 != 90 && arg1 != 89 && arg1 != 73 && arg1 != 70) return 0;
    return 1;
}

// 71C670
void SessionMessage90_Write(WeaponDirector* self, BitCursor* bitCursor) {
    exe::SessionMessage_WriteExtendedHeader(self, bitCursor);
    exe::BitCursor_WriteBoolean(bitCursor, self->cruiseThrust);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->ownerUnit, 4);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->field_24, (self->ownerUnit == 2) * 8 + 1);
}

// 71C6C0
void SessionMessage90_Read(WeaponDirector* self, s32 arg1) {
    s32 local2{};
    local2 = arg1;
    const s32 local22 = local2;
    exe::SessionMessage_ReadExtendedHeader(self, local22);
    BitCursor* bitCursor = pointer<BitCursor>(local22 + 4);
    exe::BitCursor_ReadBoolean(bitCursor, &self->cruiseThrust);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &local2, 4);
    const s32 local23 = local2;
    self->ownerUnit = local23;
    s32 local{};
    exe::BitCursor_ReadUnsignedDword(bitCursor, &local, (local23 == 2) * 8 + 1);
    self->field_24 = local;
}

// 71C730
SessionMessage* SessionMessage_GAMEUNIT_CLEARCMD_Construct(SessionMessage* self, s32 arg1, s32 arg2) {
    exe::SessionMessage_ConstructBase(self, 93);
    self->name = 0;
    self->field_1A = 0;
    part<u8>(self->direction.field_0, 0) = 0;
    part<u8>(self->direction.field_4, 0) = u8(arg1);
    self->field_4 = 1;
    self->vtable = kTable_WeaponDirector;
    self->direction.field_8 = arg2;
    return self;
}

// 71C770
s32 SessionMessage93_MatchesType(s32 arg1) {
    if (arg1 != 93 && arg1 != 89 && arg1 != 73 && arg1 != 70) return 0;
    return 1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::SessionMessage_COMMANDBUILDING_INFERIORLIST_Read), "auto_network", "SessionMessage_COMMANDBUILDING_INFERIORLIST_Read", GAME_MEMBER(SessionMessage_COMMANDBUILDING_INFERIORLIST_Read)},
    {EXE_ROW(fn::network::SessionMessage_COMMANDBUILDING_INFERIORLIST_Dest), "auto_network", "SessionMessage_COMMANDBUILDING_INFERIORLIST_DestructBody", GAME_MEMBER(SessionMessage_COMMANDBUILDING_INFERIORLIST_DestructBody)},
    {EXE_ROW(fn::network::SessionMessage_DEPTHCHARGE_CREATE_ApplyFields), "auto_network", "SessionMessage_DEPTHCHARGE_CREATE_ApplyFields", GAME_MEMBER(SessionMessage_DEPTHCHARGE_CREATE_ApplyFields)},
    {EXE_ROW(fn::network::SessionMessage_DEPTHCHARGE_CREATE_IsType), "auto_network", "SessionMessage_DEPTHCHARGE_CREATE_IsType", GAME_STDCALL(SessionMessage_DEPTHCHARGE_CREATE_IsType)},
    {EXE_ROW(fn::network::SessionMessage_DEPTHCHARGE_CREATE_Write), "auto_network", "SessionMessage_DEPTHCHARGE_CREATE_Write", GAME_MEMBER(SessionMessage_DEPTHCHARGE_CREATE_Write)},
    {EXE_ROW(fn::network::SessionMessage_DEPTHCHARGE_CREATE_Read), "auto_network", "SessionMessage_DEPTHCHARGE_CREATE_Read", GAME_MEMBER(SessionMessage_DEPTHCHARGE_CREATE_Read)},
    {s32(game::exe::fn::other::BSP_ObserverMember_WriteRef_0070e890), "auto_network", "ObserverMember_WriteRef", enter_70E890},
    {EXE_ROW(fn::network::SessionMessage90_MatchesType), "auto_network", "SessionMessage90_MatchesType", GAME_STDCALL(SessionMessage90_MatchesType)},
    {EXE_ROW(fn::network::SessionMessage90_Write), "auto_network", "SessionMessage90_Write", GAME_MEMBER(SessionMessage90_Write)},
    {EXE_ROW(fn::network::SessionMessage90_Read), "auto_network", "SessionMessage90_Read", GAME_MEMBER(SessionMessage90_Read)},
    {EXE_ROW(fn::message::clearOrder), "auto_network", "SessionMessage_GAMEUNIT_CLEARCMD_Construct", GAME_MEMBER(SessionMessage_GAMEUNIT_CLEARCMD_Construct)},
    {EXE_ROW(fn::network::SessionMessage93_MatchesType), "auto_network", "SessionMessage93_MatchesType", GAME_STDCALL(SessionMessage93_MatchesType)},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_0070E890 = &::game::xnetwork6f4270e::enter_70E890; extern "C" void k3_0070E890(x32::Cpu& c) { k3a_0070E890(c); }   // K3 direct target (batch 6: adapter of this module)
