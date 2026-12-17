// xscript422490e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript422490e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xscript422490e {
namespace {
// 422490
void function_422490(CountedRecord* countedRecord, CountedRecord* countedRecord2) {
    for (; countedRecord != countedRecord2; countedRecord += 12) exe::CountedRecord_Destruct(countedRecord);
}

// 42A9A0
void function_42A9A0(Object_2* self, float x1) {
    self->field_1CC = x1;
}

// 42C090
void RandomWander_Evaluate(RandomWander* self) {
    float x = self->field_24 / self->field_28;
    if (!(1.0f > x)) x = 1.0f;
    const float x2 = 1.0f - x * x;
    const float x3 = self->field_10 + (self->field_4 - self->field_10) * x2;
    const float x4 = self->field_14 + x2 * (self->field_8 - self->field_14);
    const float x5 = self->field_C + (self->start00 - self->field_C) * x2;
    self->field_18 = x5;
    self->field_1C = x3;
    self->field_20 = x4;
    float x6 = self->field_24 / self->field_30;
    if (!(1.0f > x6)) x6 = 1.0f;
    const float x7 = 1.0f - x6 * x6;
    self->field_18 *= x7;
    self->field_1C *= x7;
    self->field_20 = x7 * self->field_20;
}

// 43C1C0
LuaValue* LuaValue_FormatSourceText(LuaValue* self, LuaObject* object) {
    if (exe::LuaObject_IsNil(object)) {
        exe::NativeString_Assign(self, kText_nil);
        return self;
    }
    if (exe::LuaObject_IsBoolean(object)) {
        s32 value{};
        if (exe::LuaObject_GetBoolean(object) == 0) {
            value = kText_false;
        }
        else {
            value = kText_true;
        }
        exe::NativeString_Assign(self, value);
        return self;
    }
    if (exe::LuaObject_IsInteger(object)) {
        exe::NativeString_FromInt(self, exe::LuaObject_GetInteger(object));
        return self;
    }
    if (exe::LuaObject_IsNumber(object)) {
        exe::NativeString_ConstructFromFloat(self, exe::LuaObject_GetNumber(object));
        return self;
    }
    String string{};
    String string2{};
    String string3{};
    String string4{};
    String* string5{};
    if (!exe::LuaObject_IsString(object)) {
        if (exe::LuaObject_IsLightUserdata(object)) {
            auto* toUserdata = exe::LuaObject_ToUserdata(object);
            if (!toUserdata) {
                exe::NativeString_Assign(self, kText_ptr_x);
                return self;
            }
            exe::NativeString_Assign(&string2, kText_x);
            auto* assign = exe::NativeString_Assign(&string3, kText_ptr);
            exe::NativeString_Concat(exe::NativeString_ConcatInt(assign, &string4, toUserdata->field_174), self, &string2);
            exe::NativeString_DestroyStorage(&string4);
            string5 = &string3;
            exe::NativeString_DestroyStorage(string5);
            exe::NativeString_DestroyStorage(&string2);
            return self;
        }
        if (exe::LuaObject_IsFunction(object)) {
            exe::NativeString_Assign(&string2, kText_x);
            auto* assign2 = exe::NativeString_Assign(&string3, kText_function);
            exe::NativeString_Concat(exe::NativeString_ConcatInt(assign2, &string4, exe::Lua_ToPointerThunk(object)), self, &string2);
            exe::NativeString_DestroyStorage(&string4);
            string5 = &string3;
            exe::NativeString_DestroyStorage(string5);
            exe::NativeString_DestroyStorage(&string2);
            return self;
        }
        exe::NativeString_Assign(&string2, kText_x);
        auto* typeName = exe::LuaObject_GetTypeName(object, &string);
        exe::NativeString_Concat(exe::NativeString_Concat(exe::NativeString_Assign(&string3, kText_other_type), &string4, typeName), self, &string2);
        exe::NativeString_DestroyStorage(&string4);
        exe::NativeString_DestroyStorage(&string3);
    }
    else {
        exe::NativeString_Assign(&string2, s32(game::exe::var::rdata::rdata_CE436C));
        exe::NativeString_Assign(&string, exe::LuaObject_GetString(object));
        exe::NativeString_Concat(exe::NativeString_Concat(exe::NativeString_Assign(&string4, s32(game::exe::var::rdata::rdata_CE436C)), &string3, &string), self, &string2);
        exe::NativeString_DestroyStorage(&string3);
        exe::NativeString_DestroyStorage(&string4);
    }
    string5 = &string;
    exe::NativeString_DestroyStorage(string5);
    exe::NativeString_DestroyStorage(&string2);
    return self;
}

// 43C530
// to be polished: plain form, because: plain form asked for
void enter_43C530(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false, less = false;
    const u32 entry = c.esp;
    const u32 aligned = (entry - 4) & 0xFFFFFFF8u;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &low4 = memory<u32>(aligned - 4);
    u32 &low8 = memory<u32>(aligned - 8), &lowC = memory<u32>(aligned - 0xC), &low3C = memory<u32>(aligned - 0x3C), &low40 = memory<u32>(aligned - 0x40);
    u32 &low44 = memory<u32>(aligned - 0x44), &low48 = memory<u32>(aligned - 0x48), &low4C = memory<u32>(aligned - 0x4C), &low50 = memory<u32>(aligned - 0x50);
    u32 &low54 = memory<u32>(aligned - 0x54), &low58 = memory<u32>(aligned - 0x58), &low5C = memory<u32>(aligned - 0x5C), &low60 = memory<u32>(aligned - 0x60);
    u32 &low64 = memory<u32>(aligned - 0x64), &low68 = memory<u32>(aligned - 0x68), &low6C = memory<u32>(aligned - 0x6C), &low70 = memory<u32>(aligned - 0x70);
    u32 &low74 = memory<u32>(aligned - 0x74), &low78 = memory<u32>(aligned - 0x78), &low7C = memory<u32>(aligned - 0x7C), &low80 = memory<u32>(aligned - 0x80);
    u32 &low84 = memory<u32>(aligned - 0x84), &low88 = memory<u32>(aligned - 0x88), &low8C = memory<u32>(aligned - 0x8C), &low90 = memory<u32>(aligned - 0x90);
    u32 &low94 = memory<u32>(aligned - 0x94), &low98 = memory<u32>(aligned - 0x98), &low9C = memory<u32>(aligned - 0x9C), &lowA0 = memory<u32>(aligned - 0xA0);
    u32 &lowA4 = memory<u32>(aligned - 0xA4), &lowA8 = memory<u32>(aligned - 0xA8), &lowAC = memory<u32>(aligned - 0xAC), &lowB0 = memory<u32>(aligned - 0xB0);
    u32 &lowB4 = memory<u32>(aligned - 0xB4), &lowB8 = memory<u32>(aligned - 0xB8), &lowBC = memory<u32>(aligned - 0xBC);
    word4 = ebp;
    ebp = (entry - 4);
    low4 = 0xFFFFFFFFu;
    low8 = game::exe::fn::eh::BSP_LuaTable_DumpSourceText;
    eax = memory<u32>(x32::g_fs);
    lowC = eax;
    memory<u32>(x32::g_fs) = (aligned - 0xC);
    eax = memory<u32>(game::exe::var::mission::storage);
    lowA8 = ebx;
    lowAC = esi;
    lowB0 = edi;
    edi = 0;
    low78 = edx;
    low74 = ecx;
    low8C = eax;
    low94 = edi;
    low90 = edi;
    lowB4 = 1;
    lowB8 = edx;
    ecx = aligned - 0x94;
    low4 = edi;
    enter(c, aligned - 0xB8, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_LuaTable_DumpSourceText + 0x52);  // NativeString_Resize
    ebx = low94;
    { const u32 left = ebx, right = edi, result = u32(left - right); carry = left < right; zero = result == 0; }
    esi = low90;
    if (carry || zero) goto at43C59A;
    lowB4 = ebx;
    lowB8 = 0x20u;
    lowBC = esi;
    enter(c, aligned - 0xBC, game::exe::fn::other::memset, game::exe::fn::script::BSP_LuaTable_DumpSourceText + 0x67);  // _memset
at43C59A:
    if (esi == edi) goto at43C5AA;
    lowB4 = ebx;
    lowB8 = 9;
    lowBC = esi;
    enter(c, aligned - 0xBC, game::exe::fn::other::memset, game::exe::fn::script::BSP_LuaTable_DumpSourceText + 0x77);  // _memset
at43C5AA:
    { const u32 left = arg1, right = edi, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    ecx = aligned - 0xA4;
    if (!less) goto at43C65B;
    lowB4 = game::exe::var::rdata::rdata_CE43A0;
    enter(c, aligned - 0xB4, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::script::BSP_LuaTable_DumpSourceText + 0x91);  // NativeString_Assign
    ecx = aligned - 0xA4;
    lowB4 = ecx;
    edx = aligned - 0x9C;
    lowB8 = edx;
    ecx = aligned - 0x94;
    part<u8>(low4, 0) = u8(1);
    enter(c, aligned - 0xB8, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::script::BSP_LuaTable_DumpSourceText + 0xAC);  // NativeString_Concat
    ecx = low8C;
    lowB4 = eax;
    part<u8>(low4, 0) = u8(2);
    enter(c, aligned - 0xB4, game::exe::fn::mission::appendText, game::exe::fn::script::BSP_LuaTable_DumpSourceText + 0xBE);  // SaveStorage_AppendArchiveBytes
    eax = low98;
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    part<u8>(low4, 0) = u8(1);
    if (zero) goto at43C615;
    ecx = low9C;
    lowB4 = 1;
    ecx += 1;
    lowB8 = ecx;
    lowBC = eax;
    enter(c, aligned - 0xBC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_LuaTable_DumpSourceText + 0xDE);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, aligned - 0xBC, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_LuaTable_DumpSourceText + 0xE5);  // SizedStoragePool_ReturnBlock
at43C615:
    ecx = lowA0;
    { const u32 left = ecx, right = edi, result = u32(left - right); zero = result == 0; }
    part<u8>(low4, 0) = u8(0);
    if (zero) goto at43C63C;
    eax = lowA4;
    lowB4 = 1;
    eax += 1;
    lowB8 = eax;
    lowBC = ecx;
    enter(c, aligned - 0xBC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_LuaTable_DumpSourceText + 0x105);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, aligned - 0xBC, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_LuaTable_DumpSourceText + 0x10C);  // SizedStoragePool_ReturnBlock
at43C63C:
    { const u32 left = esi, right = edi, result = u32(left - right); zero = result == 0; }
    low4 = 0xFFFFFFFFu;
    if (zero) goto at43CC03;
    lowB4 = 1;
    ebx += 1;
    lowB8 = ebx;
    lowBC = esi;
    goto at43CBF7;
at43C65B:
    lowB4 = game::exe::var::rdata::rdata_CE439C;
    enter(c, aligned - 0xB4, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::script::BSP_LuaTable_DumpSourceText + 0x135);  // NativeString_Assign
    eax = aligned - 0xA4;
    lowB4 = eax;
    ecx = aligned - 0x9C;
    lowB8 = ecx;
    ecx = aligned - 0x94;
    part<u8>(low4, 0) = u8(3);
    enter(c, aligned - 0xB8, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::script::BSP_LuaTable_DumpSourceText + 0x150);  // NativeString_Concat
    ecx = low8C;
    lowB4 = eax;
    part<u8>(low4, 0) = u8(4);
    enter(c, aligned - 0xB4, game::exe::fn::mission::appendText, game::exe::fn::script::BSP_LuaTable_DumpSourceText + 0x162);  // SaveStorage_AppendArchiveBytes
    eax = low98;
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    part<u8>(low4, 0) = u8(3);
    if (zero) goto at43C6B9;
    ecx = low9C;
    lowB4 = 1;
    ecx += 1;
    lowB8 = ecx;
    lowBC = eax;
    enter(c, aligned - 0xBC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_LuaTable_DumpSourceText + 0x182);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, aligned - 0xBC, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_LuaTable_DumpSourceText + 0x189);  // SizedStoragePool_ReturnBlock
at43C6B9:
    ecx = lowA0;
    { const u32 left = ecx, right = edi, result = u32(left - right); zero = result == 0; }
    part<u8>(low4, 0) = u8(0);
    if (zero) goto at43C6E0;
    eax = lowA4;
    lowB4 = 1;
    eax += 1;
    lowB8 = eax;
    lowBC = ecx;
    enter(c, aligned - 0xBC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_LuaTable_DumpSourceText + 0x1A9);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, aligned - 0xBC, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_LuaTable_DumpSourceText + 0x1B0);  // SizedStoragePool_ReturnBlock
at43C6E0:
    ecx = aligned - 0x24;
    enter(c, aligned - 0xB0, game::exe::fn::luaObject::construct, game::exe::fn::script::BSP_LuaTable_DumpSourceText + 0x1BC);  // LuaObject_Construct
    ecx = aligned - 0x38;
    part<u8>(low4, 0) = u8(5);
    enter(c, aligned - 0xB0, game::exe::fn::luaObject::construct, game::exe::fn::script::BSP_LuaTable_DumpSourceText + 0x1CD);  // LuaObject_Construct
    esi = low74;
    edx = aligned - 0x38;
    lowB4 = edx;
    eax = aligned - 0x24;
    lowB8 = eax;
    ecx = esi;
    part<u8>(low4, 0) = u8(6);
    enter(c, aligned - 0xB8, game::exe::fn::mission::firstPair, game::exe::fn::script::BSP_LuaTable_DumpSourceText + 0x1ED);  // LuaObject_IterateFirst
    ecx = aligned - 0x24;
    lowB4 = ecx;
    ecx = esi;
    enter(c, aligned - 0xB4, game::exe::fn::mission::pairsOver, game::exe::fn::script::BSP_LuaTable_DumpSourceText + 0x1FC);  // LuaObject_IsUnbound
    if (u8(eax) != 0) goto at43CAEC;
at43C734:
    lowB4 = 1;
    lowB8 = 3;
    ecx = aligned - 0x88;
    low88 = edi;
    low84 = edi;
    enter(c, aligned - 0xB8, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_LuaTable_DumpSourceText + 0x219);  // NativeString_Resize
    eax = low84;
    if (eax == edi) goto at43C767;
    edx = low88;
    edx += 1;
    lowB4 = edx;
    lowB8 = game::exe::var::rdata::rdata_CE4398;  // "] ="
    lowBC = eax;
    enter(c, aligned - 0xBC, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_LuaTable_DumpSourceText + 0x234);  // _memcpy
at43C767:
    lowB4 = 1;
    lowB8 = 2;
    ecx = aligned - 0x9C;
    part<u8>(low4, 0) = u8(7);
    low9C = edi;
    low98 = edi;
    enter(c, aligned - 0xB8, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_LuaTable_DumpSourceText + 0x254);  // NativeString_Resize
    ebx = low98;
    if (ebx == edi) goto at43C7A2;
    eax = low9C;
    eax += 1;
    lowB4 = eax;
    lowB8 = game::exe::var::rdata::rdata_CE4394;
    lowBC = ebx;
    enter(c, aligned - 0xBC, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_LuaTable_DumpSourceText + 0x26F);  // _memcpy
at43C7A2:
    edx = aligned - 0x24;
    ecx = aligned - 0x40;
    part<u8>(low4, 0) = u8(8);
    enter(c, aligned - 0xB0, game::exe::fn::script::BSP_LuaValue_FormatSourceText, game::exe::fn::script::BSP_LuaTable_DumpSourceText + 0x28A);  // LuaValue_FormatSourceText
    esi = eax;
    ecx = aligned - 0x9C;
    lowB4 = ecx;
    edx = aligned - 0x58;
    lowB8 = edx;
    ecx = aligned - 0x94;
    part<u8>(low4, 0) = u8(9);
    enter(c, aligned - 0xB8, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::script::BSP_LuaTable_DumpSourceText + 0x2A7);  // NativeString_Concat
    lowB4 = esi;
    ecx = aligned - 0x50;
    lowB8 = ecx;
    ecx = eax;
    part<u8>(low4, 0) = u8(0xAu);
    enter(c, aligned - 0xB8, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::script::BSP_LuaTable_DumpSourceText + 0x2BC);  // NativeString_Concat
    edx = aligned - 0x88;
    lowB4 = edx;
    ecx = aligned - 0x68;
    lowB8 = ecx;
    ecx = eax;
    part<u8>(low4, 0) = u8(0xBu);
    enter(c, aligned - 0xB8, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::script::BSP_LuaTable_DumpSourceText + 0x2D5);  // NativeString_Concat
    esi = low8C;
    lowB4 = eax;
    ecx = esi;
    part<u8>(low4, 0) = u8(0xCu);
    enter(c, aligned - 0xB4, game::exe::fn::mission::appendText, game::exe::fn::script::BSP_LuaTable_DumpSourceText + 0x2E9);  // SaveStorage_AppendArchiveBytes
    eax = low64;
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    part<u8>(low4, 0) = u8(0xBu);
    if (zero) goto at43C840;
    ecx = low68;
    lowB4 = 1;
    ecx += 1;
    lowB8 = ecx;
    lowBC = eax;
    enter(c, aligned - 0xBC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_LuaTable_DumpSourceText + 0x309);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, aligned - 0xBC, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_LuaTable_DumpSourceText + 0x310);  // SizedStoragePool_ReturnBlock
at43C840:
    ecx = low4C;
    { const u32 left = ecx, right = edi, result = u32(left - right); zero = result == 0; }
    part<u8>(low4, 0) = u8(0xAu);
    if (zero) goto at43C867;
    eax = low50;
    lowB4 = 1;
    eax += 1;
    lowB8 = eax;
    lowBC = ecx;
    enter(c, aligned - 0xBC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_LuaTable_DumpSourceText + 0x330);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, aligned - 0xBC, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_LuaTable_DumpSourceText + 0x337);  // SizedStoragePool_ReturnBlock
at43C867:
    ecx = low54;
    { const u32 left = ecx, right = edi, result = u32(left - right); zero = result == 0; }
    part<u8>(low4, 0) = u8(9);
    if (zero) goto at43C88E;
    eax = low58;
    lowB4 = 1;
    eax += 1;
    lowB8 = eax;
    lowBC = ecx;
    enter(c, aligned - 0xBC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_LuaTable_DumpSourceText + 0x357);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, aligned - 0xBC, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_LuaTable_DumpSourceText + 0x35E);  // SizedStoragePool_ReturnBlock
at43C88E:
    ecx = low3C;
    { const u32 left = ecx, right = edi, result = u32(left - right); zero = result == 0; }
    part<u8>(low4, 0) = u8(8);
    if (zero) goto at43C8B5;
    eax = low40;
    lowB4 = 1;
    eax += 1;
    lowB8 = eax;
    lowBC = ecx;
    enter(c, aligned - 0xBC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_LuaTable_DumpSourceText + 0x37E);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, aligned - 0xBC, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_LuaTable_DumpSourceText + 0x385);  // SizedStoragePool_ReturnBlock
at43C8B5:
    { const u32 left = ebx, right = edi, result = u32(left - right); zero = result == 0; }
    part<u8>(low4, 0) = u8(7);
    if (zero) goto at43C8D8;
    eax = low9C;
    lowB4 = 1;
    eax += 1;
    lowB8 = eax;
    lowBC = ebx;
    enter(c, aligned - 0xBC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_LuaTable_DumpSourceText + 0x3A1);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, aligned - 0xBC, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_LuaTable_DumpSourceText + 0x3A8);  // SizedStoragePool_ReturnBlock
at43C8D8:
    ecx = low84;
    { const u32 left = ecx, right = edi, result = u32(left - right); zero = result == 0; }
    part<u8>(low4, 0) = u8(6);
    if (zero) goto at43C8FF;
    eax = low88;
    lowB4 = 1;
    eax += 1;
    lowB8 = eax;
    lowBC = ecx;
    enter(c, aligned - 0xBC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_LuaTable_DumpSourceText + 0x3C8);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, aligned - 0xBC, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_LuaTable_DumpSourceText + 0x3CF);  // SizedStoragePool_ReturnBlock
at43C8FF:
    ecx = aligned - 0x38;
    enter(c, aligned - 0xB0, game::exe::fn::luaObject::isTable, game::exe::fn::script::BSP_LuaTable_DumpSourceText + 0x3D8);  // LuaObject_IsTable
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    lowB4 = 1;
    if (zero) goto at43C9A1;
    lowB8 = 1;
    ecx = aligned - 0x80;
    low80 = edi;
    low7C = edi;
    enter(c, aligned - 0xB8, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_LuaTable_DumpSourceText + 0x3F5);  // NativeString_Resize
    eax = low7C;
    if (eax == edi) goto at43C943;
    edx = low80;
    edx += 1;
    lowB4 = edx;
    lowB8 = game::exe::var::rdata::rdata_CE4390;
    lowBC = eax;
    enter(c, aligned - 0xBC, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_LuaTable_DumpSourceText + 0x410);  // _memcpy
at43C943:
    eax = aligned - 0x80;
    lowB4 = eax;
    ecx = esi;
    part<u8>(low4, 0) = u8(0xDu);
    enter(c, aligned - 0xB4, game::exe::fn::mission::appendText, game::exe::fn::script::BSP_LuaTable_DumpSourceText + 0x427);  // SaveStorage_AppendArchiveBytes
    eax = low7C;
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    part<u8>(low4, 0) = u8(6);
    if (zero) goto at43C97E;
    ecx = low80;
    lowB4 = 1;
    ecx += 1;
    lowB8 = ecx;
    lowBC = eax;
    enter(c, aligned - 0xBC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_LuaTable_DumpSourceText + 0x447);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, aligned - 0xBC, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_LuaTable_DumpSourceText + 0x44E);  // SizedStoragePool_ReturnBlock
at43C97E:
    ecx = arg2;
    edx = arg1;
    edx += 0xFFFFFFFFu;
    lowB4 = ecx;
    lowB8 = edx;
    edx = low78;
    edx += 1;
    ecx = aligned - 0x38;
    enter(c, aligned - 0xB8, game::exe::fn::script::BSP_LuaTable_DumpSourceText, game::exe::fn::script::BSP_LuaTable_DumpSourceText + 0x46C);  // LuaTable_DumpSourceText
    goto at43CABD;
at43C9A1:
    lowB8 = 2;
    ecx = aligned - 0xA4;
    lowA4 = edi;
    lowA0 = edi;
    enter(c, aligned - 0xB8, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_LuaTable_DumpSourceText + 0x484);  // NativeString_Resize
    esi = lowA0;
    { const u32 left = esi, right = edi, result = u32(left - right); zero = result == 0; }
    ebx = lowA4;
    if (zero) goto at43C9D2;
    eax = ebx + 1;
    lowB4 = eax;
    lowB8 = game::exe::var::rdata::rdata_CE438C;
    lowBC = esi;
    enter(c, aligned - 0xBC, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_LuaTable_DumpSourceText + 0x49F);  // _memcpy
at43C9D2:
    edx = aligned - 0x38;
    ecx = aligned - 0x70;
    part<u8>(low4, 0) = u8(0xEu);
    enter(c, aligned - 0xB0, game::exe::fn::script::BSP_LuaValue_FormatSourceText, game::exe::fn::script::BSP_LuaTable_DumpSourceText + 0x4B7);  // LuaValue_FormatSourceText
    lowB4 = eax;
    edx = game::exe::var::rdata::rdata_CE3A90;
    ecx = aligned - 0x60;
    part<u8>(low4, 0) = u8(0xFu);
    enter(c, aligned - 0xB4, game::exe::fn::other::BSP_NativeString_ConstructPrefixedHeader, game::exe::fn::script::BSP_LuaTable_DumpSourceText + 0x4CE);  // NativeString_ConstructPrefixedHeader
    ecx = aligned - 0xA4;
    lowB4 = ecx;
    edx = aligned - 0x48;
    lowB8 = edx;
    ecx = eax;
    part<u8>(low4, 0) = u8(0x10u);
    enter(c, aligned - 0xB8, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::script::BSP_LuaTable_DumpSourceText + 0x4E7);  // NativeString_Concat
    ecx = low8C;
    lowB4 = eax;
    part<u8>(low4, 0) = u8(0x11u);
    enter(c, aligned - 0xB4, game::exe::fn::mission::appendText, game::exe::fn::script::BSP_LuaTable_DumpSourceText + 0x4F9);  // SaveStorage_AppendArchiveBytes
    eax = low44;
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    part<u8>(low4, 0) = u8(0x10u);
    if (zero) goto at43CA50;
    ecx = low48;
    lowB4 = 1;
    ecx += 1;
    lowB8 = ecx;
    lowBC = eax;
    enter(c, aligned - 0xBC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_LuaTable_DumpSourceText + 0x519);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, aligned - 0xBC, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_LuaTable_DumpSourceText + 0x520);  // SizedStoragePool_ReturnBlock
at43CA50:
    ecx = low5C;
    { const u32 left = ecx, right = edi, result = u32(left - right); zero = result == 0; }
    part<u8>(low4, 0) = u8(0xFu);
    if (zero) goto at43CA77;
    eax = low60;
    lowB4 = 1;
    eax += 1;
    lowB8 = eax;
    lowBC = ecx;
    enter(c, aligned - 0xBC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_LuaTable_DumpSourceText + 0x540);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, aligned - 0xBC, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_LuaTable_DumpSourceText + 0x547);  // SizedStoragePool_ReturnBlock
at43CA77:
    ecx = low6C;
    { const u32 left = ecx, right = edi, result = u32(left - right); zero = result == 0; }
    part<u8>(low4, 0) = u8(0xEu);
    if (zero) goto at43CA9E;
    eax = low70;
    lowB4 = 1;
    eax += 1;
    lowB8 = eax;
    lowBC = ecx;
    enter(c, aligned - 0xBC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_LuaTable_DumpSourceText + 0x567);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, aligned - 0xBC, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_LuaTable_DumpSourceText + 0x56E);  // SizedStoragePool_ReturnBlock
at43CA9E:
    { const u32 left = esi, right = edi, result = u32(left - right); zero = result == 0; }
    part<u8>(low4, 0) = u8(6);
    if (zero) goto at43CABD;
    lowB4 = 1;
    eax = ebx + 1;
    lowB8 = eax;
    lowBC = esi;
    enter(c, aligned - 0xBC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_LuaTable_DumpSourceText + 0x586);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, aligned - 0xBC, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_LuaTable_DumpSourceText + 0x58D);  // SizedStoragePool_ReturnBlock
at43CABD:
    esi = low74;
    eax = aligned - 0x38;
    lowB4 = eax;
    ecx = aligned - 0x24;
    lowB8 = ecx;
    ecx = esi;
    enter(c, aligned - 0xB8, game::exe::fn::mission::nextPair, game::exe::fn::script::BSP_LuaTable_DumpSourceText + 0x5A5);  // LuaObject_IterateNext
    edx = aligned - 0x24;
    lowB4 = edx;
    ecx = esi;
    enter(c, aligned - 0xB4, game::exe::fn::mission::pairsOver, game::exe::fn::script::BSP_LuaTable_DumpSourceText + 0x5B4);  // LuaObject_IsUnbound
    if (u8(eax) == 0) goto at43C734;
at43CAEC:
    { const u32 left = low78, right = edi, result = u32(left - right); zero = result == 0; }
    ebx = game::exe::var::rdata::rdata_CE4388;
    if (!zero) goto at43CAFC;
    ebx = game::exe::var::rdata::rdata_CE4384;
at43CAFC:
    eax = ebx;
    lowA4 = edi;
    lowA0 = edi;
    edx = eax + 1;
at43CB10:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != 0) goto at43CB10;
    eax -= edx;
    lowB4 = 1;
    lowB8 = eax;
    ecx = aligned - 0xA4;
    enter(c, aligned - 0xB8, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_LuaTable_DumpSourceText + 0x5F7);  // NativeString_Resize
    esi = lowA0;
    { const u32 left = esi, right = edi, result = u32(left - right); zero = result == 0; }
    edi = lowA4;
    if (zero) goto at43CB41;
    eax = edi + 1;
    lowB4 = eax;
    lowB8 = ebx;
    lowBC = esi;
    enter(c, aligned - 0xBC, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_LuaTable_DumpSourceText + 0x60E);  // _memcpy
at43CB41:
    ecx = aligned - 0xA4;
    lowB4 = ecx;
    edx = aligned - 0x70;
    setLow(ebx, 0x12u);
    lowB8 = edx;
    ecx = aligned - 0x94;
    part<u8>(low4, 0) = u8(u8(ebx));
    enter(c, aligned - 0xB8, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::script::BSP_LuaTable_DumpSourceText + 0x62D);  // NativeString_Concat
    ecx = low8C;
    lowB4 = eax;
    part<u8>(low4, 0) = u8(0x13u);
    enter(c, aligned - 0xB4, game::exe::fn::mission::appendText, game::exe::fn::script::BSP_LuaTable_DumpSourceText + 0x63F);  // SaveStorage_AppendArchiveBytes
    eax = low6C;
    { const u32 result = u32(eax); zero = result == 0; }
    part<u8>(low4, 0) = u8(u8(ebx));
    if (zero) goto at43CB95;
    ecx = low70;
    lowB4 = 1;
    ecx += 1;
    lowB8 = ecx;
    lowBC = eax;
    enter(c, aligned - 0xBC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_LuaTable_DumpSourceText + 0x65E);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, aligned - 0xBC, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_LuaTable_DumpSourceText + 0x665);  // SizedStoragePool_ReturnBlock
at43CB95:
    { const u32 result = u32(esi); zero = result == 0; }
    part<u8>(low4, 0) = u8(6);
    if (zero) goto at43CBB4;
    lowB4 = 1;
    eax = edi + 1;
    lowB8 = eax;
    lowBC = esi;
    enter(c, aligned - 0xBC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_LuaTable_DumpSourceText + 0x67D);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, aligned - 0xBC, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_LuaTable_DumpSourceText + 0x684);  // SizedStoragePool_ReturnBlock
at43CBB4:
    ecx = aligned - 0x38;
    part<u8>(low4, 0) = u8(5);
    enter(c, aligned - 0xB0, game::exe::fn::lua::end, game::exe::fn::script::BSP_LuaTable_DumpSourceText + 0x695);  // LuaObject_Destruct
    ecx = aligned - 0x24;
    part<u8>(low4, 0) = u8(0);
    enter(c, aligned - 0xB0, game::exe::fn::lua::end, game::exe::fn::script::BSP_LuaTable_DumpSourceText + 0x6A9);  // LuaObject_Destruct
    eax = low90;
    { const u32 result = u32(eax); zero = result == 0; }
    low4 = 0xFFFFFFFFu;
    if (zero) goto at43CC03;
    ecx = low94;
    lowB4 = 1;
    ecx += 1;
    lowB8 = ecx;
    lowBC = eax;
at43CBF7:
    enter(c, aligned - 0xBC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_LuaTable_DumpSourceText + 0x6CC);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, aligned - 0xBC, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_LuaTable_DumpSourceText + 0x6D3);  // SizedStoragePool_ReturnBlock
at43CC03:
    ecx = lowC;
    edi = lowB0;
    esi = lowAC;
    memory<u32>(x32::g_fs) = ecx;
    ebx = lowA8;
    ebp = word4;
    c.esp = entry + 0xC; return;
}

// 43D8F0
void LuaTable_CopyIntoPropertyBag(LuaTable* self, PropertyMap* bag) {
    struct { LuaObject part; u8 rest[12]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    exe::LuaObject_Construct(&luaObject2);
    struct { LuaObject part; u8 rest[12]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    exe::LuaObject_Construct(&luaObject);
    exe::LuaObject_IterateFirst(self, &luaObject2, &luaObject);
    LuaObject* isUnbound = pointer<LuaObject>(exe::LuaObject_IsUnbound(&luaObject2));
    while (u8(addressOf(isUnbound)) == 0) {
        const s32 string = exe::LuaObject_GetString(&luaObject2);
        exe::PropertyMap_EraseByName(bag, self, string);
        if (!exe::LuaObject_IsTable(&luaObject)) {
            if (!exe::LuaObject_IsInteger(&luaObject)) {
                if (!exe::LuaObject_IsBoolean(&luaObject)) {
                    if (!exe::LuaObject_IsNumber(&luaObject)) {
                        if (exe::LuaObject_IsString(&luaObject)) {
                            exe::ScenePropertyBag_AddStringProperty(bag, string, exe::LuaObject_GetString(&luaObject));
                        }
                    }
                    else {
                        exe::ScenePropertyBag_AddFloatProperty(bag, string, exe::LuaObject_GetNumber(&luaObject));
                    }
                }
                else {
                    exe::ScenePropertyBag_AddBoolProperty(bag, string, exe::LuaObject_GetBoolean(&luaObject));
                }
            }
            else {
                exe::ScenePropertyBag_AddIntProperty(bag, string, exe::LuaObject_GetInteger(&luaObject));
            }
        }
        else {
            auto* allocate2 = as<ScenePropertyBag>(allocate(276u));
            PropertyMap* construct{};
            if (!allocate2) {
                construct = nullptr;
            }
            else {
                construct = exe::ScenePropertyBag_Construct(allocate2, 0);
            }
            exe::ScenePropertyBag_AddSubBagProperty(bag, string, construct);
            exe::LuaTable_CopyIntoPropertyBag(&luaObject, construct);
        }
        exe::LuaObject_IterateNext(self, &luaObject2, &luaObject);
        isUnbound = pointer<LuaObject>(exe::LuaObject_IsUnbound(&luaObject2));
    }
    exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Destruct(&luaObject, isUnbound));
}

// 440AC0
void GunClass_ReadLuaExplosionEfx(DeviceClass* self, LuaObject* luaObject) {
    Ref<LuaObject> local{};
    local.address = addressOf(luaObject);
    auto* local2 = local.get();
    exe::DamageableClass_ReadLuaFields(self, local2);
    struct { LuaObject part; u8 rest[12]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    exe::LuaObject_GetByName(local2, &luaObject2, kText_ExplosionEfx);
    EffectHandle effectHandle{};
    u32 value{};
    Ref<LuaObject>* acquire{};
    if (!exe::LuaObject_IsNil(&luaObject2)) {
        acquire = exe::EffectHandle_Acquire(&effectHandle, exe::LuaObject_GetInteger(&luaObject2), 1);
        value = 2u;
    }
    else {
        local.address = 0;
        acquire = &local;
        value = 1u;
    }
    auto* acquire2 = (*acquire).get();
    auto* luaObject_70 = self->luaObject_70.get();
    const s32 global_CE2220 = g_CE2220;
    if (luaObject_70 != acquire2) {
        self->luaObject_70.address = addressOf(acquire2);
        if (acquire2) acquire2 = call<LuaObject*>(imported(kImport_InterlockedIncrement), 0, {&acquire2->kind});
        if (luaObject_70) {
            acquire2 = call<LuaObject*>(u32(global_CE2220), 0, {&luaObject_70->kind});
            if (!acquire2) acquire2 = callVirtual<LuaObject*>(luaObject_70, 0);
        }
    }
    if (value & 2) {
        auto* luaObject_0 = effectHandle.luaObject_0.get();
        value &= 0xFDu;
        if (!luaObject_0) {
            acquire2 = luaObject_0;
        }
        else {
            acquire2 = call<LuaObject*>(u32(global_CE2220), 0, {&luaObject_0->kind});
            if (!acquire2) acquire2 = callVirtual<LuaObject*>(luaObject_0, 0);
            effectHandle.luaObject_0.address = 0;
        }
    }
    if (value & 1) {
        acquire2 = local.get();
        if (acquire2) {
            acquire2 = call<LuaObject*>(u32(global_CE2220), 0, {&acquire2->kind});
            if (!acquire2) acquire2 = callVirtual<LuaObject*>(local.get(), 0);
        }
    }
    exe::LuaObject_Destruct(&luaObject2, acquire2);
}

// 440CF0
s32 function_440CF0(u32 value, s32 arg1, s32 arg2, s32 arg3) {
    exe::std_Uninit_fill_n_LuaObject(arg1, arg2, arg3, value, arg3, value & 0xFFFFFF00u);
    return arg1 + arg2 * 20;
}

// 440F50
// to polish: 5 places without a name
void DeviceEntity_OnKilledLua(GunBase* self) {
    if (self->field_70 == 1) {
        struct { String part; u8 rest[16]; } string_{};
        String& string = string_.part;
        exe::NativeString_Assign(&string, kText_destroyed);
        callVirtual(self, 101, {&string, 0});
        string.destroy();
        auto* child_3C = self->field_3C.get();
        if (callVirtual<bool>(child_3C, 23, {27}) && child_3C->field_538->field_175 == 0) callVirtual(child_3C, 106);
        auto* child_3C2 = self->field_3C.get();
        if (child_3C2->field_5C != 0 && child_3C2->field_5D == 0 && child_3C2->field_60 == 0 && child_3C2->field_5E == 0) {
            auto* child_70 = self->field_354->field_70.get();
            const s32 global_CE221C = g_CE221C;
            if (!child_70) {
                child_70 = nullptr;
            }
            else {
                call(u32(global_CE221C), 0, {advance(child_70, 4)});
            }
            if (child_70) {
                auto* child_4 = self->field_344.field_4.get();
                auto* object = &self->field_344;
                s32 value{};
                if (child_4 && object->field_8 - s32(addressOf(child_4)) >> 2 != 0) {
                    child_4 = exe::function_43F8E0(object, 0);
                    value = *child_4 + 12;
                }
                else {
                    value = game::exe::var::nowhere;
                }
                if (self->field_C8 == 0) exe::EntityPose_RefreshWorld(self, child_4);
                exe::Vector3f_TransformProjectPoint(&string, value, &self->field_CC, 0);
                const s32 transformAffinePoint = exe::Vector3f_TransformAffinePoint(&string, advance(&string, 12), exe::Node_GetInverseWorldMatrix(self->field_360->field_160->node_C));
                auto* node_C = self->field_360->field_160->node_C.get();
                Ref<Object_16> local{};
                local.address = 0;
                if (child_70) {
                    local.address = addressOf(child_70);
                    call(u32(global_CE221C), 0, {advance(child_70, 4)});
                }
                PointEffect pointEffect{};
                auto* create = exe::PointEffect_Create(&pointEffect, node_C, local, transformAffinePoint, 1, 0, 0);
                auto* create2 = (*create).get();
                auto* child_0 = pointEffect.field_0.get();
                if (child_0 && call<s32>(imported(kImport_InterlockedDecrement), 0, {advance(child_0, 4)}) == 0) callVirtual(child_0, 0);
                create2->field_9 = 1;
            }
            if (child_70 && call<s32>(imported(kImport_InterlockedDecrement), 0, {advance(child_70, 4)}) == 0) callVirtual(child_70, 0);
        }
    }
    exe::UnitTickableEntity_OnKilled(self);
}

// 441210
void LuaObjectVector_Tidy(LuaObjectVector* self, LuaObject* destruct) {
    auto* luaObject_4 = self->luaObject_4.get();
    if (luaObject_4) {
        auto* luaObject_8 = self->luaObject_8.get();
        for (; luaObject_4 != luaObject_8; luaObject_4 = advance(luaObject_4, 20)) {
            destruct = exe::LuaObject_Destruct(luaObject_4, destruct);
        }
        exe::free(self->luaObject_4);
    }
    self->luaObject_4.address = 0;
    self->luaObject_8.address = 0;
    self->field_C = 0;
}

// 4413C0
void thunk_BSP_LuaObjectVector_Tidy(LuaObjectVector* self) {
    exe::LuaObjectVector_Tidy(self);
}

// 4413D0
void function_4413D0() {
    CharacterString characterString{};
    characterString.field_18 = 15;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, kText_vector_T_too_long, 18);
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
    logic_error_std.field_0 = kTable_length_error_std;
    exe::throwException(&logic_error_std, s32(game::exe::var::rdata::rdata_D83F98));
    return;
}

// ---- functions whose arguments come in registers
void enter_441210(Cpu& c) { enterPrivate(c, 0, [&] { return LuaObjectVector_Tidy(incoming<LuaObjectVector*>(c.ecx), incoming<LuaObject*>(c.eax)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::script::fn_422490), "auto_script", "function_422490", GAME_STDCALL(function_422490)},
    {EXE_ROW(fn::script::setShakeDecayCall), "auto_script", "function_42A9A0", GAME_MEMBER(function_42A9A0)},
    {EXE_ROW(fn::script::BSP_RandomWander_Evaluate), "auto_script", "RandomWander_Evaluate", GAME_MEMBER(RandomWander_Evaluate)},
    {EXE_ROW(fn::script::BSP_LuaValue_FormatSourceText), "auto_script", "LuaValue_FormatSourceText", GAME_REGISTERS(LuaValue_FormatSourceText)},
    {s32(game::exe::fn::script::BSP_LuaTable_DumpSourceText), "auto_script", "LuaTable_DumpSourceText", enter_43C530},
    {EXE_ROW(fn::luaTable::copyIntoPropertyBag), "auto_script", "LuaTable_CopyIntoPropertyBag", GAME_REGISTERS(LuaTable_CopyIntoPropertyBag)},
    {EXE_ROW(fn::weapons::BSP_GunClass_ReadLuaExplosionEfx), "auto_script", "GunClass_ReadLuaExplosionEfx", GAME_MEMBER(GunClass_ReadLuaExplosionEfx)},
    {EXE_ROW(fn::script::fn_440CF0), "auto_script", "function_440CF0", GAME_MEMBER(function_440CF0)},
    {EXE_ROW(fn::device::isActive), "auto_script", "DeviceEntity_OnKilledLua", GAME_MEMBER(DeviceEntity_OnKilledLua)},
    {s32(game::exe::fn::script::BSP_LuaObjectVector_Tidy), "auto_script", "LuaObjectVector_Tidy", enter_441210},
    {EXE_ROW(fn::script::thunk_BSP_LuaObjectVector_Tidy), "auto_script", "thunk_BSP_LuaObjectVector_Tidy", GAME_MEMBER(thunk_BSP_LuaObjectVector_Tidy)},
    {EXE_ROW(fn::script::fn_4413D0), "auto_script", "function_4413D0", GAME_STDCALL(function_4413D0)},
};
extern "C" const x32::Fn k3a_0043D8F0 = GAME_REGISTERS(LuaTable_CopyIntoPropertyBag); extern "C" void k3_0043D8F0(x32::Cpu& c) { k3a_0043D8F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00422490 = GAME_STDCALL(function_422490); extern "C" void k3_00422490(x32::Cpu& c) { k3a_00422490(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0043C1C0 = GAME_REGISTERS(LuaValue_FormatSourceText); extern "C" void k3_0043C1C0(x32::Cpu& c) { k3a_0043C1C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00440AC0 = GAME_MEMBER(GunClass_ReadLuaExplosionEfx); extern "C" void k3_00440AC0(x32::Cpu& c) { k3a_00440AC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00440CF0 = GAME_MEMBER(function_440CF0); extern "C" void k3_00440CF0(x32::Cpu& c) { k3a_00440CF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004413D0 = GAME_STDCALL(function_4413D0); extern "C" void k3_004413D0(x32::Cpu& c) { k3a_004413D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0042C090 = GAME_MEMBER(RandomWander_Evaluate); extern "C" void k3_0042C090(x32::Cpu& c) { k3a_0042C090(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_0043C530 = &::game::xscript422490e::enter_43C530; extern "C" void k3_0043C530(x32::Cpu& c) { k3a_0043C530(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00441210 = &::game::xscript422490e::enter_441210; extern "C" void k3_00441210(x32::Cpu& c) { k3a_00441210(c); }   // K3 direct target (batch 6: adapter of this module)
