// xnetwork9d6650e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork9d6650e {
#pragma pack(push, 1)
struct SessionMessage9D;
struct Object_2;
struct Session;
struct Object_5;
struct InGameInterface;
struct Game;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct SupportSite;
struct Object_14;
struct NetworkConsoleBase;
struct BSP;
struct SessionTransport;
struct Object_18;
struct Object_20;
struct Object_19;
struct Unit;
struct SupportSites;
struct VehicleClass;
struct SpawnManager;
struct NetworkConsoleSend;

struct SessionMessage9D {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x10];
    u16 field_18;
    u8 field_1A;
    u8 unknown_1B[0x1];
    s32 field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
};
static_assert(sizeof(SessionMessage9D) == 0x30);
struct Object_2 {
    u8 unknown_0[0x134];
    s32 field_134;
};
static_assert(sizeof(Object_2) == 0x138);
struct Session {
    s32 mode;
};
static_assert(sizeof(Session) == 0x4);
struct Object_5 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_11>> field_4;
    s32 field_8;
    u32 field_C;
    Ref<Ref<Object_14>> field_10;
    s32 field_14;
};
static_assert(sizeof(Object_5) == 0x18);
struct InGameInterface {
    u8 unknown_0[0xBC];
    s32 field_BC;
};
static_assert(sizeof(InGameInterface) == 0xC0);
struct Game {
    u8 unknown_0[0x19CC];
    Ref<Object_8> world;
    u8 unknown_19D0[0x614];
    s32 sessionMode;
};
static_assert(sizeof(Game) == 0x1FE8);
struct Object_8 {
    u8 unknown_0[0x34];
    Ref<Object_9> field_34;
};
static_assert(sizeof(Object_8) == 0x38);
struct Object_9 {
    u8 unknown_0[0x4];
    Ref<Object_9> field_4;
    Ref<Unit> unit_8;
};
static_assert(sizeof(Object_9) == 0xC);
struct Object_10 {
    u8 unknown_0[0x8];
    u8 field_8;
    u8 field_9;
    u8 field_A;
    u8 unknown_B[0x1D];
    Ref<SupportSites> supportSites_28;
};
static_assert(sizeof(Object_10) == 0x2C);
struct Object_11 {
    u8 unknown_0[0x10];
    Ref<Ref<Object_12>> field_10;
    s32 field_14;
};
static_assert(sizeof(Object_11) == 0x18);
struct Object_12 {
    u8 unknown_0[0x8];
    Ref<SupportSite> supportSite_8;
};
static_assert(sizeof(Object_12) == 0xC);
struct SupportSite {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SupportSite) == 0x4);
struct Object_14 {
    u8 unknown_0[0x8];
    Ref<VehicleClass> vehicleClass_8;
};
static_assert(sizeof(Object_14) == 0xC);
struct NetworkConsoleBase {
    u32 table;
    u8 unknown_4[0x800];
    u8 field_804;
    u8 unknown_805[0x13];
    u8 field_818;
    u8 field_819;
    u8 field_81A;
    u8 unknown_81B[0x1];
};
static_assert(sizeof(NetworkConsoleBase) == 0x81C);
struct BSP {
    u32 table;
    u32 order;
    u8 unknown_8[0x800];
    s32 field_808;
    s32 field_80C;
    s32 field_810;
    s32 field_814;
    u8 field_818;
    u8 field_819;
    u8 unknown_81A[0x2];
    u32 field_81C;
    u8 unknown_820[0x38];
    s32 field_858;
    s32 field_85C;
    u8 field_860;
    u8 field_861;
    u8 unknown_862[0x2];
};
static_assert(sizeof(BSP) == 0x864);
struct SessionTransport {
    u8 unknown_0[0x858];
    s32 field_858;
};
static_assert(sizeof(SessionTransport) == 0x85C);
struct Object_18 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_18) == 0x10);
struct Object_20 {
    u16 field_0;
    u16 field_2;
};
static_assert(sizeof(Object_20) == 0x4);
struct Object_19 {
    s32 field_0;
    s32 field_4;
    Object_20 field_8;
    u8 unknown_C[0x2];
    s32 field_E;
    u8 unknown_12[0x2];
};
static_assert(sizeof(Object_19) == 0x14);
struct Unit {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Unit) == 0x4);
struct SupportSites {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SupportSites) == 0x4);
struct VehicleClass {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VehicleClass) == 0x4);
struct SpawnManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SpawnManager) == 0x4);
struct NetworkConsoleSend {
    u8 unknown_0[0x4];
};
static_assert(sizeof(NetworkConsoleSend) == 0x4);
#pragma pack(pop)
}
