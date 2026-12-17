// xscene991000e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscene991000e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene991000e {
namespace {
// 991000
void std_ios_base_clear(Vtable_D1D474* self, u32 arg1, s32 arg2) {
    const u32 value = arg1 & 0x17u;
    self->field_8 = value;
    Vtable_D1D46C* vtable_D1D46C2 = pointer<Vtable_D1D46C>(self->field_C & value);
    if (!vtable_D1D46C2) return;
    if (u8(arg2) != 0) exe::throwException(0, 0);
    struct { Vtable_D1D46C part; u8 rest[24]; } vtable_D1D46C_{};
    Vtable_D1D46C& vtable_D1D46C = vtable_D1D46C_.part;
    if (addressOf(vtable_D1D46C2) & 4) {
        exe::LegacySboString_ConstructFromCString(&vtable_D1D46C.field_28, kText_ios_base_badbit_set);
        exe::std_runtime_error_ctor(&vtable_D1D46C, &vtable_D1D46C.field_28);
        vtable_D1D46C.field_0 = kTable_vtable_D1D474;
        exe::throwException(&vtable_D1D46C, s32(game::exe::var::rdata::rdata_DE17B4));
        vtable_D1D46C2 = &vtable_D1D46C;
    }
    if (addressOf(vtable_D1D46C2) & 2) {
        exe::LegacySboString_ConstructFromCString(&vtable_D1D46C.field_28, kText_ios_base_failbit_set);
        exe::std_runtime_error_ctor(&vtable_D1D46C, &vtable_D1D46C.field_28);
        vtable_D1D46C.field_0 = kTable_vtable_D1D474;
        exe::throwException(&vtable_D1D46C, s32(game::exe::var::rdata::rdata_DE17B4));
    }
    exe::LegacySboString_ConstructFromCString(&vtable_D1D46C.field_6C, kText_ios_base_eofbit_set);
    exe::std_runtime_error_ctor(&vtable_D1D46C.field_44, &vtable_D1D46C.field_6C);
    vtable_D1D46C.field_44 = kTable_vtable_D1D474;
    exe::throwException(&vtable_D1D46C.field_44, s32(game::exe::var::rdata::rdata_DE17B4));
}

// 991120
Vtable_D1D474* function_991120(Vtable_D1D474* self, s32 arg1) {
    exe::std_runtime_error_copy_ctor(self, arg1);
    self->field_0 = kTable_vtable_D1D474;
    return self;
}

// 991150
void function_991150(Vtable_D1D474* self) {
    self->field_24.address = 0;
    self->field_C = 0u;
    self->field_10 = 513;
    self->field_14 = 6;
    self->field_18 = 0;
    self->field_1C = 0;
    self->field_20 = 0;
    exe::std_ios_base_clear(self, 0, 0);
    auto* allocate2 = as<s32>(allocate(4u));
    if (!allocate2) {
        self->field_24.address = 0;
        return;
    }
    *allocate2 = exe::function_BF5CC2();
    auto* result = exe::function_BF5ACC();
    u32 local{};
    exe::function_BF5993(&local, 0);
    const s32 value_4 = result->field_4;
    if (u32(value_4) < 0xFFFFFFFFu) result->field_4 = value_4 + 1;
    exe::function_BF59B4(&local);
    self->field_24.address = addressOf(allocate2);
}

// 9916C0
StdCodecvt* std_facet_ctor(StdCodecvt* self, s32 arg1) {
    self->field_4 = arg1;
    self->field_0 = kTable_StdCodecvt;
    u32 local[29]{};
    exe::std_Locinfo_ctor(local, s32(game::exe::var::rdata::rdata_D08204));
    exe::function_98FB50(local);
    return self;
}

// 9919D0
s32 std_facet_Getcat(Ref<StdCodecvt>* to) {
    if (to && !*to) {
        auto* allocate2 = as<StdCodecvt>(allocate(8u));
        StdCodecvt* ctor{};
        if (!allocate2) {
            ctor = nullptr;
        }
        else {
            ctor = exe::std_facet_ctor(allocate2, 0);
        }
        (*to).address = addressOf(ctor);
    }
    return 2;
}

// 991A40
// to polish: 4 places without a name
Object_6* std_basic_ostream_flush(Object_6* self) {
    auto* vtable_D1D474 = as<Vtable_D1D474>(&self->items_0[at<s32>(pointer<u8>(at<s32>(self, 0)), 4)]);
    u32 value{};
    if (!(part<u8>(vtable_D1D474->field_8, 0) & 6) && callVirtual<s32>(vtable_D1D474->field_28.get(), 12) == -1) {
        value = 4u;
    }
    else {
        value = 0u;
    }
    auto* vtable_D1D4742 = as<Vtable_D1D474>(&self->items_0[at<s32>(pointer<u8>(at<s32>(self, 0)), 4)]);
    if (value != 0u) {
        u32 value2 = vtable_D1D4742->field_8 | value;
        if (!vtable_D1D4742->field_28) value2 |= 4;
        exe::std_ios_base_clear(vtable_D1D4742, value2, 0);
    }
    return self;
}

// 992370
Object_7* std_basic_filebuf_open(Object_7* self, s32 arg1, s32 arg2, s32 arg3) {
    s32 local{};
    local = arg3;
    if (self->field_4C == 0) {
        const s32 result = exe::function_BF622C(arg1, arg2, local);
        if (result != 0) {
            self->field_48 = 1;
            self->field_41 = 0;
            exe::function_98E250(self);
            const s32 value = result + 4;
            self->field_30 = value;
            self->field_34 = value;
            const s32 value2 = result + 8;
            self->field_10 = value2;
            self->field_14 = value2;
            self->field_20 = result;
            self->field_24 = result;
            self->field_4C = result;
            self->field_44 = g_F8A2E8;
            self->field_3C.address = 0;
            auto* facet = exe::std_use_facet(exe::function_98E210(self, &local));
            if (callVirtual<bool>(facet, 1)) {
                self->field_3C.address = 0;
                exe::function_98DAF0(&local);
                return self;
            }
            self->field_3C.address = addressOf(facet);
            exe::function_98E250(self);
            exe::function_98DAF0(&local);
            return self;
        }
    }
    return nullptr;
}

// 994770
s32 ContentPath_Compose(s32 arg1, s32 arg2, char* to) {
    String& string2 = argumentObject<String>(2);
    String string{};
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 1, 1);
    auto* characters = string.characters.get();
    const s32 length2 = string.length;
    if (characters) std::memcpy(characters, pointer<void>(game::exe::var::rdata::rdata_CE7894), u32(length2 + 1));
    exe::NativeString_Concat(&string2, arg1, &string);
    if (characters) {
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, length2 + 1, 1);
    }
    string2.destroy();
    return arg1;
}

// 9B1E30
bool LandTarget_IsKind9(LandTarget* self) {
    if (self->field_30 && callVirtual<bool>(self->field_30.get(), 23, {9})) return true;
    return false;
}

// 9BE0F0
MoveToTarget* MoveToTarget_ConstructFromEntity(MoveToTarget* self, s32 extra, EntityPose* entityPose) {
    self->field_0 = kTable_MoveToTarget;
    self->entityPose_10.address = addressOf(entityPose);
    if (entityPose) {
        if (entityPose->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose, extra);
        self->field_4 = entityPose->field_FC;
        self->field_8 = entityPose->field_100;
        self->field_C = entityPose->field_104;
    }
    return self;
}

// 9BE140
EntityPose* MoveToTargetEntity_GetEntity(MoveToTarget* self) {
    return self->entityPose_10.get();
}

// 9FA510
// to polish: block left with break
float GGame_WorldEdgeOverrun(GGame* self, Vec3* p, float margin) {
    float x{};
    float x2{};
    do {
        const float x3 = self->lowX + margin;
        x2 = p->x;
        if (x3 > x2) {
            x = x3 - x2;
            if (!(0.0f > x)) break;
        }
        x = 0.0f;
    } while (false);
    const float x4 = self->highX - margin;
    if (x2 > x4) {
        const float x5 = x2 - x4;
        if (!(x > x5)) x = x5;
    }
    const float x6 = self->highZ - margin;
    const float z = p->z;
    if (z > x6) {
        const float x7 = z - x6;
        if (!(x > x7)) x = x7;
    }
    const float x8 = margin + self->lowZ;
    if (x8 > z) {
        const float x9 = x8 - z;
        if (!(x > x9)) return x9;
    }
    return x;
}

// ---- functions whose arguments come in registers
void enter_9BE0F0(Cpu& c) { enterPrivate(c, 1, [&] { return MoveToTarget_ConstructFromEntity(incoming<MoveToTarget*>(c.ecx), incoming<s32>(c.eax), incomingArgument<EntityPose*>(c, 0)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::other::std_ios_base_clear_00991000), "auto_scene", "std_ios_base_clear", GAME_MEMBER(std_ios_base_clear)},
    {EXE_ROW(fn::scene::function_991120), "auto_scene", "function_991120", GAME_MEMBER(function_991120)},
    {EXE_ROW(fn::scene::fn_991150), "auto_scene", "function_991150", GAME_MEMBER(function_991150)},
    {EXE_ROW(fn::other::std_facet_ctor_009916c0), "auto_scene", "std_facet_ctor", GAME_MEMBER(std_facet_ctor)},
    {EXE_ROW(fn::other::std_facet_Getcat_009919d0), "auto_scene", "std_facet_Getcat", GAME_CDECL(std_facet_Getcat)},
    {EXE_ROW(fn::files::std_basic_ostream_flush_00991a40), "auto_scene", "std_basic_ostream_flush", GAME_MEMBER(std_basic_ostream_flush)},
    {EXE_ROW(fn::other::std_basic_filebuf_open_00992370), "auto_scene", "std_basic_filebuf_open", GAME_MEMBER(std_basic_filebuf_open)},
    {EXE_ROW(fn::other::BSP_ContentPath_Compose), "auto_scene", "ContentPath_Compose", GAME_STDCALL(ContentPath_Compose)},
    {EXE_ROW(fn::models::BSP_LandTarget_IsKind9), "auto_scene", "LandTarget_IsKind9", GAME_MEMBER(LandTarget_IsKind9)},
    {s32(game::exe::fn::ai::BSP_MoveToTarget_ConstructFromEntity), "auto_scene", "MoveToTarget_ConstructFromEntity", enter_9BE0F0},
    {EXE_ROW(fn::scene::MoveToTargetEntity_GetEntity), "auto_scene", "MoveToTargetEntity_GetEntity", GAME_MEMBER(MoveToTargetEntity_GetEntity)},
    {EXE_ROW(fn::other::BSP_GGame_WorldEdgeOverrun), "auto_scene", "GGame_WorldEdgeOverrun", GAME_MEMBER(GGame_WorldEdgeOverrun)},
};
extern "C" const x32::Fn k3a_00991000 = GAME_MEMBER(std_ios_base_clear); extern "C" void k3_00991000(x32::Cpu& c) { k3a_00991000(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00991150 = GAME_MEMBER(function_991150); extern "C" void k3_00991150(x32::Cpu& c) { k3a_00991150(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009916C0 = GAME_MEMBER(std_facet_ctor); extern "C" void k3_009916C0(x32::Cpu& c) { k3a_009916C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009919D0 = GAME_CDECL(std_facet_Getcat); extern "C" void k3_009919D0(x32::Cpu& c) { k3a_009919D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00991A40 = GAME_MEMBER(std_basic_ostream_flush); extern "C" void k3_00991A40(x32::Cpu& c) { k3a_00991A40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00992370 = GAME_MEMBER(std_basic_filebuf_open); extern "C" void k3_00992370(x32::Cpu& c) { k3a_00992370(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00994770 = GAME_STDCALL(ContentPath_Compose); extern "C" void k3_00994770(x32::Cpu& c) { k3a_00994770(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009B1E30 = GAME_MEMBER(LandTarget_IsKind9); extern "C" void k3_009B1E30(x32::Cpu& c) { k3a_009B1E30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009FA510 = GAME_MEMBER(GGame_WorldEdgeOverrun); extern "C" void k3_009FA510(x32::Cpu& c) { k3a_009FA510(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_009BE0F0 = &::game::xscene991000e::enter_9BE0F0; extern "C" void k3_009BE0F0(x32::Cpu& c) { k3a_009BE0F0(c); }   // K3 direct target (batch 6: adapter of this module)
