// xscene48a650e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xscene48a650e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "own/ships/unit_state.h"

namespace game::xscene48a650e {
namespace {
// 48A650
// to polish: 2 places without a name
bool TrafficRuntime_ViewGate(PathRuntime* self) {
    if (exe::Game_IsAabbInView(g_E188A8, &self->field_150)) {
        auto* child_168 = self->field_168.get();
        // the nearest base (chosen once, 4A50D0) may be gone: then as without one (ASan sweep 24.12: child_168->field_54 of a freed base, 3 missions)
        if (child_168 && !::units::alive(child_168)) { self->field_168.address = 0; child_168 = nullptr; }
        if (!child_168) {
            auto* game2 = g_E188A8.get();
            const bool yes = at<s32>(pointer<u8>(at<s32>(game2, game2->localPlayer * 4 + 6348)), 40) == 0;
            self->field_16C = yes;
            exe::SceneTrafficRuntime_RemapSideTemplates(self);
            return true;
        }
        const s32 value_54 = child_168->field_54;
        const s32 value_16C = self->field_16C;
        if (value_54 == value_16C) {
            if (value_16C < 2) return true;
        }
        else {
            self->field_16C = value_54;
            exe::SceneTrafficRuntime_RemapSideTemplates(self);
        }
    }
    return false;
}

// 48C900
void TrafficProxy_IsInView(TrafficCellTree* self, u32) {
    exe::TrafficBounds_IsInView(self, &self->field_80, &self->field_58);
}

// 48C920
void SceneProxy_Destruct(SceneProxy* self) {
    self->field_0 = kTable_SceneProxy;
    auto* missionEntity_24 = self->missionEntity_24.get();
    if (missionEntity_24) {
        callVirtual(missionEntity_24, 69, {0});
        exe::MissionEntity_Kill(missionEntity_24, 2);
    }
    self->missionEntity_24.address = 0;
    exe::ListNode_Destruct(self);
}

// 48CBB0
u8 Manager21D0_IsEntryActiveAndSet(Manager21D0* self, s32 arg1) {
    s32 local2{};
    local2 = arg1;
    auto* child_4 = self->field_4.get();
    call(imported(kImport_EnterCriticalSection), 0, {child_4});
    ++child_4->field_18;
    auto* object = &self->field_28;
    Object_9 local{};
    exe::STL_Tree_Find(object, &local, &local2);
    auto* child_42 = object->field_4.get();
    const u32 owner = part<u32>(local, 0);
    ::game::checked::checkIteratorOwner(owner, addressOf(object));
    auto* child_43 = local.field_4.get();
    s32 value{};
    if (child_43 != child_42 &&
        (::game::checked::checkIteratorNode(owner, addressOf(child_43)), child_43->field_10->field_DC != 0) &&
        (::game::checked::checkIterator(addressOf(child_43) != at<u32>(owner, 4)), child_43->field_10->field_BC != 0)) {
        value = 1;
    }
    else {
        value = 0;
    }
    auto* child_44 = self->field_4.get();
    --child_44->field_18;
    call(imported(kImport_LeaveCriticalSection), 0, {child_44});
    return u8(value);
}

// 48D100
Object_14* function_48D100(Object_13* self, Object_14* object) {
    const s32 value_8 = self->field_8;
    ::game::checked::checkIteratorRange(value_8, at<u32>(self, 12));
    object->field_0.address = 0;
    object->field_4 = value_8;
    object->field_8 = 0;
    ::game::checked::checkIterator(self != nullptr);
    object->field_0.address = addressOf(self);
    return object;
}

// 48D480
Object_17* EnumSymbol_FindNode(EnumSymbol* self, String* string, s32* to) {
    const s32 bucket = exe::EnumSymbol_Bucket(string);
    *to = bucket;
    auto* child_8 = self->items_8[bucket].get();
    if (child_8) {
        const s32 length2 = string->length;
        do {
            if (child_8->field_0 == length2) {
                s32 value_4 = child_8->field_4;
                if (value_4 == 0) value_4 = game::exe::var::data::data_E186ED;
                if (exe::CString_CompareInsensitive(exe::NativeString_DataOrEmpty(string), value_4) == 0) break;
            }
            child_8 = child_8->field_C.get();
        } while (child_8);
    }
    return child_8;
}

// 48D6C0
void SceneEntity_SetName(SceneEntity* self, s32 arg1) {
    auto* string = &self->field_154;
    s32 value{};
    if (arg1 == 0) {
        value = 0;
    }
    else {
        value = s32(std::strlen(as<char>(pointer<void>(arg1))));
    }
    exe::NativeString_Resize(string, value, 0);
    auto* characters = string->characters.get();
    if (characters) std::memcpy(characters, pointer<void>(arg1), u32(string->length));
}

// 48DBD0
void ClassEntity37_SEntityInitBase(ClassEntity37* self) {
    exe::Entity_InheritRaceAndActivate(self);
    s32 value_8 = self->field_170->field_8;
    if (value_8 == 0) value_8 = game::exe::var::data::data_E186ED;
    auto* string = &self->field_154;
    s32 value{};
    if (value_8 == 0) {
        value = 0;
    }
    else {
        value = s32(std::strlen(as<char>(pointer<void>(value_8))));
    }
    exe::NativeString_Resize(string, value, 0);
    auto* characters = string->characters.get();
    if (characters) std::memcpy(characters, pointer<void>(value_8), u32(string->length));
    callVirtual(self, 72);
}

// 48E1F0
TrafficStringPair* TrafficStringPair_Construct(TrafficStringPair* self, String* string, String* string2) {
    self->field_0 = 0;
    self->field_4 = 0;
    as<String>(self)->assign(*string);
    auto* string3 = &self->field_8;
    string3->length = 0;
    string3->characters.address = 0;
    string3->assign(*string2);
    return self;
}

// 48E500
TrafficStringPair* TrafficStringPair_CopyConstruct(TrafficStringPair* self, String* string) {
    self->field_0 = 0;
    self->field_4 = 0;
    as<String>(self)->assign(*string);
    auto* string2 = advance(string, 8);
    auto* string3 = &self->field_8;
    string3->length = 0;
    string3->characters.address = 0;
    string3->assign(*string2);
    return self;
}

// 48E840
s32 EnumSymbol_ReadWord(EnumSymbol* self, s32 arg1) {
    if (!self) return 0;                                                  // memreview: the enum itself is missing (EnumTable_ReadWord named it in the log)
    s32 local{};
    local = arg1;
    String string{};
    exe::NativeString_Assign(&string, local);
    auto* node = self ? exe::EnumSymbol_FindNode(advance(self, 4), &string, &local) : nullptr;      // no enum: EnumTable_ReadWord did not know its name
    // by hand: a word that is in no enum read +8 of a null node, as the exe does. Now the log names it and it counts as 0
    if (!node) ::x32::glog("scene: '%s' is no word of its enum: taken as 0", string.characters.address ? pointer<const char>(string.characters.address) : "");
    const s32 value_8 = node ? node->field_8 : 0;
    string.destroy();
    return value_8;
}

// 48E9F0
u8 ScenePropertyBag_Contains(ScenePropertyBag* self, s32 arg1) {
    s32 local{};
    local = arg1;
    String string{};
    exe::NativeString_Assign(&string, local);
    const s32 borrowedKeyNode = exe::PropertyMap_FindBorrowedKeyNode(&self->field_4, &string, &local);
    auto* characters = string.characters.get();
    const bool yes = borrowedKeyNode != 0;
    if (characters) {
        SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(string.length + 1);
        auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, sizedStoragePool, 1);
    }
    return yes;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::TrafficRuntime_ViewGate), "auto_scene", "TrafficRuntime_ViewGate", GAME_MEMBER(TrafficRuntime_ViewGate)},
    {EXE_ROW(fn::scene::TrafficProxy_IsInView), "auto_scene", "TrafficProxy_IsInView", GAME_MEMBER(TrafficProxy_IsInView)},
    {EXE_ROW(fn::scene::SceneProxy_Destruct), "auto_scene", "SceneProxy_Destruct", GAME_MEMBER(SceneProxy_Destruct)},
    {EXE_ROW(fn::other::BSP_Manager21D0_IsEntryActiveAndSet), "auto_scene", "Manager21D0_IsEntryActiveAndSet", GAME_MEMBER(Manager21D0_IsEntryActiveAndSet)},
    {EXE_ROW(fn::scene::fn_48D100), "auto_scene", "function_48D100", GAME_MEMBER(function_48D100)},
    {EXE_ROW(fn::other::BSP_EnumSymbol_FindNode), "auto_scene", "EnumSymbol_FindNode", GAME_MEMBER(EnumSymbol_FindNode)},
    {EXE_ROW(fn::other::BSP_SceneEntity_SetName), "auto_scene", "SceneEntity_SetName", GAME_MEMBER(SceneEntity_SetName)},
    {EXE_ROW(fn::app::BSP_ClassEntity37_SEntityInitBase), "auto_scene", "ClassEntity37_SEntityInitBase", GAME_MEMBER(ClassEntity37_SEntityInitBase)},
    {EXE_ROW(fn::scene::TrafficStringPair_Construct), "auto_scene", "TrafficStringPair_Construct", GAME_MEMBER(TrafficStringPair_Construct)},
    {EXE_ROW(fn::scene::TrafficStringPair_CopyConstruct), "auto_scene", "TrafficStringPair_CopyConstruct", GAME_MEMBER(TrafficStringPair_CopyConstruct)},
    {EXE_ROW(fn::sceneEnumeration::valueOf), "auto_scene", "EnumSymbol_ReadWord", GAME_MEMBER(EnumSymbol_ReadWord)},
    {EXE_ROW(fn::other::BSP_ScenePropertyBag_Contains), "auto_scene", "ScenePropertyBag_Contains", GAME_MEMBER(ScenePropertyBag_Contains)},
};
extern "C" const x32::Fn k3a_0048CBB0 = GAME_MEMBER(Manager21D0_IsEntryActiveAndSet); extern "C" void k3_0048CBB0(x32::Cpu& c) { k3a_0048CBB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0048D100 = GAME_MEMBER(function_48D100); extern "C" void k3_0048D100(x32::Cpu& c) { k3a_0048D100(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0048D480 = GAME_MEMBER(EnumSymbol_FindNode); extern "C" void k3_0048D480(x32::Cpu& c) { k3a_0048D480(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0048D6C0 = GAME_MEMBER(SceneEntity_SetName); extern "C" void k3_0048D6C0(x32::Cpu& c) { k3a_0048D6C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0048DBD0 = GAME_MEMBER(ClassEntity37_SEntityInitBase); extern "C" void k3_0048DBD0(x32::Cpu& c) { k3a_0048DBD0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
