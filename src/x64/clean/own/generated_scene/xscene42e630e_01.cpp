// xscene42e630e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xscene42e630e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene42e630e {
namespace {
// 42E630
s32 SpatialIndex_GetSingleton() {
    const s32 global_F8A0D8 = g_F8A0D8;
    if (global_F8A0D8 != 0) return global_F8A0D8;
    auto* manager = exe::SingletonLifetime_GetManager();
    auto* child_10 = manager->field_10.get();
    if (child_10) {
        call(imported(kImport_EnterCriticalSection), 0, {child_10});
        ++child_10->field_18;
    }
    if (g_F8A0D8 == 0) {
        auto* allocate2 = as<SpatialIndex>(allocate(90136u));
        s32 construct{};
        if (!allocate2) {
            construct = 0;
        }
        else {
            construct = exe::SpatialIndex_Construct(allocate2);
        }
        g_F8A0D8 = construct;
        auto* manager2 = exe::SingletonLifetime_GetManager();
        exe::SingletonLifetime_Register(manager2, g_F8A0D8);
    }
    if (child_10) {
        --child_10->field_18;
        call(imported(kImport_LeaveCriticalSection), 0, {child_10});
    }
    const s32 global_F8A0D82 = g_F8A0D8;
    return global_F8A0D82;
}

// 438FE0
Object_4* transfer_cstring_key(Object_4* self, Object_5* object) {
    self->field_4 = object->field_4;
    object->field_4 = 0;
    self->field_0 = object->field_0;
    return self;
}

// 439040
// to polish: 4 places without a name
void Application_CaptureModulePath() {
    struct { Object_6 part; u8 rest[256]; } local_{};
    Object_6& local = local_.part;
    call(imported(kImport_GetModuleFileNameA), 0, {0, &local.field_4, 260});
    exe::function_BF8F6E(&local.field_4);
    struct { Object_7 part; u8 rest[252]; } local2_{};
    Object_7& local2 = local2_.part;
    u32 local3[64]{};
    u32 local4[64]{};
    exe::function_BF8D35(&local.field_4, &local, &local2, local4, local3);
    Object_8* object = nullptr;
    s32 value_0{};
    do {
        value_0 = local.items_0[s32(addressOf(object))];
        object->field_E176C8 = u8(value_0);
        object = advance(object, 1);
    } while (u8(value_0) != 0);
    auto* object2 = &local2;
    Object_7* object3{};
    for (;;) {
        object3 = as<Object_7>(advance(&object2->items_0[0], 1));
        if (at<u8>(&object2->items_0[0], 0) == 0) break;
        object2 = object3;
    }
    const u32 value = s32(addressOf(object3) - addressOf(&local2));
    auto* object4 = pointer<Object_9>(game::exe::var::data::data_E176C7);
    Object_9* object5{};
    for (;;) {
        object5 = as<Object_9>(advance(&object4->items_0[0], 1));
        if (at<u8>(&object4->items_0[0], 1) == 0) break;
        object4 = object5;
    }
    const s32 value2 = value >> 2;
    std::memcpy(object5, &local2, u32(value2 * 4));
    std::memcpy(&object5->items_0[value2], &local2.items_0[value2], value & 3);
}

// 43B8B0
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list), kept below: still called in this file
void enter_43B8B0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    word4 = ebx;
    ebx = arg1;
    word8 = esi;
    wordC = edi;
    word10 = ebx;
    esi = ecx;
    enter(c, entry - 0x10, game::exe::fn::other::BSP_PropertyKey_ComputeBucket, game::exe::fn::other::BSP_PropertyMap_FindBorrowedKeyNode + 0xF);  // PropertyKey_ComputeBucket
    ecx = arg2;
    memory<u32>(ecx) = eax;
    edi = memory<u32>(esi + eax * 4 + 8);
    if (edi == 0) goto at43B911;
    word10 = ebp;
    ebp = memory<u32>(ebx);
at43B8D0:
    if (memory<u32>(edi) != ebp) goto at43B901;
    esi = memory<u32>(edi + 4);
    if (esi != 0) goto at43B8E0;
    esi = game::exe::var::data::data_E177E4;
at43B8E0:
    ecx = ebx;
    enter(c, entry - 0x10, game::exe::fn::other::BSP_NativeString_DataOrEmpty, game::exe::fn::other::BSP_PropertyMap_FindBorrowedKeyNode + 0x37);  // NativeString_DataOrEmpty
    if (eax == esi) goto at43B908;
    if (eax == 0) goto at43B901;
    if (esi == 0) goto at43B901;
    word14 = esi;
    word18 = eax;
    enter(c, entry - 0x18, game::exe::fn::other::stricmp, game::exe::fn::other::BSP_PropertyMap_FindBorrowedKeyNode + 0x4A);  // __stricmp
    if (eax == 0) goto at43B908;
at43B901:
    edi = memory<u32>(edi + 0xC);
    if (edi != 0) goto at43B8D0;
at43B908:
    ebp = word10;
    eax = edi;
    edi = wordC;
    esi = word8;
    ebx = word4;
    c.esp = entry + 0xC; return;
at43B911:
    eax = edi;
    edi = wordC;
    esi = word8;
    ebx = word4;
    c.esp = entry + 0xC; return;
}

// 43B8B0 typed name kept for callers in this unit
String* PropertyMap_FindBorrowedKeyNode(PropertyMap* self, String* key, Ref<String>* bucket) { return callVia<String*>(enter_43B8B0, ::game::exe::fn::other::BSP_PropertyMap_FindBorrowedKeyNode, self, {key, bucket}); }   // lane F 17.12: forwards to the plain form at 43B8B0 (direct), one path; typed text in tools/_retired/laneF_gen

// 43D2D0
// to polish: 3 places without a name
void PropertyMapNode_Destroy(String* string) {
    Object_12* object = pointer<Object_12>(at<s32>(string, 8));
    if (object) {
        callVirtual(object, 0, {1});
        at<s32>(string, 8) = 0;
    }
    if (string) {
        string->destroy();
        exe::EnumNodePool_Return14h(game::exe::var::data::data_E175B0, string);
    }
}

// 43D4D0
// to polish: 5 places without a name
bool PropertyMap_Erase(PropertyMap* self, String* string) {
    Ref<String> local{};
    local.address = addressOf(string);
    auto* borrowedKeyNode = exe::PropertyMap_FindBorrowedKeyNode(self, local, &local);
    if (!borrowedKeyNode) return false;
    auto* local2 = local.get();
    auto* size = self->size[s32(addressOf(local2))].get();
    if (size == borrowedKeyNode) {
        self->size[s32(addressOf(local2))].address = at<s32>(borrowedKeyNode, 12);
        exe::PropertyMapNode_Destroy(borrowedKeyNode);
        --self->head;
        return true;
    }
    while (at<s32>(size, 12) != s32(addressOf(borrowedKeyNode))) size = pointer<String>(at<s32>(size, 12));
    at<s32>(size, 12) = at<s32>(borrowedKeyNode, 12);
    exe::PropertyMapNode_Destroy(borrowedKeyNode);
    --self->head;
    return true;
}

// 43D7F0
void function_43D7F0(s32 arg1, s32 arg2, s32 arg3) {
    exe::STL_Record10hRange_CopyBackward(arg1, arg2, arg3);
}

// 43D870
u8 PropertyMap_EraseByName(PropertyMap* self, s32 arg1) {
    String string{};
    exe::NativeString_Assign(&string, arg1);
    const s32 value = exe::PropertyMap_Erase(&self->head, &string);
    string.destroy();
    return u8(value);
}

// 43EBD0
void DamageableClass_EnsureModelResource(DeviceClass* self, s32 arg) {
    if (self->field_44 == 0) exe::DamageableClass_ActivateModelResource(self, arg);
}

// 43F860
bool Entity_HandleMessages4B4C(GunBase* self, Object_15* message) {
    if (u32(message->field_10 - 75) > 1u) return exe::Entity_HandleMessageFallback(self, message);
    return true;
}

// 444BE0
s32 WeatherFloatMap_LookupOrInsert(WeatherFloatMap* self, String* string) {
    s32 lowerBound = exe::WeatherFloatMap_LowerBound(self, string);
    u32 local[2]{};
    struct { String part; u8 rest[4]; } string2_{};
    String& string2 = string2_.part;
    ::game::checked::checkIterator(self != nullptr);
    if (lowerBound == self->field_4 || exe::NativeString_LessCaseInsensitive(string, lowerBound + 12)) {
        string2.length = 0;
        string2.characters.address = 0;
        char* characters{};
        if (&string2 == string) {
            characters = nullptr;
        }
        else {
            exe::NativeString_Resize(&string2, string->length, 1);
            characters = string2.characters.get();
            if (string->length != 0) std::memcpy(characters, string->characters.get(), u32(string2.length));
        }
        at<float>(&string2, 8) = 0.0f;
        auto* insertHint = exe::STL_StringFloatMap_InsertHint(self, local, self, lowerBound, &string2);
        self = insertHint->weatherFloatMap_0.get();
        lowerBound = insertHint->field_4;
        if (characters) {
            const s32 value = string2.length + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
        }
    }
    ::game::checked::checkIteratorNode(addressOf(self), lowerBound);
    return lowerBound + 20;
}

// 454340
Object_20* function_454340(Object_19* self, Object_20* object, u32) {
    const s32 value_0 = self->field_0;
    auto* child_4 = self->field_4.get();
    object->field_0 = value_0;
    object->field_4.address = addressOf(child_4);
    ::game::checked::checkIterator(value_0 != 0);
    auto* child_42 = self->field_4->field_4.get();
    self->field_4.address = addressOf(child_42);
    ::game::checked::checkIterator(addressOf(child_42) != at<u32>(u32(self->field_0), 4));
    return object;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::hit::space), "auto_scene", "SpatialIndex_GetSingleton", GAME_STDCALL(SpatialIndex_GetSingleton)},
    {EXE_ROW(fn::other::transfer_cstring_key_00438fe0), "auto_scene", "transfer_cstring_key", GAME_MEMBER(transfer_cstring_key)},
    {EXE_ROW(fn::app::BSP_Application_CaptureModulePath), "auto_scene", "Application_CaptureModulePath", GAME_STDCALL(Application_CaptureModulePath)},
    {EXE_ROW(fn::other::BSP_PropertyMap_FindBorrowedKeyNode), "auto_scene", "PropertyMap_FindBorrowedKeyNode", enter_43B8B0},
    {EXE_ROW(fn::other::BSP_PropertyMapNode_Destroy), "auto_scene", "PropertyMapNode_Destroy", GAME_STDCALL(PropertyMapNode_Destroy)},
    {EXE_ROW(fn::other::BSP_PropertyMap_Erase), "auto_scene", "PropertyMap_Erase", GAME_MEMBER(PropertyMap_Erase)},
    {EXE_ROW(fn::scene::function_43D7F0), "auto_scene", "function_43D7F0", GAME_CDECL(function_43D7F0)},
    {EXE_ROW(fn::other::BSP_PropertyMap_EraseByName), "auto_scene", "PropertyMap_EraseByName", GAME_MEMBER(PropertyMap_EraseByName)},
    {EXE_ROW(fn::gunClass::needModel), "auto_scene", "DamageableClass_EnsureModelResource", GAME_MEMBER(DamageableClass_EnsureModelResource)},
    {EXE_ROW(fn::scene::Entity_HandleMessages4B4C), "auto_scene", "Entity_HandleMessages4B4C", GAME_MEMBER(Entity_HandleMessages4B4C)},
    {EXE_ROW(fn::ocean::BSP_WeatherFloatMap_LookupOrInsert), "auto_scene", "WeatherFloatMap_LookupOrInsert", GAME_MEMBER(WeatherFloatMap_LookupOrInsert)},
    {EXE_ROW(fn::scene::function_454340), "auto_scene", "function_454340", GAME_MEMBER(function_454340)},
};
extern "C" const x32::Fn k3a_0042E630 = GAME_STDCALL(SpatialIndex_GetSingleton); extern "C" void k3_0042E630(x32::Cpu& c) { k3a_0042E630(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00439040 = GAME_STDCALL(Application_CaptureModulePath); extern "C" void k3_00439040(x32::Cpu& c) { k3a_00439040(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0043B8B0 = enter_43B8B0; extern "C" void k3_0043B8B0(x32::Cpu& c) { k3a_0043B8B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0043D2D0 = GAME_STDCALL(PropertyMapNode_Destroy); extern "C" void k3_0043D2D0(x32::Cpu& c) { k3a_0043D2D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0043D4D0 = GAME_MEMBER(PropertyMap_Erase); extern "C" void k3_0043D4D0(x32::Cpu& c) { k3a_0043D4D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00444BE0 = GAME_MEMBER(WeatherFloatMap_LookupOrInsert); extern "C" void k3_00444BE0(x32::Cpu& c) { k3a_00444BE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00438FE0 = GAME_MEMBER(transfer_cstring_key); extern "C" void k3_00438FE0(x32::Cpu& c) { k3a_00438FE0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
