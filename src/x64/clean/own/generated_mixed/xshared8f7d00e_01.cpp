// xshared8f7d00e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared8f7d00e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xshared8f7d00e {
namespace {
// 8F7D00
void thunk_BSP_RandomThreads_UnregisterCurrent() {
    exe::RandomThreads_UnregisterCurrent();
}

// 8F7DB0
// to polish: 34 places without a name
void Startup_ResolveLanguage(Startup* self) {
    struct { String part; u8 rest[288]; } string_{};
    String& string = string_.part;
    at<s32>(&string, 32) = 0;
    exe::NativeString_Assign(self, kText_english);
    at<s32>(&string, 32) = 1;
    call(imported(kImport_SHGetSpecialFolderPathA), 0, {0, advance(&string, 36), 5, 1});
    string.construct(pointer<char>(kText_Battlestations_Pacific));
    auto* characters = string.characters.get();
    at<s32>(&string, 8) = 0;
    at<s32>(&string, 12) = 0;
    exe::NativeString_Resize(advance(&string, 8), s32(std::strlen(as<char>(advance(&string, 36)))), 1);
    char* p = pointer<char>(at<s32>(&string, 12));
    const s32 value = at<s32>(&string, 8);
    if (p) std::memcpy(p, advance(&string, 36), u32(value + 1));
    exe::NativeString_Concat(advance(&string, 8), advance(&string, 20), &string);
    if (p) {
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, p, value + 1, 1);
    }
    if (characters) {
        const s32 value2 = string.length + 1;
        auto* singleton2 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters, value2, 1);
    }
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 12, 1);
    auto* characters2 = string.characters.get();
    MemoryBacking* length2 = pointer<MemoryBacking>(string.length);
    if (characters2) std::memcpy(characters2, pointer<void>(kText_options_txt), addressOf(advance(length2, 1)));
    if (length2) {
        const s32 value3 = at<s32>(&string, 20);
        exe::NativeString_Resize(advance(&string, 20), advance(length2, value3), 1);
        std::memcpy(pointer<void>(at<s32>(&string, 24) + value3), characters2, addressOf(length2));
    }
    if (characters2) {
        auto* singleton3 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, characters2, advance(length2, 1), 1);
    }
    s32 value4 = at<s32>(&string, 24);
    if (value4 == 0) value4 = 0xf89984;
    const s32 fopen = exe::fopen(value4, kText_rt);
    if (fopen == 0) {
        if (call<s32>(imported(kImport_RegOpenKeyExA), 0, {-0x7FFFFFFE, kText_SOFTWARE_Eidos_Battlestations_Pacific, 0, 0x20019, advance(&string, 28)}) == 0) {
            at<s32>(&string, 8) = 1024;
            s32 local[256]{};
            if (call<s32>(imported(kImport_RegQueryValueExA), 0, {at<s32>(&string, 28), kText_language, 0, &string, local, advance(&string, 8)}) == 0 && string.length == 4) {
                const s32 value5 = *local - 1031;
                s32 value6{};
                switch (value5) {
                case 0: {
                    value6 = kText_german;
                    break;
                }
                case 3: {
                    value6 = kText_spanish;
                    break;
                }
                case 5: {
                    value6 = kText_french;
                    break;
                }
                case 9: {
                    value6 = kText_italian;
                    break;
                }
                default: {
                    value6 = kText_english;
                    break;
                }
                }
                exe::NativeString_AssignCString(self, value6);
            }
            call(imported(kImport_RegCloseKey), 0, {at<s32>(&string, 28)});
        }
    }
    else {
        exe::function_BFB72B(fopen, 0, 2);
        const s32 result = exe::function_BFB636(fopen);
        exe::function_BFB72B(fopen, 0, 0);
        auto* allocate2 = as<MemoryBacking>(allocate(16u));
        string.length = addressOf(allocate2);
        MemoryStream* construct{};
        if (!allocate2) {
            construct = nullptr;
        }
        else {
            construct = exe::MemoryBacking_Construct(allocate2, result);
        }
        exe::unmatched(construct->imports, 1, result, fopen);
        exe::function_BF8081(fopen);
        auto* fromBacking = exe::MemoryStream_CreateFromBacking(construct);
        struct { SceneTokenizer part; u8 rest[36]; } sceneTokenizer_{};
        SceneTokenizer& sceneTokenizer = sceneTokenizer_.part;
        exe::SceneTokenizer_ConstructFromStream(&sceneTokenizer, fromBacking, 0);
        Object_4* object{};
        for (;;) {
            exe::SceneTokenizer_PeekToken(&sceneTokenizer);
            if (sceneTokenizer.field_80A != 0) break;
            auto* object2 = &sceneTokenizer.field_5;
            for (;;) {
                object = advance(object2, 1);
                if (object2->field_0 == 0) break;
                object2 = object;
            }
            if (object == &sceneTokenizer.field_6 && sceneTokenizer.reported == 0) break;
            if (exe::CString_CompareInsensitive(exe::SceneTokenizer_PeekToken(&sceneTokenizer), kText_Language) == 0) {
                exe::SceneTokenizer_ConsumeToken(&sceneTokenizer);
                exe::NativeString_AssignCString(self, exe::SceneTokenizer_ReadNonemptyString(&sceneTokenizer, advance(&string, 19)));
                break;
            }
            exe::SceneTokenizer_ConsumeToken(&sceneTokenizer);
        }
        const s32 global_CE2220 = g_CE2220;
        if (call<s32>(u32(global_CE2220), 0, {&construct->retainedMemory}) == 0) callVirtual(construct, 0 /* InvokeDeletingDestructor */);
        if (fromBacking && call<s32>(u32(global_CE2220), 0, {advance(fromBacking, 4)}) == 0) callVirtual(fromBacking, 0);
        exe::SceneTokenizer_Destroy(&sceneTokenizer);
    }
    advance(&string, 20)->destroy();
}

// 8F81F0
// to be polished: plain form, because: stack at join
void enter_8F81F0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    esp -= 0xC48u;
    push(c, esi);
    push(c, edi);
    push(c, 8);
    push(c, 0);
    enter(c, esp, memory<u32>(0xCE257Cu), 0x8F8202u);
    if (s32(eax) < 0) goto at8F82CC;
    push(c, 0);
    push(c, 0);
    push(c, 0);
    push(c, 3);
    push(c, 0);
    push(c, 0);
    push(c, 0);
    push(c, 0xFFFFFFFFu);
    push(c, 0);
    enter(c, esp, memory<u32>(0xCE2578u), 0x8F8222u);
    if (s32(eax) < 0) goto at8F82CC;
    eax = esp + 8;
    push(c, eax);
    push(c, 0xD16844u);
    push(c, 0x17u);
    push(c, 0);
    push(c, 0xD16A94u);
    memory<u32>(esp + 0x1C) = 0;
    enter(c, esp, memory<u32>(0xCE2574u), 0x8F824Bu);
    if (s32(eax) < 0) goto at8F82BC;
    ecx = esp + 0x38;
    push(c, ecx);
    push(c, 0xBFEu);
    enter(c, esp, memory<u32>(0xCE2264u), 0x8F825Fu);
    edi = esp + 0x38;
    edi += 0xFFFFFFFFu;
at8F8266:
    setLow(eax, memory<u8>(edi + 1));
    edi += 1;
    if (u8(eax) != 0) goto at8F8266;
    ecx = 6;
    esi = 0xD16A78u;
    for (; ecx; --ecx) { memory<u32>(edi) = memory<u32>(esi); edi += 4; esi += 4; }
    memory<u16>(edi) = memory<u16>(esi); edi += 2; esi += 2;
    edx = esp + 0x38;
    push(c, edx);
    ecx = esp + 0x18;
    memory<u8>(edi) = memory<u8>(esi); edi += 1; esi += 1;
    enter(c, esp, 0x4C5E60u, 0x8F828Du);  // WideString_ConstructFromCString
    ecx = memory<u32>(esp + 0x18);
    if (ecx != 0) goto at8F829A;
    ecx = 0xF89988u;
at8F829A:
    eax = memory<u32>(esp + 8);
    edx = memory<u32>(eax);
    esi = esp + 0x10;
    push(c, esi);
    push(c, ecx);
    push(c, eax);
    eax = memory<u32>(edx + 0x18);
    enter(c, esp, eax, 0x8F82ACu);
    if (memory<u32>(esp + 0x10) == 0) goto at8F82EE;
    ecx = esp + 0x14;
    enter(c, esp, 0x436430u, 0x8F82BCu);  // WideString_Destruct
at8F82BC:
    eax = memory<u32>(esp + 8);
    if (eax == 0) goto at8F82CC;
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx + 8);
    push(c, eax);
    enter(c, esp, edx, 0x8F82CCu);
at8F82CC:
    enter(c, esp, memory<u32>(0xCE2580u), 0x8F82D2u);
    enter(c, esp, 0xBD2E20u, 0x8F82D7u);  // RandomThreads_Initialize
    push(c, 1);
    enter(c, esp, 0xBF681Bu, 0x8F82DEu);  // operator_new_00bf681b
    esi = eax;
    esp += 4;
    if (esi == 0) goto at8F82F5;
    enter(c, esp, 0xBD2FE0u, 0x8F82ECu);  // RandomThreads_RegisterCurrent
    goto at8F82F7;
at8F82EE:
    push(c, 0);
    enter(c, esp, 0xBFBDBBu, 0x8F82F5u);
at8F82F5:
    esi = 0;
at8F82F7:
    push(c, ebp);
    push(c, 0xD16A64u);  // "MidwayThreadMutex"
    push(c, 1);
    push(c, 0);
    enter(c, esp, memory<u32>(0xCE228Cu), 0x8F8307u);
    ebp = eax;
    if (ebp == 0) goto at8F83FC;
    enter(c, esp, memory<u32>(0xCE2258u), 0x8F8317u);
    if (eax != 0xB7u) goto at8F83FC;
    ecx = esp + 0xC;
    enter(c, esp, 0x8F7DB0u, 0x8F832Bu);  // Startup_ResolveLanguage
    push(c, 0xD15B14u);  // "english"
    ecx = esp + 0x10;
    esi = 0xD16A10u;
    edi = 0xD16A00u;
    enter(c, esp, 0x425850u, 0x8F8343u);  // NativeString_EqualsCStringInsensitive
    if (u8(eax) == 0) goto at8F8349;
    goto at8F83BA;
at8F8349:
    push(c, 0xCE432Cu);  // "french"
    ecx = esp + 0x10;
    enter(c, esp, 0x425850u, 0x8F8357u);  // NativeString_EqualsCStringInsensitive
    if (u8(eax) == 0) goto at8F8367;
    esi = 0xD16990u;
    edi = 0xD1697Cu;
    goto at8F83BF;
at8F8367:
    push(c, 0xCE4324u);  // "italian"
    ecx = esp + 0x10;
    enter(c, esp, 0x425850u, 0x8F8375u);  // NativeString_EqualsCStringInsensitive
    if (u8(eax) == 0) goto at8F8385;
    esi = 0xD16920u;
    edi = 0xD16910u;
    goto at8F83BF;
at8F8385:
    push(c, 0xCE4308u);  // "german"
    ecx = esp + 0x10;
    enter(c, esp, 0x425850u, 0x8F8393u);  // NativeString_EqualsCStringInsensitive
    if (u8(eax) == 0) goto at8F83A3;
    esi = 0xD168C0u;
    edi = 0xD168B0u;
    goto at8F83BF;
at8F83A3:
    push(c, 0xCE431Cu);  // "spanish"
    ecx = esp + 0x10;
    enter(c, esp, 0x425850u, 0x8F83B1u);  // NativeString_EqualsCStringInsensitive
    if (u8(eax) == 0) goto at8F83BF;
    esi = 0xD16858u;
at8F83BA:
    edi = 0xD16A00u;
at8F83BF:
    push(c, 0x10u);
    push(c, edi);
    push(c, esi);
    push(c, 0);
    enter(c, esp, memory<u32>(0xCE2358u), 0x8F83CBu);
    ecx = memory<u32>(esp + 0x10);
    if (ecx == 0) goto at8F848B;
    eax = memory<u32>(esp + 0xC);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, 0x419CC0u, 0x8F83E7u);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, 0xBD1510u, 0x8F83EEu);  // SizedStoragePool_ReturnBlock
    ebp = pop(c);
    edi = pop(c);
    eax = 0;
    esi = pop(c);
    esp += 0xC48u;
    c.esp = esp + 0x14; return;
at8F83FC:
    enter(c, esp, memory<u32>(0xCE2288u), 0x8F8402u);
    enter(c, esp, 0x7175D0u, 0x8F8410u);  // GameResourceFactory_GetSingleton
    ecx = esp + 0x20;
    memory<u32>(0xF8D31Cu) = eax;
    enter(c, esp, 0x737970u, 0x8F841Eu);  // Application_Construct
    push(c, 0x1252C68u);
    push(c, 0);
    ecx = esp + 0x28;
    enter(c, esp, 0x73D410u, 0x8F842Eu);  // Application_Initialize
    ecx = esp + 0x20;
    enter(c, esp, 0xBEA800u, 0x8F8437u);  // Platform_RunLoopDispatch
    ecx = esp + 0x20;
    enter(c, esp, 0x737F30u, 0x8F8440u);  // Application_Shutdown
    ecx = esp + 0x20;
    enter(c, esp, 0x7379A0u, 0x8F8449u);  // Application_Destruct
    ecx = memory<u32>(0x1090AA0u);
    if (ecx == 0) goto at8F846D;
    edi = ecx;
    enter(c, esp, 0xBD0400u, 0x8F845Au);  // SingletonLifetime_Destroy
    push(c, edi);
    enter(c, esp, 0xBF65ACu, 0x8F8460u);  // _free
    esp += 4;
    memory<u32>(0x1090AA0u) = 0;
at8F846D:
    push(c, ebp);
    enter(c, esp, memory<u32>(0xCE225Cu), 0x8F8474u);
    if (esi == 0) goto at8F8486;
    enter(c, esp, 0xBD3050u, 0x8F847Du);  // RandomThreads_UnregisterCurrent
    push(c, esi);
    enter(c, esp, 0xBF65ACu, 0x8F8483u);  // _free
    esp += 4;
at8F8486:
    enter(c, esp, 0xBD30D0u, 0x8F848Bu);  // RandomThreads_Shutdown
at8F848B:
    ebp = pop(c);
    edi = pop(c);
    eax = 0;
    esi = pop(c);
    esp += 0xC48u;
    c.esp = esp + 0x14; return;
}

// 8FB4B0
void thunk_destroy_cstring_key(s32 value) {
    exe::destroy_cstring_key(value);
}

// 90D340
LuaObjectHolder* function_90D340(LuaObjectHolder* self, u32 arg1) {
    self->field_0 = kTable_LuaObjectHolder;
    exe::LuaObjectVector_Tidy(&self->field_4);
    self->field_0 = kTable_PlayerProfile;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 90E740
void* function_90E740(Object_12* self, s32* key) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_15 == 0) {
        const s32 key2 = *key;
        do {
            if (child_42->field_C >= key2) {
                auto* child_0 = child_42->field_0.get();
                child_4 = child_42;
                child_42 = child_0;
            }
            else {
                child_42 = child_42->field_8.get();
            }
        } while (child_42->field_15 == 0);
    }
    struct { Object_13 part; u8 rest[4]; } local_{};
    Object_13& local = local_.part;
    if (child_4 == self->field_4.get() || *key < child_4->field_C) {
        local.field_0 = *key;
        local.field_4 = 0.0f;
        auto* result = exe::function_90DE80(self, &local.field_8, self, child_4, &local);
        self = result->field_0.get();
        child_4 = result->field_4.get();
    }
    return &child_4->field_10;
}

// 911890
void* function_911890(Object_16* self, s32* key) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_1D == 0) {
        const s32 key2 = *key;
        do {
            if (child_42->field_C >= key2) {
                auto* child_0 = child_42->field_0.get();
                child_4 = child_42;
                child_42 = child_0;
            }
            else {
                child_42 = child_42->field_8.get();
            }
        } while (child_42->field_1D == 0);
    }
    u32 local[2]{};
    u32 local2[2]{};
    Object_17 local3{};
    if (child_4 == self->field_4.get() || *key < child_4->field_C) {
        auto* result = exe::function_5827F0();
        local3.field_4.address = addressOf(result);
        result->field_15 = 1;
        auto* child_43 = local3.field_4.get();
        child_43->field_4.address = addressOf(child_43);
        auto* child_44 = local3.field_4.get();
        child_44->field_0.address = addressOf(child_44);
        auto* child_45 = local3.field_4.get();
        child_45->field_8.address = addressOf(child_45);
        local3.field_8 = 0;
        local3.field_C = *key;
        exe::function_58D4B0(&local3.field_10, &local3);
        auto* result2 = exe::function_9114E0(self, local, self, child_4, &local3.field_C);
        self = result2->field_0.get();
        child_4 = result2->field_4.get();
        auto* child_14 = local3.field_14.get();
        exe::STL_MissionScalarTree_EraseRange(&local3.field_10, local2, &local3.field_10, *child_14, &local3.field_10, child_14);
        exe::free(local3.field_14);
        auto* child_46 = local3.field_4.get();
        local3.field_14.address = 0;
        local3.field_18 = 0;
        exe::STL_MissionScalarTree_EraseRange(&local3, local2, &local3, child_46->field_0, &local3, child_46);
        exe::free(local3.field_4);
        local3.field_4.address = 0;
        local3.field_8 = 0;
    }
    return &child_4->field_10;
}

// 915610
void* function_915610(Object_21* self, s32* key) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_1D == 0) {
        const s32 key2 = *key;
        do {
            if (child_42->field_C >= key2) {
                auto* child_0 = child_42->field_0.get();
                child_4 = child_42;
                child_42 = child_0;
            }
            else {
                child_42 = child_42->field_8.get();
            }
        } while (child_42->field_1D == 0);
    }
    u32 local[2]{};
    u32 local2[2]{};
    Object_22 local3{};
    if (child_4 == self->field_4.get() || *key < child_4->field_C) {
        auto* result = exe::function_5827A0();
        local3.field_4.address = addressOf(result);
        result->field_1D = 1;
        auto* child_43 = local3.field_4.get();
        child_43->field_4.address = addressOf(child_43);
        auto* child_44 = local3.field_4.get();
        child_44->field_0.address = addressOf(child_44);
        auto* child_45 = local3.field_4.get();
        child_45->field_8.address = addressOf(child_45);
        local3.field_8 = 0;
        local3.field_C = *key;
        exe::function_591D90(&local3.field_10, &local3);
        auto* result2 = exe::function_915450(self, local, self, child_4, &local3.field_C);
        self = result2->field_0.get();
        child_4 = result2->field_4.get();
        auto* child_14 = local3.field_14.get();
        exe::STL_MissionNestedCounterTree_EraseRange(&local3.field_10, local2, &local3.field_10, *child_14, &local3.field_10, child_14);
        exe::free(local3.field_14);
        auto* child_46 = local3.field_4.get();
        local3.field_14.address = 0;
        local3.field_18 = 0;
        exe::STL_MissionNestedCounterTree_EraseRange(&local3, local2, &local3, child_46->field_0, &local3, child_46);
        exe::free(local3.field_4);
        local3.field_4.address = 0;
        local3.field_8 = 0;
    }
    return &child_4->field_10;
}

// 922950
WatchList* function_922950(WatchList* self, u32 arg1) {
    auto* pooledStringList = &self->field_4;
    self->field_0 = kTable_WatchList;
    exe::PooledStringList_ClearStorage(pooledStringList);
    exe::free(pooledStringList->field_4);
    pooledStringList->field_4 = 0;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 923620
void SingletonResetBase0109ce90(BSP* self) {
    g_109CE90 = 0;
    self->model = kText_A;
}

// 923680
void SingletonResetBase00f899ec(BSP* self) {
    g_F899EC = 0;
    self->model = kText_A;
}

// 92BE90
s32 function_92BE90(Object_29* self) {
    return self->field_374;
}

x32::Rep rows[] = {
    {0x8F7D00, "auto_mixed", "thunk_BSP_RandomThreads_UnregisterCurrent", GAME_STDCALL(thunk_BSP_RandomThreads_UnregisterCurrent)},
    {0x8F7DB0, "auto_mixed", "Startup_ResolveLanguage", GAME_MEMBER(Startup_ResolveLanguage)},
    {0x8F81F0, "auto_mixed", "WinMain", enter_8F81F0},
    {0x8FB4B0, "auto_mixed", "thunk_destroy_cstring_key", GAME_MEMBER(thunk_destroy_cstring_key)},
    {0x90D340, "auto_mixed", "function_90D340", GAME_MEMBER(function_90D340)},
    {0x90E740, "auto_mixed", "function_90E740", GAME_MEMBER(function_90E740)},
    {0x911890, "auto_mixed", "function_911890", GAME_MEMBER(function_911890)},
    {0x915610, "auto_mixed", "function_915610", GAME_MEMBER(function_915610)},
    {0x922950, "auto_mixed", "function_922950", GAME_MEMBER(function_922950)},
    {0x923620, "auto_mixed", "SingletonResetBase0109ce90", GAME_MEMBER(SingletonResetBase0109ce90)},
    {0x923680, "auto_mixed", "SingletonResetBase00f899ec", GAME_MEMBER(SingletonResetBase00f899ec)},
    {0x92BE90, "auto_mixed", "function_92BE90", GAME_MEMBER(function_92BE90)},
};
extern "C" const x32::Fn k3a_0090E740 = GAME_MEMBER(function_90E740); extern "C" void k3_0090E740(x32::Cpu& c) { k3a_0090E740(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00911890 = GAME_MEMBER(function_911890); extern "C" void k3_00911890(x32::Cpu& c) { k3a_00911890(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
