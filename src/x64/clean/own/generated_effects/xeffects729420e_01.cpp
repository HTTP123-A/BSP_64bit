// xeffects729420e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xeffects729420e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xeffects729420e {
namespace {
// 729420
void NativeParticlePopulationLock_ClearBase(s32* self) {
    g_108FF50 = 0;
    *self = kText_A;
}

// 7401B0
// to polish: 3 places without a name
void RefPairHolder_ReleaseAll(RefPairHolder* self) {
    auto* child_18 = self->field_18.get();
    const s32 global_CE2220 = g_CE2220;
    if (child_18) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_18, 4)}) == 0) callVirtual(child_18, 0);
        self->field_18.address = 0;
    }
    auto* child_1C = self->field_1C.get();
    if (child_1C) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_1C, 4)}) == 0) callVirtual(child_1C, 0);
        self->field_1C.address = 0;
    }
    auto* child_14 = self->field_14.get();
    if (child_14) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_14, 4)}) == 0) callVirtual(child_14, 0);
        self->field_14.address = 0;
    }
    as<String>(self)->destroy();
}

// 740410
DecalDefinition* DecalDefinition_Ctor(DecalDefinition* self) {
    at<s32>(self, 0) = 0;
    self->sizedStoragePool_4.address = 0;
    self->field_14 = 0;
    self->textureName = 0;
    self->shaderName = 0;
    String string{};
    string.construct(pointer<char>(kText_decal_mvfm));
    const s32 result = callVirtual<s32>(g_F8D394.get(), 13, {&string});
    auto* characters = string.characters.get();
    self->field_14 = result;
    if (characters) {
        char* p = pointer<char>(string.length + 1);
        auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, p, 1);
    }
    return self;
}

// 7404D0
// to polish: 8 places without a name
void DecalListCFF230_Destruct(DecalListCFF230* self) {
    self->vtable = kTable_DecalListCFF230;
    for (u32 i = 0u; i < self->field_C; ++i) {
        const s32 value = i * 4;
        Object_9* object = pointer<Object_9>(at<s32>(self->field_8, value));
        exe::RefChain_UnlinkAndRelease(object->field_20, object->field_1C);
        Object_9* object2 = pointer<Object_9>(at<s32>(self->field_8, value));
        auto* child_20 = object2->field_20.get();
        auto* p = &object2->field_20;
        if (child_20) {
            letGo(child_20);
            (*p).address = 0;
        }
        Object_9* object3 = pointer<Object_9>(at<s32>(self->field_8, value));
        auto* child_10 = object3->field_10.get();
        auto* p2 = &object3->field_10;
        if (child_10) {
            letGo(child_10);
            (*p2).address = 0;
        }
        Object_9* object4 = pointer<Object_9>(at<s32>(self->field_8, value));
        auto* child_1C = object4->field_1C.get();
        auto* p3 = &object4->field_1C;
        if (child_1C) {
            letGo(child_1C);
            (*p3).address = 0;
        }
        auto* p4 = as<Ref<Object_13>>(&self->field_8->items_0[value]);
        auto* p42 = (*p4).get();
        if (p42) {
            letGo(p42);
            (*p4).address = 0;
        }
    }
    auto* p5 = &self->field_8;
    exe::NativeDwordVector_Resize(p5, 0);
    exe::NativeDwordVector_Resize(p5, 0);
    exe::free(*p5);
    exe::RefCounted_DestroyBase(self);
}

// 7407C0
void DecalList_AddDecal(u32, u32, u32, u32) {
    if (!(g_E1AEA8 & 1)) {
        global<u32>(game::exe::var::data::data_E1AEA8) |= 1;
        String string{};
        exe::NativeString_Assign(&string, kText_cDecalList_AddDecal);
        auto* characters = string.characters.get();
        g_E1AEA4 = 0;
        if (characters) {
            char* p = pointer<char>(string.length + 1);
            auto* singleton = exe::SizedStoragePool_GetSingleton(p);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, p, 1);
        }
    }
}

// 740840
// to polish: 64 places without a name
DecalSystem* DecalSystem_LoadDefinitions(DecalSystem* self) {
    struct { String part; u8 rest[120]; } string_{};
    String& string = string_.part;
    at<s32>(&string, 24) = addressOf(self);
    exe::DecalSystem_BaseCtor(self);
    self->field_0 = kTable_DecalSystem;
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_10.field_0.address = 0;
    self->field_10.field_4 = 0u;
    self->field_18 = 0u;
    struct { LuaStateOwner part; u8 rest[1224]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_Construct(&luaStateOwner);
    exe::LuaStateOwner_Open(&luaStateOwner, 1);
    string.construct(pointer<char>(kText_scripts_datatables_decals_lua));
    exe::LuaStateOwner_RunScriptWithOverrides(&luaStateOwner, &string, 0);
    string.destroy();
    exe::LuaObject_Destruct(advance(&string, 108), exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(&luaStateOwner, advance(&string, 108)), advance(&string, 88), kText_Decals));
    exe::LuaObject_Construct(advance(&string, 68));
    exe::LuaObject_Construct(advance(&string, 48));
    exe::LuaObject_IterateFirst(advance(&string, 88), advance(&string, 68), advance(&string, 48));
    LuaObject* isUnbound = pointer<LuaObject>(exe::LuaObject_IsUnbound(advance(&string, 48)));
    while (u8(addressOf(isUnbound)) == 0) {
        if (exe::LuaObject_IsString(advance(&string, 68))) {
            auto* allocate2 = as<DecalDefinition>(allocate(40u));
            string.length = addressOf(allocate2);
            DecalDefinition* ctor{};
            if (!allocate2) {
                ctor = nullptr;
            }
            else {
                ctor = exe::DecalDefinition_Ctor(allocate2);
            }
            auto* string2 = exe::LuaObject_GetString(advance(&string, 68));
            string.length = addressOf(string2);
            char* p{};
            if (!string2) {
                p = nullptr;
            }
            else {
                p = pointer<char>(s32(std::strlen(as<char>(string2))));
            }
            char* p2 = pointer<char>(at<s32>(ctor, 0));
            if (p != p2) {
                if (!p) {
                    auto* sizedStoragePool_4 = ctor->sizedStoragePool_4.get();
                    if (sizedStoragePool_4) {
                        auto* p3 = p2 + 1;
                        auto* singleton = exe::SizedStoragePool_GetSingleton(p3);
                        exe::SizedStoragePool_ReturnBlock(singleton, singleton, sizedStoragePool_4, p3, 1);
                    }
                    ctor->sizedStoragePool_4.address = 0;
                    at<s32>(ctor, 0) = 0;
                }
                else {
                    auto* allocateBlock = exe::SizedStoragePool_AllocateBlock(exe::SizedStoragePool_GetSingleton(p2), p + 1, 1);
                    char* p4 = pointer<char>(at<s32>(ctor, 0));
                    auto* sizedStoragePool_42 = ctor->sizedStoragePool_4.get();
                    if (sizedStoragePool_42) {
                        auto* p5 = p4 + 1;
                        auto* singleton2 = exe::SizedStoragePool_GetSingleton(p5);
                        exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, sizedStoragePool_42, p5, 1);
                    }
                    ctor->sizedStoragePool_4.address = addressOf(allocateBlock);
                    at<s32>(ctor, 0) = addressOf(p);
                    p[s32(addressOf(allocateBlock))] = 0;
                    string2 = pointer<DecalDefinition>(string.length);
                }
            }
            auto* sizedStoragePool_43 = ctor->sizedStoragePool_4.get();
            if (sizedStoragePool_43) std::memcpy(sizedStoragePool_43, string2, u32(at<s32>(ctor, 0)));
            ctor->size = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string, 48), advance(&string, 28), kText_Size));
            exe::LuaObject_Destruct(advance(&string, 28), 0);
            ctor->radius = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string, 48), advance(&string, 28), kText_Radius));
            exe::LuaObject_Destruct(advance(&string, 28), 0);
            auto* integer = exe::LuaObject_GetInteger(exe::LuaObject_GetByName(advance(&string, 48), advance(&string, 28), kText_Maxnum));
            ctor->maxCount.address = addressOf(integer);
            exe::LuaObject_Destruct(advance(&string, 28), integer);
            auto* string3 = exe::LuaObject_GetString(exe::LuaObject_GetByName(advance(&string, 48), advance(&string, 28), kText_Texture));
            advance(&string, 8)->construct(as<char>(string3));
            ctor->textureName = callVirtual<s32>(g_F8D394.get(), 25, {advance(&string, 8), 0});
            char* returnBlock = pointer<char>(at<s32>(&string, 12));
            if (returnBlock) {
                char* p6 = pointer<char>(at<s32>(&string, 8) + 1);
                auto* singleton3 = exe::SizedStoragePool_GetSingleton(p6);
                returnBlock = exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, returnBlock, p6, 1);
            }
            exe::LuaObject_Destruct(advance(&string, 28), returnBlock);
            auto* string4 = exe::LuaObject_GetString(exe::LuaObject_GetByName(advance(&string, 48), advance(&string, 28), kText_Shader));
            advance(&string, 16)->construct(as<char>(string4));
            ctor->shaderName = callVirtual<s32>(g_F8D394.get(), 18, {advance(&string, 16)});
            char* returnBlock2 = pointer<char>(at<s32>(&string, 20));
            if (returnBlock2) {
                char* p7 = pointer<char>(at<s32>(&string, 16) + 1);
                auto* singleton4 = exe::SizedStoragePool_GetSingleton(p7);
                returnBlock2 = exe::SizedStoragePool_ReturnBlock(singleton4, singleton4, returnBlock2, p7, 1);
            }
            exe::LuaObject_Destruct(advance(&string, 28), returnBlock2);
            ctor->lifeTime = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string, 48), advance(&string, 28), kText_LifeTime));
            exe::LuaObject_Destruct(advance(&string, 28), 0);
            ctor->fadeOutTime = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string, 48), advance(&string, 28), kText_FadeOutTime));
            exe::LuaObject_Destruct(advance(&string, 28), 0);
            DecalSystem* decalSystem = pointer<DecalSystem>(at<s32>(&string, 24));
            const u32 value_18 = decalSystem->field_18;
            auto* decalRecordVector = &decalSystem->field_10;
            if (decalRecordVector->field_4 == value_18) {
                s32 value = value_18 * 2;
                if (value <= 1) value = 1;
                exe::DecalRecordVector_Reserve(decalRecordVector, value);
            }
            auto* p8 = as<Ref<DecalDefinition>>(decalRecordVector->field_0.get() + s32(decalRecordVector->field_4));
            if (p8) (*p8).address = addressOf(ctor);
            ++decalRecordVector->field_4;
            self = pointer<DecalSystem>(at<s32>(&string, 24));
        }
        exe::LuaObject_IterateNext(advance(&string, 88), advance(&string, 68), advance(&string, 48));
        isUnbound = pointer<LuaObject>(exe::LuaObject_IsUnbound(advance(&string, 48)));
    }
    exe::LuaObject_Destruct(advance(&string, 88), exe::LuaObject_Destruct(advance(&string, 68), exe::LuaObject_Destruct(advance(&string, 48), isUnbound)));
    exe::LuaStateOwner_Close(&luaStateOwner);
    return self;
}

// 740E10
void DecalManager_Update(DecalManager* self, u32) {
    if (!(g_E1AEB0 & 1)) {
        global<u32>(game::exe::var::data::data_E1AEB0) |= 1;
        String string{};
        exe::NativeString_Assign(&string, kText_cDecalManager_Update);
        auto* characters = string.characters.get();
        g_E1AEAC = 0;
        if (characters) {
            char* p = pointer<char>(string.length + 1);
            auto* singleton = exe::SizedStoragePool_GetSingleton(p);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, p, 1);
        }
    }
    s32 decals = self->decals;
    const s32 value = decals + self->field_8 * 4;
    while (decals != value) decals += 4;
}

// 740F10
void DecalListCFF2A0_Destruct(DecalListCFF2A0* self) {
    self->field_0 = kTable_DecalSystem;
    for (u32 i = 0u; i < self->field_10.field_4; ++i) {
        auto* child_0 = self->field_10.field_0.get();
        auto* child_02 = child_0[i].get();
        auto* p = as<s32>(child_0 + i);
        if (child_02) {
            exe::RefPairHolder_ReleaseAll(child_02);
            exe::free_BF65AC(child_02);
            *p = 0;
        }
    }
    auto* decalRecordVector = &self->field_10;
    exe::DecalRecordVector_Resize(decalRecordVector, 0);
    exe::DecalRecordVector_Resize(decalRecordVector, 0);
    exe::free(decalRecordVector->field_0);
    auto* p2 = &self->field_4;
    exe::NativeDwordVector_Resize_73EA40(p2, 0);
    exe::free(*p2);
    exe::DecalManager_Destruct(self);
}

// 743F40
s32 thunk_BSP_Unit_ReleaseEffects(LandFort* self) {
    return exe::Unit_ReleaseEffects(self);
}

// 745130
void LandFort_SetEffectAnchor(LandFort* self, Vec3* to) {
    self->field_100 = to->x;
    self->field_104 = to->y;
    self->field_108 = to->z;
    auto* transform_8C = self->transform_8C.get();
    if (!transform_8C) {
        callVirtual(self->field_110.get(), 13, {&self->field_D0});
        return;
    }
    if (!(transform_8C->flags & 2)) exe::Transform_RefreshWorldMatrix(transform_8C);
    Object_26* table = pointer<Object_26>(self->field_110->table);
    u32 local[16]{};
    const s32 multiply4x4 = exe::Matrix_Multiply4x4(&self->field_D0, local, &transform_8C->world);
    call(u32(table->field_34), self->field_110, {multiply4x4});
}

// 745FA0
void LandFort_CreateDamageEffect(LandFort* self, Object_27* object, s32 arg2) {
    PointEffect& pointEffect = argumentObject<PointEffect>(1);
    auto* child_0 = pointEffect.field_0.get();
    const s32 value_4A4 = self->field_4A4;
    auto* object2 = as<Object_31>(advance(self->field_538.get(), 336));
    Object_28 local2{};
    local2.field_0 = 1.0f;
    local2.field_4 = 0.0f;
    local2.field_8 = 0.0f;
    local2.field_C = 0.0f;
    local2.field_10 = 0.0f;
    local2.field_14 = 1.0f;
    local2.field_18 = 0.0f;
    local2.field_1C = 0.0f;
    local2.field_20 = 0.0f;
    local2.field_24 = 0.0f;
    local2.field_28 = 1.0f;
    local2.field_2C = 0.0f;
    local2.field_30 = 0.0f;
    local2.field_34 = 0.0f;
    local2.field_38 = 0.0f;
    local2.field_3C = 1.0f;
    checked::checkIndex<4>(object2, addressOf(child_0));
    auto* child_4 = object2->field_4.get();
    Ref<Object_30> local{};
    local.address = addressOf(child_4);
    local.address = 0;
    auto* child_02 = advance(&child_4->items_0[0], s32(addressOf(child_0) * 4))->get();
    if (child_02) {
        local.address = addressOf(child_02);
        hold(child_02);
    }
    auto* withParentMatrix = exe::PointEffect_CreateWithParentMatrix(&pointEffect, value_4A4, local, &local2, 1, 0, 0);
    auto* withParentMatrix2 = (*withParentMatrix).get();
    auto* child_03 = pointEffect.field_0.get();
    if (child_03) {
        letGo(child_03);
        pointEffect.field_0.address = 0;
    }
    const s32 value_4 = bitsOf(pointEffect.field_4);
    withParentMatrix2->field_9 = 1;
    if (value_4 != 0) exe::LandFort_SetEffectAnchor(withParentMatrix2, self->field_538->field_28 + value_4 * 12);
}

// 7460E0
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list), kept below: still called in this file
void enter_7460E0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0];
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    u32 &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28);
    u32 &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::LandFort_CreateStateEffect;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word10 = ecx;
    { const u32 left = arg1, right = 7, result = u32(left - right); zero = result == 0; }
    word14 = ebx;
    word18 = ebp;
    word1C = esi;
    word20 = edi;
    esi = ecx;
    if (!zero) goto at7461FF;
    edi = memory<u32>(esi + 0x740);
    ebp = esi + 0x740;
    eax = edi;
    { const u32 old = eax, result = u32(0 - old); eax = result; carry = old != 0; }
    eax = carry ? 0xFFFFFFFFu : 0;
    if ((eax & ::game::exe::var::data::data_E186EC) == 0) goto at746134;
    ecx = edi;
    enter(c, entry - 0x20, game::exe::fn::pointEffect::stopAllParts, game::exe::fn::effects::LandFort_CreateStateEffect + 0x47);  // PointEffect_StopChildren
    word24 = 0;
    ecx = ebp;
    memory<u8>(edi + 9) = u8(1);
    enter(c, entry - 0x24, game::exe::fn::other::BSP_EffectReference_AdoptWithoutRetain, game::exe::fn::effects::LandFort_CreateStateEffect + 0x54);  // EffectReference_AdoptWithoutRetain
at746134:
    ecx = memory<u32>(esi + 0x744);
    ebp = esi + 0x744;
    { const u32 old = ecx, result = u32(0 - old); ecx = result; carry = old != 0; }
    ecx = carry ? 0xFFFFFFFFu : 0;
    if ((ecx & ::game::exe::var::data::data_E186EC) != 0) goto at74630B;
    eax = memory<u32>(esi + 0x538);
    edx = memory<u32>(eax + 0x160);
    { const u32 old = edx, result = u32(0 - old); edx = result; carry = old != 0; }
    edx = carry ? 0xFFFFFFFFu : 0;
    if ((edx & ::game::exe::var::data::data_E17BF8) == 0) goto at74630B;
    word24 = 0;
    word28 = 0;
    word2C = 1;
    word30 = 0;
    ecx = eax + 0x18;
    enter(c, entry - 0x30, game::exe::fn::effects::fn_744C40, game::exe::fn::effects::LandFort_CreateStateEffect + 0x9C);
    edi = memory<u32>(esi + 0x4A4);
    eax += 0x18u;
    word30 = eax;
    eax = memory<u32>(esi + 0x538);
    word34 = ecx;
    ecx = (entry - 0x34);
    memory<u32>(ecx) = 0;
    eax = memory<u32>(eax + 0x160);
    { const u32 result = u32(eax); zero = result == 0; }
    word10 = (entry - 0x34);
    if (zero) goto at7461AF;
    memory<u32>(ecx) = eax;
    eax += 4;
    word38 = eax;
    enter(c, entry - 0x38, memory<u32>(game::exe::var::imports::interlockedIncrement), game::exe::fn::effects::LandFort_CreateStateEffect + 0xCF);
at7461AF:
    edx = edi;
    ecx = entry + 4;
    enter(c, entry - 0x34, game::exe::fn::planes::effectOnPart, game::exe::fn::effects::LandFort_CreateStateEffect + 0xDA);  // PointEffect_Create
    word24 = eax;
    ecx = ebp;
    word4 = 0;
    enter(c, entry - 0x24, game::exe::fn::effect::keepEffect, game::exe::fn::effects::LandFort_CreateStateEffect + 0xEA);  // RetainedReference_Assign_004845D0
    eax = arg1;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto at7462FD;
    edi = eax;
    eax += 4;
    word24 = eax;
    enter(c, entry - 0x24, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::effects::LandFort_CreateStateEffect + 0x10A);
    if (eax != 0) goto at7462FD;
    eax = memory<u32>(edi);
    edx = memory<u32>(eax);
    ecx = edi;
    enter(c, entry - 0x20, edx, game::exe::fn::effects::LandFort_CreateStateEffect + 0x11A);
    goto at7462FD;
at7461FF:
    edi = memory<u32>(esi + 0x744);
    ebp = esi + 0x744;
    eax = edi;
    { const u32 old = eax, result = u32(0 - old); eax = result; carry = old != 0; }
    eax = carry ? 0xFFFFFFFFu : 0;
    if ((eax & ::game::exe::var::data::data_E186EC) == 0) goto at74622C;
    ecx = edi;
    enter(c, entry - 0x20, game::exe::fn::pointEffect::stopAllParts, game::exe::fn::effects::LandFort_CreateStateEffect + 0x13F);  // PointEffect_StopChildren
    word24 = 0;
    ecx = ebp;
    memory<u8>(edi + 9) = u8(1);
    enter(c, entry - 0x24, game::exe::fn::other::BSP_EffectReference_AdoptWithoutRetain, game::exe::fn::effects::LandFort_CreateStateEffect + 0x14C);  // EffectReference_AdoptWithoutRetain
at74622C:
    ecx = memory<u32>(esi + 0x740);
    ebx = esi + 0x740;
    { const u32 old = ecx, result = u32(0 - old); ecx = result; carry = old != 0; }
    ecx = carry ? 0xFFFFFFFFu : 0;
    if ((ecx & ::game::exe::var::data::data_E186EC) != 0) goto at74630B;
    eax = memory<u32>(esi + 0x538);
    word24 = 0;
    word28 = 0;
    word2C = 1;
    word30 = 0;
    ecx = eax + 0x18;
    enter(c, entry - 0x30, game::exe::fn::effects::fn_744C40, game::exe::fn::effects::LandFort_CreateStateEffect + 0x17E);
    edi = memory<u32>(esi + 0x538);
    ecx = memory<u32>(edi + 0x144);
    ebp = memory<u32>(esi + 0x4A4);
    eax += 0x18u;
    { const u32 result = u32(ecx); zero = result == 0; }
    word30 = eax;
    if (zero) goto at746289;
    eax = memory<u32>(edi + 0x148);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (arg1 < eax) goto at74628E;
at746289:
    enter(c, entry - 0x30, game::exe::fn::crt::invalidParameter, game::exe::fn::effects::LandFort_CreateStateEffect + 0x1AE);  // LIBCRT_unmatched_00bf6713
at74628E:
    edx = memory<u32>(edi + 0x144);
    eax = arg1;
    word34 = ecx;
    ecx = (entry - 0x34);
    eax = edx + eax * 4;
    memory<u32>(ecx) = 0;
    eax = memory<u32>(eax);
    { const u32 result = u32(eax); zero = result == 0; }
    arg1 = (entry - 0x34);
    if (zero) goto at7462BA;
    memory<u32>(ecx) = eax;
    eax += 4;
    word38 = eax;
    enter(c, entry - 0x38, memory<u32>(game::exe::var::imports::interlockedIncrement), game::exe::fn::effects::LandFort_CreateStateEffect + 0x1DA);
at7462BA:
    edx = ebp;
    ecx = entry - 0x10;
    enter(c, entry - 0x34, game::exe::fn::planes::effectOnPart, game::exe::fn::effects::LandFort_CreateStateEffect + 0x1E5);  // PointEffect_Create
    word24 = eax;
    ecx = ebx;
    word4 = 1;
    enter(c, entry - 0x24, game::exe::fn::effect::keepEffect, game::exe::fn::effects::LandFort_CreateStateEffect + 0x1F5);  // RetainedReference_Assign_004845D0
    eax = word10;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto at7462FD;
    edi = eax;
    eax += 4;
    word24 = eax;
    enter(c, entry - 0x24, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::effects::LandFort_CreateStateEffect + 0x211);
    if (eax != 0) goto at7462FD;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, entry - 0x20, eax, game::exe::fn::effects::LandFort_CreateStateEffect + 0x21D);
at7462FD:
    { const u32 bits = arg2; x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x748) = x0.u[0];
at74630B:
    ecx = wordC;
    edi = word20;
    esi = word1C;
    ebp = word18;
    memory<u32>(x32::g_fs) = ecx;
    ebx = word14;
    c.esp = entry + 0xC; return;
}


x32::Rep rows[] = {
    {EXE_ROW(fn::effects::NativeParticlePopulationLock_ClearBase), "auto_effects", "NativeParticlePopulationLock_ClearBase", GAME_MEMBER(NativeParticlePopulationLock_ClearBase)},
    {EXE_ROW(fn::other::BSP_RefPairHolder_ReleaseAll), "auto_effects", "RefPairHolder_ReleaseAll", GAME_MEMBER(RefPairHolder_ReleaseAll)},
    {EXE_ROW(fn::effects::BSP_DecalDefinition_Ctor), "auto_effects", "DecalDefinition_Ctor", GAME_MEMBER(DecalDefinition_Ctor)},
    {EXE_ROW(fn::effects::DecalListCFF230_Destruct), "auto_effects", "DecalListCFF230_Destruct", GAME_MEMBER(DecalListCFF230_Destruct)},
    {EXE_ROW(fn::effects::BSP_DecalList_AddDecal), "auto_effects", "DecalList_AddDecal", GAME_STDCALL(DecalList_AddDecal)},
    {EXE_ROW(fn::effects::BSP_DecalSystem_LoadDefinitions), "auto_effects", "DecalSystem_LoadDefinitions", GAME_MEMBER(DecalSystem_LoadDefinitions)},
    {EXE_ROW(fn::effects::DecalManager_Update), "auto_effects", "DecalManager_Update", GAME_MEMBER(DecalManager_Update)},
    {EXE_ROW(fn::effects::DecalListCFF2A0_Destruct), "auto_effects", "DecalListCFF2A0_Destruct", GAME_MEMBER(DecalListCFF2A0_Destruct)},
    {EXE_ROW(fn::effects::thunk_BSP_Unit_ReleaseEffects), "auto_effects", "thunk_BSP_Unit_ReleaseEffects", GAME_MEMBER(thunk_BSP_Unit_ReleaseEffects)},
    {EXE_ROW(fn::landFort::setEffectAnchor), "auto_effects", "LandFort_SetEffectAnchor", GAME_MEMBER(LandFort_SetEffectAnchor)},
    {EXE_ROW(fn::effects::LandFort_CreateDamageEffect), "auto_effects", "LandFort_CreateDamageEffect", GAME_MEMBER(LandFort_CreateDamageEffect)},
    {EXE_ROW(fn::effects::LandFort_CreateStateEffect), "auto_effects", "LandFort_CreateStateEffect", enter_7460E0},
};
extern "C" const x32::Fn k3a_00740840 = GAME_MEMBER(DecalSystem_LoadDefinitions); extern "C" void k3_00740840(x32::Cpu& c) { k3a_00740840(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007401B0 = GAME_MEMBER(RefPairHolder_ReleaseAll); extern "C" void k3_007401B0(x32::Cpu& c) { k3a_007401B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00740410 = GAME_MEMBER(DecalDefinition_Ctor); extern "C" void k3_00740410(x32::Cpu& c) { k3a_00740410(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00745130 = GAME_MEMBER(LandFort_SetEffectAnchor); extern "C" void k3_00745130(x32::Cpu& c) { k3a_00745130(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
