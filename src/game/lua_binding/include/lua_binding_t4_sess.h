// lua_binding turn 4, group sess (claude3 port_lua_binding_1211, 11/12/2026). CHUA THU in game.
// Bindings of this group, 1:1 from the exe machine code (capstone, MOD\agents\claude3\port_lua_binding_1211\asm\).
// Order of LB_T4_LIST_SESS = BINDS of test/lb_t4_sess.py. All: `int __fastcall f(lua_State*)`, plain `ret`.
//
// Extra H interface of this group (harness: test\lb_ref_t4_sess.inc, ops 100..119):
//   u32 Local(size)   address of a fresh local object of `size` bytes (the exe keeps it in its stack frame: session
//                     messages built by a constructor and destructed at the end). DLL: a stack/heap buffer of that
//                     size (the exe sizes are noted at each use); its contents are only touched by engine calls.
// Engine-call argument kinds added (test\lb_t4_sess.py EXT_KINDS):
//   'ecxso'  this pointer (ecx) of a constructor / destructor on a Local object (thiscall, given as first logical arg)
//   'so'     pointer to a Local object passed on the stack
#pragma once
namespace luabinding {
namespace sess {
// ---- engine functions (conventions = ENG in test\lb_t4_sess.py)
constexpr u32 F_AwardTracker = 0x4E1CA0,       // AwardTracker_GetSingleton() -> tracker*
    F_TriggerHint = 0x690FD0,                   // AwardTracker_TriggerHint(tracker, NativeString*, 1) ret 8
    F_SendHint = 0x770870,                      // Session_SendHintMessage(session = g+1EF0h, NativeString*) ret 4
    F_Broadcast = 0x76A9F0,                     // Session_Broadcast(session = g+1EF0h, msg*, 0) ret 8 (jmp 0x784790)
    F_StartDialog = 0x451A90,                   // PanelOwner_StartDialogFromLua([g+21E4h], NativeString by value,
                                                //   LuaObject by value) ret 1Ch
    F_MsgE1Ctor = 0x44C970,                     // SessionMessageE1_Construct(ecx = msg, NativeString*, LuaObject by
                                                //   value, 1) ret 1Ch
    F_MsgE1Dtor = 0x44CCE0,                     // SessionMessageE1_Destruct(ecx = msg)
    F_LoadMsgMap = 0x706760,                    // MessageManager_LoadMessageMap([g+21DCh], NativeString*, n) ret 8
    F_UnloadMsgMap = 0x706FC0,                  // MessageManager_UnloadMessageMap([g+21DCh], NativeString*, n) ret 8
    F_MsgE2Ctor = 0x88B6D0,                     // named_message_e2_construct(ecx = msg, NativeString*, n, flag) ret 0Ch
    F_MsgManageDtor = 0x765590;                 // SessionMessage_MANAGE_MESSAGES_Destruct(ecx = msg)
constexpr u32 F_SendToPeer = 0x770B50,         // Session_SendMessageToNonlocalPeer(g+1EF0h, peer, msg*) ret 8
    F_SetCondMsg = 0x90BDA0;                    // MissionScoreRecord_SetConditionMessage(rec, NativeString by value) ret 8
constexpr u32 F_MsgE4Ctor = 0x4C9780,          // SessionMessageE4_BuildSessionManager(ecx = msg, mgr, 1) ret 8
    F_MsgVarClear = 0x4C0FD0,                   // E4 member (msg+1Ch) clear when byte [msg+18h] == 3
    F_MsgVarFree = 0x4C1F70;                    // E4 member (msg+1Ch) destruct
constexpr u32 F_New = 0xBF681B,                // operator new(size) cdecl
    F_VarPushBack = 0x6EDF00,                   // LuaVariantVector_PushBack(vec, const variant*) ret 4
    F_NarrAppend = 0x734870,                    // NarrativeList_Append(list, id, NativeString*, extra) ret 0Ch
    F_NarrReplaceAll = 0x734E50,                // NarrativeList_ReplaceAll (same arguments)
    F_NarrPushFront = 0x7349C0,                 // NarrativeList_PushFrontUnlessSame (same arguments)
    F_ShowCountdown = 0x52B9B0,                 // HudCounters_ShowCountdown(hud, NativeString by value, float) ret 0Ch
    F_CountdownStart = 0x733FF0,                // MissionCountdown_Start(cd, id, f, f, NativeString*, extra) ret 14h
    F_BroadcastCountdown = 0x772B30;            // Session_BroadcastCountdownText(g+1EF0h, id, f, f) ret 0Ch
constexpr u32 F_ReportStringList = 0x979670,   // WarningManager_ReportStringList(mgr, vector<NativeString>*, a1, a2) ret 0Ch
    F_ReportFirstString = 0x976CB0,             // WarningManager_ReportFirstString(mgr, vector<NativeString>*, a1, a2) ret 0Ch
    F_MsgE7Ctor = 0x88B7B0,                     // named_message_e7_construct(ecx = msg, NativeString*) ret 4
    F_MsgE7Dtor = 0x7656E0;                     // SessionMessage_VOICEOVER_Destruct(ecx = msg)
constexpr u32 kKeyParty = 0xD14754, kKeyAi = 0xD14750, kKeyPlayerIndex = 0xD14744, kKeyPlayerSlot = 0xD14738,
              kKeyPlayerName = 0xD1472C, kKeyAiLevel = 0xD14724;   // "party" "ai" "playerindex" "playerslot" ...
constexpr u32 kEndScoreUi = 0xF8A2FC;         // EndSCore: UI object, [vt+198h] ready -> [vt+184h] show
constexpr u32 V_EndReady = 0x198, V_EndShow = 0x184;
constexpr u32 kEmptyStr = 0xF8790C;            // "" used for a NULL NativeString buffer
constexpr u32 kVtMsgBase = 0xD02C68, kVtMsgDead = 0xCE4974, kVtMsgCondition = 0xD035B8;
constexpr u32 kMsgSize = 0x500;                 // >= every message slot of these frames (E1 4E8h, E2 4F0h)

// 0x75B430 SessionMessage_ConstructBase(msg, type) ret 4 (small, pure: inlined): [+0] base vtable, [+4] = 3,
//   [+8] = [+0Ch] = 0, byte [+10h] = type, [+14h] = 0 <= [g+18ECh] <= 7 ? [g+18CCh + 4*[g+18ECh]] : 0
template <class H> void MsgBase(H& h, u32 msg, u32 type) {
    h.W32(msg + 4, 3);
    h.W32(msg + 8, 0);
    h.W32(msg + 0xC, 0);
    h.W32(msg, kVtMsgBase);
    h.W8(msg + 0x10, type);
    const u32 g = h.U32(kGame);
    const i32 n = static_cast<i32>(h.U32(g + 0x18EC));
    h.W32(msg + 0x14, (n >= 0 && n <= 7) ? h.U32(g + 0x18CC + 4 * static_cast<u32>(n)) : 0u);
}
// 0x4B4750 MissionScoring_GetCommitRecord(g) (pure): a = [g+21A0h]; a + 4 + 284h * [a+1424h]
template <class H> u32 CommitRecord(H& h) {
    const u32 a = h.U32(h.U32(kGame) + 0x21A0);
    return h.U32(a + 0x1424) * 0x284u + a + 4;
}
// 0x449AF0 NativeString_NotEqualCaseInsensitive / 0x435C40 NativeString_EqualsInsensitive (pure; CRT _stricmp in the
// C locale folds A..Z only). NativeString = {len, buf}.
inline bool StrICmpNe(const char* a, const char* b) {
    for (;; ++a, ++b) {
        int x = static_cast<unsigned char>(*a), y = static_cast<unsigned char>(*b);
        if (x >= 'A' && x <= 'Z') x += 32;
        if (y >= 'A' && y <= 'Z') y += 32;
        if (x != y) return true;
        if (x == 0) return false;
    }
}
template <class H> bool HStrICmpNe(H& h, u32 a, u32 b) {   // the same on exe memory
    for (u32 i = 0;; ++i) {
        int x = h.U8(a + i), y = h.U8(b + i);
        if (x >= 'A' && x <= 'Z') x += 32;
        if (y >= 'A' && y <= 'Z') y += 32;
        if (x != y) return true;
        if (x == 0) return false;
    }
}
template <class H> bool NStrNotEqualI(H& h, u32 a, u32 b) {
    if (h.U32(a) == 0) return h.U32(b) != 0;
    if (h.U32(b) == 0) return true;
    return HStrICmpNe(h, h.U32(a + 4), h.U32(b + 4));
}
// b given as (len, char*) of a NativeString built from a C string
template <class H> bool NStrEqualsI(H& h, u32 a, u32 blen, u32 bbuf) {
    const u32 alen = h.U32(a);
    if (alen != blen) return false;
    if (alen == 0) return true;
    return !HStrICmpNe(h, h.U32(a + 4), bbuf);
}
// 0x54D3C0: cvttss2si [ecx+54h]
inline i32 Cvtt(float f) {
    if (!(f >= -2147483648.0f && f < 2147483648.0f)) return INT32_MIN;
    return static_cast<i32>(f);
}
// the exe copies the NativeString (Resize + memcpy of len bytes): touch the source bytes like memcpy does
template <class H> void CopyTouch(H& h, u32 ns) {
    const u32 n = h.U32(ns);
    if (n != 0) {
        const u32 b = h.U32(ns + 4);
        h.U8(b);
        h.U8(b + n - 1);
    }
}
template <class H> i32 HintDuration(H& h) { return Cvtt(h.F32(h.U32(h.U32(kGui) + 0xA8) + 0x54)); }
constexpr u32 kHintIdKey = 0xD15934, kDurationKey = 0xCF7B2C;   // "HintID", "duration"
}  // namespace sess

// 0x8D1F50 ShowHint(name): only when [g+624h] == 0:
//   TriggerHint(AwardTracker(), &NativeString(tostring(arg1)), 1); SendHintMessage(g+1EF0h, &NativeString(tostring(arg1)))
template <class H> int ShowHint(H& h) {
    using namespace sess;
    if (h.U32(h.U32(kGame) + 0x624) == 0) {
        const u32 s = h.ArgStr(0);
        h.StrOrCrash(s);
        const u32 t = h.E(F_AwardTracker, 0);
        h.E(F_TriggerHint, t, {s, 1u});
        const u32 s2 = h.ArgStr(0);
        h.StrOrCrash(s2);
        h.E(F_SendHint, h.U32(kGame) + 0x1EF0, {s2});
    }
    return h.Results();
}

// 0x8B0540 StartDialog(name, data): StartDialogFromLua([g+21E4h], NativeString(tostring(arg1)) by value, arg2 by
//   value); [g+1FE4h] == 1 -> msg = E1(&NativeString(tostring(arg1)), arg2, 1); Broadcast(g+1EF0h, &msg, 0); ~msg
template <class H> int StartDialog(H& h) {
    using namespace sess;
    const u32 s = h.ArgStr(0);
    h.StrOrCrash(s);
    h.E(F_StartDialog, h.U32(h.U32(kGame) + 0x21E4), {s, 1u});
    if (h.U32(h.U32(kGame) + 0x1FE4) == 1) {
        const u32 s2 = h.ArgStr(0);
        h.StrOrCrash(s2);
        const u32 msg = h.Local(kMsgSize);
        h.E(F_MsgE1Ctor, 0, {msg, s2, 1u, 1u});
        h.E(F_Broadcast, h.U32(kGame) + 0x1EF0, {msg, 0u});
        h.E(F_MsgE1Dtor, 0, {msg});
    }
    return h.Results();
}

// 0x8C61C0 LoadMessageMap(name, n) / 0x8C6490 UnloadMessageMap(name, n) (same body, other manager call and the E2
//   flag 0 / 1): mm([g+21DCh], &NativeString(tostring(arg1)), GetInteger(arg2)); [g+1FE4h] == 1 ->
//   msg = E2(&NativeString(tostring(arg1)), GetInteger(arg2), flag); Broadcast(g+1EF0h, &msg, 0); ~msg
template <class H> int MessageMapImpl(H& h, u32 fn, u32 flag) {
    using namespace sess;
    const u32 s = h.ArgStr(0);
    h.StrOrCrash(s);
    const i32 n = LuaGetInteger(h.ArgNum(1));
    h.E(fn, h.U32(h.U32(kGame) + 0x21DC), {s, u32(n)});
    if (h.U32(h.U32(kGame) + 0x1FE4) == 1) {
        const u32 s2 = h.ArgStr(0);
        h.StrOrCrash(s2);
        const i32 n2 = LuaGetInteger(h.ArgNum(1));
        const u32 msg = h.Local(kMsgSize);
        h.E(F_MsgE2Ctor, 0, {msg, s2, u32(n2), flag});
        h.E(F_Broadcast, h.U32(kGame) + 0x1EF0, {msg, 0u});
        h.E(F_MsgManageDtor, 0, {msg});
    }
    return h.Results();
}
template <class H> int LoadMessageMap(H& h) { return MessageMapImpl(h, sess::F_LoadMsgMap, 0); }
template <class H> int UnloadMessageMap(H& h) { return MessageMapImpl(h, sess::F_UnloadMsgMap, 1); }

// 0x8BBE00 Scoring_SetConditionMessage([slot,] text): slot = [g+18ECh], multiplayer ([g+1FE4h] != 0): slot =
//   GetInteger(arg1) and the text is arg2. s = NativeString(tostring(text)); p = [g+18CCh+4*slot];
//   peer = [p+50h] (EXE CRASH p bad); peer != 0: msg (stack, 648h bytes) = ConstructBase(15h); [+4] = 1, [+0] =
//   D035B8h, [+18h] = 15h, [+1Ch] = slot, strcpy(msg+7Ch, s.buf ? s.buf : "") (unbounded, as the exe);
//   byte [[g+18CCh+4*slot]+0Bh] != 0 ? SendMessageToNonlocalPeer(g+1EF0h, peer, &msg) :
//   SetConditionMessage(CommitRecord(), NativeString copy of s by value); [+0] = CE4974h (inline destructor)
template <class H> int ScoringSetConditionMessage(H& h) {
    using namespace sess;
    const u32 g = h.U32(kGame);
    u32 slot = h.U32(g + 0x18EC);
    int k = 0;
    if (h.U32(g + 0x1FE4) != 0) {
        slot = static_cast<u32>(LuaGetInteger(h.ArgNum(0)));
        k = 1;
    }
    const u32 s = h.ArgStr(k);
    h.StrOrCrash(s);
    const u32 p = h.U32(h.U32(kGame) + slot * 4 + 0x18CC);
    const u32 peer = h.U32(p + 0x50);
    if (peer != 0) {
        const u32 msg = h.Local(0x650);
        MsgBase(h, msg, 0x15);
        h.W32(msg + 4, 1);
        h.W32(msg, kVtMsgCondition);
        h.W32(msg + 0x18, 0x15);
        h.W32(msg + 0x1C, slot);
        for (u32 i = 0;; ++i) {                 // strcpy (the exe has no bound either)
            const u32 c = h.U8(s + i);
            h.W8(msg + 0x7C + i, c);
            if (c == 0) break;
        }
        const u32 q = h.U32(h.U32(kGame) + slot * 4 + 0x18CC);
        if (h.U8(q + 0xB) != 0) h.E(F_SendToPeer, h.U32(kGame) + 0x1EF0, {peer, msg});
        else h.E(F_SetCondMsg, CommitRecord(h), {s});
        h.W32(msg, kVtMsgDead);
    }
    return h.Results();
}

// 0x8D2850 IsHintActive([name]): AwardTracker_CopyActiveHintName (0x68E5B0, pure: copy of NativeString [t+60h]) =
//   name. No argument: name != "" (NotEqualCaseInsensitive) -> returns {HintID = name, duration = HintDuration()}
//   (tracker and name fetched again). With an argument: EqualsInsensitive(name, NativeString(tostring(arg1))) ->
//   returns HintDuration() (cvttss2si [[[E198C4h]+A8h]+54h]); else nothing.
template <class H> int IsHintActive(H& h) {
    using namespace sess;
    if (h.ArgCount() == 0) {
        const u32 t = h.E(F_AwardTracker, 0);
        CopyTouch(h, t + 0x60);
        if (h.U32(t + 0x60) != 0) {          // NotEqualCaseInsensitive(name, "") == (name.len != 0)
            h.NewTable();
            const u32 t2 = h.E(F_AwardTracker, 0);
            CopyTouch(h, t2 + 0x60);
            h.SetFieldNStr(kHintIdKey, t2 + 0x60);
            h.SetFieldInt(kDurationKey, HintDuration(h));
        }
    } else {
        const u32 s = h.ArgStr(0);
        h.StrOrCrash(s);
        u32 n = 0;
        while (h.U8(s + n)) ++n;
        const u32 t = h.E(F_AwardTracker, 0);
        CopyTouch(h, t + 0x60);
        if (NStrEqualsI(h, t + 0x60, n, s)) h.PushInt(HintDuration(h));
    }
    return h.Results();
}

// 0x8AFFC0 EndSCore(): no call frame, returns 0 (no ResultCount). Multiplayer host ([g+1FE4h] == 1) and byte
//   [g+1EF4h] == 0: byte [g+1EF4h] = 1; msg = E4(ecx = msg, [g+18C8h], 1) (BuildSessionManager 0x4C9780 ret 8);
//   Broadcast(g+1EF0h, &msg, 0); inline ~msg: byte [msg+18h] == 3 -> 0x4C0FD0(msg+1Ch); 0x4C1F70(msg+1Ch).
//   Then n = number of the 8 player slots s = g+750h+118h*k with byte s[0] != 0 && (s[1] == 0 || s[2] != 0);
//   n == 1 and o = [F8A2FCh] != 0 and (bool) o->[vt+198h]() -> o->[vt+184h]() (o read again).
template <class H> int EndSCore(H& h) {
    using namespace sess;
    const u32 g = h.U32(kGame);
    if (h.U32(g + 0x1FE4) != 1 || h.U8(g + 0x1EF4) != 0) return 0;
    h.W8(g + 0x1EF4, 1);
    const u32 msg = h.Local(0x30);                       // exe frame slot esp+14h..44h
    h.E(F_MsgE4Ctor, 0, {msg, h.U32(h.U32(kGame) + 0x18C8), 1u});
    h.E(F_Broadcast, h.U32(kGame) + 0x1EF0, {msg, 0u});
    if (h.U8(msg + 0x18) == 3) h.E(F_MsgVarClear, 0, {msg + 0x1C});
    h.E(F_MsgVarFree, 0, {msg + 0x1C});
    const u32 g2 = h.U32(kGame);
    int n = 0;
    for (u32 k = 0; k < 8; ++k) {
        const u32 s = g2 + 0x750 + 0x118 * k;
        if (h.U8(s) != 0 && (h.U8(s + 1) == 0 || h.U8(s + 2) != 0)) ++n;
    }
    if (n == 1) {
        const u32 o = h.U32(kEndScoreUi);
        if (o != 0 && Lo(h.V(o, V_EndReady))) h.V(h.U32(kEndScoreUi), V_EndShow);
    }
    return 0;
}

// ---- LuaStateHolder bindings: LuaStateHolder(L) + LuaScriptOverrideList; 0x887120 collects every Lua argument
// into a vector of 14h-byte variants {vt D0E6F4h, type, value, 0, 0} (BuildVariantFromStack 0x886E00: number /
// boolean -> type 0 float, string -> type 1 NativeString*, userdata 4, table 5 map*, nil 6). H.ArgVariants() gives
// that vector {data, count, cap} (DLL: the exe's own collector on a LuaScriptOverrideList, freed by Tidy 0x887670
// after the binding). Variant k value = [data + 14h*k + 8].
// Variants 2.. (3.. for Countdown: 4..) are copied into a new vector {0,0,0} (operator new 0xBF681B(0Ch)) by
// LuaVariantVector_PushBack 0x6EDF00; the engine call takes ownership.
template <class H> u32 ExtraVariants(H& h, u32 data, i32 n, i32 first) {
    if (n < first + 1) return 0;
    const u32 vec = h.E(sess::F_New, 0, {0xCu});
    h.W32(vec, 0);
    h.W32(vec + 4, 0);
    h.W32(vec + 8, 0);
    for (i32 i = first; i < n; ++i) h.E(sess::F_VarPushBack, vec, {data + 0x14 * static_cast<u32>(i)});
    return vec;
}

// 0x8B0C10 MissionNarrative / 0x8B1010 MissionNarrativeOverride / 0x8B0E10 MissionNarrativeUrgent (id, text, ...):
//   no call frame, returns 0. v = variants; str = n >= 2 ? copy of NativeString* v1 : ""; extra = n >= 3 ? new vector
//   of v2.. : 0; NarrativeList_{Append 0x734870, ReplaceAll 0x734E50, PushFrontUnlessSame 0x7349C0}([g+21E8h],
//   value(v0), &str, extra) ret 0Ch. EXE CRASH: no argument (data 0), v1 not a string (its value is not a pointer).
template <class H> int NarrativeImpl(H& h, u32 fn) {
    using namespace sess;
    const u32 v = h.ArgVariants();
    const u32 data = h.U32(v);
    const i32 n = static_cast<i32>(h.U32(v + 4));
    u32 str = 0, extra = 0;
    if (n >= 2) {
        str = h.U32(data + 0x1C);
        CopyTouch(h, str);
        extra = ExtraVariants(h, data, n, 2);
    }
    h.E(fn, h.U32(h.U32(kGame) + 0x21E8), {h.U32(data + 8), str, extra});
    return 0;
}
template <class H> int MissionNarrative(H& h) { return NarrativeImpl(h, sess::F_NarrAppend); }
template <class H> int MissionNarrativeOverride(H& h) { return NarrativeImpl(h, sess::F_NarrReplaceAll); }
template <class H> int MissionNarrativeUrgent(H& h) { return NarrativeImpl(h, sess::F_NarrPushFront); }

// 0x8B16E0 Countdown(text, a, b [, text2, ...]): no call frame, returns 0. v = variants; str = n >= 4 ? copy of v3 :
//   ""; extra = n >= 5 ? new vector of v4.. : 0; HudCounters_ShowCountdown([[E198C4h]+C8h], copy of NativeString* v0
//   by value, float v2) ret 0Ch; MissionCountdown_Start([g+21E8h], value(v0), float v1, float v2, &str, extra)
//   ret 14h; [g+1FE4h] == 1 -> Session_BroadcastCountdownText(g+1EF0h, value(v0), v1, v2) ret 0Ch.
//   Floats go through fld/fstp dword (SNaN quieted). EXE CRASH: no argument, v0 not a string.
template <class H> int Countdown(H& h) {
    using namespace sess;
    const u32 v = h.ArgVariants();
    const u32 data = h.U32(v);
    const i32 n = static_cast<i32>(h.U32(v + 4));
    u32 str = 0, extra = 0;
    if (n >= 4) {
        str = h.U32(data + 0x44);
        CopyTouch(h, str);
        extra = ExtraVariants(h, data, n, 4);
    }
    auto q = [&](u32 a) { return BitsOf(spawn::QuietF(FloatBits(h.U32(a)))); };
    const u32 f2 = q(data + 0x30);
    const u32 s0 = h.U32(data + 8);
    CopyTouch(h, s0);
    h.E(F_ShowCountdown, h.U32(h.U32(kGui) + 0xC8), {s0, f2});
    const u32 b2 = q(data + 0x30), b1 = q(data + 0x1C);
    h.E(F_CountdownStart, h.U32(h.U32(kGame) + 0x21E8), {h.U32(data + 8), b1, b2, str, extra});
    const u32 g = h.U32(kGame);
    const u32 st = h.U32(g + 0x1FE4);
    if (st != 0 && st == 1) h.E(F_BroadcastCountdown, g + 0x1EF0, {h.U32(data + 8), q(data + 0x1C), q(data + 0x30)});
    return 0;
}

// ArgIsInteger (0xB66A60): lua_binding_t3.h
// MS STL checked map iterator ++ (0x57F4A0 nil flag at node+15h, 0x57F920 / 0x57F3C0 at node+1Dh):
//   right not nil -> leftmost of right; else climb while node == parent->right; node = parent
template <class H> u32 TreeNext(H& h, u32 node, u32 nil) {
    u32 r = h.U32(node + 8);
    if (h.U8(r + nil) == 0) {
        for (u32 l = h.U32(r); h.U8(l + nil) == 0; l = h.U32(r)) r = l;
        return r;
    }
    u32 p = h.U32(node + 4);
    while (h.U8(p + nil) == 0 && node == h.U32(p + 8)) {
        node = p;
        p = h.U32(p + 4);
    }
    return p;
}

// 0x8BC9B0 ScoringGetPlayerShotDown([slot]): slot = (argc == 1 && IsInteger(arg1)) ? GetIntegerOrDefault(arg1, 0)
//   (0xB66380: float + _ftol2) : 0; rec = [g+21A0h] + 4 + 284h*slot; sum over the map rec+0B4h (header [rec+0B8h],
//   nodes nil flag +1Dh) entries with key [n+0Ch] == 1 of their map n+10h (header [n+14h], nil +1Dh) of their map
//   m+10h (header [m+14h], nil +15h): key [k+0Ch] in 7..12 -> sum += [k+10h]; returns sum (PushInteger).
//   The exe re-reads g and the outer header each outer step; checked-iterator asserts never fire on a sane map.
template <class H> int ScoringGetPlayerShotDown(H& h) {
    i32 slot = 0;
    if (h.ArgCount() == 1 && ArgIsInteger(h, 0)) slot = LuaGetInteger(h.ArgNum(0));
    const u32 off = static_cast<u32>(slot) * 0x284u;
    u32 sum = 0;
    u32 n = h.U32(h.U32(h.U32(h.U32(kGame) + 0x21A0) + 4 + off + 0xB8));
    for (;;) {
        const u32 head = h.U32(h.U32(h.U32(kGame) + 0x21A0) + 4 + off + 0xB8);
        if (n == head) break;
        if (h.U32(n + 0xC) == 1) {
            for (u32 m = h.U32(h.U32(n + 0x14)); m != h.U32(n + 0x14); m = TreeNext(h, m, 0x1D)) {
                const u32 end3 = h.U32(m + 0x14);
                for (u32 k = h.U32(end3); k != h.U32(m + 0x14); k = TreeNext(h, k, 0x15)) {
                    const u32 key = h.U32(k + 0xC);
                    if (key >= 7 && key <= 12) sum += h.U32(k + 0x10);
                }
            }
        }
        n = TreeNext(h, n, 0x1D);
    }
    h.PushInt(static_cast<i32>(sum));
    return h.Results();
}

// 0x8BCF10 GetPlayerDetails(): t = {}; for the 8 player records p = [g+18CCh+4*i] (g re-read) with byte p[8] != 0
//   and !(p[9] != 0 && p[0Ah] == 0): t[i] = {} (SetNewTableAtIndex), s = t[i] (GetByIndex): s.party = [p+28h],
//   s.ai = bool byte p[9], s.playerindex = [p+1Ch], s.playerslot = i, s.playerName = C string p+58h,
//   s.ailevel = [p+2Ch]. Returns t. EXE CRASH: p = 0.
template <class H> int GetPlayerDetails(H& h) {
    using namespace sess;
    h.NewTable();
    for (u32 i = 0; i < 8; ++i) {
        const u32 p = h.U32(h.U32(kGame) + 0x18CC + 4 * i);
        if (h.U8(p + 8) == 0) continue;
        if (h.U8(p + 9) != 0 && h.U8(p + 0xA) == 0) continue;
        const int t = static_cast<int>(i);
        h.NewSubTable(t);
        h.SetFieldInt(kKeyParty, static_cast<i32>(h.U32(p + 0x28)), t);
        h.SetFieldBool(kKeyAi, h.U8(p + 9), t);
        h.SetFieldInt(kKeyPlayerIndex, static_cast<i32>(h.U32(p + 0x1C)), t);
        h.SetFieldInt(kKeyPlayerSlot, t, t);
        h.SetFieldCStr(kKeyPlayerName, p + 0x58, t);
        h.SetFieldInt(kKeyAiLevel, static_cast<i32>(h.U32(p + 0x2C)), t);
    }
    return h.Results();
}

// Lua argument k as a list of strings into the vector<NativeString> sv (CheckedNativeStringVector_Append 0x450540
// per element): IsString(arg) -> NativeString(tostring(arg)); else every value of the table arg in lua_next order:
// tostring(value) (NULL -> strlen crash). Non-table, non-string -> lua_next error.
template <class H> void ArgStrings(H& h, int k, u32 sv) {
    if (h.ArgType(k) == 4) {
        const u32 s = h.ArgStr(k);
        h.StrOrCrash(s);
        h.StrVecAppend(sv, s);
        return;
    }
    for (int i = 0;; ++i) {
        const u32 s = h.ArgTableStr(k, i);
        if (s == 0xFFFFFFFFu) break;
        h.StrOrCrash(s);
        h.StrVecAppend(sv, s);
    }
}

// 0x8D0EA0 OverrideMessage(texts [, unit1 [, unit2]]): sv = vector<NativeString> {?, 0, 0, 0}; a1 = a2 = 0;
//   argc >= 1 -> ArgStrings(arg1); argc >= 2 -> a1 = arg2.Ptr; argc >= 3 -> a2 = arg3.Ptr;
//   WarningManager_ReportStringList([F8A0C4h], &sv, a1, a2) ret 0Ch; destroy sv.
template <class H> int OverrideMessage(H& h) {
    using namespace sess;
    const u32 sv = h.Local(0x10);
    h.W32(sv + 4, 0);
    h.W32(sv + 8, 0);
    h.W32(sv + 0xC, 0);
    u32 a1 = 0, a2 = 0;
    const int argc = h.ArgCount();
    if (argc >= 1) ArgStrings(h, 0, sv);
    if (argc >= 2) a1 = h.ArgPtr(1);
    if (argc >= 3) a2 = h.ArgPtr(2);
    h.E(F_ReportStringList, h.U32(kListenerMgr2), {sv, a1, a2});
    return h.Results();
}

// 0x8D08B0 DisplayMessage([slot,] texts [, unit1 [, unit2]]): IsInteger(arg1) (result unused); local = target =
//   [g+18ECh]; k = 0; IsInteger(arg1) -> target = GetInteger(arg1), k = 1; ArgStrings(arg k+1) into sv;
//   argc >= 3 -> a1 = arg(k+2).Ptr; argc >= 4 -> a2 = arg(k+3).Ptr (the exe compares argc with 3 / 4 whatever k is).
//   target == local: WarningManager_ReportFirstString([F8A0C4h], &sv, a1, a2) ret 0Ch. Else p = [g+18CCh+4*target]:
//   byte p[8] != 0, !(p[9] != 0 && p[0Ah] == 0), peer = [p+50h] != 0: sv empty -> CRT invalid parameter (EXE CRASH);
//   msg = E7(ecx = msg, &sv[0]) ret 4; SendMessageToNonlocalPeer(g+1EF0h, peer, &msg); ~E7.
template <class H> int DisplayMessage(H& h) {
    using namespace sess;
    ArgIsInteger(h, 0);
    const u32 sv = h.Local(0x10);
    h.W32(sv + 4, 0);
    h.W32(sv + 8, 0);
    h.W32(sv + 0xC, 0);
    const u32 local = h.U32(h.U32(kGame) + 0x18EC);
    u32 target = local, a1 = 0, a2 = 0;
    int k = 0;
    if (ArgIsInteger(h, 0)) {
        target = static_cast<u32>(LuaGetInteger(h.ArgNum(0)));
        k = 1;
    }
    ArgStrings(h, k, sv);
    if (h.ArgCount() >= 3) a1 = h.ArgPtr(k + 1);
    if (h.ArgCount() >= 4) a2 = h.ArgPtr(k + 2);
    if (target == local) {
        h.E(F_ReportFirstString, h.U32(kListenerMgr2), {sv, a1, a2});
        return h.Results();
    }
    const u32 p = h.U32(h.U32(kGame) + target * 4 + 0x18CC);
    if (h.U8(p + 8) == 0) return h.Results();
    if (h.U8(p + 9) != 0 && h.U8(p + 0xA) == 0) return h.Results();
    if (h.U32(p + 0x50) == 0) return h.Results();
    const u32 first = h.U32(sv + 4);
    if (first == 0 || ((h.U32(sv + 8) - first) >> 3) == 0) h.Crash("DisplayMessage: empty text list (CRT invalid parameter)");
    const u32 msg = h.Local(kMsgSize);
    h.E(F_MsgE7Ctor, 0, {msg, h.U32(sv + 4)});
    h.E(F_SendToPeer, h.U32(kGame) + 0x1EF0, {h.U32(p + 0x50), msg});
    h.E(F_MsgE7Dtor, 0, {msg});
    return h.Results();
}
}  // namespace luabinding

#define LB_T4_LIST_SESS(X)                                                                                            \
    X(ShowHint, 0x8D1F50) X(StartDialog, 0x8B0540) X(LoadMessageMap, 0x8C61C0) X(UnloadMessageMap, 0x8C6490)         \
    X(ScoringSetConditionMessage, 0x8BBE00) X(IsHintActive, 0x8D2850) X(EndSCore, 0x8AFFC0)                \
    X(MissionNarrative, 0x8B0C10) X(MissionNarrativeOverride, 0x8B1010) X(MissionNarrativeUrgent, 0x8B0E10)          \
    X(Countdown, 0x8B16E0) X(ScoringGetPlayerShotDown, 0x8BC9B0) X(GetPlayerDetails, 0x8BCF10)                      \
    X(OverrideMessage, 0x8D0EA0) X(DisplayMessage, 0x8D08B0)
