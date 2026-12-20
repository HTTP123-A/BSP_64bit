// xmission66e2b0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmission66e2b0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xmission66e2b0e {
namespace {
// 66E2B0
void SupportSites_Filter(SupportSites* self, Object_2* object, Length_error_std* length_error_std, s32 arg2) {
    exe::STL_List_ClearNested(length_error_std);
    auto* child_0 = object->field_4->field_0.get();
    for (;;) {
        if (child_0 == object->field_4.get()) return;
        auto* p = &child_0->field_8;
        if (!child_0->field_8) {
            checked::checkIterator(addressOf(child_0) != at<u32>(object, 4));
            auto* child_10 = child_0->field_10.get();
            auto* child_102 = (*child_10).get();
            checked::checkIterator(addressOf(child_102) != addressOf(child_10));
            auto* supportSite_8 = child_102->supportSite_8.get();
            if (supportSite_8->supportSites_54.get() == self && (arg2 == -1 || exe::SupportSite_CanSupplyClass(supportSite_8, p, arg2))) {
                checked::checkIterator(addressOf(child_0) != at<u32>(object, 4));
                auto* child_4 = length_error_std->field_4.get();
                auto* buyNode = exe::STL_List_BuyNode(length_error_std, child_4, child_4->field_4, p);
                exe::function_663CC0(length_error_std, 1);
                child_4->field_4.address = addressOf(buyNode);
                (*buyNode->field_4.get()).address = addressOf(buyNode);
            }
        }
        else {
            checked::checkIterator(addressOf(child_0) != at<u32>(object, 4));
            if ((*p)->supportSites_54.get() == self) {
                checked::checkIterator(addressOf(child_0) != at<u32>(object, 4));
                auto* child_42 = length_error_std->field_4.get();
                auto* buyNode2 = exe::STL_List_BuyNode(length_error_std, child_42, child_42->field_4, p);
                exe::function_663CC0(length_error_std, 1);
                child_42->field_4.address = addressOf(buyNode2);
                (*buyNode2->field_4.get()).address = addressOf(buyNode2);
            }
        }
        checked::checkIterator(addressOf(child_0) != at<u32>(object, 4));
        child_0 = child_0->field_0.get();
    }
}

// 67C8F0
u8 Game_IsSignInStateValid() {
    if (!g_E19880) return 0;
    auto* xenonSystemManager = g_F8ABE8.get();
    const bool hasSelectedUser = exe::XenonSystemManager_HasSelectedUser(xenonSystemManager);
    if (!hasSelectedUser) return hasSelectedUser;
    const s32 slotForInvitee = exe::XenonSystemManager_FindSlotForInvitee(xenonSystemManager);
    return slotForInvitee == exe::XenonSystemManager_GetActiveUserSlot(xenonSystemManager);
}

// 67D6E0
// to polish: block left with break
bool Game_AcceptPendingInvite() {
    if (!g_E19880) return false;
    do {
        const s32 slotForInvitee = exe::XenonSystemManager_FindSlotForInvitee(g_F8ABE8);
        auto* object = as<Object_13>(advance(g_F8BBF4.get(), 180));
        auto* child_4 = object->field_4.get();
        if (child_4 && object->field_8 - s32(addressOf(child_4)) >> 2 != 0) {
            checked::checkIndex<4>(object, 0);
            auto* object2 = (*object->field_4.get()).get();
            if (object2) {
                if (callVirtual<s32>(object2, 13) == slotForInvitee) break;
                exe::Game_RebindPrimaryInput();
            }
        }
        exe::InputBackend_ActivateDeviceSlot_Provisional(g_F8BBF4, 2, slotForInvitee);
    } while (false);
    struct { SessionRecord part; u8 rest[120]; } sessionRecord_{};
    SessionRecord& sessionRecord = sessionRecord_.part;
    exe::SessionRecord_Construct(&sessionRecord);
    sessionRecord.field_4 = 255;
    auto* allocate2 = as<Object_15>(allocate(136u));
    if (!allocate2) {
        allocate2 = nullptr;
    }
    else {
        allocate2->field_0 = kTable_SessionSearchResult;
    }
    auto* object_16 = g_E19880.get();
    sessionRecord.kind04.address = addressOf(allocate2);
    auto* object3 = as<Object_17>(&object_16->field_40);
    allocate2->field_C = object_16->field_40;
    allocate2->field_10 = object3->field_4;
    allocate2->field_14 = object3->field_8;
    allocate2->field_18 = object3->field_C;
    auto* object_162 = g_E19880.get();
    allocate2->field_4 = object_162->field_14;
    allocate2->field_8 = object_162->field_18;
    std::memcpy(&allocate2->field_1C, &g_E19880->field_1C, 36u);
    exe::STL_WString_AssignN(&sessionRecord.field_8, s32(game::exe::var::rdata::rdata_CF6DEC), 7);
    sessionRecord.field_24 = -1;
    callVirtual(g_F8A2FC.get(), 27, {&sessionRecord});
    g_E19880.address = 0;
    if (sessionRecord.field_20 >= 8u) exe::free(sessionRecord.field_C);
    return true;
}

// 685170
void LogoSequence_PollSkip(LogoSequence* self) {
    u32 local[4]{};
    u32 local2[4]{};
    auto* subtract = exe::Timestamp_Subtract(callVirtual<Timestamp*>(g_1090AB0.get(), 8, {local2}), local, &self->field_68);
    if (float(double(std::int64_t(subtract->field_0)) / double(std::int64_t(subtract->field_8))) > self->field_78 && exe::FrontEnd_ActionEdgeOrRepeat(g_E188A8, 74)) {
        exe::LogoSequence_AdvanceOrFinish(self);
    }
}

// 6851E0
LogoSequence* LogoSequence_Construct(LogoSequence* self) {
    exe::FrontEndManager_ConstructBase(self);
    self->entries = kTable_LogoSequence;
    self->field_44 = 0;
    self->field_48 = 0;
    self->field_4C = 0;
    self->field_54 = 0;
    self->field_58 = 0;
    self->field_5C = 0;
    self->field_68 = 0;
    self->field_6C = 0;
    self->field_74 = 0;
    self->field_70 = 1;
    g_E198A4.address = addressOf(self);
    return self;
}

// 6AE120
void MissionLoad_ResolveFunctionRefByStringKey(s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7) {
    LuaObject& luaObject4 = argumentObject<LuaObject>(1);
    String& string3 = argumentObject<String>(6);
    LuaObject luaObject2{};
    exe::LuaObject_GetByNativeString(&luaObject4, &luaObject2, &string3);
    String string{};
    String string2{};
    exe::NativeString_Substring(exe::NativeString_Assign(&string2, exe::LuaObject_GetString(&luaObject2)), &string, 3, 0x7fffffff);
    string2.destroy();
    LuaObject luaObject{};
    LuaObject luaObject3{};
    exe::LuaObject_Destruct(&luaObject3, exe::LuaObject_GetByNativeString(exe::LuaStateOwner_GetGlobals(&g_E188A8->field_1A0C, &luaObject3), &luaObject, &string));
    exe::LuaObject_Destruct(&luaObject, exe::LuaObject_SetObject(&luaObject4, &string3, &luaObject));
    s32 characters = string.characters.address;
    if (characters != 0) {
        const s32 value = string.length + 1;
        auto* singleton = exe::SizedStoragePool_GetSingleton(value);
        characters = exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
    }
    exe::LuaObject_Destruct(&luaObject4, exe::LuaObject_Destruct(&luaObject2, characters));
    string3.destroy();
}

// 6AE730
void MissionLoad_ResolveFunctionRefByNumberKey(s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    LuaObject& luaObject4 = argumentObject<LuaObject>(1);
    const s32 value = s32(floatOf(luaObject4.owned.length));
    LuaObject luaObject2{};
    exe::LuaObject_GetByIndex(&luaObject4, &luaObject2, value);
    String string{};
    String string2{};
    exe::NativeString_Substring(exe::NativeString_Assign(&string2, exe::LuaObject_GetString(&luaObject2)), &string, 3, 0x7fffffff);
    string2.destroy();
    LuaObject luaObject{};
    LuaObject luaObject3{};
    exe::LuaObject_Destruct(&luaObject3, exe::LuaObject_GetByNativeString(exe::LuaStateOwner_GetGlobals(&g_E188A8->field_1A0C, &luaObject3), &luaObject, &string));
    exe::LuaObject_Destruct(&luaObject, exe::LuaObject_SetObjectAtIndex(&luaObject4, value, &luaObject));
    s32 characters = string.characters.address;
    if (characters != 0) {
        const s32 value2 = string.length + 1;
        auto* singleton = exe::SizedStoragePool_GetSingleton(value2);
        characters = exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value2, 1);
    }
    exe::LuaObject_Destruct(&luaObject4, exe::LuaObject_Destruct(&luaObject2, characters));
}

// 6AEA00
// to be polished: plain form, because: plain form asked for
void enter_6AEA00(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi;
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg7 = memory<u32>(entry + 0x1C), &arg6 = memory<u32>(entry + 0x18), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C);
    u32 &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C);
    u32 &word40 = memory<u32>(entry - 0x40), &word44 = memory<u32>(entry - 0x44), &word48 = memory<u32>(entry - 0x48), &word4C = memory<u32>(entry - 0x4C);
    u32 &word60 = memory<u32>(entry - 0x60);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_MissionLoad_DecodeSlotByStringKey;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word3C = ebx;
    word40 = esi;
    eax = entry + 0x18;
    word44 = eax;
    ecx = entry - 0x20;
    word48 = ecx;
    ecx = entry + 4;
    word4 = 1;
    enter(c, entry - 0x48, game::exe::fn::units::valueAtString, game::exe::fn::script::BSP_MissionLoad_DecodeSlotByStringKey + 0x35);  // LuaObject_GetByNativeString_00b68100
    ecx = entry - 0x20;
    part<u8>(word4, 0) = u8(2);
    enter(c, entry - 0x40, game::exe::fn::lua::text, game::exe::fn::script::BSP_MissionLoad_DecodeSlotByStringKey + 0x43);  // LuaObject_GetString
    word44 = eax;
    ecx = entry - 0x28;
    enter(c, entry - 0x44, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::script::BSP_MissionLoad_DecodeSlotByStringKey + 0x4D);  // NativeString_Assign
    esi = word28;
    { const u32 left = esi, right = 3, result = u32(left - right); carry = left < right; }
    part<u8>(word4, 0) = u8(3);
    if (carry) goto at6AEB74;
    word44 = 3;
    word48 = 0;
    edx = entry - 0x30;
    word4C = edx;
    ecx = entry - 0x28;
    enter(c, entry - 0x4C, game::exe::fn::other::BSP_NativeString_Substring, game::exe::fn::script::BSP_MissionLoad_DecodeSlotByStringKey + 0x71);  // NativeString_Substring
    setLow(ebx, 4);
    word44 = game::exe::var::rdata::rdata_CF8298;  // "_t_"
    ecx = entry - 0x30;
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x44, game::exe::fn::nativeString::equalsCStringInsensitive, game::exe::fn::script::BSP_MissionLoad_DecodeSlotByStringKey + 0x85);  // NativeString_EqualsCStringInsensitive
    if (u8(eax) == 0) goto at6AEAC2;
    eax = entry + 0x18;
    ecx = (entry - 0x48);
    word38 = (entry - 0x48);
    word4C = eax;
    enter(c, entry - 0x4C, game::exe::fn::other::BSP_NativeString_CopyConstruct, game::exe::fn::script::BSP_MissionLoad_DecodeSlotByStringKey + 0x9C);  // NativeString_CopyConstruct
    edx = entry + 4;
    ecx = (entry - 0x5C);
    word34 = (entry - 0x5C);
    word60 = edx;
    part<u8>(word4, 0) = u8(5);
    enter(c, entry - 0x60, game::exe::fn::luaObject::copyConstruct, game::exe::fn::script::BSP_MissionLoad_DecodeSlotByStringKey + 0xB4);  // LuaObject_CopyConstruct
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x5C, game::exe::fn::script::BSP_MissionLoad_ResolveTableRefByStringKey, game::exe::fn::script::BSP_MissionLoad_DecodeSlotByStringKey + 0xBD);  // MissionLoad_ResolveTableRefByStringKey
    goto at6AEB50;
at6AEAC2:
    word44 = game::exe::var::rdata::rdata_CF8294;  // "_f_"
    ecx = entry - 0x30;
    enter(c, entry - 0x44, game::exe::fn::nativeString::equalsCStringInsensitive, game::exe::fn::script::BSP_MissionLoad_DecodeSlotByStringKey + 0xD0);  // NativeString_EqualsCStringInsensitive
    if (u8(eax) == 0) goto at6AEB0A;
    eax = entry + 0x18;
    ecx = (entry - 0x48);
    word34 = (entry - 0x48);
    word4C = eax;
    enter(c, entry - 0x4C, game::exe::fn::other::BSP_NativeString_CopyConstruct, game::exe::fn::script::BSP_MissionLoad_DecodeSlotByStringKey + 0xE7);  // NativeString_CopyConstruct
    edx = entry + 4;
    ecx = (entry - 0x5C);
    word38 = (entry - 0x5C);
    word60 = edx;
    part<u8>(word4, 0) = u8(6);
    enter(c, entry - 0x60, game::exe::fn::luaObject::copyConstruct, game::exe::fn::script::BSP_MissionLoad_DecodeSlotByStringKey + 0xFF);  // LuaObject_CopyConstruct
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x5C, game::exe::fn::script::BSP_MissionLoad_ResolveFunctionRefByStringKey, game::exe::fn::script::BSP_MissionLoad_DecodeSlotByStringKey + 0x108);  // MissionLoad_ResolveFunctionRefByStringKey
    goto at6AEB50;
at6AEB0A:
    word44 = game::exe::var::rdata::rdata_CF8290;  // "_p_"
    ecx = entry - 0x30;
    enter(c, entry - 0x44, game::exe::fn::nativeString::equalsCStringInsensitive, game::exe::fn::script::BSP_MissionLoad_DecodeSlotByStringKey + 0x118);  // NativeString_EqualsCStringInsensitive
    if (u8(eax) == 0) goto at6AEB50;
    eax = entry + 0x18;
    ecx = (entry - 0x48);
    word34 = (entry - 0x48);
    word4C = eax;
    enter(c, entry - 0x4C, game::exe::fn::other::BSP_NativeString_CopyConstruct, game::exe::fn::script::BSP_MissionLoad_DecodeSlotByStringKey + 0x12F);  // NativeString_CopyConstruct
    edx = entry + 4;
    ecx = (entry - 0x5C);
    word38 = (entry - 0x5C);
    word60 = edx;
    part<u8>(word4, 0) = u8(7);
    enter(c, entry - 0x60, game::exe::fn::luaObject::copyConstruct, game::exe::fn::script::BSP_MissionLoad_DecodeSlotByStringKey + 0x147);  // LuaObject_CopyConstruct
    part<u8>(word4, 0) = u8(u8(ebx));
    enter(c, entry - 0x5C, game::exe::fn::script::BSP_MissionLoad_ResolveEntityRefByStringKey, game::exe::fn::script::BSP_MissionLoad_DecodeSlotByStringKey + 0x150);  // MissionLoad_ResolveEntityRefByStringKey
at6AEB50:
    ecx = word2C;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(word4, 0) = u8(3);
    if (zero) goto at6AEB74;
    eax = word30;
    word44 = 1;
    eax += 1;
    word48 = eax;
    word4C = ecx;
    enter(c, entry - 0x4C, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MissionLoad_DecodeSlotByStringKey + 0x16D);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x4C, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MissionLoad_DecodeSlotByStringKey + 0x174);  // SizedStoragePool_ReturnBlock
at6AEB74:
    ecx = word24;
    { const u32 result = u32(ecx); zero = result == 0; }
    part<u8>(word4, 0) = u8(2);
    if (zero) goto at6AEB94;
    word44 = 1;
    eax = esi + 1;
    word48 = eax;
    word4C = ecx;
    enter(c, entry - 0x4C, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MissionLoad_DecodeSlotByStringKey + 0x18D);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x4C, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MissionLoad_DecodeSlotByStringKey + 0x194);  // SizedStoragePool_ReturnBlock
at6AEB94:
    ecx = entry - 0x20;
    part<u8>(word4, 0) = u8(1);
    enter(c, entry - 0x40, game::exe::fn::lua::end, game::exe::fn::script::BSP_MissionLoad_DecodeSlotByStringKey + 0x1A2);  // LuaObject_Destruct
    ecx = entry + 4;
    part<u8>(word4, 0) = u8(0);
    enter(c, entry - 0x40, game::exe::fn::lua::end, game::exe::fn::script::BSP_MissionLoad_DecodeSlotByStringKey + 0x1B0);  // LuaObject_Destruct
    ecx = arg7;
    { const u32 result = u32(ecx); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto at6AEBD7;
    eax = arg6;
    word44 = 1;
    eax += 1;
    word48 = eax;
    word4C = ecx;
    enter(c, entry - 0x4C, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::script::BSP_MissionLoad_DecodeSlotByStringKey + 0x1D0);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x4C, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::script::BSP_MissionLoad_DecodeSlotByStringKey + 0x1D7);  // SizedStoragePool_ReturnBlock
at6AEBD7:
    ecx = wordC;
    esi = word40;
    memory<u32>(x32::g_fs) = ecx;
    ebx = word3C;
    c.esp = entry + 0x20; return;
}

// 6AF120
void MissionLoad_DecodeSlotByNumberKey(s32 extra, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    LuaObject& luaObject3 = argumentObject<LuaObject>(1);
    LuaObject luaObject2{};
    exe::LuaObject_GetByIndex(&luaObject3, &luaObject2, s32(floatOf(luaObject3.owned.length)));
    String string2{};
    auto* assign = exe::NativeString_Assign(&string2, exe::LuaObject_GetString(&luaObject2));
    const s32 length2 = string2.length;
    OnGameStack<LuaObject, 24> luaObject_;
    LuaObject& luaObject = *luaObject_.get();
    String string{};
    if (u32(length2) >= 3u) {
        exe::NativeString_Substring(&string2, &string, 0, 3);
        if (!exe::NativeString_EqualsCStringInsensitive(&string, kText_t)) {
            if (!exe::NativeString_EqualsCStringInsensitive(&string, kText_f)) {
                assign = pointer<String>(exe::NativeString_EqualsCStringInsensitive(&string, kText_p));
                if (u8(addressOf(assign)) != 0) {
                    luaObject.owned.length = luaObject3.owned.length;
                    exe::LuaObject_CopyConstruct(&luaObject, &luaObject3);
                    assign = exe::MissionLoad_ResolveEntityRefByNumberKey_placed(extra, &luaObject);
                }
            }
            else {
                luaObject.owned.length = luaObject3.owned.length;
                exe::LuaObject_CopyConstruct(&luaObject, &luaObject3);
                assign = exe::MissionLoad_ResolveFunctionRefByNumberKey_placed(extra, &luaObject);
            }
        }
        else {
            luaObject.owned.length = luaObject3.owned.length;
            exe::LuaObject_CopyConstruct(&luaObject, &luaObject3);
            assign = exe::MissionLoad_ResolveTableRefByNumberKey_placed(extra, &luaObject);
        }
        string.destroy();
    }
    const s32 characters = string2.characters.address;
    if (characters != 0) {
        auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
        assign = pointer<String>(exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, length2 + 1, 1));
    }
    exe::LuaObject_Destruct(&luaObject3, exe::LuaObject_Destruct(&luaObject2, assign));
}

// 6B0020
// to polish: block left with break, long
void MissionLoad_DecodeTableByStringKey(s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7) {
    LuaObject& luaObject2 = argumentObject<LuaObject>(1);
    String& string2 = argumentObject<String>(6);
    struct { Object_25 part; u8 rest[12]; } local2_{};
    Object_25& local2 = local2_.part;
    exe::LuaObject_GetByNativeString(&luaObject2, &local2.field_44, &string2);
    const bool isNil = exe::LuaObject_IsNil(exe::LuaObject_GetByName(&local2.field_44, &local2.field_70.owned, kText_R));
    u32 value = !isNil;
    const s32 destruct = exe::LuaObject_Destruct(&local2.field_70.owned, isNil);
    OnGameStack<LuaObject, 28> luaObject_;
    LuaObject& luaObject = *luaObject_.get();
    char local[4]{};
    String string{};
    s32 characters{};
    if (u8(value) == 0) {
        exe::NativeString_Assign(&string, kText_R);
        exe::LuaObject_SetBoolean(&local2.field_44, &string, 1);
        string.destroy();
        exe::LuaObject_Construct(&local2.field_20);
        exe::LuaObject_Construct(&local2.field_70);
        local2.field_14.address = 0;
        local2.field_18.address = 0;
        local2.field_1C = 0;
        local2.field_4.address = 0;
        local2.field_8.address = 0;
        local2.field_C = 0;
        local2.field_20.owned.characters.address = 0;
        local2.field_3C = 0;
        local2.field_40 = 0;
        local2.field_44.owned.characters.address = 0;
        local2.field_60 = 0;
        local2.field_64 = 0;
        exe::LuaObject_IterateFirst(&local2.field_44, &local2.field_20, &local2.field_70);
        if (!exe::LuaObject_IsUnbound(&local2.field_20)) {
            void* p{};
            s32 length2{};
            float number{};
            s32 characters2{};
            char* singleton{};
            do {
                bool leave = false;
                do {
                    if (!exe::LuaObject_IsTable(&local2.field_70)) {
                        if (!exe::LuaObject_IsString(&local2.field_70)) {
                            leave = true;
                            break;
                        }
                        if (!exe::LuaObject_IsString(&local2.field_20)) {
                            if (!exe::LuaObject_IsNumber(&local2.field_20)) {
                                leave = true;
                                break;
                            }
                            number = exe::LuaObject_GetNumber(&local2.field_20);
                            luaObject.owned.characters.address = addressOf(local);
                            p = as<void>(&local2.field_44.owned);
                            break;
                        }
                        exe::NativeString_Assign(&local2.field_68, exe::LuaObject_GetString(&local2.field_20));
                        exe::STL_CheckedNativeStringVector_Append(&local2, &local2.field_68);
                        characters2 = local2.field_68.characters.address;
                        if (characters2 == 0) {
                            leave = true;
                            break;
                        }
                        length2 = local2.field_68.length;
                    }
                    else {
                        if (!exe::LuaObject_IsString(&local2.field_20)) {
                            if (!exe::LuaObject_IsNumber(&local2.field_20)) {
                                leave = true;
                                break;
                            }
                            number = exe::LuaObject_GetNumber(&local2.field_20);
                            luaObject.owned.characters.address = addressOf(local);
                            p = as<void>(&local2.field_20.owned);
                            break;
                        }
                        exe::NativeString_Assign(&string, exe::LuaObject_GetString(&local2.field_20));
                        exe::STL_CheckedNativeStringVector_Append(&local2.field_10, &string);
                        characters2 = string.characters.address;
                        if (characters2 == 0) {
                            leave = true;
                            break;
                        }
                        length2 = string.length;
                    }
                    singleton = exe::SizedStoragePool_GetSingleton(characters2);
                    exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters2, length2 + 1, 1);
                    leave = true;
                    break;
                } while (false);
                if (!leave) {
                    at<float>(local, 0) = number;
                    exe::function_45AFD0(p, luaObject.owned.characters);
                }
                exe::LuaObject_IterateNext(&local2.field_44, &local2.field_20, &local2.field_70);
            } while (!exe::LuaObject_IsUnbound(&local2.field_20));
            value = 12u;
        }
        const u32 value2 = (value & 0xFFFFFF00u) | 0xDu;
        u32 value3 = 0u;
        for (;;) {
            auto* child_14 = local2.field_14.get();
            if (!child_14 || value3 >= u32(s32(local2.field_18.address - addressOf(child_14)) >> 3)) break;
            auto* string3 = child_14 + s32(value3);
            luaObject.owned.length = 0;
            luaObject.owned.characters.address = 0;
            luaObject.owned.assign(*string3);
            exe::LuaObject_CopyConstruct(&luaObject, &local2.field_44);
            exe::MissionLoad_DecodeTableByStringKey_placed(&luaObject);
            ++value3;
        }
        u32 value4 = 0u;
        for (;;) {
            const s32 characters3 = local2.field_20.owned.characters.address;
            if (characters3 == 0 || value4 >= u32(local2.field_3C - characters3 >> 2)) break;
            luaObject.owned.characters.address = bitsOf(at<float>(pointer<char>(characters3), s32(value4) * 4));
            exe::LuaObject_CopyConstruct(&luaObject.kind, &local2.field_44);
            exe::MissionLoad_DecodeTableByNumberKey_placed(&luaObject.kind);
            ++value4;
        }
        const s32 value5 = (value2 & 0xFFFFFF00u) | 0xEu;
        u32 value6 = 0u;
        for (;;) {
            auto* child_4 = local2.field_4.get();
            if (!child_4 || value6 >= u32(s32(local2.field_8.address - addressOf(child_4)) >> 3)) break;
            auto* string4 = child_4 + s32(value6);
            luaObject.owned.length = 0;
            luaObject.owned.characters.address = 0;
            luaObject.owned.assign(*string4);
            exe::LuaObject_CopyConstruct(&luaObject, &local2.field_44);
            exe::MissionLoad_DecodeSlotByStringKey_placed(value5, &luaObject);
            ++value6;
        }
        u32 value7 = 0u;
        for (;;) {
            auto* characters4 = as<float>(local2.field_44.owned.characters.get());
            if (!characters4) break;
            if (value7 >= u32(local2.field_60 - s32(addressOf(characters4)) >> 2)) {
                exe::free(characters4);
                break;
            }
            luaObject.owned.characters.address = bitsOf(characters4[s32(value7)]);
            exe::LuaObject_CopyConstruct(&luaObject.kind, &local2.field_44);
            exe::MissionLoad_DecodeSlotByNumberKey_placed(value5, &luaObject.kind);
            ++value7;
        }
        s32 characters5 = local2.field_20.owned.characters.address;
        local2.field_44.owned.characters.address = 0;
        local2.field_60 = 0;
        local2.field_64 = 0;
        if (characters5 != 0) characters5 = exe::free(characters5);
        auto* child_42 = local2.field_4.get();
        local2.field_20.owned.characters.address = 0;
        local2.field_3C = 0;
        local2.field_40 = 0;
        if (child_42) {
            auto* child_8 = local2.field_8.get();
            if (child_42 != child_8) {
                do {
                    child_42->destroy();
                    ++child_42;
                } while (child_42 != child_8);
                child_42 = local2.field_4.get();
            }
            characters5 = exe::free(child_42);
        }
        auto* child_142 = local2.field_14.get();
        local2.field_4.address = 0;
        local2.field_8.address = 0;
        local2.field_C = 0;
        if (child_142) {
            auto* child_18 = local2.field_18.get();
            if (child_142 != child_18) {
                do {
                    child_142->destroy();
                    ++child_142;
                } while (child_142 != child_18);
                child_142 = local2.field_14.get();
            }
            characters5 = exe::free(child_142);
        }
        local2.field_14.address = 0;
        local2.field_18.address = 0;
        local2.field_1C = 0;
        exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Destruct(&local2.field_44, exe::LuaObject_Destruct(&local2.field_20, exe::LuaObject_Destruct(&local2.field_70, characters5))));
        const s32 characters6 = string2.characters.address;
        if (characters6 == 0) return;
        luaObject.owned.characters.address = addressOf(pointer<char>(0x1));
        characters = string2.length + 1;
        luaObject.owned.length = characters;
        luaObject.tracked = characters6;
    }
    else {
        exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Destruct(&local2.field_44, destruct));
        characters = string2.characters.address;
        if (characters == 0) return;
        luaObject.owned.characters.address = addressOf(pointer<char>(0x1));
        luaObject.owned.length = string2.length + 1;
        luaObject.tracked = characters;
    }
    auto* singleton2 = exe::SizedStoragePool_GetSingleton(characters);
    exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, luaObject.tracked, luaObject.owned.length, luaObject.owned.characters);
}

// 6B1490
// to polish: 50 places without a name
void MissionLoad_StripVisitMarks(s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    LuaObject& luaObject2 = argumentObject<LuaObject>(1);
    struct { String part; u8 rest[100]; } string_{};
    String& string = string_.part;
    const bool isNil = exe::LuaObject_IsNil(exe::LuaObject_GetByName(&luaObject2, advance(&string, 88), kText_R));
    s32 destruct = exe::LuaObject_Destruct(advance(&string, 88), isNil);
    OnGameStack<LuaObject, 20> luaObject_;
    LuaObject& luaObject = *luaObject_.get();
    if (!isNil) {
        exe::NativeString_Assign(&string, kText_R);
        exe::LuaObject_SetNil(&luaObject2, &string);
        string.destroy();
        exe::LuaObject_Construct(advance(&string, 48));
        exe::LuaObject_Construct(advance(&string, 68));
        at<s32>(&string, 20) = 0;
        at<s32>(&string, 24) = 0;
        at<s32>(&string, 28) = 0;
        at<s32>(&string, 36) = 0;
        at<s32>(&string, 40) = 0;
        at<s32>(&string, 44) = 0;
        exe::LuaObject_IterateFirst(&luaObject2, advance(&string, 48), advance(&string, 68));
        s32 isUnbound = exe::LuaObject_IsUnbound(advance(&string, 48));
        while (u8(isUnbound) == 0) {
            if (exe::LuaObject_IsTable(advance(&string, 68))) {
                if (!exe::LuaObject_IsString(advance(&string, 48))) {
                    if (exe::LuaObject_IsNumber(advance(&string, 48))) {
                        string.length = bitsOf(exe::LuaObject_GetNumber(advance(&string, 48)));
                        exe::function_45AFD0(advance(&string, 32), &string);
                    }
                }
                else {
                    exe::NativeString_Assign(advance(&string, 8), exe::LuaObject_GetString(advance(&string, 48)));
                    exe::STL_CheckedNativeStringVector_Append(advance(&string, 16), advance(&string, 8));
                    advance(&string, 8)->destroy();
                }
            }
            exe::LuaObject_IterateNext(&luaObject2, advance(&string, 48), advance(&string, 68));
            isUnbound = exe::LuaObject_IsUnbound(advance(&string, 48));
        }
        u32 value = 0u;
        for (;;) {
            String* string2 = pointer<String>(at<s32>(&string, 20));
            if (!string2) break;
            isUnbound = at<s32>(&string, 24) - s32(addressOf(string2)) >> 3;
            if (value >= u32(isUnbound)) break;
            exe::LuaObject_GetByNativeString(&luaObject2, &luaObject, string2 + s32(value));
            isUnbound = exe::MissionLoad_StripVisitMarks_placed(&luaObject);
            ++value;
        }
        u32 value2 = 0u;
        bool leave = false;
        float* p{};
        for (;;) {
            p = pointer<float>(at<s32>(&string, 36));
            if (!p) {
                leave = true;
                break;
            }
            if (value2 >= u32(at<s32>(&string, 40) - s32(addressOf(p)) >> 2)) break;
            exe::LuaObject_GetByIndex(&luaObject2, &luaObject, s32(p[s32(value2)]));
            isUnbound = exe::MissionLoad_StripVisitMarks_placed(&luaObject);
            ++value2;
        }
        if (!leave) isUnbound = exe::free(p);
        String* string3 = pointer<String>(at<s32>(&string, 20));
        at<s32>(&string, 36) = 0;
        at<s32>(&string, 40) = 0;
        at<s32>(&string, 44) = 0;
        if (string3) {
            String* string4 = pointer<String>(at<s32>(&string, 24));
            if (string3 != string4) {
                do {
                    string3->destroy();
                    ++string3;
                } while (string3 != string4);
                string3 = pointer<String>(at<s32>(&string, 20));
            }
            isUnbound = exe::free(string3);
        }
        at<s32>(&string, 20) = 0;
        at<s32>(&string, 24) = 0;
        at<s32>(&string, 28) = 0;
        destruct = exe::LuaObject_Destruct(advance(&string, 48), exe::LuaObject_Destruct(advance(&string, 68), isUnbound));
    }
    exe::LuaObject_Destruct(&luaObject2, destruct);
}

// ---- functions whose arguments come in registers
void enter_6AF120(Cpu& c) { enterPrivate(c, 6, [&] { return MissionLoad_DecodeSlotByNumberKey(incoming<s32>(c.ebx), incomingArgument<s32>(c, 0), incomingArgument<s32>(c, 1), incomingArgument<s32>(c, 2), incomingArgument<s32>(c, 3), incomingArgument<s32>(c, 4), incomingArgument<s32>(c, 5)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::mission::SupportSites_Filter), "auto_mission", "SupportSites_Filter", GAME_REGISTERS(SupportSites_Filter)},
    {EXE_ROW(fn::other::BSP_Game_IsSignInStateValid), "auto_mission", "Game_IsSignInStateValid", GAME_STDCALL(Game_IsSignInStateValid)},
    {EXE_ROW(fn::other::BSP_Game_AcceptPendingInvite), "auto_mission", "Game_AcceptPendingInvite", GAME_STDCALL(Game_AcceptPendingInvite)},
    {EXE_ROW(fn::mission::LogoSequence_PollSkip), "auto_mission", "LogoSequence_PollSkip", GAME_MEMBER(LogoSequence_PollSkip)},
    {EXE_ROW(fn::mission::LogoSequence_Construct), "auto_mission", "LogoSequence_Construct", GAME_MEMBER(LogoSequence_Construct)},
    {EXE_ROW(fn::script::BSP_MissionLoad_ResolveFunctionRefByStringKey), "auto_mission", "MissionLoad_ResolveFunctionRefByStringKey", GAME_STDCALL(MissionLoad_ResolveFunctionRefByStringKey)},
    {EXE_ROW(fn::script::BSP_MissionLoad_ResolveFunctionRefByNumberKey), "auto_mission", "MissionLoad_ResolveFunctionRefByNumberKey", GAME_STDCALL(MissionLoad_ResolveFunctionRefByNumberKey)},
    {s32(game::exe::fn::script::BSP_MissionLoad_DecodeSlotByStringKey), "auto_mission", "MissionLoad_DecodeSlotByStringKey", enter_6AEA00},
    {s32(game::exe::fn::script::BSP_MissionLoad_DecodeSlotByNumberKey), "auto_mission", "MissionLoad_DecodeSlotByNumberKey", enter_6AF120},
    {EXE_ROW(fn::script::BSP_MissionLoad_DecodeTableByStringKey), "auto_mission", "MissionLoad_DecodeTableByStringKey", GAME_STDCALL(MissionLoad_DecodeTableByStringKey)},
    {EXE_ROW(fn::script::BSP_MissionLoad_StripVisitMarks), "auto_mission", "MissionLoad_StripVisitMarks", GAME_STDCALL(MissionLoad_StripVisitMarks)},
};
extern "C" const x32::Fn k3a_0067C8F0 = GAME_STDCALL(Game_IsSignInStateValid); extern "C" void k3_0067C8F0(x32::Cpu& c) { k3a_0067C8F0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
