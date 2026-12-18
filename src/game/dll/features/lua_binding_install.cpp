#include <initializer_list>
#include <xmmintrin.h>
#include <cstdlib>
#include "../ultra.h"
#include "lua51.h"
#include "guns_env.h"
#include "lua_binding_core.h"
#include <cstdio>
#include <cstring>

namespace ultra::luabinding {
namespace {
using ::luabinding::u32;
using lua::State;
using ::luabinding::kTable;
const auto removeAt = reinterpret_cast<void(__fastcall*)(State*, int)>(0xA67430);
const auto toUserdata = reinterpret_cast<void*(__fastcall*)(State*, int)>(0xA67910);

struct Host {
    State* L;
    int nargs;
    int table = 0;
    bool guarded = false;
    unsigned spins = 0;
    static void Crash(const char*) {
        // ClearMaskInSphere's invalid span faults on a write in the game CRT memset.
        // Use an unmapped destination instead of passing an unchecked stack-relative span.
        reinterpret_cast<void*(__cdecl*)(void*, int, size_t)>(0xBF79F0)(nullptr, 0, 1);
    }
    void Spin() {
        // The port calls this once per ground sample, including ordinary finite searches.
        if (guarded && ++spins >= 1000000) RaiseException(EXCEPTION_ACCESS_VIOLATION, 0, 0, nullptr);
    }
    bool ArgHasID(int k) {
        lua::getfield(L, k + 1, "ID");
        bool found = lua::type(L, -1) != lua::kNil;
        lua::settop(L, -2);
        return found;
    }
    bool ArgIsEntity(int k) {
        if (ArgType(k) != lua::kTable) return false;
        lua::getfield(L, k + 1, "Ptr");
        u32 p = lua::type(L, -1) == lua::kLightUserdata ? reinterpret_cast<u32>(toUserdata(L, -1)) : 0;
        lua::settop(L, -2);
        return p && VCallB(p, ::luabinding::V_IsKind, 1);
    }
    // 88BD20 reserves 0x4C8 bytes for the borrowed LuaStateOwner.
    struct BorrowedOwner {
        u32 storage[0x4C8 / 4];
        explicit BorrowedOwner(State* state) { method<void>(0xB66C00, reinterpret_cast<u32>(this), state); }
        ~BorrowedOwner() { method<void>(0xB669A0, reinterpret_cast<u32>(this)); }
    };
    void ArgVec(int k, float v[3]) {
        BorrowedOwner owner(L);
        u32 frame[5], arg[5];
        method<void>(0xB679B0, reinterpret_cast<u32>(&owner), frame);
        method<void>(0xB677E0, reinterpret_cast<u32>(frame), arg, k);
        reinterpret_cast<float*(__fastcall*)(float*, u32*)>(0x888760)(v, arg);
        method<void>(0xB67700, reinterpret_cast<u32>(arg));
        method<void>(0xB67700, reinterpret_cast<u32>(frame));
    }
    void PushNStr(u32 a) {
        lua::checkstack(L, 1);
        const char* buf = reinterpret_cast<const char*>(U32(a + 4));
        reinterpret_cast<void(__fastcall*)(State*, const char*, u32)>(0xA67A10)(L, buf ? buf : "", U32(a));
    }
    void SetIndexInt(int index, int value) {
        lua::checkstack(L, 2);
        PushInt(index);
        PushInt(value);
        reinterpret_cast<void(__fastcall*)(State*, int)>(0xA67E10)(L, table);
    }
    int ArgCount() const { return nargs; }
    int Results() const { return lua::gettop(L) - nargs; }
    bool ArgBool(int k) const { return lua::toboolean(L, k + 1) != 0; }
    int ArgType(int k) const { return lua::type(L, k + 1); }
    double ArgNum(int k) const { return lua::tonumber(L, k + 1); }
    u32 ArgPtr(int k) {
        lua::getfield(L, k + 1, "Ptr");
        const auto p = reinterpret_cast<u32>(toUserdata(L, -1));
        lua::settop(L, -2);
        return p;
    }
    static bool Pc53() { return ::guns::pc_mode() == ::guns::PC53; }
    static uint8_t U8(u32 a) { return At<uint8_t>(a); }
    static uint16_t U16(u32 a) { return At<uint16_t>(a); }
    static u32 U32(u32 a) { return At<u32>(a); }
    static float F32(u32 a) { return At<float>(a); }
    static u32 slot(u32 o, u32 off) { return U32(U32(o) + off); }
    template<class R, class... Args>
    static R method(u32 fn, u32 o, Args... args) {
        return reinterpret_cast<R(__thiscall*)(void*, Args...)>(fn)(reinterpret_cast<void*>(o), args...);
    }
    static u32 VCallB(u32 o, u32 off, int k) { return method<uint8_t>(slot(o, off), o, k); }
    static double VCallF(u32 o, u32 off) { return method<double>(slot(o, off), o); }
    static void VCallVF(u32 o, u32 off, float f) { method<void>(slot(o, off), o, f); }
    static u32 VCall0(u32 o, u32 off) { return method<u32>(slot(o, off), o); }
    template<class... Args>
    static void Call(u32 fn, u32 o, Args... args) { method<void>(fn, o, args...); }
    static void CallVoid(u32 fn, u32 o) { method<void>(fn, o); }
    static u32 Call0(u32 fn) { return reinterpret_cast<u32(__cdecl*)()>(fn)(); }
    static void MatrixToEuler(u32 m, float r[3]) {
        reinterpret_cast<void(__fastcall*)(u32, float*, float*, float*)>(::luabinding::F_MatrixToEuler)(
            m, r, r + 1, r + 2);
    }
    static void TreeInsertInt(u32 fn, u32 o, int key) {
        u32 pair[3] = {};   // pair<iterator, bool> = 0Ch: 69FAB5 writes the bool at +8 (was [2]: it hit the return address, user crash 13/12 02:13)
        method<void>(fn, o, pair, &key);
    }
    u32 ArgStr(int k) { return reinterpret_cast<u32>(lua::tolstring(L, k + 1, nullptr)); }
    void PushBool(bool value) { lua::pushboolean(L, value); }
    void PushInt(int value) { lua::pushnumber(L, value); }
    void PushStr(u32 value) { lua::pushstring(L, reinterpret_cast<const char*>(value)); }
    void PushNil() { lua::pushnil(L); }
    static void W8(u32 a, u32 v) { At<uint8_t>(a) = static_cast<uint8_t>(v); }
    static void W32(u32 a, u32 v) { At<u32>(a) = v; }
    static void WF(u32 a, float v) { At<float>(a) = v; }

    struct NativeString { u32 length, data; };
    static void Construct(NativeString& s, u32 text) {
        method<void>(0x41E870, reinterpret_cast<u32>(&s), text);
    }
    static void StrOrCrash(u32 text) {
        if (!text) {
            NativeString s{};
            Construct(s, text); // Same null argument to the game's strlen.
        }
    }
    struct ScopedString {
        NativeString s{};
        explicit ScopedString(u32 text) { Construct(s, text); }
        ~ScopedString() {
            if (s.data) method<void>(0xBD1510, Call0(0x419CC0), s.data, s.length + 1, 1);
        }
    };
    static void VOut(u32 o, u32 offset, u32* a, int) {
        if (offset == ::luabinding::V_Bounding) {
            method<void>(slot(o, offset), o, a);
            return;
        }
        ScopedString name(a[0]);
        float value = 0;
        method<void>(slot(o, offset), o, &name.s, a[1], &value);
        a[2] = ::luabinding::BitsOf(value);
    }
    static u32 V(u32 o, u32 offset, std::initializer_list<u32> args = {}) {
        using namespace ::luabinding;
        const auto a = args.begin();
        const u32 fn = slot(o, offset);
        if (offset == V_SetGuiName && args.size() == 2) {
            ScopedString name(a[0]);
            method<void>(fn, o, &name.s, a[1]);
            return 0;
        }
        switch (offset) {
        case V_SetCtrlFactor: {
            ScopedString name(a[0]);
            method<void>(fn, o, &name.s, a[1], FloatBits(a[2]));
            break;
        }
        case spawn::V_SetPos: method<void>(fn, o, a); break;
        case spawn::V_SetHeading: method<void>(fn, o, FloatBits(a[0])); break;
        case V_TriggerList: return method<u32>(fn, o);
        case V_SetSkill: method<void>(fn, o, a[0]); break;
        case V_DirHasFlag: return method<uint8_t>(fn, o, a[0]);
        case V_LandingTraffic: case V_TorpLive: return method<uint8_t>(fn, o);
        case V_DirTarget: case V_CmdKind: return method<u32>(fn, o);
        default: std::abort();
        }
        return 0;
    }
    static double EF(u32 fn, u32 o, std::initializer_list<u32> args = {}) {
        if (fn == ::luabinding::F_PartsTotal) return method<double>(fn, o);
        const auto a = args.begin();
        return method<double>(fn, o, ::luabinding::FloatBits(a[0]), ::luabinding::FloatBits(a[1]));
    }
    static u32 EOut(u32 fn, u32 o, u32* a, int) {
        using namespace ::luabinding;
        using namespace ::luabinding::spawn;
        switch (fn) {
        case F_GroundHeight: return method<uint8_t>(fn, o, a, a + 3);
        case F_MatMul: method<u32>(fn, o, a, a[16]); break;
        case F_BoxEdge: method<void>(fn, o, a, a+3, a+6, a+9, a+12, a+15); break;
        case F_PlaceDirectly:
            reinterpret_cast<u32(__fastcall*)(u32*, u32, u32*, float, float, float, float, float, u32)>(fn)(
                a, a[3], a+4, FloatBits(a[7]), FloatBits(a[8]), FloatBits(a[9]), FloatBits(a[10]), FloatBits(a[11]), a[12]);
            break;
        case F_CountdownStop: method<void>(fn, o, a); break;
        case F_SumLeakZones: method<void>(fn, o, a, a+1, a+2, a+3, a+4, a+5); break;
        default: std::abort();
        }
        return 0;
    }
    u32 E(u32 fn, u32 o, std::initializer_list<u32> args = {}) {
        using namespace ::luabinding;
        const auto a = args.begin();
        switch (fn) {
        case spawn::F_FindHidden: return method<u32>(fn, o, a[0]);
        case spawn::F_CmpI: return reinterpret_cast<u32(__fastcall*)(u32,u32)>(fn)(a[0], a[1]);
        case spawn::F_SpawnByName: return method<u32>(fn, o, a[0], a[1], a[2]);
        case spawn::F_ExtraStep: reinterpret_cast<void(__fastcall*)(uint8_t)>(fn)(static_cast<uint8_t>(a[0])); break;
        case spawn::F_ResolveDeferred: case F_PlayerRecordsReset: case F_HudCancelCountdown:
        case F_BroadcastCountdownStop: case F_ClearWaiting: method<void>(fn, o); break;
        case F_DebugLog: {
            double time;
            std::memcpy(&time, a + 2, sizeof time);
            reinterpret_cast<void(__cdecl*)(const char*, ...)>(fn)(
                reinterpret_cast<const char*>(a[0]), static_cast<int>(a[1]), time, reinterpret_cast<const char*>(a[4]));
            break;
        }
        case F_ScoreMapErase: case F_RemoveGuiHighlight: method<void>(fn, o, a[0]); break;
        case F_SetRepairLevel: method<void>(fn, o, a[0], a[1]); break;
        case F_HasDropKamikaze: return method<uint8_t>(fn, o, a[0]);
        case F_CommandByName: return reinterpret_cast<u32(__fastcall*)(u32)>(fn)(a[0]);
        case F_RepairIndex: case F_EntityByName: {
            NativeString name{};
            Construct(name, a[0]);
            return reinterpret_cast<u32(__stdcall*)(NativeString)>(fn)(name);
        }
        case F_RunScript: {
            BorrowedOwner owner(L);
            ScopedString file(a[0]);
            method<void>(fn, reinterpret_cast<u32>(&owner), &file.s, a[1]);
            break;
        }
        case F_FindWidgetPath: case F_TriggerInvoke: case F_StartAnim: {
            ScopedString name(a[0]);
            if (fn == F_FindWidgetPath) return reinterpret_cast<u32(__fastcall*)(NativeString*)>(fn)(&name.s);
            if (fn == F_TriggerInvoke) return reinterpret_cast<uint8_t(__fastcall*)(u32, NativeString*)>(fn)(o, &name.s);
            method<void>(fn, o, &name.s, FloatBits(a[1]));
            break;
        }
        case F_ByteMapIndex: return method<u32>(fn, o, a);
        case F_AddGuiHighlight: method<void>(fn, o, a[0], a[1], a[2]); break;
        case F_SetTompiMode: method<void>(fn, o, a[0], a+1, a[4], a+5); break;
        case F_AimForTarget:
            reinterpret_cast<void(__fastcall*)(u32,u32,u32,const u32*,const u32*,float,u32)>(fn)(
                o, a[0], a[1], a+2, a+5, FloatBits(a[8]), a[9]); break;
        case F_SlotShipScore: case F_NarrativeToPlayer: case F_GrantAward: {
            ScopedString name(a[1]);
            if (fn == F_SlotShipScore) return method<u32>(fn, o, a[0], &name.s);
            if (fn == F_GrantAward) method<void>(fn, o, a[0], &name.s, a[2], a[3]);
            else method<void>(fn, o, a[0], &name.s);
            break;
        }
        case F_UserRegion: case F_AiModeIndex: return Call0(fn);
        case F_RebuildObjectives: case F_DefaultStrings:
            reinterpret_cast<void(__cdecl*)()>(fn)(); break;
        case F_RainSetDrop:
            reinterpret_cast<void(__stdcall*)(float)>(fn)(FloatBits(a[0])); break;
        case F_AirOpsBlock2:
            return reinterpret_cast<u32(__fastcall*)(u32, uint8_t)>(fn)(o, static_cast<uint8_t>(a[0]));
        case F_ShakeDecay: method<void>(fn, o, FloatBits(a[0])); break;
        case F_SkillOfLevel: case F_PartsObject: case F_CurrentCommand:
        case F_ActiveTargetDesc: case F_ResolveTarget2: case F_MovCamEnsure:
            return method<u32>(fn, o);
        case F_MovCamResetSpeed: case F_PleaseWaitHide: case F_GroupSnapshot:
        case F_ConvoyStop: case F_DetachParts: method<void>(fn, o); break;
        case F_SetCinematic: method<void>(fn, o, a[0], a[1], a[2]); break;
        case F_HideScore: case F_ConsumeStock: case F_DialogChannel: case F_SetHandModeDeck:
            method<void>(fn, o, a[0], a[1]); break;
        case F_ToggleTactical: case F_KillEntity: case F_HideUnitHP: case F_GroupRelease:
        case F_TorpAvoid: case F_SubDepth: case F_SubKind4: case F_ResizeSlots: case F_SetThinkName:
            method<void>(fn, o, a[0]); break;
        case F_IssueCommand: method<void>(fn, o, a[0], a + 1, a[7]); break;
        case F_PtrSetInsert: TreeInsertInt(fn, o, static_cast<int>(a[1])); break;
        case F_ReplaceSky: case F_TrafficRemoveTemp: {
            ScopedString name(a[0]);
            method<void>(fn, o, &name.s);
            break;
        }
        case F_AddActionScore: case F_SetCommandScore: case F_AddPartyLoss: {
            ScopedString name(a[1]);
            method<void>(fn, o, a[0], &name.s, a[2]);
            break;
        }
        case F_CameraIndexOfName: {
            ScopedString name(a[0]);
            return reinterpret_cast<u32(__fastcall*)(u32, NativeString*)>(fn)(o, &name.s);
        }
        case F_WatchRemove: {
            NativeString name{};
            Construct(name, a[0]);
            method<void>(fn, o, name); // By value, engine releases the buffer.
            break;
        }
        default: std::abort();
        }
        return 0;
    }
    void PushFloat(float f) { lua::pushnumber(L, f); }
    void NewTable() { lua::createtable(L, 0, 0); table = lua::gettop(L); }
    void SetVec(const float v[3]) {
        const char* keys[] = {"x", "y", "z"};
        for (int i = 0; i < 3; ++i) {
            PushFloat(v[i]);
            lua::setfield(L, table, keys[i]);
        }
    }
    void PushUnit(uint16_t id) {
        char key[16];
        std::snprintf(key, sizeof key, "%u", unsigned(id));
        lua::getfield(L, lua::kGlobalsIndex, "thisTable");
        lua::getfield(L, -1, key);
        removeAt(L, -2);
    }
    void SetIndexSelf(int index, u32 entity) {
        // 8CFA28..57: resolve the engine's LuaObject, assign, release the temporary.
        struct OwnerView { u32 unused; State* state; } owner{0, L};
        struct Object { OwnerView* owner; u32 kind; int index; u32 links[2]; };
        Object target{&owner, 0, table, {}}, value{};
        method<Object*>(0x927B40, entity, &value);
        method<void>(0xB666C0, reinterpret_cast<u32>(&target), index, &value);
        method<void>(0xB67700, reinterpret_cast<u32>(&value));
    }
};

template<int I> int __fastcall Wrap(State*);
struct Site {
    u32 entry;
    bool writes;
    lua::CFunction thunk;
    lua::CFunction original;
    alignas(8) volatile LONG64 calls;
};
#define PORT_SITES(X) \
    X(GameTime, 0x8A9320, 0xE0C6F8, false) \
    X(GetPosition, 0x8A7B00, 0xE0BB80, false) \
    X(GetRotation, 0x8A7E60, 0xE0BB98, false) \
    X(GetEntitySpeed, 0x8C0820, 0xE0C630, false) \
    X(Kill, 0x8AC5C0, 0xE0C0A0, true) \
    X(AddDamage, 0x88E000, 0xE0B878, true) \
    X(GetGun, 0x8CF350, 0xE0C598, false) \
    X(GetGuns, 0x8CF7E0, 0xE0C590, false) \
    X(KillTorpedoesFromUnit, 0x89BB70, 0xE0C508, true) \
    X(SetInvincible, 0x897A50, 0xE0B990, true) \
    X(UnitSetFireStance, 0x8A6490, 0xE0BE68, true) \
    X(ShipSetTorpedoStock, 0x89EEE0, 0xE0BC00, true) \
    X(EnableInput, 0x8AFBD0, 0xE0C178, true) \
    X(ForceEnableInput, 0x8CBAD0, 0xE0C550, true) \
    X(UnlockAllMission, 0x88D000, 0xE0B870, false) \
    X(Region, 0x8C7D20, 0xE0C850, false) \
    X(ShowHideSupportManager, 0x88CA70, 0xE0BB00, true) \
    X(MovCam_ResetSpeedLimits, 0x8B6ED0, 0xE0C2F8, true) \
    X(GetPlayerActWeapon, 0x8BE2F0, 0xE0C538, false) \
    X(Objectives_ClientRefresh, 0x8BDEC0, 0xE0C4E8, true) \
    X(Loading_Finish, 0x8C77F0, 0xE0C818, true) \
    X(RemoveWrecks, 0x8970B0, 0xE0B970, true) \
    X(IsLimboGuiActive, 0x8AB6F0, 0xE0C100, false) \
    X(KillBullets, 0x8AE2F0, 0xE0C0A8, true) \
    X(GetMapCursorPos, 0x8BFEE0, 0xE0C5B0, false) \
    X(SetDeviceReloadTimeMul, 0x8C14B0, 0xE0C110, true) \
    X(HideUnitHP, 0x8C1F50, 0xE0C138, true) \
    X(AISetDefendResourcePercent, 0xA37D50, 0xE0C8E0, true) \
    X(SetRainDropNumPercent, 0x8C7F50, 0xE0C238, true) \
    X(Camera_SetShakeDecay, 0x8B84C0, 0xE0C370, true) \
    X(Music_Control_Suspend, 0x8C4ED0, 0xE0C6A8, true) \
    X(SquadronEnablePlayerTakeoff, 0x8A0360, 0xE0BDF0, true) \
    X(DisbandFormation, 0x89A020, 0xE0BA50, true) \
    X(LandConvoyStop, 0x8956E0, 0xE0BFB0, true) \
    X(LeaveFormation, 0x899EB0, 0xE0BA48, true) \
    X(ExplodeToParts, 0x88E1B0, 0xE0B890, true) \
    X(GetShipSpeed, 0x890EF0, 0xE0BF10, false) \
    X(IsLandingTrafficActive, 0x89AF40, 0xE0BBE8, false) \
    X(SquadronSetOldStyleBombing, 0x89EA00, 0xE0BE30, true) \
    X(DeleteScript, 0x898AC0, 0xE0BA90, true) \
    X(GetAirbaseOrders, 0x8AE760, 0xE0C0F0, false) \
    X(NavigatorSetTorpedoEvasion, 0x8A3CD0, 0xE0BC70, true) \
    X(SetRepairEffectivity, 0x8AD8D0, 0xE0B958, true) \
    X(SquadronSetDropAllBombPercent, 0x8A1F40, 0xE0BD88, true) \
    X(HackSensitiveUnit, 0x8CBEB0, 0xE0C650, true) \
    X(SquadronEnableVehicleAvoidance, 0x8A0000, 0xE0BE08, true) \
    X(SquadronEnableGunfireAvoidance, 0x8A01B0, 0xE0BE10, true) \
    X(SetSubmarineDepthLevel, 0x893F40, 0xE0BF28, true) \
    X(PilotStop, 0x8A7780, 0xE0BCF0, true) \
    X(PilotClearOrders, 0x8A7940, 0xE0BCF8, true) \
    X(AAEnable, 0x89C740, 0xE0BEB8, true) \
    X(PlaneSetGunfire, 0x89E050, 0xE0BD40, true) \
    X(SetPlanePowerControl, 0x89DEB0, 0xE0BD28, true) \
    X(SetThinkDelay, 0x898150, 0xE0BA70, true) \
    X(SetCrewLevel, 0x894F20, 0xE0BF88, true) \
    X(HideScoreDisplay, 0x8C24B0, 0xE0C148, true) \
    X(SetAirBaseSlotCount, 0x8963E0, 0xE0B9C8, true) \
    X(RemoveShipyardStock, 0x896EE0, 0xE0B9F8, true) \
    X(SquadronSetTravelSpeed, 0x8A0630, 0xE0BDB8, true) \
    X(SquadronSetAttackAlt, 0x8A22B0, 0xE0BDA0, true) \
    X(SquadronSetReleaseAlt, 0x8A24E0, 0xE0BDA8, true) \
    X(SetCheatTurbo, 0x8A62A0, 0xE0BB10, true) \
    X(GetControlFactor, 0x88EDC0, 0xE0B8A8, false) \
    X(SetControlFactor, 0x88EB50, 0xE0B8A0, true) \
    X(SetThink, 0x897FB0, 0xE0BA68, true) \
    X(RemoveWatch, 0x88D560, 0xE0B860, true) \
    X(SetSky, 0x8C49A0, 0xE0C870, true) \
    X(RemoveTempAddedStuff, 0x8C5E20, 0xE0C718, true) \
    X(UnitGetAttackTarget, 0x8A6DE0, 0xE0BE98, false) \
    X(FindEntityByID, 0x8990B0, 0xE0BAA8, false) \
    X(GetSquadTorpedoes, 0x8BEF80, 0xE0C588, false) \
    X(MovCam_HandMode_Deck, 0x8B2FE0, 0xE0C280, true) \
    X(Scoring_AddPartyLoss, 0x8C3FE0, 0xE0C620, true) \
    X(Spawn, 0x944680, 0xE0BFE8, true) \
    X(dprintf, 0x8C7E10, 0xE0C848, true) \
    X(ScoringClearAllMissionsScore, 0x8D2D60, 0xE0C460, true) \
    X(CountdownCancel, 0x8B19A0, 0xE0C1D0, true) \
    X(NavigatorMoveToPos, 0x8A2BC0, 0xE0BC28, true) \
    X(NavigatorMoveToRange, 0x8A2F20, 0xE0BC20, true) \
    X(PilotLand, 0x8A47B0, 0xE0BCB0, true) \
    X(NavigatorAttackMove, 0x8A30D0, 0xE0BC78, true) \
    X(PilotBomb, 0x8A4F00, 0xE0BCD0, true) \
    X(Order, 0x89A660, 0xE0BAC8, true) \
    X(GetRoleOwner, 0x8ABF90, 0xE0C080, false) \
    X(DoFileOutsideMPAK, 0x88BD20, 0xE0B7C8, true) \
    X(MissionNarrativePlayer, 0x8B13E0, 0xE0C1B8, true) \
    X(SetRepairLevel, 0x8AD150, 0xE0B938, true) \
    X(GetBounding, 0x89B4E0, 0xE0BB88, false) \
    X(RemoveTrigger, 0x8C5FD0, 0xE0C770, true) \
    X(Scoring_GetShipScore, 0x8BA350, 0xE0C3F0, false) \
    X(GetLeaks, 0x8918D0, 0xE0B900, false) \
    X(SetGuiName, 0x8A8F90, 0xE0BAF0, true) \
    X(EnableMessages, 0x8CFE40, 0xE0C788, true) \
    X(Scoring_AddActionScore, 0x8B9E90, 0xE0C3E0, true) \
    X(Scoring_SetCommandScore, 0x8BAE70, 0xE0C418, true) \
    X(Random, 0x88C160, 0xE0B868, true) \
    X(FindEntity, 0x898E30, 0xE0BAA0, false) \
    X(SetAchievements, 0x8BC740, 0xE0C468, true) \
    X(StartVehicleAnim, 0x8C2E00, 0xE0C738, true) \
    X(MovCam_TompiMode, 0x8B5DF0, 0xE0C2C8, true) \
    X(HitTarget, 0x892F70, 0xE0B920, true) \
    X(AISetSpawnSceneUnitsWeightMul, 0xA37EB0, 0xE0C8F0, true) \
    X(GetRawText, 0x8CA450, 0xE0C5F8, false) \
    X(SetGUIHighlight, 0x8CA1F0, 0xE0C530, true)
#define SITE_ID(name, fn, entry, writes) site_##name,
enum { PORT_SITES(SITE_ID) kSites };
#undef SITE_ID
#define SITE_REG(name, fn, entry, writes) {entry, writes, Wrap<site_##name>, nullptr, 0},
Site sites[] = {PORT_SITES(SITE_REG)};
#undef SITE_REG
#define SITE_FN(name, fn, entry, writes) fn,
constexpr u32 kSiteFn[] = {PORT_SITES(SITE_FN)};
#undef SITE_FN
constexpr int PortIdOf(u32 fn) {
    for (int i = 0; i < ::luabinding::kCount; ++i)
        if (kTable[i].addr == fn) return i;
    return -1;
}
constexpr bool SameName(const char* a, const char* b) {
    while (*a && *a == *b) { ++a; ++b; }
    return *a == *b;
}
#define CHECK_SITE(binding, fn, entry, writes) static_assert(SameName(kTable[PortIdOf(fn)].name, #binding));
PORT_SITES(CHECK_SITE)
#undef CHECK_SITE
#define SITE_RUN(name, fn, entry, writes) &::luabinding::name<Host>,
constexpr int (*kSiteRun[])(Host&) = {PORT_SITES(SITE_RUN)};
#undef SITE_RUN
#undef PORT_SITES

bool guardRead, guardWrite;
volatile LONG faults;
int Filter(EXCEPTION_POINTERS* info, void*& address) {
    if (info->ExceptionRecord->ExceptionCode != EXCEPTION_ACCESS_VIOLATION)
        return EXCEPTION_CONTINUE_SEARCH;
    address = info->ExceptionRecord->ExceptionAddress;
    return EXCEPTION_EXECUTE_HANDLER;
}
template<int I> int Guarded(Host& h) {
    unsigned short cw;
    __asm fnstcw cw
    const unsigned mxcsr = _mm_getcsr();
    void* address = nullptr;
    h.guarded = true;
    __try {
        return kSiteRun[I](h);
    } __except(Filter(GetExceptionInformation(), address)) {
        __asm fldcw cw
        _mm_setcsr(mxcsr);
        lua::settop(h.L, h.nargs);
        if (InterlockedIncrement(&faults) <= 20)
            Log("luabinding guard %s fault code=%08X addr=%p", kTable[PortIdOf(kSiteFn[I])].name,
                unsigned(EXCEPTION_ACCESS_VIOLATION), address);
        return 0;
    }
}
template<int I> int __fastcall Wrap(State* L) {
    ::guns::PcScope pc(::guns::pc_bits_now() ? ::guns::PC53 : ::guns::PC24);
    InterlockedIncrement64(&sites[I].calls);
    Host h{L, lua::gettop(L)};
    if constexpr (I == site_GetEntitySpeed || I == site_GetGun || I == site_GetGuns ||
                  I == site_GetBounding || I == site_GetRawText) {
        if (guardRead) return Guarded<I>(h);
    } else if constexpr (I == site_AddDamage || I == site_Spawn) {
        if (guardWrite) return Guarded<I>(h);
    }
    return kSiteRun[I](h);
}

const char* RegisteredName(int i) {
    if (i == site_SetPlanePowerControl) return "PlaneSetPowerCtrl";
    if (i == site_Random) return "random";
    if (i == site_ScoringClearAllMissionsScore) return "Scoring_ClearAllMissionsScore";
    if (i == site_SetThinkDelay) return "SetWait";
    return kTable[PortIdOf(kSiteFn[i])].name;
}

bool listed(const char* p, const char* name) {
    while (*(p += std::strspn(p, " ,\t"))) {
        size_t n = std::strcspn(p, " ,\t");
        if (std::strlen(name) == n && !_strnicmp(p, name, n)) return true;
        p += n;
    }
    return false;
}

struct VanillaBody {
    u32 address;
    u32 length;
    const uint8_t* bytes;
};
#include "lua_vanilla_bodies.inc"

const VanillaBody* FindVanillaBody(u32 address) {
    for (const auto& body : vanillaBodies)
        if (body.address == address) return &body;
    return nullptr;
}

volatile LONG patchedSkips;
bool SkipBody(int i, bool allowPatched) {
    const u32 start = kSiteFn[i];
    const auto* body = FindVanillaBody(start);
    const auto* live = reinterpret_cast<const volatile uint8_t*>(start);
    if (body && body->length && body->bytes) {
        const u32 length = body->length;
        u32 diff = length;
        __try {
            // Read even after a difference: the override requires a fully readable body.
            for (u32 j = 0; j < length; ++j) {
                if (live[j] != body->bytes[j] && diff == length) diff = j;
            }
            if (allowPatched || (diff == length && i != site_GetPlayerActWeapon)) return false;
            // Bytes already established a patch. Locate its rel32 destination for the diagnostic.
            u32 at = start + (diff == length ? 0 : diff), target = 0;
            for (u32 j = 0; j + 5 <= length; ++j) {
                if (live[j] != 0xE8 && live[j] != 0xE9) continue;
                if (diff != length && !(j <= diff && diff < j + 5)) continue;
                u32 rel;
                std::memcpy(&rel, reinterpret_cast<const void*>(start + j + 1), sizeof rel);
                u32 dest = start + j + 5 + rel;
                if (dest >= 0x401000 && dest < 0xce1136) continue;
                at = start + j;
                target = dest;
                break;
            }
            Log("luabinding skip %s: exe function patched at %08X -> %08X (WPN-style)", RegisteredName(i), at, target);
            InterlockedIncrement(&patchedSkips);
            return true;
        } __except(EXCEPTION_EXECUTE_HANDLER) {
            // A partial comparison cannot authorize a swap.
        }
    }
    Log("luabinding skip %s: no vanilla reference", RegisteredName(i));
    InterlockedIncrement(&patchedSkips);
    return true;
}

bool swap(int i, bool restore, bool allowPatched = false) {
    auto& s = sites[i];
    const auto& binding = kTable[PortIdOf(kSiteFn[i])];
    auto* reg = reinterpret_cast<lua::Reg*>(s.entry);
    const auto exe = reinterpret_cast<lua::CFunction>(binding.addr);
    const auto expected = restore ? s.thunk : exe;
    __try {
        if (reg->func != expected || std::strcmp(reg->name, RegisteredName(i))) {
            Log("luabinding skip %s entry=%08X expected=%p found=%p", binding.name, s.entry, expected, reg->func);
            return false;
        }
        if (!restore && SkipBody(i, allowPatched)) return false;
        DWORD old;
        if (!VirtualProtect(&reg->func, sizeof reg->func, PAGE_READWRITE, &old)) {
            Log("luabinding skip %s VirtualProtect error=%lu", binding.name, GetLastError());
            return false;
        }
        auto observed = InterlockedCompareExchangePointer(reinterpret_cast<void* volatile*>(&reg->func),
            reinterpret_cast<void*>(restore ? s.original : s.thunk), reinterpret_cast<void*>(expected));
        DWORD ignored;
        if (!VirtualProtect(&reg->func, sizeof reg->func, old, &ignored))
            Log("luabinding %s protection restore error=%lu", binding.name, GetLastError());
        if (observed != reinterpret_cast<void*>(expected)) {
            Log("luabinding skip %s slot changed to %p", binding.name, observed);
            return false;
        }
        s.original = restore ? nullptr : reinterpret_cast<lua::CFunction>(observed);
        return true;
    } __except(EXCEPTION_EXECUTE_HANDLER) {
        Log("luabinding skip %s unreadable entry=%08X", binding.name, s.entry);
        return false;
    }
}

void Report(CompStats& stats) {
    unsigned used = 0;
    for (auto& site : sites) {
        auto calls = InterlockedCompareExchange64(&site.calls, 0, 0);
        stats.calls += calls;
        used += calls != 0;
    }
    Log("BSPCHECK luaport_patched_skips=%ld", InterlockedCompareExchange(&patchedSkips, 0, 0));
    Log("BSPCHECK luaport_guard_faults=%ld", InterlockedCompareExchange(&faults, 0, 0));
    Log("BSPCHECK luaport_calls=%lld luaport_used=%u", stats.calls, used);
}
} // namespace

void Install() {
    if (!IniInt("luabinding", "enabled", 0)) return;
    const bool writes = IniInt("luabinding", "replace", 0) == 1;
    const int guard = IniInt("luabinding", "guard", -1);
    guardRead = guard == -1 || guard == 1;
    guardWrite = guard == -1 ? writes : guard == 1;
    char only[1024], skip[1024];
    IniString("luabinding", "only", "", only, sizeof only);
    IniString("luabinding", "skip", "", skip, sizeof skip);
    const bool allowPatched = IniInt("luabinding", "allow_wpn_slots", 0) == 1;
    unsigned installed = 0;
    for (int i = 0; i < kSites; ++i) {
        const char* name = RegisteredName(i);
        if (sites[i].original || (sites[i].writes && !writes) ||
            (*only && !listed(only, name)) || listed(skip, name)) continue;
        installed += swap(i, false, allowPatched);
    }
    Log("luabinding installed=%u replace=%d", installed, int(writes));
    static bool registered;
    if (!registered) { CompRegister("luabinding", "replace", &Report); registered = true; }
}

void Restore() {
    for (int i = 0; i < kSites; ++i)
        if (sites[i].original) swap(i, true);
}
} // namespace ultra::luabinding
