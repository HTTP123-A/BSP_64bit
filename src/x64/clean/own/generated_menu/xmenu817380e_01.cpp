// xmenu817380e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu817380e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu817380e {
namespace {
// 817380
void Unit_BroadcastControlledPartFlag(Unit* self, s32 arg1) {
    const s32 value = u8(arg1);
    auto* child_FFC = self->field_FFC.get();
    self->field_1008 = u8(value);
    auto* p = child_FFC + self->field_1000;
    for (; child_FFC != p; ++child_FFC) {
        const float x = u8(value) == 0 ? 1.0f : 0.0f;
        exe::EffectGroup_SetScalar(*child_FFC, x);
    }
}

// 846FD0
ShipyardSlot* function_846FD0(Object_3* self, ShipyardSlot* out, s32 index) {
    checked::checkIndex<76>(advance(self, 1936), index);
    exe::ShipyardSlot_CopyConstruct(out, s32(u32(index) * 76 + self->field_794));
    return out;
}

// 851E90
FixedStringBuilder* FixedStringBuilder_Construct(FixedStringBuilder* self, u32 arg1) {
    self->field_0 = kTable_FixedStringBuilder;
    const s32 new_ = exe::operator_new(arg1 + 1);
    self->field_8 = arg1;
    self->field_4 = new_;
    self->field_C.address = 0;
    return self;
}

// 851EC0
void FixedStringBuilder_Destruct(FixedStringBuilder* self) {
    self->field_0 = kTable_FixedStringBuilder;
    exe::free(self->field_4);
}

// 851F20
FixedStringBuilder* function_851F20(FixedStringBuilder* self, u32 arg1) {
    self->field_0 = kTable_FixedStringBuilder;
    exe::free(self->field_4);
    if (arg1 & 1) exe::free_BF65AC(self);
    return self;
}

// 851F50
FixedStringBuilder* FixedStringBuilder_AppendCString(FixedStringBuilder* self, s32 arg1) {
    const s32 value = s32(std::strlen(as<char>(pointer<void>(arg1))));
    auto* child_C = self->field_C.get();
    if (addressOf(child_C + value) <= self->field_8) {
        std::memcpy(child_C + self->field_4, pointer<void>(arg1), u32(value));
        self->field_C.address = addressOf(self->field_C.get() + value);
        self->field_C.get()[self->field_4] = 0;
    }
    return self;
}

// 851FA0
FixedStringBuilder* FixedStringBuilder_AppendInteger(FixedStringBuilder* self, s32 arg1) {
    u32 local[8]{};
    exe::function_BF9010(arg1, local, 10);
    const s32 value = s32(std::strlen(as<char>(local)));
    auto* child_C = self->field_C.get();
    if (addressOf(child_C + value) <= self->field_8) {
        std::memcpy(child_C + self->field_4, local, u32(value));
        self->field_C.address = addressOf(self->field_C.get() + value);
        self->field_C.get()[self->field_4] = 0;
    }
    return self;
}

// 8520D0
s32 text_buffer_append_format(BSP* self, s32 arg1, s32 arg2) {
    u32 local[256]{};
    const s32 result = exe::function_BF7289(local, 1024, arg1, arg2);
    const s32 particles = self->particles;
    if (u32(particles + result) > self->field_8) return particles;
    std::memcpy(self->order.get() + particles, local, u32(result));
    self->particles += result;
    const s32 particles2 = self->particles;
    self->order.get()[particles2] = 0;
    return particles2;
}

// 852140
FixedStringBuilder* FixedStringBuilder_AppendNativeString(FixedStringBuilder* self, Object_7* object) {
    const s32 value_0 = object->field_0;
    s32 value_4 = object->field_4;
    if (value_4 == 0) value_4 = game::exe::var::data::data_F8756C;
    auto* child_C = self->field_C.get();
    if (addressOf(child_C + value_0) <= self->field_8) {
        std::memcpy(child_C + self->field_4, pointer<void>(value_4), u32(value_0));
        self->field_C.address = addressOf(self->field_C.get() + value_0);
        self->field_C.get()[self->field_4] = 0;
    }
    return self;
}

// 885470
String* variant_to_short_text(Object_8* self, s32 extra, String* string) {
    String string2{};
    string2.length = 0;
    const s32 value_4 = self->field_4;
    if (value_4 == 0) {
        exe::NativeString_ConstructFromFloat(string, self->field_8);
        return string;
    }
    const s32 value = value_4 - 1;
    if (value_4 != 1) {
        if (value == 4) {
            exe::NativeString_Assign(string, kText_Map);
            return string;
        }
        exe::NativeString_Assign(string, s32(game::exe::var::strings::empty));
        return string;
    }
    exe::NativeString_Assign(&string2, s32(game::exe::var::rdata::rdata_CE436C));
    String string3{};
    exe::NativeString_Concat(exe::NativeString_ConstructPrefixedHeader(&string3, s32(game::exe::var::rdata::rdata_CE436C), extra, self->field_8), string, &string2);
    string3.destroy();
    string2.destroy();
    return string;
}

// 8855B0
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list); moved to tools/_retired/laneF_gen
void enter_8855B0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const Fpu fpu{c};
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    u32 &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C);
    u32 &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C);
    u32 &word40 = memory<u32>(entry - 0x40), &word44 = memory<u32>(entry - 0x44), &word48 = memory<u32>(entry - 0x48), &word4C = memory<u32>(entry - 0x4C);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::variant_append_text_008855b0;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word34 = ebp;
    ebp = ecx;
    eax = memory<u32>(ebp + 4);
    { const u32 result = u32(eax); zero = result == 0; }
    word30 = ebp;
    if (!zero) goto at8855F8;
    fpu.push(memory<float>(ebp + 8));
    word38 = ecx;
    ecx = arg1;
    part<float>(word38, 0) = float(fpu.pop());
    enter(c, entry - 0x38, game::exe::fn::other::BSP_NativeString_AppendFloat, game::exe::fn::hud::variant_append_text_008855b0 + 0x36);  // NativeString_AppendFloat
    ebp = word34;
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 8; return;
at8855F8:
    { const u32 left = eax, right = 1, result = u32(left - right); zero = result == 0; }
    word38 = ebx;
    word3C = esi;
    word40 = edi;
    if (!zero) goto at885711;
    word44 = game::exe::var::rdata::rdata_CE436C;
    ecx = entry - 0x2C;
    enter(c, entry - 0x44, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::variant_append_text_008855b0 + 0x62);  // NativeString_Assign
    edi = word2C;
    { const u32 result = u32(edi); zero = result == 0; }
    esi = arg1;
    word4 = 0;
    if (zero) goto at885649;
    ebx = memory<u32>(esi);
    word44 = 1;
    eax = edi + ebx;
    word48 = eax;
    ecx = esi;
    enter(c, entry - 0x48, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::variant_append_text_008855b0 + 0x85);  // NativeString_Resize
    ecx = word28;
    edx = memory<u32>(esi + 4);
    word44 = edi;
    word48 = ecx;
    edx += ebx;
    word4C = edx;
    enter(c, entry - 0x4C, game::exe::fn::other::memcpy, game::exe::fn::hud::variant_append_text_008855b0 + 0x96);  // _memcpy
at885649:
    eax = word28;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto at88566C;
    word44 = 1;
    edi += 1;
    word48 = edi;
    word4C = eax;
    enter(c, entry - 0x4C, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::variant_append_text_008855b0 + 0xB5);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x4C, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::variant_append_text_008855b0 + 0xBC);  // SizedStoragePool_ReturnBlock
at88566C:
    ebp = memory<u32>(ebp + 8);
    edi = memory<u32>(ebp);
    if (edi == 0) goto at885698;
    ebx = memory<u32>(esi);
    word44 = 1;
    eax = edi + ebx;
    word48 = eax;
    ecx = esi;
    enter(c, entry - 0x48, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::variant_append_text_008855b0 + 0xD5);  // NativeString_Resize
    ecx = memory<u32>(ebp + 4);
    edx = memory<u32>(esi + 4);
    word44 = edi;
    word48 = ecx;
    edx += ebx;
    word4C = edx;
    enter(c, entry - 0x4C, game::exe::fn::other::memcpy, game::exe::fn::hud::variant_append_text_008855b0 + 0xE5);  // _memcpy
at885698:
    word44 = game::exe::var::rdata::rdata_CE436C;
    ecx = entry - 0x2C;
    enter(c, entry - 0x44, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::variant_append_text_008855b0 + 0xF6);  // NativeString_Assign
    edi = word2C;
    { const u32 result = u32(edi); zero = result == 0; }
    ebp = word28;
    word4 = 1;
    if (zero) goto at8856D9;
    ebx = memory<u32>(esi);
    word44 = 1;
    eax = edi + ebx;
    word48 = eax;
    ecx = esi;
    enter(c, entry - 0x48, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::variant_append_text_008855b0 + 0x119);  // NativeString_Resize
    ecx = memory<u32>(esi + 4);
    word44 = edi;
    ecx += ebx;
    word48 = ebp;
    word4C = ecx;
    enter(c, entry - 0x4C, game::exe::fn::other::memcpy, game::exe::fn::hud::variant_append_text_008855b0 + 0x126);  // _memcpy
at8856D9:
    { const u32 result = u32(ebp); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto at885A18;
    word44 = 1;
    edi += 1;
    word48 = edi;
    word4C = ebp;
    enter(c, entry - 0x4C, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::variant_append_text_008855b0 + 0x145);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x4C, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::variant_append_text_008855b0 + 0x14C);  // SizedStoragePool_ReturnBlock
    edi = word40;
    esi = word3C;
    ebx = word38;
    ebp = word34;
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 8; return;
at885711:
    if (eax != 5) goto at885979;
    word44 = game::exe::var::rdata::rdata_CE4D38;
    ecx = entry - 0x2C;
    enter(c, entry - 0x44, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::variant_append_text_008855b0 + 0x178);  // NativeString_Assign
    esi = arg1;
    edx = entry - 0x2C;
    word44 = edx;
    ecx = esi;
    word4 = 2;
    enter(c, entry - 0x44, game::exe::fn::other::BSP_NativeString_Append, game::exe::fn::hud::variant_append_text_008855b0 + 0x190);  // NativeString_Append
    ecx = word28;
    { const u32 result = u32(ecx); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto at885767;
    eax = word2C;
    word44 = 1;
    eax += 1;
    word48 = eax;
    word4C = ecx;
    enter(c, entry - 0x4C, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::variant_append_text_008855b0 + 0x1B0);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x4C, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::variant_append_text_008855b0 + 0x1B7);  // SizedStoragePool_ReturnBlock
at885767:
    edi = memory<u32>(ebp + 8);
    eax = memory<u32>(edi + 4);
    ebx = memory<u32>(eax);
    word28 = ebx;
    word2C = edi;
at885777:
    { const u32 result = u32(edi); zero = result == 0; }
    eax = memory<u32>(ebp + 8);
    ebp = memory<u32>(eax + 4);
    if (zero) goto at885785;
    if (edi == eax) goto at88578A;
at885785:
    enter(c, entry - 0x40, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::variant_append_text_008855b0 + 0x1DA);  // LIBCRT_unmatched_00bf6713
at88578A:
    if (ebx == ebp) goto at885900;
    if (edi != 0) goto at88579B;
    enter(c, entry - 0x40, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::variant_append_text_008855b0 + 0x1EB);  // LIBCRT_unmatched_00bf6713
at88579B:
    if (ebx != memory<u32>(edi + 4)) goto at8857A5;
    enter(c, entry - 0x40, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::variant_append_text_008855b0 + 0x1F5);  // LIBCRT_unmatched_00bf6713
at8857A5:
    eax = entry - 0x24;
    ecx = ebx + 0xC;
    word44 = eax;
    enter(c, entry - 0x44, game::exe::fn::script::lua_key_to_text_00885400, game::exe::fn::hud::variant_append_text_008855b0 + 0x202);  // lua_key_to_text_00885400
    ebx = eax;
    edi = memory<u32>(ebx);
    { const u32 result = u32(edi); zero = result == 0; }
    word4 = 3;
    if (zero) goto at8857E4;
    ebp = memory<u32>(esi);
    word44 = 1;
    ecx = edi + ebp;
    word48 = ecx;
    ecx = esi;
    enter(c, entry - 0x48, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::variant_append_text_008855b0 + 0x221);  // NativeString_Resize
    edx = memory<u32>(ebx + 4);
    eax = memory<u32>(esi + 4);
    word44 = edi;
    word48 = edx;
    eax += ebp;
    word4C = eax;
    enter(c, entry - 0x4C, game::exe::fn::other::memcpy, game::exe::fn::hud::variant_append_text_008855b0 + 0x231);  // _memcpy
at8857E4:
    ecx = word20;
    { const u32 result = u32(ecx); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto at88580B;
    eax = word24;
    word44 = 1;
    eax += 1;
    word48 = eax;
    word4C = ecx;
    enter(c, entry - 0x4C, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::variant_append_text_008855b0 + 0x254);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x4C, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::variant_append_text_008855b0 + 0x25B);  // SizedStoragePool_ReturnBlock
at88580B:
    word44 = game::exe::var::rdata::rdata_CE55BC;
    ecx = entry - 0x1C;
    enter(c, entry - 0x44, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::variant_append_text_008855b0 + 0x269);  // NativeString_Assign
    edi = word1C;
    { const u32 result = u32(edi); zero = result == 0; }
    ebp = word18;
    word4 = 4;
    if (zero) goto at88584C;
    ebx = memory<u32>(esi);
    word44 = 1;
    ecx = edi + ebx;
    word48 = ecx;
    ecx = esi;
    enter(c, entry - 0x48, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::variant_append_text_008855b0 + 0x28C);  // NativeString_Resize
    edx = memory<u32>(esi + 4);
    word44 = edi;
    edx += ebx;
    word48 = ebp;
    word4C = edx;
    enter(c, entry - 0x4C, game::exe::fn::other::memcpy, game::exe::fn::hud::variant_append_text_008855b0 + 0x299);  // _memcpy
at88584C:
    { const u32 result = u32(ebp); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto at88586B;
    word44 = 1;
    edi += 1;
    word48 = edi;
    word4C = ebp;
    enter(c, entry - 0x4C, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::variant_append_text_008855b0 + 0x2B4);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x4C, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::variant_append_text_008855b0 + 0x2BB);  // SizedStoragePool_ReturnBlock
at88586B:
    edi = word28;
    eax = word2C;
    if (edi != memory<u32>(eax + 4)) goto at88587D;
    enter(c, entry - 0x40, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::variant_append_text_008855b0 + 0x2CD);  // LIBCRT_unmatched_00bf6713
at88587D:
    word44 = esi;
    ecx = edi + 0x1C;
    enter(c, entry - 0x44, game::exe::fn::hud::variant_append_text_008855b0, game::exe::fn::hud::variant_append_text_008855b0 + 0x2D6);  // variant_append_text_008855b0
    word44 = game::exe::var::rdata::rdata_CE5698;
    ecx = entry - 0x14;
    enter(c, entry - 0x44, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::variant_append_text_008855b0 + 0x2E4);  // NativeString_Assign
    edi = word14;
    { const u32 result = u32(edi); zero = result == 0; }
    ebp = word10;
    word4 = 5;
    if (zero) goto at8858C7;
    ebx = memory<u32>(esi);
    word44 = 1;
    ecx = edi + ebx;
    word48 = ecx;
    ecx = esi;
    enter(c, entry - 0x48, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::variant_append_text_008855b0 + 0x307);  // NativeString_Resize
    edx = memory<u32>(esi + 4);
    word44 = edi;
    edx += ebx;
    word48 = ebp;
    word4C = edx;
    enter(c, entry - 0x4C, game::exe::fn::other::memcpy, game::exe::fn::hud::variant_append_text_008855b0 + 0x314);  // _memcpy
at8858C7:
    { const u32 result = u32(ebp); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto at8858E6;
    word44 = 1;
    edi += 1;
    word48 = edi;
    word4C = ebp;
    enter(c, entry - 0x4C, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::variant_append_text_008855b0 + 0x32F);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x4C, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::variant_append_text_008855b0 + 0x336);  // SizedStoragePool_ReturnBlock
at8858E6:
    ecx = entry - 0x2C;
    enter(c, entry - 0x40, game::exe::fn::script::BSP_MissionLuaVariant_AdvancePair, game::exe::fn::hud::variant_append_text_008855b0 + 0x33F);  // MissionLuaVariant_AdvancePair
    edi = word2C;
    ebx = word28;
    ebp = word30;
    goto at885777;
at885900:
    word44 = game::exe::var::rdata::rdata_CE4CD4;
    ecx = entry - 0x14;
    enter(c, entry - 0x44, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::variant_append_text_008855b0 + 0x35E);  // NativeString_Assign
    ebx = word14;
    { const u32 result = u32(ebx); zero = result == 0; }
    ebp = word10;
    word4 = 6;
    if (zero) goto at885941;
    edi = memory<u32>(esi);
    word44 = 1;
    eax = ebx + edi;
    word48 = eax;
    ecx = esi;
    enter(c, entry - 0x48, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::variant_append_text_008855b0 + 0x381);  // NativeString_Resize
    ecx = memory<u32>(esi + 4);
    word44 = ebx;
    ecx += edi;
    word48 = ebp;
    word4C = ecx;
    enter(c, entry - 0x4C, game::exe::fn::other::memcpy, game::exe::fn::hud::variant_append_text_008855b0 + 0x38E);  // _memcpy
at885941:
    { const u32 result = u32(ebp); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto at885A18;
    word44 = 1;
    ebx += 1;
    word48 = ebx;
    word4C = ebp;
    enter(c, entry - 0x4C, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::variant_append_text_008855b0 + 0x3AD);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x4C, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::variant_append_text_008855b0 + 0x3B4);  // SizedStoragePool_ReturnBlock
    edi = word40;
    esi = word3C;
    ebx = word38;
    ebp = word34;
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 8; return;
at885979:
    if (eax != 6) goto at8859DE;
    word44 = game::exe::var::text::NIL;  // "<NIL>"
    ecx = entry - 0x2C;
    enter(c, entry - 0x44, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::variant_append_text_008855b0 + 0x3DC);  // NativeString_Assign
    ecx = arg1;
    edx = entry - 0x2C;
    word44 = edx;
    word4 = 7;
    enter(c, entry - 0x44, game::exe::fn::other::BSP_NativeString_Append, game::exe::fn::hud::variant_append_text_008855b0 + 0x3F2);  // NativeString_Append
    eax = word28;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto at885A18;
    ecx = word2C;
    word44 = 1;
    ecx += 1;
    word48 = ecx;
    word4C = eax;
    enter(c, entry - 0x4C, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::variant_append_text_008855b0 + 0x412);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x4C, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::variant_append_text_008855b0 + 0x419);  // SizedStoragePool_ReturnBlock
    edi = word40;
    esi = word3C;
    ebx = word38;
    ebp = word34;
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 8; return;
at8859DE:
    if (eax != 4) goto at885A18;
    word44 = game::exe::var::text::C_Ptr;  // " <C Ptr>"
    ecx = entry - 0x14;
    enter(c, entry - 0x44, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::variant_append_text_008855b0 + 0x441);  // NativeString_Assign
    ecx = arg1;
    edx = entry - 0x14;
    word44 = edx;
    word4 = 8;
    enter(c, entry - 0x44, game::exe::fn::other::BSP_NativeString_Append, game::exe::fn::hud::variant_append_text_008855b0 + 0x457);  // NativeString_Append
    ecx = entry - 0x14;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x40, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::hud::variant_append_text_008855b0 + 0x468);  // NativeString_DestroyStorage
at885A18:
    ecx = wordC;
    edi = word40;
    esi = word3C;
    ebx = word38;
    ebp = word34;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 8; return;
}

// 89A390
void Game_PlayNamedMovie(Game* self, s32 goToDebrief) {
    String string{};
    string.construct(pointer<char>(kText_movies));
    auto* characters = string.characters.get();
    String string2{};
    const s32 concat = exe::NativeString_Concat(&string, &string2, self);
    exe::Game_SetEndOfMissionMovie(g_E188A8, concat, goToDebrief);
    string2.destroy();
    if (characters) {
        Object_12* object = pointer<Object_12>(string.length + 1);
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, object, 1);
    }
    if (u8(goToDebrief) != 0) exe::Game_EndScene(g_E188A8, 0);
}

// ---- functions whose arguments come in registers
void enter_885470(Cpu& c) { enterPrivate(c, 1, [&] { return variant_to_short_text(incoming<Object_8*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<String*>(c, 0)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::Unit_BroadcastControlledPartFlag), "auto_menu", "Unit_BroadcastControlledPartFlag", GAME_MEMBER(Unit_BroadcastControlledPartFlag)},
    {EXE_ROW(fn::menu::fn_846FD0), "auto_menu", "function_846FD0", GAME_MEMBER(function_846FD0)},
    {EXE_ROW(fn::other::BSP_FixedStringBuilder_Construct), "auto_menu", "FixedStringBuilder_Construct", GAME_MEMBER(FixedStringBuilder_Construct)},
    {EXE_ROW(fn::other::BSP_FixedStringBuilder_Destruct), "auto_menu", "FixedStringBuilder_Destruct", GAME_MEMBER(FixedStringBuilder_Destruct)},
    {EXE_ROW(fn::menu::function_851F20), "auto_menu", "function_851F20", GAME_MEMBER(function_851F20)},
    {EXE_ROW(fn::other::BSP_FixedStringBuilder_AppendCString), "auto_menu", "FixedStringBuilder_AppendCString", GAME_MEMBER(FixedStringBuilder_AppendCString)},
    {EXE_ROW(fn::other::BSP_FixedStringBuilder_AppendInteger), "auto_menu", "FixedStringBuilder_AppendInteger", GAME_MEMBER(FixedStringBuilder_AppendInteger)},
    {EXE_ROW(fn::menu::text_buffer_append_format), "auto_menu", "text_buffer_append_format", GAME_MEMBER(text_buffer_append_format)},
    {EXE_ROW(fn::other::BSP_FixedStringBuilder_AppendNativeString), "auto_menu", "FixedStringBuilder_AppendNativeString", GAME_MEMBER(FixedStringBuilder_AppendNativeString)},
    {s32(game::exe::fn::hud::variant_to_short_text_00885470), "auto_menu", "variant_to_short_text", enter_885470},
    {EXE_ROW(fn::hud::variant_append_text_008855b0), "auto_menu", "variant_append_text", enter_8855B0},
    {EXE_ROW(fn::game::playNamedMovie), "auto_menu", "Game_PlayNamedMovie", GAME_REGISTERS(Game_PlayNamedMovie)},
};
extern "C" const x32::Fn k3a_00846FD0 = GAME_MEMBER(function_846FD0); extern "C" void k3_00846FD0(x32::Cpu& c) { k3a_00846FD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00851E90 = GAME_MEMBER(FixedStringBuilder_Construct); extern "C" void k3_00851E90(x32::Cpu& c) { k3a_00851E90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00851EC0 = GAME_MEMBER(FixedStringBuilder_Destruct); extern "C" void k3_00851EC0(x32::Cpu& c) { k3a_00851EC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00851F50 = GAME_MEMBER(FixedStringBuilder_AppendCString); extern "C" void k3_00851F50(x32::Cpu& c) { k3a_00851F50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00851FA0 = GAME_MEMBER(FixedStringBuilder_AppendInteger); extern "C" void k3_00851FA0(x32::Cpu& c) { k3a_00851FA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00852140 = GAME_MEMBER(FixedStringBuilder_AppendNativeString); extern "C" void k3_00852140(x32::Cpu& c) { k3a_00852140(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
