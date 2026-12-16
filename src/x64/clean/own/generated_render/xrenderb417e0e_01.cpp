// xrenderb417e0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderb417e0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xrenderb417e0e {
namespace {
// B417E0
void DrawSection_SetInstanceGeneratorBinding(DrawSection* self, Object_2* object) {
    auto* child_5C = self->field_5C.get();
    if (child_5C != object) {
        self->field_5C.address = addressOf(object);
        hold(object);
        if (child_5C && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_5C->field_4}) == 0) callVirtual(child_5C, 0);
    }
}

// B41830
void ShaderDescriptor_ReadSamplerTable(ShaderDescriptor* self, LuaObject* luaObject) {
    struct { LuaObject part; u8 rest[16]; } luaObject5_{};
    LuaObject& luaObject5 = luaObject5_.part;
    const bool isTable = exe::LuaObject_IsTable(exe::LuaObject_GetByName(luaObject, &luaObject5, kText_Samplers));
    exe::LuaObject_Destruct(&luaObject5, isTable);
    if (!isTable) return;
    struct { LuaObject part; u8 rest[16]; } luaObject3_{};
    LuaObject& luaObject3 = luaObject3_.part;
    exe::LuaObject_GetByName(luaObject, &luaObject3, kText_Samplers);
    struct { LuaObject part; u8 rest[16]; } luaObject4_{};
    LuaObject& luaObject4 = luaObject4_.part;
    exe::LuaObject_Construct(&luaObject4);
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    exe::LuaObject_Construct(&luaObject2);
    exe::LuaObject_IterateFirst(&luaObject3, &luaObject4, &luaObject2);
    s32 isUnbound = exe::LuaObject_IsUnbound(&luaObject2);
    while (u8(isUnbound) == 0) {
        if (exe::LuaObject_IsInteger(&luaObject4)) {
            const s32 sampler = exe::ShaderStateDefinitions_ReadSampler(g_108FE90, &luaObject2);
            auto* pointerArray = &self->field_C4;
            const s32 capacity = pointerArray->capacity;
            if (pointerArray->count == capacity) {
                s32 value = capacity + 4;
                if (value <= 6) value = 6;
                exe::PointerArray_ReserveMinimumSix(pointerArray, value);
            }
            auto* p = &pointerArray->block->items_0[pointerArray->count];
            if (p) *p = sampler;
            ++pointerArray->count;
        }
        exe::LuaObject_IterateNext(&luaObject3, &luaObject4, &luaObject2);
        isUnbound = exe::LuaObject_IsUnbound(&luaObject2);
    }
    exe::LuaObject_Destruct(&luaObject3, exe::LuaObject_Destruct(&luaObject4, exe::LuaObject_Destruct(&luaObject2, isUnbound)));
}

// B419B0
void ShaderDescriptor_AppendFieldTable(LuaObject* luaObject, PointerArray* pointerArray, s32 arg3) {
    struct { LuaObject part; u8 rest[16]; } luaObject5_{};
    LuaObject& luaObject5 = luaObject5_.part;
    const bool isTable = exe::LuaObject_IsTable(exe::LuaObject_GetByNativeString(luaObject, &luaObject5, arg3));
    exe::LuaObject_Destruct(&luaObject5, isTable);
    if (!isTable) return;
    struct { LuaObject part; u8 rest[16]; } luaObject3_{};
    LuaObject& luaObject3 = luaObject3_.part;
    exe::LuaObject_GetByNativeString(luaObject, &luaObject3, arg3);
    struct { LuaObject part; u8 rest[16]; } luaObject4_{};
    LuaObject& luaObject4 = luaObject4_.part;
    exe::LuaObject_Construct(&luaObject4);
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    exe::LuaObject_Construct(&luaObject2);
    exe::LuaObject_IterateFirst(&luaObject3, &luaObject4, &luaObject2);
    s32 isUnbound = exe::LuaObject_IsUnbound(&luaObject2);
    while (u8(isUnbound) == 0) {
        const s32 fromLuaTable = exe::ShaderField_FromLuaTable(&luaObject2);
        const s32 capacity = pointerArray->capacity;
        if (pointerArray->count == capacity) {
            s32 value = capacity + 5;
            if (value <= 10) value = 10;
            exe::PointerArray_ReserveMinimumTen(pointerArray, value);
        }
        auto* p = &pointerArray->block->items_0[pointerArray->count];
        if (p) *p = fromLuaTable;
        ++pointerArray->count;
        exe::LuaObject_IterateNext(&luaObject3, &luaObject4, &luaObject2);
        isUnbound = exe::LuaObject_IsUnbound(&luaObject2);
    }
    exe::LuaObject_Destruct(&luaObject3, exe::LuaObject_Destruct(&luaObject4, exe::LuaObject_Destruct(&luaObject2, isUnbound)));
}

// B43700
ShaderDescriptor* ShaderDescriptor_Construct(ShaderDescriptor* self) {
    self->table = kTable_ShaderDescriptor;
    self->strings.length = 0;
    self->strings.characters.address = 0;
    self->field_28.length = 0;
    self->field_28.characters.address = 0;
    self->field_34.length = 0;
    self->field_34.characters.address = 0;
    self->field_3C.length = 0;
    self->field_3C.characters.address = 0;
    exe::function_BF7CD1(&self->field_48, 8, 14, kFunction_NativeStringHeader_InitializeEmpty, kFunction_NativeString_DestroyStorage);
    self->field_B8.address = 0;
    self->field_BC = 0;
    self->field_C0 = 0;
    self->field_C4.block.address = 0;
    self->field_C4.count = 0;
    self->field_C4.capacity = 0;
    self->field_D0.address = 0;
    self->field_D4 = 0;
    self->field_D8 = 0;
    self->field_DC.address = 0;
    self->field_E0 = 0;
    self->field_E4 = 0;
    self->field_E8.length = 0;
    self->field_E8.characters.address = 0;
    self->field_F0.length = 0;
    self->field_F0.characters.address = 0;
    self->field_F8.length = 0;
    self->field_F8.characters.address = 0;
    self->field_100.length = 0;
    self->field_100.characters.address = 0;
    return self;
}

// B439C0
void ShaderDescriptor_ReadCombinerTable(s32 arg1, LuaObject* luaObject, s32 arg3) {
    struct { LuaObject part; u8 rest[16]; } luaObject5_{};
    LuaObject& luaObject5 = luaObject5_.part;
    const bool isTable = exe::LuaObject_IsTable(exe::LuaObject_GetByNativeString(luaObject, &luaObject5, arg3));
    exe::LuaObject_Destruct(&luaObject5, isTable);
    if (!isTable) return;
    struct { LuaObject part; u8 rest[16]; } luaObject3_{};
    LuaObject& luaObject3 = luaObject3_.part;
    exe::LuaObject_GetByNativeString(luaObject, &luaObject3, arg3);
    struct { LuaObject part; u8 rest[16]; } luaObject4_{};
    LuaObject& luaObject4 = luaObject4_.part;
    exe::LuaObject_Construct(&luaObject4);
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    exe::LuaObject_Construct(&luaObject2);
    exe::LuaObject_IterateFirst(&luaObject3, &luaObject4, &luaObject2);
    s32 isUnbound = exe::LuaObject_IsUnbound(&luaObject2);
    while (u8(isUnbound) == 0) {
        if (exe::LuaObject_IsInteger(&luaObject4)) exe::ShaderDescriptor_ReadCombinerEntry(arg1, &luaObject2);
        exe::LuaObject_IterateNext(&luaObject3, &luaObject4, &luaObject2);
        isUnbound = exe::LuaObject_IsUnbound(&luaObject2);
    }
    exe::LuaObject_Destruct(&luaObject3, exe::LuaObject_Destruct(&luaObject4, exe::LuaObject_Destruct(&luaObject2, isUnbound)));
}

// B43B00
// to be polished: plain form, because: plain form asked for
void enter_B43B00(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const Fpu fpu{c};
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word514 = memory<u32>(entry - 0x514), &word518 = memory<u32>(entry - 0x518), &word51C = memory<u32>(entry - 0x51C);
    u32 &word520 = memory<u32>(entry - 0x520), &word524 = memory<u32>(entry - 0x524), &word528 = memory<u32>(entry - 0x528), &word52C = memory<u32>(entry - 0x52C);
    u32 &word530 = memory<u32>(entry - 0x530), &word534 = memory<u32>(entry - 0x534), &word538 = memory<u32>(entry - 0x538);
    word4 = 0xFFFFFFFFu;
    word8 = 0xCBF388u;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word520 = ebx;
    word524 = ebp;
    word528 = esi;
    esi = ecx;
    word52C = edi;
    ecx = entry - 0x4D4;
    enter(c, entry - 0x52C, 0xB66BD0u, 0xB43B2Au);  // LuaStateOwner_Construct
    word530 = 1;
    ecx = entry - 0x4D4;
    word4 = 0;
    enter(c, entry - 0x530, 0xB6A020u, 0xB43B40u);  // LuaStateOwner_Open
    eax = arg1;
    word530 = 0;
    word534 = eax;
    ecx = entry - 0x4D4;
    enter(c, entry - 0x534, 0xB69D40u, 0xB43B53u);  // LuaStateOwner_RunScriptWithOverrides
    ecx = entry - 0x4E8;
    word530 = ecx;
    ecx = entry - 0x4D4;
    enter(c, entry - 0x530, 0xB67980u, 0xB43B61u);  // LuaStateOwner_GetGlobals
    word530 = 0xCFF268u;  // "Shader"
    edx = entry - 0x4FC;
    word534 = edx;
    ecx = eax;
    part<u8>(word4, 0) = u8(1);
    enter(c, entry - 0x534, 0xB67800u, 0xB43B7Au);  // LuaObject_GetByName
    ebx = 3;
    ecx = entry - 0x4E8;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x52C, 0xB67700u, 0xB43B8Fu);  // LuaObject_Destruct
    word530 = 0xD61BE0u;  // "PipeID"
    eax = entry - 0x510;
    word534 = eax;
    ecx = entry - 0x4FC;
    enter(c, entry - 0x534, 0xB67800u, 0xB43BA2u);  // LuaObject_GetByName
    word530 = 0;
    ecx = eax;
    part<u8>(word4, 0) = u8(4);
    enter(c, entry - 0x530, 0xB66380u, 0xB43BB3u);  // LuaReference_GetIntegerOrDefault
    ecx = entry - 0x510;
    memory<u32>(esi + 4) = eax;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x52C, 0xB67700u, 0xB43BC6u);  // LuaObject_Destruct
    word530 = 0xD5CB00u;  // "Priority"
    ecx = entry - 0x510;
    word534 = ecx;
    ecx = entry - 0x4FC;
    enter(c, entry - 0x534, 0xB67800u, 0xB43BD9u);  // LuaObject_GetByName
    word530 = 0;
    ecx = eax;
    part<u8>(word4, 0) = u8(5);
    enter(c, entry - 0x530, 0xB66380u, 0xB43BEAu);  // LuaReference_GetIntegerOrDefault
    ecx = entry - 0x510;
    memory<u32>(esi + 8) = eax;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x52C, 0xB67700u, 0xB43BFDu);  // LuaObject_Destruct
    word530 = 0xD61BD0u;  // "VertexFormat"
    edx = entry - 0x510;
    word534 = edx;
    ecx = entry - 0x4FC;
    enter(c, entry - 0x534, 0xB67800u, 0xB43C10u);  // LuaObject_GetByName
    word530 = 0xD5EFBCu;  // "simple.mvfm"
    ecx = entry - 0x518;
    word534 = ecx;
    ecx = eax;
    part<u8>(word4, 0) = u8(6);
    enter(c, entry - 0x534, 0xB685C0u, 0xB43C29u);  // LuaObject_ConstructStringOrDefault
    edi = eax;
    ebp = esi + 0xC;
    { const u32 left = ebp, right = edi, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(7);
    if (zero) goto atB43C5F;
    eax = memory<u32>(edi);
    word530 = 1;
    word534 = eax;
    ecx = ebp;
    enter(c, entry - 0x534, 0x41DD40u, 0xB43C46u);  // NativeString_Resize
    if (memory<u32>(edi) == 0) goto atB43C5F;
    eax = memory<u32>(ebp);
    edx = memory<u32>(edi + 4);
    word530 = eax;
    eax = memory<u32>(ebp + 4);
    word534 = edx;
    word538 = eax;
    enter(c, entry - 0x538, 0xBF7680u, 0xB43C5Cu);  // _memcpy
atB43C5F:
    ecx = word514;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(word4, 0) = u8(6);
    if (zero) goto atB43C86;
    eax = word518;
    word530 = 1;
    eax += 1;
    word534 = eax;
    word538 = ecx;
    enter(c, entry - 0x538, 0x419CC0u, 0xB43C7Fu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x538, 0xBD1510u, 0xB43C86u);  // SizedStoragePool_ReturnBlock
atB43C86:
    ecx = entry - 0x510;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x52C, 0xB67700u, 0xB43C96u);  // LuaObject_Destruct
    word530 = 0xD61BC0u;  // "ReceiveShadows"
    ecx = entry - 0x510;
    word534 = ecx;
    ecx = entry - 0x4FC;
    enter(c, entry - 0x534, 0xB67800u, 0xB43CA9u);  // LuaObject_GetByName
    word530 = 0;
    ecx = eax;
    part<u8>(word4, 0) = u8(8);
    enter(c, entry - 0x530, 0xB662F0u, 0xB43CBAu);  // LuaReference_GetBooleanOrDefault
    ecx = entry - 0x510;
    memory<u8>(esi + 0x15) = u8(u8(eax));
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x52C, 0xB67700u, 0xB43CCDu);  // LuaObject_Destruct
    word530 = 0xD61BB0u;  // "ShadowShader"
    edx = entry - 0x510;
    word534 = edx;
    ecx = entry - 0x4FC;
    enter(c, entry - 0x534, 0xB67800u, 0xB43CE0u);  // LuaObject_GetByName
    word530 = 0xCE3A0Cu;
    ecx = entry - 0x518;
    word534 = ecx;
    ecx = eax;
    part<u8>(word4, 0) = u8(9);
    enter(c, entry - 0x534, 0xB685C0u, 0xB43CF9u);  // LuaObject_ConstructStringOrDefault
    ebp = eax;
    edi = esi + 0x100;
    { const u32 left = edi, right = ebp, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0xAu);
    if (zero) goto atB43D33;
    eax = memory<u32>(ebp);
    word530 = 1;
    word534 = eax;
    ecx = edi;
    enter(c, entry - 0x534, 0x41DD40u, 0xB43D1Au);  // NativeString_Resize
    if (memory<u32>(ebp) == 0) goto atB43D33;
    eax = memory<u32>(edi);
    edx = memory<u32>(ebp + 4);
    word530 = eax;
    eax = memory<u32>(edi + 4);
    word534 = edx;
    word538 = eax;
    enter(c, entry - 0x538, 0xBF7680u, 0xB43D30u);  // _memcpy
atB43D33:
    ecx = word514;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(word4, 0) = u8(9);
    if (zero) goto atB43D5A;
    eax = word518;
    word530 = 1;
    eax += 1;
    word534 = eax;
    word538 = ecx;
    enter(c, entry - 0x538, 0x419CC0u, 0xB43D53u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x538, 0xBD1510u, 0xB43D5Au);  // SizedStoragePool_ReturnBlock
atB43D5A:
    ecx = entry - 0x510;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x52C, 0xB67700u, 0xB43D6Au);  // LuaObject_Destruct
    { const u32 left = memory<u32>(edi), right = 0, result = u32(left - right); carry = left < right; zero = result == 0; }
    word530 = 0xD61BA0u;  // "FinalLODFadeOut"
    setLow(ecx, (!carry && !zero) ? 1 : 0);
    edx = entry - 0x510;
    memory<u8>(esi + 0x14) = u8(u8(ecx));
    word534 = edx;
    ecx = entry - 0x4FC;
    enter(c, entry - 0x534, 0xB67800u, 0xB43D86u);  // LuaObject_GetByName
    word530 = 0;
    ecx = eax;
    part<u8>(word4, 0) = u8(0xBu);
    enter(c, entry - 0x530, 0xB662F0u, 0xB43D97u);  // LuaReference_GetBooleanOrDefault
    ecx = entry - 0x510;
    memory<u8>(esi + 0x16) = u8(u8(eax));
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x52C, 0xB67700u, 0xB43DAAu);  // LuaObject_Destruct
    word530 = 0xD61B88u;  // "FinalLODFadeOutRange"
    eax = entry - 0x510;
    word534 = eax;
    ecx = entry - 0x4FC;
    enter(c, entry - 0x534, 0xB67800u, 0xB43DBDu);  // LuaObject_GetByName
    fpu.push(memory<float>(0xD7A238u));
    word530 = ecx;
    ecx = eax;
    part<float>(word530, 0) = float(fpu.pop());
    part<u8>(word4, 0) = u8(0xCu);
    enter(c, entry - 0x530, 0xB66330u, 0xB43DD6u);  // LuaReference_GetFloatOrDefault
    memory<float>(esi + 0x18) = float(fpu.pop());
    ecx = entry - 0x510;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x52C, 0xB67700u, 0xB43DE9u);  // LuaObject_Destruct
    word530 = 0xD61B80u;  // "RTCount"
    ecx = entry - 0x510;
    word534 = ecx;
    ecx = entry - 0x4FC;
    enter(c, entry - 0x534, 0xB67800u, 0xB43DFCu);  // LuaObject_GetByName
    word530 = 1;
    ecx = eax;
    part<u8>(word4, 0) = u8(0xDu);
    enter(c, entry - 0x530, 0xB66380u, 0xB43E0Du);  // LuaReference_GetIntegerOrDefault
    ecx = entry - 0x510;
    memory<u32>(esi + 0x108) = eax;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x52C, 0xB67700u, 0xB43E23u);  // LuaObject_Destruct
    word530 = 0xD61B70u;  // "VisilityFade"
    edx = entry - 0x510;
    word534 = edx;
    ecx = entry - 0x4FC;
    enter(c, entry - 0x534, 0xB67800u, 0xB43E36u);  // LuaObject_GetByName
    word530 = 1;
    ecx = eax;
    part<u8>(word4, 0) = u8(0xEu);
    enter(c, entry - 0x530, 0xB662F0u, 0xB43E47u);  // LuaReference_GetBooleanOrDefault
    ecx = entry - 0x510;
    memory<u8>(esi + 0x44) = u8(u8(eax));
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x52C, 0xB67700u, 0xB43E5Au);  // LuaObject_Destruct
    word530 = 0xD61B60u;  // "AlphaToCoverage"
    eax = entry - 0x510;
    word534 = eax;
    ecx = entry - 0x4FC;
    enter(c, entry - 0x534, 0xB67800u, 0xB43E6Du);  // LuaObject_GetByName
    word530 = 0;
    ecx = eax;
    part<u8>(word4, 0) = u8(0xFu);
    enter(c, entry - 0x530, 0xB662F0u, 0xB43E7Eu);  // LuaReference_GetBooleanOrDefault
    ecx = entry - 0x510;
    memory<u8>(esi + 0x1C) = u8(u8(eax));
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x52C, 0xB67700u, 0xB43E91u);  // LuaObject_Destruct
    word530 = 0xD61B50u;  // "NoBandingFix"
    ecx = entry - 0x510;
    word534 = ecx;
    ecx = entry - 0x4FC;
    enter(c, entry - 0x534, 0xB67800u, 0xB43EA4u);  // LuaObject_GetByName
    word530 = 0;
    ecx = eax;
    part<u8>(word4, 0) = u8(0x10u);
    enter(c, entry - 0x530, 0xB662F0u, 0xB43EB5u);  // LuaReference_GetBooleanOrDefault
    ecx = entry - 0x510;
    memory<u8>(esi + 0x1D) = u8(u8(eax));
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x52C, 0xB67700u, 0xB43EC8u);  // LuaObject_Destruct
    word530 = 0xD61B38u;  // "DisableAlphaToCoverage"
    edx = entry - 0x510;
    word534 = edx;
    ecx = entry - 0x4FC;
    enter(c, entry - 0x534, 0xB67800u, 0xB43EDBu);  // LuaObject_GetByName
    word530 = 0;
    ecx = eax;
    part<u8>(word4, 0) = u8(0x11u);
    enter(c, entry - 0x530, 0xB662F0u, 0xB43EECu);  // LuaReference_GetBooleanOrDefault
    ecx = entry - 0x510;
    memory<u8>(esi + 0x1E) = u8(u8(eax));
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x52C, 0xB67700u, 0xB43EFFu);  // LuaObject_Destruct
    word530 = 0xD61B24u;  // "CompressedVertices"
    eax = entry - 0x510;
    word534 = eax;
    ecx = entry - 0x4FC;
    enter(c, entry - 0x534, 0xB67800u, 0xB43F12u);  // LuaObject_GetByName
    word530 = 1;
    ecx = eax;
    part<u8>(word4, 0) = u8(0x12u);
    enter(c, entry - 0x530, 0xB662F0u, 0xB43F23u);  // LuaReference_GetBooleanOrDefault
    ecx = entry - 0x510;
    memory<u8>(esi + 0x1F) = u8(u8(eax));
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x52C, 0xB67700u, 0xB43F36u);  // LuaObject_Destruct
    word530 = 0xD61B10u;  // "CompressedElemCount"
    ecx = entry - 0x510;
    word534 = ecx;
    ecx = entry - 0x4FC;
    enter(c, entry - 0x534, 0xB67800u, 0xB43F49u);  // LuaObject_GetByName
    word530 = 0x3E7u;
    ecx = eax;
    part<u8>(word4, 0) = u8(0x13u);
    enter(c, entry - 0x530, 0xB66380u, 0xB43F5Du);  // LuaReference_GetIntegerOrDefault
    ecx = entry - 0x510;
    memory<u32>(esi + 0x20) = eax;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x52C, 0xB67700u, 0xB43F70u);  // LuaObject_Destruct
    word530 = 0xD61AFCu;  // "InstanceGenerator"
    edx = entry - 0x510;
    word534 = edx;
    ecx = entry - 0x4FC;
    enter(c, entry - 0x534, 0xB67800u, 0xB43F83u);  // LuaObject_GetByName
    word530 = 0xCE3A0Cu;
    ecx = entry - 0x518;
    word534 = ecx;
    ecx = eax;
    part<u8>(word4, 0) = u8(0x14u);
    enter(c, entry - 0x534, 0xB685C0u, 0xB43F9Cu);  // LuaObject_ConstructStringOrDefault
    edi = eax;
    ebp = esi + 0x28;
    { const u32 left = ebp, right = edi, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x15u);
    if (zero) goto atB43FD2;
    eax = memory<u32>(edi);
    word530 = 1;
    word534 = eax;
    ecx = ebp;
    enter(c, entry - 0x534, 0x41DD40u, 0xB43FB9u);  // NativeString_Resize
    if (memory<u32>(edi) == 0) goto atB43FD2;
    eax = memory<u32>(ebp);
    edx = memory<u32>(edi + 4);
    word530 = eax;
    eax = memory<u32>(ebp + 4);
    word534 = edx;
    word538 = eax;
    enter(c, entry - 0x538, 0xBF7680u, 0xB43FCFu);  // _memcpy
atB43FD2:
    ecx = word514;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x14u);
    if (zero) goto atB43FF9;
    eax = word518;
    word530 = 1;
    eax += 1;
    word534 = eax;
    word538 = ecx;
    enter(c, entry - 0x538, 0x419CC0u, 0xB43FF2u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x538, 0xBD1510u, 0xB43FF9u);  // SizedStoragePool_ReturnBlock
atB43FF9:
    ecx = entry - 0x510;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x52C, 0xB67700u, 0xB44009u);  // LuaObject_Destruct
    word530 = 0xD61AE4u;  // "PixelPositionRegister"
    ecx = entry - 0x510;
    word534 = ecx;
    ecx = entry - 0x4FC;
    enter(c, entry - 0x534, 0xB67800u, 0xB4401Cu);  // LuaObject_GetByName
    edi = 0;
    word530 = edi;
    ecx = eax;
    part<u8>(word4, 0) = u8(0x16u);
    enter(c, entry - 0x530, 0xB662F0u, 0xB4402Eu);  // LuaReference_GetBooleanOrDefault
    ecx = entry - 0x510;
    memory<u8>(esi + 0x30) = u8(u8(eax));
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x52C, 0xB67700u, 0xB44041u);  // LuaObject_Destruct
    word530 = 0xD61AD8u;  // "OutputAlpha"
    edx = entry - 0x510;
    word534 = edx;
    ecx = entry - 0x4FC;
    enter(c, entry - 0x534, 0xB67800u, 0xB44054u);  // LuaObject_GetByName
    word530 = 1;
    ecx = eax;
    part<u8>(word4, 0) = u8(0x17u);
    enter(c, entry - 0x530, 0xB662F0u, 0xB44065u);  // LuaReference_GetBooleanOrDefault
    ecx = entry - 0x510;
    memory<u8>(esi + 0x31) = u8(u8(eax));
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x52C, 0xB67700u, 0xB44078u);  // LuaObject_Destruct
    word530 = 0xD61ACCu;  // "LoResBlend"
    eax = entry - 0x510;
    word534 = eax;
    ecx = entry - 0x4FC;
    enter(c, entry - 0x534, 0xB67800u, 0xB4408Bu);  // LuaObject_GetByName
    word530 = edi;
    ecx = eax;
    part<u8>(word4, 0) = u8(0x18u);
    enter(c, entry - 0x530, 0xB662F0u, 0xB4409Bu);  // LuaReference_GetBooleanOrDefault
    ecx = entry - 0x510;
    memory<u8>(esi + 0x32) = u8(u8(eax));
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x52C, 0xB67700u, 0xB440AEu);  // LuaObject_Destruct
    word530 = 0xD61AC0u;  // "WriteDepth"
    ecx = entry - 0x510;
    word534 = ecx;
    ecx = entry - 0x4FC;
    enter(c, entry - 0x534, 0xB67800u, 0xB440C1u);  // LuaObject_GetByName
    word530 = edi;
    ecx = eax;
    part<u8>(word4, 0) = u8(0x19u);
    enter(c, entry - 0x530, 0xB662F0u, 0xB440D1u);  // LuaReference_GetBooleanOrDefault
    ecx = entry - 0x510;
    memory<u8>(esi + 0x45) = u8(u8(eax));
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x52C, 0xB67700u, 0xB440E4u);  // LuaObject_Destruct
    word530 = 0xD61AB4u;  // "VSVersion"
    edx = entry - 0x510;
    word534 = edx;
    ecx = entry - 0x4FC;
    enter(c, entry - 0x534, 0xB67800u, 0xB440F7u);  // LuaObject_GetByName
    ecx = eax;
    part<u8>(word4, 0) = u8(0x1Au);
    enter(c, entry - 0x52C, 0xB660A0u, 0xB44106u);  // LuaObject_IsString
    ecx = entry - 0x510;
    part<u8>(word51C, 3) = u8(u8(eax));
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x52C, 0xB67700u, 0xB4411Au);  // LuaObject_Destruct
    if (part<u8>(word51C, 3) == 0) goto atB44192;
    word530 = 0xD61AB4u;  // "VSVersion"
    eax = entry - 0x510;
    word534 = eax;
    ecx = entry - 0x4FC;
    enter(c, entry - 0x534, 0xB67800u, 0xB44134u);  // LuaObject_GetByName
    ecx = eax;
    part<u8>(word4, 0) = u8(0x1Bu);
    enter(c, entry - 0x52C, 0xB662B0u, 0xB44143u);  // LuaObject_GetString
    edi = eax;
    { const u32 result = u32(edi); zero = result == 0; }
    ebp = esi + 0x34;
    if (zero) goto atB4415D;
    edx = eax + 1;
atB44150:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != 0) goto atB44150;
    eax -= edx;
    goto atB4415F;
atB4415D:
    eax = 0;
atB4415F:
    word530 = 0;
    word534 = eax;
    ecx = ebp;
    enter(c, entry - 0x534, 0x41DD40u, 0xB44169u);  // NativeString_Resize
    eax = memory<u32>(ebp + 4);
    if (eax == 0) goto atB4417E;
    ebp = memory<u32>(ebp);
    word530 = ebp;
    word534 = edi;
    word538 = eax;
    enter(c, entry - 0x538, 0xBF7680u, 0xB4417Bu);  // _memcpy
atB4417E:
    ecx = entry - 0x510;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x52C, 0xB67700u, 0xB4418Eu);  // LuaObject_Destruct
    edi = 0;
    goto atB441AF;
atB44192:
    { const u32 left = arg2, right = ebx, result = u32(left - right); carry = left < right; }
    ecx = esi + 0x34;
    if (carry) goto atB441A5;
    word530 = 0xD61AACu;  // "vs_3_0"
    goto atB441AA;
atB441A5:
    word530 = 0xD61AA4u;  // "vs_2_a"
atB441AA:
    enter(c, entry - 0x530, 0x41E350u, 0xB441AFu);  // NativeString_AssignCString
atB441AF:
    word530 = 0xD61A98u;  // "PSVersion"
    ecx = entry - 0x510;
    word534 = ecx;
    ecx = entry - 0x4FC;
    enter(c, entry - 0x534, 0xB67800u, 0xB441C2u);  // LuaObject_GetByName
    ecx = eax;
    part<u8>(word4, 0) = u8(0x1Cu);
    enter(c, entry - 0x52C, 0xB660A0u, 0xB441D1u);  // LuaObject_IsString
    ecx = entry - 0x510;
    part<u8>(word51C, 3) = u8(u8(eax));
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x52C, 0xB67700u, 0xB441E5u);  // LuaObject_Destruct
    if (part<u8>(word51C, 3) == 0) goto atB44262;
    word530 = 0xD61A98u;  // "PSVersion"
    edx = entry - 0x510;
    word534 = edx;
    ecx = entry - 0x4FC;
    enter(c, entry - 0x534, 0xB67800u, 0xB441FFu);  // LuaObject_GetByName
    ecx = eax;
    part<u8>(word4, 0) = u8(0x1Du);
    enter(c, entry - 0x52C, 0xB662B0u, 0xB4420Eu);  // LuaObject_GetString
    edi = eax;
    { const u32 result = u32(edi); zero = result == 0; }
    ebp = esi + 0x3C;
    if (zero) goto atB4422D;
    edx = eax + 1;
    ebx = ebx;
atB44220:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != 0) goto atB44220;
    eax -= edx;
    goto atB4422F;
atB4422D:
    eax = 0;
atB4422F:
    word530 = 0;
    word534 = eax;
    ecx = ebp;
    enter(c, entry - 0x534, 0x41DD40u, 0xB44239u);  // NativeString_Resize
    eax = memory<u32>(ebp + 4);
    if (eax == 0) goto atB4424E;
    ebp = memory<u32>(ebp);
    word530 = ebp;
    word534 = edi;
    word538 = eax;
    enter(c, entry - 0x538, 0xBF7680u, 0xB4424Bu);  // _memcpy
atB4424E:
    ecx = entry - 0x510;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x52C, 0xB67700u, 0xB4425Eu);  // LuaObject_Destruct
    edi = 0;
    goto atB4427F;
atB44262:
    { const u32 left = arg2, right = ebx, result = u32(left - right); carry = left < right; }
    ecx = esi + 0x3C;
    if (carry) goto atB44275;
    word530 = 0xD61A90u;  // "ps_3_0"
    goto atB4427A;
atB44275:
    word530 = 0xD61A88u;  // "ps_2_b"
atB4427A:
    enter(c, entry - 0x530, 0x41E350u, 0xB4427Fu);  // NativeString_AssignCString
atB4427F:
    word530 = 0xD61A78u;  // "RenderStates"
    eax = entry - 0x510;
    word534 = eax;
    ecx = entry - 0x4FC;
    enter(c, entry - 0x534, 0xB67800u, 0xB44292u);  // LuaObject_GetByName
    ecx = eax;
    part<u8>(word4, 0) = u8(0x1Eu);
    enter(c, entry - 0x52C, 0xB661B0u, 0xB442A1u);  // LuaObject_IsTable
    ecx = entry - 0x510;
    part<u8>(word51C, 3) = u8(u8(eax));
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x52C, 0xB67700u, 0xB442B5u);  // LuaObject_Destruct
    if (part<u8>(word51C, 3) == 0) goto atB442FE;
    word530 = 0xD61A78u;  // "RenderStates"
    ecx = entry - 0x510;
    word534 = ecx;
    ecx = entry - 0x4FC;
    enter(c, entry - 0x534, 0xB67800u, 0xB442CFu);  // LuaObject_GetByName
    ecx = memory<u32>(0x108FE90u);
    word530 = eax;
    edx = ecx + 4;
    word534 = edx;
    eax = esi + 0xB8;
    word538 = eax;
    part<u8>(word4, 0) = u8(0x1Fu);
    enter(c, entry - 0x538, 0xB579B0u, 0xB442EEu);  // ShaderDescriptor_ReadRenderStates
    ecx = entry - 0x510;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x52C, 0xB67700u, 0xB442FEu);  // LuaObject_Destruct
atB442FE:
    word530 = 1;
    word534 = 9;
    ecx = entry - 0x518;
    word518 = edi;
    word514 = edi;
    enter(c, entry - 0x534, 0x41DD40u, 0xB44313u);  // NativeString_Resize
    eax = word514;
    if (eax == edi) goto atB44331;
    ecx = word518;
    ecx += 1;
    word530 = ecx;
    word534 = 0xD61A6Cu;  // "Combiners"
    word538 = eax;
    enter(c, entry - 0x538, 0xBF7680u, 0xB4432Eu);  // _memcpy
atB44331:
    edx = entry - 0x518;
    word530 = edx;
    eax = entry - 0x4FC;
    word534 = eax;
    ecx = esi + 0x48;
    word538 = ecx;
    ecx = esi;
    part<u8>(word4, 0) = u8(0x20u);
    enter(c, entry - 0x538, 0xB439C0u, 0xB4434Eu);  // ShaderDescriptor_ReadCombinerTable
    ecx = word514;
    { const u32 left = ecx, right = edi, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(u8(ebx));
    if (zero) goto atB44374;
    eax = word518;
    word530 = 1;
    eax += 1;
    word534 = eax;
    word538 = ecx;
    enter(c, entry - 0x538, 0x419CC0u, 0xB4436Du);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x538, 0xBD1510u, 0xB44374u);  // SizedStoragePool_ReturnBlock
atB44374:
    edx = entry - 0x4FC;
    word530 = edx;
    ecx = esi;
    enter(c, entry - 0x530, 0xB41830u, 0xB44380u);  // ShaderDescriptor_ReadSamplerTable
    word530 = 1;
    word534 = 0xBu;
    ecx = entry - 0x518;
    word518 = edi;
    word514 = edi;
    enter(c, entry - 0x534, 0x41DD40u, 0xB44395u);  // NativeString_Resize
    eax = word514;
    if (eax == edi) goto atB443B3;
    ecx = word518;
    ecx += 1;
    word530 = ecx;
    word534 = 0xD61A60u;  // "VertexInput"
    word538 = eax;
    enter(c, entry - 0x538, 0xBF7680u, 0xB443B0u);  // _memcpy
atB443B3:
    edx = entry - 0x518;
    word530 = edx;
    eax = esi + 0xD0;
    word534 = eax;
    ecx = entry - 0x4FC;
    word538 = ecx;
    ecx = esi;
    part<u8>(word4, 0) = u8(0x21u);
    enter(c, entry - 0x538, 0xB419B0u, 0xB443D3u);  // ShaderDescriptor_AppendFieldTable
    ecx = word514;
    { const u32 left = ecx, right = edi, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(u8(ebx));
    if (zero) goto atB443F9;
    eax = word518;
    word530 = 1;
    eax += 1;
    word534 = eax;
    word538 = ecx;
    enter(c, entry - 0x538, 0x419CC0u, 0xB443F2u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x538, 0xBD1510u, 0xB443F9u);  // SizedStoragePool_ReturnBlock
atB443F9:
    word530 = 1;
    word534 = 0xDu;
    ecx = entry - 0x518;
    word518 = edi;
    word514 = edi;
    enter(c, entry - 0x534, 0x41DD40u, 0xB4440Eu);  // NativeString_Resize
    eax = word514;
    if (eax == edi) goto atB4442C;
    edx = word518;
    edx += 1;
    word530 = edx;
    word534 = 0xD61A50u;  // "Interpolators"
    word538 = eax;
    enter(c, entry - 0x538, 0xBF7680u, 0xB44429u);  // _memcpy
atB4442C:
    eax = entry - 0x518;
    word530 = eax;
    ecx = esi + 0xDC;
    word534 = ecx;
    edx = entry - 0x4FC;
    word538 = edx;
    ecx = esi;
    part<u8>(word4, 0) = u8(0x22u);
    enter(c, entry - 0x538, 0xB419B0u, 0xB4444Cu);  // ShaderDescriptor_AppendFieldTable
    ecx = word514;
    { const u32 left = ecx, right = edi, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(u8(ebx));
    if (zero) goto atB44472;
    eax = word518;
    word530 = 1;
    eax += 1;
    word534 = eax;
    word538 = ecx;
    enter(c, entry - 0x538, 0x419CC0u, 0xB4446Bu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x538, 0xBD1510u, 0xB44472u);  // SizedStoragePool_ReturnBlock
atB44472:
    word530 = 0xD237A4u;  // "Constants"
    eax = entry - 0x510;
    word534 = eax;
    ecx = entry - 0x4FC;
    enter(c, entry - 0x534, 0xB67800u, 0xB44485u);  // LuaObject_GetByName
    word530 = 0xCE3A0Cu;
    ecx = entry - 0x518;
    word534 = ecx;
    ecx = eax;
    part<u8>(word4, 0) = u8(0x23u);
    enter(c, entry - 0x534, 0xB685C0u, 0xB4449Eu);  // LuaObject_ConstructStringOrDefault
    edi = eax;
    ebp = esi + 0xE8;
    { const u32 left = ebp, right = edi, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x24u);
    if (zero) goto atB444D7;
    eax = memory<u32>(edi);
    word530 = 1;
    word534 = eax;
    ecx = ebp;
    enter(c, entry - 0x534, 0x41DD40u, 0xB444BEu);  // NativeString_Resize
    if (memory<u32>(edi) == 0) goto atB444D7;
    eax = memory<u32>(ebp);
    edx = memory<u32>(edi + 4);
    word530 = eax;
    eax = memory<u32>(ebp + 4);
    word534 = edx;
    word538 = eax;
    enter(c, entry - 0x538, 0xBF7680u, 0xB444D4u);  // _memcpy
atB444D7:
    ecx = word514;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x23u);
    if (zero) goto atB444FE;
    eax = word518;
    word530 = 1;
    eax += 1;
    word534 = eax;
    word538 = ecx;
    enter(c, entry - 0x538, 0x419CC0u, 0xB444F7u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x538, 0xBD1510u, 0xB444FEu);  // SizedStoragePool_ReturnBlock
atB444FE:
    ecx = entry - 0x510;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x52C, 0xB67700u, 0xB4450Eu);  // LuaObject_Destruct
    word530 = 0xD61A4Cu;
    ecx = entry - 0x510;
    word534 = ecx;
    ecx = entry - 0x4FC;
    enter(c, entry - 0x534, 0xB67800u, 0xB44521u);  // LuaObject_GetByName
    word530 = 0xCE3A0Cu;
    edx = entry - 0x518;
    word534 = edx;
    ecx = eax;
    part<u8>(word4, 0) = u8(0x25u);
    enter(c, entry - 0x534, 0xB685C0u, 0xB4453Au);  // LuaObject_ConstructStringOrDefault
    edi = eax;
    ebp = esi + 0xF0;
    { const u32 left = ebp, right = edi, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x26u);
    if (zero) goto atB44573;
    eax = memory<u32>(edi);
    word530 = 1;
    word534 = eax;
    ecx = ebp;
    enter(c, entry - 0x534, 0x41DD40u, 0xB4455Au);  // NativeString_Resize
    if (memory<u32>(edi) == 0) goto atB44573;
    eax = memory<u32>(ebp);
    ecx = memory<u32>(ebp + 4);
    word530 = eax;
    eax = memory<u32>(edi + 4);
    word534 = eax;
    word538 = ecx;
    enter(c, entry - 0x538, 0xBF7680u, 0xB44570u);  // _memcpy
atB44573:
    ecx = word514;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x25u);
    if (zero) goto atB4459A;
    eax = word518;
    word530 = 1;
    eax += 1;
    word534 = eax;
    word538 = ecx;
    enter(c, entry - 0x538, 0x419CC0u, 0xB44593u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x538, 0xBD1510u, 0xB4459Au);  // SizedStoragePool_ReturnBlock
atB4459A:
    ecx = entry - 0x510;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x52C, 0xB67700u, 0xB445AAu);  // LuaObject_Destruct
    word530 = 0xD61A48u;
    edx = entry - 0x510;
    word534 = edx;
    ecx = entry - 0x4FC;
    enter(c, entry - 0x534, 0xB67800u, 0xB445BDu);  // LuaObject_GetByName
    word530 = 0xCE3A0Cu;
    ecx = entry - 0x518;
    word534 = ecx;
    ecx = eax;
    part<u8>(word4, 0) = u8(0x27u);
    enter(c, entry - 0x534, 0xB685C0u, 0xB445D6u);  // LuaObject_ConstructStringOrDefault
    edi = eax;
    esi += 0xF8u;
    { const u32 left = esi, right = edi, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x28u);
    if (zero) goto atB4460E;
    eax = memory<u32>(edi);
    word530 = 1;
    word534 = eax;
    ecx = esi;
    enter(c, entry - 0x534, 0x41DD40u, 0xB445F6u);  // NativeString_Resize
    if (memory<u32>(edi) == 0) goto atB4460E;
    eax = memory<u32>(esi);
    edx = memory<u32>(edi + 4);
    word530 = eax;
    eax = memory<u32>(esi + 4);
    word534 = edx;
    word538 = eax;
    enter(c, entry - 0x538, 0xBF7680u, 0xB4460Bu);  // _memcpy
atB4460E:
    ecx = word514;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(word4, 0) = u8(0x27u);
    if (zero) goto atB44635;
    eax = word518;
    word530 = 1;
    eax += 1;
    word534 = eax;
    word538 = ecx;
    enter(c, entry - 0x538, 0x419CC0u, 0xB4462Eu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x538, 0xBD1510u, 0xB44635u);  // SizedStoragePool_ReturnBlock
atB44635:
    ecx = entry - 0x510;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x52C, 0xB67700u, 0xB44645u);  // LuaObject_Destruct
    ecx = entry - 0x4FC;
    part<u8>(word4, 0) = u8(0);
    enter(c, entry - 0x52C, 0xB67700u, 0xB44656u);  // LuaObject_Destruct
    ecx = entry - 0x4D4;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x52C, 0xB669A0u, 0xB4466Au);  // LuaStateOwner_Close_00b669a0
    ecx = wordC;
    edi = word52C;
    esi = word528;
    ebp = word524;
    ebx = word520;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0xC; return;
}

// B44C00
void MaterialSection_ApplyInstanceGeneratorModes(MaterialSection* self) {
    if (self->field_80 != 0 && self->field_6C != 0u) {
        auto* object = &self->field_5C;
        u32 value = 0u;
        struct { String part; u8 rest[4]; } string_{};
        String& string = string_.part;
        do {
            auto* child_0 = object->field_0.get();
            auto* child_4 = child_0->field_4.get();
            exe::RendererLua_ResolveStringOverride(g_F8D434, self, &string, &child_0->field_8);
            if (string.length == 0) {
                exe::NativeString_Resize(&string, 7, 0);
                auto* characters = string.characters.get();
                if (characters) std::memcpy(characters, pointer<void>(kText_Default), u32(string.length));
            }
            callVirtual(child_4, 7, {&string});
            string.destroy();
            ++value;
            object = advance(object, 4);
        } while (value < self->field_6C);
    }
}

// B454D0
void MaterialPass_DrawEntry(MaterialPass* self, s32 arg1) {
    exe::MaterialPass_BindGeometryAndDraw(self, arg1, 0);
}

// B458A0
void ShaderDescriptor_Destroy(ShaderDescriptor* self) {
    self->table = kTable_ShaderDescriptor;
    for (u32 i = 0u; i < u32(self->field_C4.count); ++i) {
        auto* block = self->field_C4.block.get();
        Object_13* child_0 = pointer<Object_13>(block->items_0[i]);
        auto* p = &block->items_0[i];
        if (child_0) {
            callVirtual(child_0, 0, {1});
            *p = 0;
        }
    }
    for (u32 j = 0u; j < u32(self->field_D4); ++j) {
        auto* child_D0 = self->field_D0.get();
        String* child_02 = pointer<String>(child_D0->items_0[j]);
        auto* p2 = &child_D0->items_0[j];
        if (child_02) {
            child_02->destroy();
            exe::free(child_02);
            *p2 = 0;
        }
    }
    for (u32 k = 0u; k < u32(self->field_E0); ++k) {
        auto* child_DC = self->field_DC.get();
        String* child_03 = pointer<String>(child_DC->items_0[k]);
        auto* p3 = &child_DC->items_0[k];
        if (child_03) {
            child_03->destroy();
            exe::free(child_03);
            *p3 = 0;
        }
    }
    self->field_100.destroy();
    self->field_F8.destroy();
    self->field_F0.destroy();
    self->field_E8.destroy();
    const s32 value_E4 = self->field_E4;
    if (value_E4 < 0 && value_E4 < 10) {
        auto* new_ = exe::operator_new(40);
        auto* object = new_;
        for (s32 m = 0; m < self->field_E0; ++m) {
            if (object) object->items_0[m] = self->field_DC->items_0[m];
        }
        exe::free_BF6989(self->field_DC);
        self->field_DC.address = addressOf(new_);
        self->field_E4 = 10;
    }
    const s32 value_E0 = self->field_E0;
    if (value_E0 < 0) {
        s32 value = value_E0 * 4;
        do {
            auto* p4 = as<s32>(advance(self->field_DC.get(), value));
            if (p4) *p4 = 0;
            value += 4;
        } while (value < 0);
    }
    while (self->field_E0 > 0) --self->field_E0;
    self->field_E0 = 0;
    exe::free_BF6989(self->field_DC);
    const s32 value_D8 = self->field_D8;
    if (value_D8 < 0 && value_D8 < 10) {
        auto* new_2 = as<Object_14>(exe::operator_new(40));
        auto* object2 = new_2;
        for (s32 n = 0; n < self->field_D4; ++n) {
            if (object2) object2->items_0[n] = self->field_D0->items_0[n];
        }
        exe::free_BF6989(self->field_D0);
        self->field_D0.address = addressOf(new_2);
        self->field_D8 = 10;
    }
    const s32 value_D4 = self->field_D4;
    if (value_D4 < 0) {
        s32 value2 = value_D4 * 4;
        do {
            auto* p5 = as<s32>(advance(self->field_D0.get(), value2));
            if (p5) *p5 = 0;
            value2 += 4;
        } while (value2 < 0);
    }
    while (self->field_D4 > 0) --self->field_D4;
    self->field_D4 = 0;
    exe::free_BF6989(self->field_D0);
    const s32 capacity = self->field_C4.capacity;
    if (capacity < 0 && capacity < 6) {
        auto* new_3 = as<Object_7>(exe::operator_new(24));
        auto* object3 = new_3;
        for (s32 index = 0; index < self->field_C4.count; ++index) {
            if (object3) object3->items_0[index] = self->field_C4.block->items_0[index];
        }
        exe::free_BF6989(self->field_C4.block);
        self->field_C4.block.address = addressOf(new_3);
        self->field_C4.capacity = 6;
    }
    const s32 count = self->field_C4.count;
    if (count < 0) {
        s32 value3 = count * 4;
        do {
            auto* p6 = as<s32>(advance(self->field_C4.block.get(), value3));
            if (p6) *p6 = 0;
            value3 += 4;
        } while (value3 < 0);
    }
    while (self->field_C4.count > 0) --self->field_C4.count;
    self->field_C4.count = 0;
    exe::free_BF6989(self->field_C4.block);
    const s32 value_C0 = self->field_C0;
    if (value_C0 < 0 && value_C0 < 10) {
        auto* new_4 = as<Object_16>(exe::operator_new(80));
        auto* object4 = new_4;
        for (s32 index2 = 0; index2 < self->field_BC; ++index2) {
            if (object4) {
                auto* child_B8 = self->field_B8.get();
                at<s32>(object4, index2 * 8) = at<s32>(child_B8, index2 * 8);
                at<s32>(object4, index2 * 8 + 4) = at<s32>(child_B8, index2 * 8 + 4);
            }
        }
        exe::free_BF6989(self->field_B8);
        self->field_B8.address = addressOf(new_4);
        self->field_C0 = 10;
    }
    while (self->field_BC > 0) --self->field_BC;
    self->field_BC = 0;
    exe::free_BF6989(self->field_B8);
    exe::destroyArray(&self->field_48, 8, 14, kFunction_NativeString_DestroyStorage);
    self->field_3C.destroy();
    self->field_34.destroy();
    self->field_28.destroy();
    self->strings.destroy();
}

// B48D50
s32 LogicalVertexStream_GetBaseVertex(LogicalVertexStream* self) {
    return self->baseVertex;
}

// B4CD30
// to polish: 3 places without a name
void Downscale2x2_WriteSampleOffsets(s32 arg1, s32 arg2, s32 arg3) {
    float x = float(arg1);
    if (arg1 < 0) x += 4.2949673e+09f;
    const float x2 = 1.0f / x;
    float x3 = float(arg2);
    if (arg2 < 0) x3 += 4.2949673e+09f;
    Object_18* object = pointer<Object_18>(arg3 + 16);
    const float x4 = (0.0f - 1.5f) * x2;
    const float x5 = 1.0f / x3;
    const float x6 = x2 * -0.5f;
    s32 value = 0;
    for (;;) {
        const s32 value2 = value + 1;
        at<float>(object, -16) = x4;
        object->field_0 = x6;
        object = advance(object, 32);
        const float x7 = (float(value) - 1.5f) * x5;
        at<float>(object, -44) = x7;
        at<float>(object, -28) = x7;
        if (value2 >= 2) return;
        value = value2;
    }
}

x32::Rep rows[] = {
    {0xB417E0, "auto_render", "DrawSection_SetInstanceGeneratorBinding", GAME_MEMBER(DrawSection_SetInstanceGeneratorBinding)},
    {0xB41830, "auto_render", "ShaderDescriptor_ReadSamplerTable", GAME_MEMBER(ShaderDescriptor_ReadSamplerTable)},
    {0xB419B0, "auto_render", "ShaderDescriptor_AppendFieldTable", GAME_STDCALL(ShaderDescriptor_AppendFieldTable)},
    {0xB43700, "auto_render", "ShaderDescriptor_Construct", GAME_MEMBER(ShaderDescriptor_Construct)},
    {0xB439C0, "auto_render", "ShaderDescriptor_ReadCombinerTable", GAME_STDCALL(ShaderDescriptor_ReadCombinerTable)},
    {0xB43B00, "auto_render", "ShaderDescriptor_ReadShaderTable", enter_B43B00},
    {0xB44C00, "auto_render", "MaterialSection_ApplyInstanceGeneratorModes", GAME_MEMBER(MaterialSection_ApplyInstanceGeneratorModes)},
    {0xB454D0, "auto_render", "MaterialPass_DrawEntry", GAME_MEMBER(MaterialPass_DrawEntry)},
    {0xB458A0, "auto_render", "ShaderDescriptor_Destroy", GAME_MEMBER(ShaderDescriptor_Destroy)},
    {0xB48D50, "auto_render", "LogicalVertexStream_GetBaseVertex", GAME_MEMBER(LogicalVertexStream_GetBaseVertex)},
    {0xB4CD30, "auto_render", "Downscale2x2_WriteSampleOffsets", GAME_STDCALL(Downscale2x2_WriteSampleOffsets)},
};
extern "C" const x32::Fn k3a_00B417E0 = GAME_MEMBER(DrawSection_SetInstanceGeneratorBinding); extern "C" void k3_00B417E0(x32::Cpu& c) { k3a_00B417E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B43700 = GAME_MEMBER(ShaderDescriptor_Construct); extern "C" void k3_00B43700(x32::Cpu& c) { k3a_00B43700(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B44C00 = GAME_MEMBER(MaterialSection_ApplyInstanceGeneratorModes); extern "C" void k3_00B44C00(x32::Cpu& c) { k3a_00B44C00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B4CD30 = GAME_STDCALL(Downscale2x2_WriteSampleOffsets); extern "C" void k3_00B4CD30(x32::Cpu& c) { k3a_00B4CD30(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
